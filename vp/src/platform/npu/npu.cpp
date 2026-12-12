#include "npu.h"

#include <algorithm>
#include <cstring>
#include <iostream>
#include <memory>
#include <limits>
#include <stdexcept>
#include <sstream>
#include <string>
#include <vector>

// Define dst_config.hpp content directly since npu_toolchain is read-only
#define DST_PROJECT_NAME "dst"
#define DST_VERSION_MAJOR "2"
#define DST_VERSION_MINOR "9"
#define DST_VERSION_PATCH "0"
#define DST_VERSION "2.9.0"
#define DST_USE_OPENMP 1

#include <dst/npu_simulator.hpp>
#include <dst/npuv1/npuv1_simulator.hpp>
#include <dst/sim_space.hpp>

#include "util/propertytree.h"

namespace {
constexpr uint64_t kLowMask = 0xFFFFFFFFULL;

inline uint32_t low32(uint64_t v) {
    return static_cast<uint32_t>(v & kLowMask);
}

inline uint32_t high32(uint64_t v) {
    return static_cast<uint32_t>((v >> 32) & kLowMask);
}

inline void set_low32(uint64_t &v, uint32_t low) {
    v = (v & 0xFFFFFFFF00000000ULL) | static_cast<uint64_t>(low);
}

inline void set_high32(uint64_t &v, uint32_t high) {
    v = (v & kLowMask) | (static_cast<uint64_t>(high) << 32);
}
}  // namespace

SimpleNPU::SimpleNPU(sc_module_name name, uint32_t irq_number) : irq_number(irq_number) { //构造函数
    // 属性名是 npu_clock_cycle_period，不会匹配到 vppp.clock_cycle_period。
    VPPP_PROPERTY_GET("SimpleNPU." + std::string(name), "npu_clock_cycle_period", sc_core::sc_time,
                      npu_clock_cycle_period);

    tsock.register_b_transport(this, &SimpleNPU::b_transport);

    ext = new tlm_ext_initiator(this);
    trans.set_extension<tlm_ext_initiator>(ext);
    SC_THREAD(run);//唯一线程

    stat = STATE_IDLE;
    err = ERR_NONE;
}

SimpleNPU::~SimpleNPU() {
    ext = nullptr;
}

void SimpleNPU::set_error(ErrorCode code, const char *msg) {
    err = static_cast<uint32_t>(code);
    stat = STATE_ERROR;
    if (msg != nullptr) {
        SC_REPORT_ERROR("SimpleNPU", msg);
    }
}

bool SimpleNPU::check_u64_nonzero(uint64_t value, const char *name) {
    if (value == 0) {
        set_error(ERR_PARAMS, name);
        return false;
    }
    return true;
}

bool SimpleNPU::has_task_configuration() const {
    return task_inst_bin_size != 0 && task_io_size != 0;
}

bool SimpleNPU::has_legacy_configuration() const {
    return inst_size != 0 && len != 0;
}

void SimpleNPU::_copy_block(uint32_t off, uint32_t n) {
    do_transaction(tlm::TLM_READ_COMMAND, src + off, &buffer[0], n);
    do_transaction(tlm::TLM_WRITE_COMMAND, dst + off, &buffer[0], n);
}

void SimpleNPU::_perform_memcpy() {
    uint32_t n = len;
    uint32_t off = 0;

    while (n > buffer.size()) {
        _copy_block(off, buffer.size());
        n -= buffer.size();
        off += buffer.size();
    }

    if (n > 0) {
        _copy_block(off, n);
    }
}

void SimpleNPU::_read_memory(uint64_t addr, std::vector<uint8_t> &data) {
    uint64_t off = 0;
    while (off < data.size()) {
        const uint32_t chunk_size = static_cast<uint32_t>(
            std::min<uint64_t>(buffer.size(), static_cast<uint64_t>(data.size()) - off));
        do_transaction(tlm::TLM_READ_COMMAND, addr + off, &buffer[0], chunk_size);
        std::memcpy(&data[static_cast<size_t>(off)], &buffer[0], chunk_size);
        off += chunk_size;
    }
}

void SimpleNPU::_write_memory(uint64_t addr, const std::vector<uint8_t> &data) {
    uint64_t off = 0;
    while (off < data.size()) {
        const uint32_t chunk_size = static_cast<uint32_t>(
            std::min<uint64_t>(buffer.size(), static_cast<uint64_t>(data.size()) - off));
        std::memcpy(&buffer[0], &data[static_cast<size_t>(off)], chunk_size);
        do_transaction(tlm::TLM_WRITE_COMMAND, addr + off, &buffer[0], chunk_size);
        off += chunk_size;
    }
}

int8_t SimpleNPU::clamp_i8(int32_t value) {
    if (value > 127) {
        return 127;
    }
    if (value < -128) {
        return -128;
    }
    return static_cast<int8_t>(value);
}

