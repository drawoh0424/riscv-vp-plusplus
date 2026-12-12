#pragma once

#include <systemc.h>
#include <tlm.h>
#include <tlm_utils/simple_target_socket.h>
#include <tlm_utils/simple_initiator_socket.h>
#include <array>
#include <cstdint>
#include <vector>

#include "core/common/irq_if.h"
#include "util/initiator_if.h"
#include "util/tlm_ext_initiator.h"

class SimpleNPU : public sc_module, public initiator_if {
public:
    sc_core::sc_time prop_clock_cycle_period = sc_core::sc_time(10, sc_core::SC_NS);
    // NPU 自己的时钟，不跟随 VP 的 clock_cycle_period。
    // profile() 的 finish_time 以这个周期计数。默认 1 ns（1 GHz），
    // 与 dst_profiler 的默认 NPU 频率一致；VP 默认时钟是 10 ns（100 MHz）。
    // 可用属性 npu_clock_cycle_period 覆盖，该名字不会向上匹配到全局 clock_cycle_period。
    sc_core::sc_time npu_clock_cycle_period = sc_core::sc_time(1, sc_core::SC_NS);

    tlm_utils::simple_target_socket<SimpleNPU> tsock;
    tlm_utils::simple_initiator_socket<SimpleNPU> isock;
    tlm::tlm_generic_payload trans;

    tlm_ext_initiator *ext;

    interrupt_gateway *plic = 0;
    uint32_t irq_number = 0;

    std::array<uint8_t, 4096> buffer;

    uint32_t src = 0;        // legacy path
    uint32_t dst = 0;        // legacy path
    uint32_t len = 0;        // legacy path
    uint32_t op = 0;
    uint32_t stat = 0;
    uint32_t err = 0;
    uint32_t exec_mode = 0;
    uint32_t trace_last_rsp = static_cast<uint32_t>(tlm::TLM_OK_RESPONSE);
    uint32_t trace_last_cmd = 0;
    uint32_t trace_last_len = 0;
    uint64_t trace_last_addr = 0;
    uint32_t trace_incomplete_count = 0;
    uint32_t feature_width = 0;
    uint32_t feature_height = 0;
    uint32_t feature_channels = 1;
    uint32_t kernel_size = 3;
    uint32_t stride = 1;
    uint32_t pool_size = 2;

    uint32_t inst_addr = 0;  // legacy path
    uint32_t wgt_addr = 0;   // legacy path
    uint32_t inst_size = 0;  // legacy path
    uint32_t wgt_size = 0;   // legacy path

    // NPUv1 task-style control fields (aligned to ndi npuv1_task_t semantics)
    uint64_t task_inst_base_addr = 0;
    uint64_t task_io_base_addr = 0;
    uint64_t task_param_base_addr = 0;
    uint64_t task_dbg_base_addr = 0;
    uint64_t task_load_base_addr = 0;
    uint64_t task_save_base_addr = 0;
    uint64_t task_io_size = 0;
    uint64_t task_param_size = 0;
    uint64_t task_inst_bin_size = 0;
    uint64_t task_prof_size = 0;
    uint64_t task_dbg_size = 0;

    enum State {
        STATE_IDLE = 0,
        STATE_BUSY = 1,
        STATE_SUCCESS = 2,
        STATE_ERROR = 3
    };

    enum ErrorCode {
        ERR_NONE = 0,
        ERR_UNKNOWN = 1,
        ERR_HANDLE = 2,
        ERR_PARAMS = 3,
        ERR_TIMEOUT = 4,
        ERR_MEMORY = 5,
        ERR_HARDWARE = 6,
        ERR_SUPPORT = 7
    };

    enum {
        OP_NOP = 0,
        OP_MEMCPY = 1,
        OP_MEMSET = 2,
        OP_MEMCMP = 3,
        OP_MEMCHR = 4,
        OP_MEMMOVE = 5,
        OP_NPU_PROCESS = 6,
        OP_CONV2D_I8 = 7,
        OP_MAXPOOL2D_I8 = 8
    };

    enum {
        MODE_AUTO = 0,
        MODE_LEGACY = 1,
        MODE_TASK = 2
    };

    enum {
        SRC_ADDR = 0,
        DST_ADDR = 4,
        LEN_ADDR = 8,
        OP_ADDR = 12,
        STAT_ADDR = 16,
        INST_ADDR = 20,
        WGT_ADDR = 24,
        INST_SIZE = 28,
        WGT_SIZE = 32,
        ERR_ADDR = 36,
        EXEC_MODE_ADDR = 40,
        TRACE_LAST_RSP_ADDR = 44,
        TRACE_LAST_CMD_ADDR = 48,
        TRACE_LAST_LEN_ADDR = 52,
        TRACE_LAST_ADDR_LO = 56,
        TRACE_LAST_ADDR_HI = 60,

        TASK_INST_BASE_LO = 64,
        TASK_INST_BASE_HI = 68,
        TASK_IO_BASE_LO = 72,
        TASK_IO_BASE_HI = 76,
        TASK_PARAM_BASE_LO = 80,
        TASK_PARAM_BASE_HI = 84,
        TASK_DBG_BASE_LO = 88,
        TASK_DBG_BASE_HI = 92,
        TASK_LOAD_BASE_LO = 96,
        TASK_LOAD_BASE_HI = 100,
        TASK_SAVE_BASE_LO = 104,
        TASK_SAVE_BASE_HI = 108,
        TASK_IO_SIZE_LO = 112,
        TASK_IO_SIZE_HI = 116,
        TASK_PARAM_SIZE_LO = 120,
        TASK_PARAM_SIZE_HI = 124,
        TASK_INST_BIN_SIZE_LO = 128,
        TASK_INST_BIN_SIZE_HI = 132,
        TASK_PROF_SIZE_LO = 136,
        TASK_PROF_SIZE_HI = 140,
        TASK_DBG_SIZE_LO = 144,
        TASK_DBG_SIZE_HI = 148,

        FEATURE_WIDTH_ADDR = 152,
        FEATURE_HEIGHT_ADDR = 156,
        FEATURE_CHANNELS_ADDR = 160,
        KERNEL_SIZE_ADDR = 164,
        STRIDE_ADDR = 168,
        POOL_SIZE_ADDR = 172
    };

    sc_core::sc_event run_event;

    State current_state = STATE_IDLE;

    SC_HAS_PROCESS(SimpleNPU);

    SimpleNPU(sc_module_name name, uint32_t irq_number);
    ~SimpleNPU();

    void _copy_block(uint32_t off, uint32_t n);
    void _perform_memcpy();
    void _read_memory(uint64_t addr, std::vector<uint8_t> &data);
    void _write_memory(uint64_t addr, const std::vector<uint8_t> &data);
    static int8_t clamp_i8(int32_t value);
    void _perform_conv2d_i8();
    void _perform_maxpool2d_i8();
    void _perform_npu_process_legacy();
    void _perform_npu_process_task();
    bool has_task_configuration() const;
    bool has_legacy_configuration() const;
    void set_error(ErrorCode code, const char *msg = nullptr);
    bool check_u64_nonzero(uint64_t value, const char *name);
    uint32_t read_reg32(uint64_t addr, bool &ok) const;
    void write_reg32(uint64_t addr, uint32_t value, bool &ok);
    void run();
    void do_transaction(tlm::tlm_command cmd, uint64_t addr, uint8_t *data, unsigned num_bytes);
    void b_transport(tlm::tlm_generic_payload &trans, sc_time &delay);

    void halt() override;
    std::string name() override;
};
