#include "baremetal_types.h"
#include "irq.h"
#include "mini_printf.h"

#ifndef NPU_PRINT_OUTPUT
#define NPU_PRINT_OUTPUT 1
#endif

#define NPU_BASE_ADDR 0x73000000
#define NPU_SRC_ADDR  (NPU_BASE_ADDR + 0x0000)
#define NPU_DST_ADDR  (NPU_BASE_ADDR + 0x0004)
#define NPU_LEN_ADDR  (NPU_BASE_ADDR + 0x0008)
#define NPU_OP_ADDR   (NPU_BASE_ADDR + 0x000C)
#define NPU_STAT_ADDR (NPU_BASE_ADDR + 0x0010)
#define NPU_INST_ADDR (NPU_BASE_ADDR + 0x0014)
#define NPU_WGT_ADDR  (NPU_BASE_ADDR + 0x0018)
#define NPU_INST_SIZE (NPU_BASE_ADDR + 0x001C)
#define NPU_WGT_SIZE  (NPU_BASE_ADDR + 0x0020)
#define NPU_ERR_ADDR  (NPU_BASE_ADDR + 0x0024)
#define NPU_EXEC_MODE_ADDR (NPU_BASE_ADDR + 0x0028)
#define NPU_TASK_INST_BASE_LO      (NPU_BASE_ADDR + 0x0040)
#define NPU_TASK_IO_BASE_LO        (NPU_BASE_ADDR + 0x0048)
#define NPU_TASK_PARAM_BASE_LO     (NPU_BASE_ADDR + 0x0050)
#define NPU_TASK_DBG_BASE_LO       (NPU_BASE_ADDR + 0x0058)
#define NPU_TASK_LOAD_BASE_LO      (NPU_BASE_ADDR + 0x0060)
#define NPU_TASK_SAVE_BASE_LO      (NPU_BASE_ADDR + 0x0068)
#define NPU_TASK_IO_SIZE_LO        (NPU_BASE_ADDR + 0x0070)
#define NPU_TASK_PARAM_SIZE_LO     (NPU_BASE_ADDR + 0x0078)
#define NPU_TASK_INST_BIN_SIZE_LO  (NPU_BASE_ADDR + 0x0080)
#define NPU_TASK_PROF_SIZE_LO      (NPU_BASE_ADDR + 0x0088)
#define NPU_TASK_DBG_SIZE_LO       (NPU_BASE_ADDR + 0x0090)

#define NPU_OP_MEMCPY 1
#define NPU_OP_NPU_PROCESS 6
#define NPU_MODE_TASK 2
#define NPU_STATE_BUSY    1
#define NPU_STATE_SUCCESS 2
#define NPU_IRQ_ID 8u

#define SRC_ADDR 0x00100000
#define DST_ADDR 0x00256000
#define INST_ADDR 0x01600000
#define WGT_ADDR  0x01840000
#define COPY_LEN 256
#define RUNTIME_TASK_MAGIC 0x4E505554u  // "NPUT"
#define RUNTIME_TASK_VERSION 3u

#define RET_MEMCPY_TIMEOUT  11
#define RET_MEMCPY_STATUS   12
#define RET_MEMCPY_ERR      13
#define RET_MEMCPY_DATA     14
#define RET_MEMCPY_HASH     15

#define RET_NPU_TIMEOUT     21
#define RET_NPU_STATUS      22
#define RET_NPU_ERR         23
#define RET_NPU_EXPECTED_MISSING 27
#define RET_NPU_OUTPUT_MISMATCH  28
#define RET_RUNTIME_DESC_MISSING 29
#define RET_RUNTIME_DESC_INVALID 30

#define EXPECTED_MEMCPY_FNV 0x41C759C5u

#ifndef NPU_USE_IRQ
#define NPU_USE_IRQ 0
#endif

#ifndef NPU_FAST_VERIFY
#define NPU_FAST_VERIFY 0
#endif

#ifndef NPU_ENABLE_MEMCPY_SELFTEST
#define NPU_ENABLE_MEMCPY_SELFTEST 0
#endif

#ifndef NPU_WAIT_TIMEOUT
#define NPU_WAIT_TIMEOUT 200000000u
#endif

#define RUNTIME_TASK_ADDR 0x60000000u

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t desc_size;
    uint32_t src_addr;
    uint32_t dst_addr;
    uint32_t len;
    uint32_t inst_addr;
    uint32_t wgt_addr;
    uint32_t inst_size;
    uint32_t wgt_size;
    uint32_t input_offset;
    uint32_t expected_addr;
    uint32_t expected_offset;
    uint32_t expected_size;
    uint32_t dbg_addr;
    uint32_t dbg_size;
    uint32_t prof_size;
    uint32_t image_size;
    uint32_t checksum;
} runtime_task_desc_t; //发起一次npu任务需要19个任务描述符