void SimpleNPU::_perform_conv2d_i8() {
    const uint32_t channels = feature_channels == 0 ? 1 : feature_channels;
    const uint32_t k = kernel_size == 0 ? 3 : kernel_size;
    const uint32_t s = stride == 0 ? 1 : stride;

    if (src == 0 || dst == 0 || wgt_addr == 0 || feature_width == 0 || feature_height == 0) {
        set_error(ERR_PARAMS, "Conv2D requires src/dst/weight addresses and feature dimensions");
        return;
    }
    if (k != 3 || s != 1 || feature_width < k || feature_height < k) {
        set_error(ERR_SUPPORT, "Only 3x3 stride-1 INT8 Conv2D is supported");
        return;
    }

    const uint32_t out_w = (feature_width - k) / s + 1;
    const uint32_t out_h = (feature_height - k) / s + 1;
    const uint64_t input_bytes = static_cast<uint64_t>(channels) * feature_width * feature_height;
    const uint64_t weight_bytes = static_cast<uint64_t>(channels) * k * k;
    const uint64_t output_bytes = static_cast<uint64_t>(channels) * out_w * out_h;
    if (input_bytes > std::numeric_limits<size_t>::max() ||
        weight_bytes > std::numeric_limits<size_t>::max() ||
        output_bytes > std::numeric_limits<size_t>::max()) {
        set_error(ERR_MEMORY, "Conv2D tensor size overflow");
        return;
    }

    std::vector<uint8_t> input(static_cast<size_t>(input_bytes));
    std::vector<uint8_t> weights(static_cast<size_t>(weight_bytes));
    std::vector<uint8_t> output(static_cast<size_t>(output_bytes), 0);
    _read_memory(src, input);
    _read_memory(wgt_addr, weights);

    for (uint32_t ch = 0; ch < channels; ++ch) {
        const uint32_t in_plane = feature_width * feature_height;
        const uint32_t out_plane = out_w * out_h;
        const uint32_t weight_plane = k * k;
        for (uint32_t oy = 0; oy < out_h; ++oy) {
            for (uint32_t ox = 0; ox < out_w; ++ox) {
                int32_t acc = 0;
                for (uint32_t ky = 0; ky < k; ++ky) {
                    for (uint32_t kx = 0; kx < k; ++kx) {
                        const uint32_t in_index = ch * in_plane + (oy + ky) * feature_width + (ox + kx);
                        const uint32_t w_index = ch * weight_plane + ky * k + kx;
                        acc += static_cast<int32_t>(static_cast<int8_t>(input[in_index])) *
                               static_cast<int32_t>(static_cast<int8_t>(weights[w_index]));
                    }
                }
                output[ch * out_plane + oy * out_w + ox] = static_cast<uint8_t>(clamp_i8(acc));
            }
        }
    }

    _write_memory(dst, output);
}

void SimpleNPU::_perform_maxpool2d_i8() {
    const uint32_t channels = feature_channels == 0 ? 1 : feature_channels;
    const uint32_t window = pool_size == 0 ? 2 : pool_size;
    const uint32_t s = stride == 0 ? window : stride;

    if (src == 0 || dst == 0 || feature_width == 0 || feature_height == 0) {
        set_error(ERR_PARAMS, "MaxPool2D requires src/dst addresses and feature dimensions");
        return;
    }
    if (window != 2 || s != 2 || feature_width < window || feature_height < window) {
        set_error(ERR_SUPPORT, "Only 2x2 stride-2 INT8 MaxPool2D is supported");
        return;
    }

    const uint32_t out_w = feature_width / window;
    const uint32_t out_h = feature_height / window;
    const uint64_t input_bytes = static_cast<uint64_t>(channels) * feature_width * feature_height;
    const uint64_t output_bytes = static_cast<uint64_t>(channels) * out_w * out_h;
    if (input_bytes > std::numeric_limits<size_t>::max() ||
        output_bytes > std::numeric_limits<size_t>::max()) {
        set_error(ERR_MEMORY, "MaxPool2D tensor size overflow");
        return;
    }

    std::vector<uint8_t> input(static_cast<size_t>(input_bytes));
    std::vector<uint8_t> output(static_cast<size_t>(output_bytes), 0);
    _read_memory(src, input);

    for (uint32_t ch = 0; ch < channels; ++ch) {
        const uint32_t in_plane = feature_width * feature_height;
        const uint32_t out_plane = out_w * out_h;
        for (uint32_t oy = 0; oy < out_h; ++oy) {
            for (uint32_t ox = 0; ox < out_w; ++ox) {
                int8_t max_value = static_cast<int8_t>(input[ch * in_plane + (oy * s) * feature_width + ox * s]);
                for (uint32_t ky = 0; ky < window; ++ky) {
                    for (uint32_t kx = 0; kx < window; ++kx) {
                        const uint32_t in_index = ch * in_plane + (oy * s + ky) * feature_width + (ox * s + kx);
                        const int8_t candidate = static_cast<int8_t>(input[in_index]);
                        if (candidate > max_value) {
                            max_value = candidate;
                        }
                    }
                }
                output[ch * out_plane + oy * out_w + ox] = static_cast<uint8_t>(max_value);
            }
        }
    }

    _write_memory(dst, output);
}

void SimpleNPU::_perform_npu_process_legacy() {
    if (!check_u64_nonzero(inst_size, "Legacy mode requires INST_SIZE > 0")) {
        return;
    }
    if (!check_u64_nonzero(len, "Legacy mode requires LEN > 0")) {
        return;
    }

    std::vector<uint8_t> fmp_in_data(len);
    uint32_t off = 0;
    while (off < len) {
        uint32_t chunk_size = std::min(static_cast<uint32_t>(buffer.size()), len - off);
        do_transaction(tlm::TLM_READ_COMMAND, src + off, &buffer[0], chunk_size);
        std::memcpy(&fmp_in_data[off], &buffer[0], chunk_size);
        off += chunk_size;
    }

    std::vector<uint8_t> inst_data(inst_size);
    off = 0;
    while (off < inst_size) {
        uint32_t chunk_size = std::min(static_cast<uint32_t>(buffer.size()), inst_size - off);
        do_transaction(tlm::TLM_READ_COMMAND, inst_addr + off, &buffer[0], chunk_size);
        std::memcpy(&inst_data[off], &buffer[0], chunk_size);
        off += chunk_size;
    }

    std::vector<uint8_t> wgt_data(wgt_size);
    off = 0;
    while (off < wgt_size) {
        uint32_t chunk_size = std::min(static_cast<uint32_t>(buffer.size()), wgt_size - off);
        do_transaction(tlm::TLM_READ_COMMAND, wgt_addr + off, &buffer[0], chunk_size);
        std::memcpy(&wgt_data[off], &buffer[0], chunk_size);
        off += chunk_size;
    }

    std::unique_ptr<cps::dst::npuv1::Npuv1Simulator> npuv1_sim(
        new cps::dst::npuv1::Npuv1Simulator(inst_data.data(), static_cast<int>(inst_data.size())));
    const uint64_t total_ddr_size = std::max<uint64_t>(len * 2ULL, 2ULL * 1024ULL * 1024ULL);
    npuv1_sim->touchIoDdr(static_cast<int>(total_ddr_size));

    if (!wgt_data.empty()) {
        npuv1_sim->setWeight(wgt_data.data(), wgt_data.size(), cps::dst::npuv1::Npuv1Simulator::getSramSize());
    }

    constexpr uint64_t legacy_input_base = 1024 * 1024;
    npuv1_sim->setInput(fmp_in_data.data(), fmp_in_data.size(), legacy_input_base);

    auto run_opt = cps::dst::NpuSimulator::RunOption();
    run_opt.print_inst = false;
    run_opt.debug_dir = ".debug";
    run_opt.run_mode = cps::dst::NpuSimulator::RunMode::dependence;
    npuv1_sim->run(run_opt);

    std::vector<uint8_t> out_fmp_data(len, 0);
    npuv1_sim->getOutput(out_fmp_data.data(), out_fmp_data.size(), 0);

    off = 0;
    while (off < len) {
        uint32_t chunk_size = std::min(static_cast<uint32_t>(buffer.size()), len - off);
        std::memcpy(&buffer[0], &out_fmp_data[off], chunk_size);
        do_transaction(tlm::TLM_WRITE_COMMAND, dst + off, &buffer[0], chunk_size);
        off += chunk_size;
    }
}