static uint32_t runtime_desc_checksum(const volatile runtime_task_desc_t *desc) {
    const volatile uint32_t *w = (const volatile uint32_t *)desc;
    const uint32_t words = (uint32_t)(sizeof(runtime_task_desc_t) / sizeof(uint32_t));
    uint32_t c = 0x9E3779B9u;
    for (uint32_t i = 0; i + 1 < words; ++i) {
        c ^= w[i] + 0x7F4A7C15u + (c << 6) + (c >> 2);
    }
    return c;
}

static uint32_t fnv1a32(const volatile uint8_t *buf, uint32_t n) {
    uint32_t h = 0x811C9DC5u;
    for (uint32_t i = 0; i < n; ++i) {
        h ^= buf[i];
        h *= 0x01000193u;
    }
    return h;
}

static inline void write32(uint32_t addr, uint32_t value) {
    *((volatile uint32_t *)addr) = value;
}

static inline uint32_t read32(uint32_t addr) {
    return *((volatile uint32_t *)addr);
}

static inline void write64(uint32_t addr_lo, uint64_t value) {
    write32(addr_lo, (uint32_t)(value & 0xFFFFFFFFu));
    write32(addr_lo + 4u, (uint32_t)(value >> 32));
}

#if NPU_PRINT_OUTPUT
static void npu_print_output_volatile(volatile uint8_t *p, uint32_t n) {
    printf("[NPU] OUT_I8");
    uint32_t cap = n;
    if (cap > 4096u) {
        cap = 4096u;
    }
    for (uint32_t i = 0; i < cap; ++i) {
        int8_t sb = (int8_t)p[i];
        printf(" %d", (int)sb);
    }
    if (n > cap) {
        printf(" ...");
    }
    printf("\n");
    printf("[NPU] OUT fnv=0x%X\n", fnv1a32(p, n));
}
#endif

static volatile uint32_t npu_irq_count = 0;

static void npu_irq_handler(void) {
    ++npu_irq_count;
}

static int wait_npu_done(uint32_t timeout) {
#if NPU_USE_IRQ
    while (timeout-- > 0) {
        if (npu_irq_count != 0) {
            npu_irq_count = 0;
            return 1;
        }
        asm volatile("wfi");
    }
    return 0;
#else
    while (timeout-- > 0) {
        if (read32(NPU_STAT_ADDR) != NPU_STATE_BUSY) {
            return 1;
        }
    }
    return 0;
#endif
}