void SimpleNPU::_perform_npu_process_task() {
    // 本函数是 SystemC 外设与 NPU 功能模拟器之间的任务适配层。
    // 调用时机：CPU 配置 TASK_* 寄存器后写 OP_NPU_PROCESS，b_transport() 设置 BUSY
    // 并通知 run_event；外层 SC_THREAD(run) 选择 Task 路径后调用本函数。
    // 数据路径：VP 内存 --TLM--> 本函数的 vector --C++ 复制--> 模拟器 Ddr
    //           --LOAD--> Bank --计算指令--> Bank --SAVE--> 模拟器 Ddr
    //           --getOutput--> 本函数的 vector --TLM--> VP 内存。
    // 这里的模拟器 Ddr 与 VP 内存各自存储数据，地址数值相同也不会自动同步。
    //
    // 1. 检查指令流和 IO 区域大小；失败时设置 ERR/STAT，由外层处理任务结束。
    if (!check_u64_nonzero(task_inst_bin_size, "Task mode requires TASK_INST_BIN_SIZE > 0")) {
        return;
    }
    if (!check_u64_nonzero(task_io_size, "Task mode requires TASK_IO_SIZE > 0")) {
        return;
    }

    // 检查 vector 所需的 size_t 范围，以及指令长度、IO 大小传入模拟器时的 int 范围。
    // 权重大小在构造模拟器时使用 int64_t；此处保留原实现的检查和转换。
    if (task_inst_bin_size > std::numeric_limits<size_t>::max() ||
        task_io_size > std::numeric_limits<size_t>::max() ||
        task_param_size > std::numeric_limits<size_t>::max() ||
        task_inst_bin_size > static_cast<uint64_t>(std::numeric_limits<int>::max()) ||
        task_io_size > static_cast<uint64_t>(std::numeric_limits<int>::max())) {
        set_error(ERR_MEMORY, "Task buffer size too large");
        return;
    }
    // 注意：TASK_LOAD_BASE / TASK_SAVE_BASE 在本函数中是 IO 区域内的字节偏移，
    // 不是 VP 绝对地址。TASK_IO_BASE 才是 IO 区域在 VP 内存中的基址。
    if (task_load_base_addr >= task_io_size) {
        set_error(ERR_PARAMS, "TASK_LOAD_BASE out of io range");
        return;
    }
    if (task_save_base_addr >= task_io_size) {
        set_error(ERR_PARAMS, "TASK_SAVE_BASE out of io range");
        return;
    }

    // 2. 分配宿主机临时数组，保存从 VP 内存读出的副本；这些数组不是 NPU Bank。
    // inst_data 保存指令二进制，io_data 保存整个 IO 镜像，wgt_data 保存权重/参数。
    std::vector<uint8_t> inst_data(static_cast<size_t>(task_inst_bin_size));
    std::vector<uint8_t> io_data(static_cast<size_t>(task_io_size));
    std::vector<uint8_t> wgt_data(static_cast<size_t>(task_param_size));

    // 3. 通过 SimpleNPU 的 initiator socket 主动读取 VP 内存，每次最多 4096 字节。
    // do_transaction() 将成员 buffer 作为 TLM 数据缓冲，经 isock、连接器和总线访问
    // 内存；返回后将 buffer 复制到任务数组。事务返回非零延迟时，它会 wait(delay)。
    // CPU 写控制寄存器走 tsock；此处大块数据读取走 isock，两者职责不同。
    // 先读取完整指令流；此时还没有调用模拟器 run()，也没有执行内部 LOAD 指令。
    uint64_t off = 0;
    while (off < task_inst_bin_size) {
        uint32_t chunk_size = static_cast<uint32_t>(
            std::min<uint64_t>(buffer.size(), task_inst_bin_size - off));
        do_transaction(tlm::TLM_READ_COMMAND, task_inst_base_addr + off, &buffer[0], chunk_size);
        std::memcpy(&inst_data[off], &buffer[0], chunk_size);
        off += chunk_size;
    }

    // 读取整个 IO 区域，包括输入以及为中间数据、输出预留的空间。
    // 后面只把 load_offset 起的后缀复制进模拟器，最终仍写回整个 io_data。
    off = 0;
    while (off < task_io_size) {
        uint32_t chunk_size = static_cast<uint32_t>(
            std::min<uint64_t>(buffer.size(), task_io_size - off));
        do_transaction(tlm::TLM_READ_COMMAND, task_io_base_addr + off, &buffer[0], chunk_size);
        std::memcpy(&io_data[off], &buffer[0], chunk_size);
        off += chunk_size;
    }

    // 读取权重/参数区域。读完这三个循环，才进入内部模拟器的初始化阶段。
    off = 0;
    while (off < task_param_size) {
        uint32_t chunk_size = static_cast<uint32_t>(
            std::min<uint64_t>(buffer.size(), task_param_size - off));
        do_transaction(tlm::TLM_READ_COMMAND, task_param_base_addr + off, &buffer[0], chunk_size);
        std::memcpy(&wgt_data[off], &buffer[0], chunk_size);
        off += chunk_size;
    }

    // 4. 为模拟器设置各类存储空间的基址和大小。
    // SimSpace 是地址配置，不建立共享内存，也不安装 TLM 访存回调。
    // 例如 IO 类 LOAD 使用 io_base + 指令.ddr_addr，权重类 LOAD 使用
    // wgt_base + 指令.ddr_addr；读写目标都是模拟器自己的 Ddr 存储模型。
    cps::dst::SimSpace sim_space;
    sim_space.set(cps::dst::SimSpaceType::io, task_io_base_addr, task_io_size);
    sim_space.set(cps::dst::SimSpaceType::wgt, task_param_base_addr, task_param_size);
    sim_space.set(cps::dst::SimSpaceType::inst, task_inst_base_addr, task_inst_bin_size);
    // 以下仅登记调试和性能空间信息。本函数没有读取/注入调试符号数据，
    // 也不把性能报告写回 prof 区；运算延时在 run() 之后由 profile() 单独计算。
    if (task_dbg_size > 0) {
        sim_space.set(cps::dst::SimSpaceType::dbg, task_dbg_base_addr, task_dbg_size);
    }
    if (task_prof_size > 0) {
        sim_space.set(cps::dst::SimSpaceType::prof, 0, task_prof_size);
    }

    // 5. 用普通 C++ 构造调用创建内部功能模拟器；它不是另一个 sc_module。
    // 构造函数创建 BankManager，将 inst_data 解码成指令对象及执行器，
    // 并在模拟器 IO 基址起清零 getSramSize() 字节（当前配置为 1 MiB）。
    // 若传入权重，构造函数还会调用 setWeight(..., 0)，写入模拟器权重基址。
    // 指令在这里直接解析，不经 LOAD 装入数据 Bank，也不逐条从 VP 总线取指。
    // unique_ptr 管理本次模拟器对象的生命周期；内部 Ddr 是库级单例，
    // 不能把此对象的析构理解为清空整个模拟器 Ddr。
    std::unique_ptr<cps::dst::npuv1::Npuv1Simulator> npuv1_sim(
        new cps::dst::npuv1::Npuv1Simulator(
            inst_data.data(),
            static_cast<int>(inst_data.size()),
            wgt_data.empty() ? nullptr : wgt_data.data(),
            static_cast<int64_t>(wgt_data.size()),
            sim_space));

    // 6. 准备模拟器内部存储。touchIoDdr(S) 实际清零的范围是
    // [io_base + getSramSize(), io_base + getSramSize() + S)。
    // 它操作内部 Ddr，不会分配或清零 VP 内存；也不向计算 Bank 加载输入。
    npuv1_sim->touchIoDdr(static_cast<int>(task_io_size));
    // 当前实现会再次复制同一份权重，这次目标是 wgt_base + getSramSize()。
    // 因此这里存在偏移 0 和偏移 1 MiB 的两次权重写入，保留原有行为；
    // 具体使用哪个地址范围，由指令流中权重 LOAD 的 ddr_addr 决定。
    if (!wgt_data.empty()) {
        npuv1_sim->setWeight(wgt_data.data(), wgt_data.size(), cps::dst::npuv1::Npuv1Simulator::getSramSize());
    }
    // 把输入/输出起点解释为 IO 内偏移。搬运长度使用“区域末尾 - 起点”，
    // 而不是实际张量长度：输入为 [load_offset, IO_SIZE)，输出为
    // [save_offset, IO_SIZE)。两段范围可以重叠，布局由任务及指令流约定。
    const size_t load_offset = static_cast<size_t>(task_load_base_addr);
    const size_t save_offset = static_cast<size_t>(task_save_base_addr);
    const size_t input_bytes = io_data.size() - load_offset;
    const size_t output_bytes = io_data.size() - save_offset;

    // setInput 内部执行 Ddr::write(data, io_base + load_offset, input_bytes)。
    // 这是宿主机上的数据复制，不经过 TLM，也不推进 SystemC 仿真时间。
    // 执行后输入已经进入模拟器 Ddr；只有后续执行 LOAD 时才会进入指定 Bank。
    npuv1_sim->setInput(io_data.data() + load_offset, input_bytes, task_load_base_addr);

    // 7. 配置功能执行：关闭逐指令打印，设置调试导出目录，按依赖关系调度。
    // dependence 模式把指令分到各执行队列，检查并消费 wait 令牌，执行后 release。
    auto run_opt = cps::dst::NpuSimulator::RunOption();
    run_opt.print_inst = false;
    run_opt.debug_dir = ".debug";
    run_opt.run_mode = cps::dst::NpuSimulator::RunMode::dependence;
    // 同步调用：当前 SystemC 线程在这里执行 C++ 功能模型，直到全部指令完成。
    // LOAD：内部 Ddr -> Bank；计算指令：Bank -> 运算 -> Bank；
    // SAVE：Bank -> 内部 Ddr。内部 LOAD/SAVE 不会调用上面的 do_transaction()。
    // run() 本身不推进 SystemC 时间。运算延时由紧随其后的 profile() 和 wait() 体现。
    // 外部 TLM 数据搬运与这段内部指令执行按阶段先后发生。
    npuv1_sim->run(run_opt);

    // profile() 只估算周期，不再次执行功能。它按执行单元和 wait/release 依赖调度：
    // finish_time 是该指令在所属执行单元上的完成周期。各单元并行，
    // 整段运算的周期数是最大 finish_time，不是各指令 duration 之和。
    // 这些周期属于 NPU 时钟，乘 npu_clock_cycle_period 后才是 SystemC 时间；
    // 不能乘 VP 的 prop_clock_cycle_period。
    int64_t npu_cycles = 0;
    for (const auto &inst_prof : npuv1_sim->profile()) {
        if (inst_prof.finish_time > npu_cycles) {
            npu_cycles = inst_prof.finish_time;
        }
    }
    if (npu_cycles > 0 && npu_clock_cycle_period > sc_core::SC_ZERO_TIME) {
        const sc_core::sc_time compute_delay =
            npu_clock_cycle_period * static_cast<double>(npu_cycles);
        std::cout << "[SimpleNPU] profile_cycles=" << npu_cycles
                  << " npu_clock=" << npu_clock_cycle_period
                  << " compute_delay=" << compute_delay << std::endl;
        sc_core::wait(compute_delay);//注释掉这行就可以关掉npu延时
    }

    // 8. run() 返回后，从内部 Ddr 的 io_base + save_offset 读取输出后缀，
    // 覆盖 io_data[save_offset:IO_SIZE]。更早的 SAVE 只更新内部 Ddr，
    // CPU 可访问的 VP 内存尚未因此更新；io_data 前缀仍保留任务开始时读取的值。
    npuv1_sim->getOutput(io_data.data() + save_offset, output_bytes, task_save_base_addr);

    // 9. 把整个 IO 镜像按块写回 VP 内存，而不仅是实际输出张量。
    // 数据从 io_data 经成员 buffer 进入 TLM 写事务；本阶段会计入返回的事务延迟。
    // CPU 应在任务完成后使用结果，且任务期间不应并发修改这个 IO 区域，
    // 否则整区写回可能覆盖 CPU 的修改。
    off = 0;
    while (off < task_io_size) {
        uint32_t chunk_size = static_cast<uint32_t>(
            std::min<uint64_t>(buffer.size(), task_io_size - off));
        std::memcpy(&buffer[0], &io_data[off], chunk_size);
        do_transaction(tlm::TLM_WRITE_COMMAND, task_io_base_addr + off, &buffer[0], chunk_size);
        off += chunk_size;
    }

    // 本函数完成数据写回后返回。SUCCESS 状态、解除 BUSY 和完成中断由外层 run()
    // 统一处理；本函数不直接通知 CPU，异常也由外层捕获并转为错误状态。
}

void SimpleNPU::run() {
    while (true) {
        sc_core::wait(run_event);

        try {
            switch (op) {
                case OP_NOP:
                    stat = STATE_SUCCESS;
                    break;
                case OP_MEMCPY:
                    _perform_memcpy();
                    if (stat != STATE_ERROR) {
                        stat = STATE_SUCCESS;
                    }
                    break;
                case OP_NPU_PROCESS:
                    if (exec_mode == MODE_TASK) {
                        _perform_npu_process_task();
                    } else if (exec_mode == MODE_LEGACY) {
                        _perform_npu_process_legacy();
                    } else if (exec_mode == MODE_AUTO) {
                        const bool task_ready = has_task_configuration();
                        const bool legacy_ready = has_legacy_configuration();
                        if (task_ready && !legacy_ready) {
                            _perform_npu_process_task();
                        } else if (legacy_ready && !task_ready) {
                            _perform_npu_process_legacy();
                        } else if (task_ready && legacy_ready) {
                            set_error(ERR_PARAMS, "AUTO mode ambiguous: both legacy/task are configured");
                        } else {
                            set_error(ERR_PARAMS, "AUTO mode missing configuration");
                        }
                    } else {
                        set_error(ERR_PARAMS, "Invalid execution mode");
                    }
                    if (stat != STATE_ERROR) {
                        stat = STATE_SUCCESS;
                    }
                    break;
                case OP_CONV2D_I8:
                    _perform_conv2d_i8();
                    if (stat != STATE_ERROR) {
                        stat = STATE_SUCCESS;
                    }
                    break;
                case OP_MAXPOOL2D_I8:
                    _perform_maxpool2d_i8();
                    if (stat != STATE_ERROR) {
                        stat = STATE_SUCCESS;
                    }
                    break;
                case OP_MEMSET:
                case OP_MEMCMP:
                case OP_MEMCHR:
                case OP_MEMMOVE:
                    set_error(ERR_SUPPORT, "Unsupported operation");
                    break;
                default:
                    set_error(ERR_UNKNOWN, "Unknown operation");
                    break;
            }
        } catch (const std::bad_alloc &) {
            set_error(ERR_MEMORY, "Memory allocation failed");
        } catch (const std::exception &e) {
            set_error(ERR_HARDWARE, e.what());
        }

        current_state = STATE_IDLE;
        if (plic) {
            plic->gateway_trigger_interrupt(irq_number);
        }
    }
}