int main(void) {
#if NPU_ENABLE_MEMCPY_SELFTEST
    volatile uint8_t *src = (volatile uint8_t *)SRC_ADDR;
    volatile uint8_t *dst = (volatile uint8_t *)DST_ADDR;
#endif
    volatile runtime_task_desc_t *runtime = (volatile runtime_task_desc_t *)RUNTIME_TASK_ADDR; //从0x60000000获取这19个任务描述符

#if NPU_USE_IRQ
    register_interrupt_handler(NPU_IRQ_ID, npu_irq_handler); //目前未开启NPU的中断
#endif

#if NPU_ENABLE_MEMCPY_SELFTEST //这一段纯没用
    for (int i = 0; i < COPY_LEN; ++i) {
        src[i] = (uint8_t)(i ^ 0x5A);
        dst[i] = 0;
    }

    write32(NPU_SRC_ADDR, SRC_ADDR);
    write32(NPU_DST_ADDR, DST_ADDR);
    write32(NPU_LEN_ADDR, COPY_LEN);
    write32(NPU_OP_ADDR, NPU_OP_MEMCPY);

    if (!wait_npu_done(2000000)) {
        return RET_MEMCPY_TIMEOUT;
    }

    if (read32(NPU_STAT_ADDR) != NPU_STATE_SUCCESS) {
        return RET_MEMCPY_STATUS;
    }
    if (read32(NPU_ERR_ADDR) != 0) {
        return RET_MEMCPY_ERR;
    }

    for (int i = 0; i < COPY_LEN; ++i) {
        if (dst[i] != src[i]) {
            return RET_MEMCPY_DATA;
        }
    }
    if (fnv1a32(dst, COPY_LEN) != EXPECTED_MEMCPY_FNV) {
        return RET_MEMCPY_HASH;
    }
#endif

    uint32_t inst_size = 0;
    uint32_t wgt_size = 0;
    uint32_t io_size = 0;
    uint32_t src_addr = SRC_ADDR;
    uint32_t dst_addr = DST_ADDR;
    uint32_t inst_addr = INST_ADDR;
    uint32_t wgt_addr = WGT_ADDR;
    const uint8_t *expected_ptr = 0;
    uint32_t expected_offset = 0;
    uint32_t output_size = 0;
    uint32_t input_offset = 0;
    uint32_t dbg_addr = 0;
    uint32_t dbg_size = 0;
    uint32_t prof_size = 0;
    uint32_t io_base_addr = src_addr;
    uint32_t out_base_addr = dst_addr;

    if (runtime->magic == RUNTIME_TASK_MAGIC) {
        if (runtime->version != RUNTIME_TASK_VERSION ||
            runtime->desc_size != sizeof(runtime_task_desc_t) ||
            runtime_desc_checksum(runtime) != runtime->checksum) {
            return RET_RUNTIME_DESC_INVALID;
        }
        src_addr = runtime->src_addr;
        dst_addr = runtime->dst_addr;
        io_size = runtime->len;
        inst_addr = runtime->inst_addr;
        wgt_addr = runtime->wgt_addr;
        inst_size = runtime->inst_size;
        wgt_size = runtime->wgt_size;
        input_offset = runtime->input_offset;
        expected_ptr = (const uint8_t *)(uintptr_t)runtime->expected_addr;
        expected_offset = runtime->expected_offset;
        output_size = runtime->expected_size;
        dbg_addr = runtime->dbg_addr;
        dbg_size = runtime->dbg_size;
        prof_size = runtime->prof_size;
        if (src_addr == 0 || dst_addr == 0 || inst_addr == 0 || wgt_addr == 0 ||
            io_size == 0 || inst_size == 0 || wgt_size == 0 || output_size == 0) {
            return RET_RUNTIME_DESC_INVALID;
        }
        if (input_offset >= io_size || expected_offset >= io_size) {
            return RET_RUNTIME_DESC_INVALID;
        }
        if (output_size > io_size - expected_offset) {
            return RET_RUNTIME_DESC_INVALID;
        }
        if (dbg_size > 0 && dbg_addr == 0) {
            return RET_RUNTIME_DESC_INVALID;
        }
        for (uint32_t i = 0; i < output_size; ++i) {
            ((volatile uint8_t *)(uintptr_t)dst_addr)[i] = 0;
        }
    } else {
        return RET_RUNTIME_DESC_MISSING;
    }
    io_base_addr = src_addr;
    out_base_addr = dst_addr;
    if (dst_addr < src_addr || dst_addr - src_addr >= io_size) {
        return RET_RUNTIME_DESC_INVALID;
    }

    write64(NPU_TASK_INST_BASE_LO, (uint64_t)inst_addr);
    write64(NPU_TASK_IO_BASE_LO, (uint64_t)io_base_addr);
    write64(NPU_TASK_PARAM_BASE_LO, (uint64_t)wgt_addr);
    write64(NPU_TASK_DBG_BASE_LO, (uint64_t)dbg_addr);
    write64(NPU_TASK_LOAD_BASE_LO, (uint64_t)input_offset);
    write64(NPU_TASK_SAVE_BASE_LO, (uint64_t)(dst_addr - src_addr));
    write64(NPU_TASK_IO_SIZE_LO, (uint64_t)io_size);
    write64(NPU_TASK_PARAM_SIZE_LO, (uint64_t)wgt_size);
    write64(NPU_TASK_INST_BIN_SIZE_LO, (uint64_t)inst_size);
    write64(NPU_TASK_PROF_SIZE_LO, (uint64_t)prof_size);
    write64(NPU_TASK_DBG_SIZE_LO, (uint64_t)dbg_size);
    write32(NPU_EXEC_MODE_ADDR, NPU_MODE_TASK);
    write32(NPU_OP_ADDR, NPU_OP_NPU_PROCESS);

    if (!wait_npu_done(NPU_WAIT_TIMEOUT)) {
        return RET_NPU_TIMEOUT;
    }

    if (read32(NPU_STAT_ADDR) != NPU_STATE_SUCCESS) {
        return RET_NPU_STATUS;
    }
    if (read32(NPU_ERR_ADDR) != 0) {
        return RET_NPU_ERR;
    }

    volatile uint8_t *npu_out = (volatile uint8_t *)(uintptr_t)out_base_addr;

#if NPU_PRINT_OUTPUT
    npu_print_output_volatile(npu_out, output_size);
#endif

#if NPU_FAST_VERIFY
    printf("[NPU] quick verify: firmware output compare skipped\n");
    return 0;
#endif

    if (expected_ptr == 0) {
        return RET_NPU_EXPECTED_MISSING;
    }
    if (output_size == 0) {
        return RET_NPU_EXPECTED_MISSING;
    }
    for (uint32_t i = 0; i < output_size; ++i) {
        if (npu_out[i] != expected_ptr[expected_offset + i]) {
            return RET_NPU_OUTPUT_MISMATCH;
        }
    }
    printf("[NPU] output compare: 100%% match\n");

    return 0;
}