void SimpleNPU::do_transaction(tlm::tlm_command cmd, uint64_t addr, uint8_t *data, unsigned num_bytes) {
    sc_core::sc_time delay = sc_core::SC_ZERO_TIME;
    trace_last_cmd = static_cast<uint32_t>(cmd);
    trace_last_addr = addr;
    trace_last_len = num_bytes;
    trans.set_command(cmd);
    trans.set_address(addr);
    trans.set_data_ptr(data);
    trans.set_data_length(num_bytes);
    trans.set_response_status(tlm::TLM_INCOMPLETE_RESPONSE);

    isock->b_transport(trans, delay);

    if (delay != sc_core::SC_ZERO_TIME) {
        sc_core::wait(delay);
    }

    const auto rsp = trans.get_response_status();
    trace_last_rsp = static_cast<uint32_t>(rsp);
    if (rsp == tlm::TLM_INCOMPLETE_RESPONSE) {
        ++trace_incomplete_count;
        if (trace_incomplete_count == 1) {
            SC_REPORT_WARNING("SimpleNPU", "NPU observed INCOMPLETE memory response");
        }
    }
    if (rsp != tlm::TLM_OK_RESPONSE && rsp != tlm::TLM_INCOMPLETE_RESPONSE) {
        std::ostringstream oss;
        oss << "NPU memory transaction failed: cmd="
            << (cmd == tlm::TLM_READ_COMMAND ? "read" : "write")
            << " addr=0x" << std::hex << addr
            << " len=" << std::dec << num_bytes
            << " rsp=" << static_cast<int>(rsp);
        throw std::runtime_error(oss.str());
    }
}

uint32_t SimpleNPU::read_reg32(uint64_t addr, bool &ok) const {
    ok = true;
    switch (addr) {
        case SRC_ADDR: return src;
        case DST_ADDR: return dst;
        case LEN_ADDR: return len;
        case OP_ADDR: return op;
        case STAT_ADDR: return stat;
        case INST_ADDR: return inst_addr;
        case WGT_ADDR: return wgt_addr;
        case INST_SIZE: return inst_size;
        case WGT_SIZE: return wgt_size;
        case ERR_ADDR: return err;
        case EXEC_MODE_ADDR: return exec_mode;
        case TRACE_LAST_RSP_ADDR: return trace_last_rsp;
        case TRACE_LAST_CMD_ADDR: return trace_last_cmd;
        case TRACE_LAST_LEN_ADDR: return trace_last_len;
        case TRACE_LAST_ADDR_LO: return low32(trace_last_addr);
        case TRACE_LAST_ADDR_HI: return high32(trace_last_addr);
        case FEATURE_WIDTH_ADDR: return feature_width;
        case FEATURE_HEIGHT_ADDR: return feature_height;
        case FEATURE_CHANNELS_ADDR: return feature_channels;
        case KERNEL_SIZE_ADDR: return kernel_size;
        case STRIDE_ADDR: return stride;
        case POOL_SIZE_ADDR: return pool_size;
        case TASK_INST_BASE_LO: return low32(task_inst_base_addr);
        case TASK_INST_BASE_HI: return high32(task_inst_base_addr);
        case TASK_IO_BASE_LO: return low32(task_io_base_addr);
        case TASK_IO_BASE_HI: return high32(task_io_base_addr);
        case TASK_PARAM_BASE_LO: return low32(task_param_base_addr);
        case TASK_PARAM_BASE_HI: return high32(task_param_base_addr);
        case TASK_DBG_BASE_LO: return low32(task_dbg_base_addr);
        case TASK_DBG_BASE_HI: return high32(task_dbg_base_addr);
        case TASK_LOAD_BASE_LO: return low32(task_load_base_addr);
        case TASK_LOAD_BASE_HI: return high32(task_load_base_addr);
        case TASK_SAVE_BASE_LO: return low32(task_save_base_addr);
        case TASK_SAVE_BASE_HI: return high32(task_save_base_addr);
        case TASK_IO_SIZE_LO: return low32(task_io_size);
        case TASK_IO_SIZE_HI: return high32(task_io_size);
        case TASK_PARAM_SIZE_LO: return low32(task_param_size);
        case TASK_PARAM_SIZE_HI: return high32(task_param_size);
        case TASK_INST_BIN_SIZE_LO: return low32(task_inst_bin_size);
        case TASK_INST_BIN_SIZE_HI: return high32(task_inst_bin_size);
        case TASK_PROF_SIZE_LO: return low32(task_prof_size);
        case TASK_PROF_SIZE_HI: return high32(task_prof_size);
        case TASK_DBG_SIZE_LO: return low32(task_dbg_size);
        case TASK_DBG_SIZE_HI: return high32(task_dbg_size);
        default:
            ok = false;
            return 0;
    }
}

void SimpleNPU::write_reg32(uint64_t addr, uint32_t value, bool &ok) {
    ok = true;
    switch (addr) {
        case SRC_ADDR: src = value; break;
        case DST_ADDR: dst = value; break;
        case LEN_ADDR: len = value; break;
        case OP_ADDR: op = value; break;
        case INST_ADDR: inst_addr = value; break;
        case WGT_ADDR: wgt_addr = value; break;
        case INST_SIZE: inst_size = value; break;
        case WGT_SIZE: wgt_size = value; break;
        case EXEC_MODE_ADDR:
            if (value > MODE_TASK) {
                ok = false;
            } else {
                exec_mode = value;
            }
            break;
        case FEATURE_WIDTH_ADDR: feature_width = value; break;
        case FEATURE_HEIGHT_ADDR: feature_height = value; break;
        case FEATURE_CHANNELS_ADDR: feature_channels = value; break;
        case KERNEL_SIZE_ADDR: kernel_size = value; break;
        case STRIDE_ADDR: stride = value; break;
        case POOL_SIZE_ADDR: pool_size = value; break;
        case STAT_ADDR:
        case ERR_ADDR:
        case TRACE_LAST_RSP_ADDR:
        case TRACE_LAST_CMD_ADDR:
        case TRACE_LAST_LEN_ADDR:
        case TRACE_LAST_ADDR_LO:
        case TRACE_LAST_ADDR_HI:
            ok = false;
            break;
        case TASK_INST_BASE_LO: set_low32(task_inst_base_addr, value); break;
        case TASK_INST_BASE_HI: set_high32(task_inst_base_addr, value); break;
        case TASK_IO_BASE_LO: set_low32(task_io_base_addr, value); break;
        case TASK_IO_BASE_HI: set_high32(task_io_base_addr, value); break;
        case TASK_PARAM_BASE_LO: set_low32(task_param_base_addr, value); break;
        case TASK_PARAM_BASE_HI: set_high32(task_param_base_addr, value); break;
        case TASK_DBG_BASE_LO: set_low32(task_dbg_base_addr, value); break;
        case TASK_DBG_BASE_HI: set_high32(task_dbg_base_addr, value); break;
        case TASK_LOAD_BASE_LO: set_low32(task_load_base_addr, value); break;
        case TASK_LOAD_BASE_HI: set_high32(task_load_base_addr, value); break;
        case TASK_SAVE_BASE_LO: set_low32(task_save_base_addr, value); break;
        case TASK_SAVE_BASE_HI: set_high32(task_save_base_addr, value); break;
        case TASK_IO_SIZE_LO: set_low32(task_io_size, value); break;
        case TASK_IO_SIZE_HI: set_high32(task_io_size, value); break;
        case TASK_PARAM_SIZE_LO: set_low32(task_param_size, value); break;
        case TASK_PARAM_SIZE_HI: set_high32(task_param_size, value); break;
        case TASK_INST_BIN_SIZE_LO: set_low32(task_inst_bin_size, value); break;
        case TASK_INST_BIN_SIZE_HI: set_high32(task_inst_bin_size, value); break;
        case TASK_PROF_SIZE_LO: set_low32(task_prof_size, value); break;
        case TASK_PROF_SIZE_HI: set_high32(task_prof_size, value); break;
        case TASK_DBG_SIZE_LO: set_low32(task_dbg_size, value); break;
        case TASK_DBG_SIZE_HI: set_high32(task_dbg_size, value); break;
        default:
            ok = false;
            break;
    }
}

void SimpleNPU::b_transport(tlm::tlm_generic_payload &trans, sc_time &delay) {
    (void)delay;
    const uint64_t addr = trans.get_address();
    const auto cmd = trans.get_command();
    const unsigned data_len = trans.get_data_length();
    auto *ptr = trans.get_data_ptr();

    if (data_len != 4 || ptr == nullptr) {
        trans.set_response_status(tlm::TLM_BURST_ERROR_RESPONSE);
        return;
    }

    if (cmd == tlm::TLM_WRITE_COMMAND && current_state == STATE_BUSY) {
        SC_REPORT_WARNING("SimpleNPU", "NPU busy, ignoring write");
        trans.set_response_status(tlm::TLM_COMMAND_ERROR_RESPONSE);
        return;
    }

    bool ok = false;
    if (cmd == tlm::TLM_READ_COMMAND) {
        const uint32_t value = read_reg32(addr, ok);
        if (!ok) {
            trans.set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE);
            return;
        }
        *reinterpret_cast<uint32_t *>(ptr) = value;
    } else if (cmd == tlm::TLM_WRITE_COMMAND) {
        write_reg32(addr, *reinterpret_cast<uint32_t *>(ptr), ok);
        if (!ok) {
            trans.set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE);
            return;
        }
        if (addr == OP_ADDR) {
            current_state = STATE_BUSY;
            stat = STATE_BUSY;
            err = ERR_NONE;
            trace_incomplete_count = 0;
            run_event.notify(prop_clock_cycle_period); //prop_clock_cycle_period=10ns
        }
    } else {
        trans.set_response_status(tlm::TLM_COMMAND_ERROR_RESPONSE);
        return;
    }

    trans.set_response_status(tlm::TLM_OK_RESPONSE);
}

void SimpleNPU::halt() {
    std::cerr << "[VP] cannot halt NPU " << this->name() << std::endl;
}

std::string SimpleNPU::name() {
    return sc_core::sc_module::name();
}
