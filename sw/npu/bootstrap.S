.globl _start
.globl main
.globl level_1_interrupt_handler

.equ SYSCALL_ADDR, 0x02010000
.equ PLIC_ENABLED_IRQ_ADDR, 0x40002000

.macro SYS_EXIT, exit_code
li   a7, 93
li   a0, \exit_code
li   t0, SYSCALL_ADDR
csrr a6, mhartid
sw   a6, 0(t0)
.endm


_start:
// Set mtvec (direct; level_0_interrupt_handler)
la t0, level_0_interrupt_handler
csrw mtvec, t0 //mtvec寄存器用于保存发生中断时应该跳转到哪个地址
//当中断发生时，CPU 硬件会自动完成以下操作：
//将返回地址保存到 mepc
//将中断原因保存到 mcause
//更新 mstatus：mstatus.MPIE 保存原来的中断使能状态；mstatus.MIE 清零，暂时关闭机器模式中断
//将 PC 跳转到 mtvec 指定的入口

/*
 * enable machine-level interrupts: external (mie.MEIP),
 * timer (mie.MTIP) and software (mie.MSIP)
 */
li t1, 0x888
csrw mie, t1 //Machine Interrupt Enable 寄存器
//bit3 使能机器软件中断
//bit7 使能机器定时器中断
//bit11	使能机器外部中断
//NPU 计算完成中断属于机器外部中断，通过 PLIC 传递给 CPU

// set global (machine) interrupt enable (mstatus.MIE)
csrsi mstatus, 8 //mstatus的bit3是中断总开关

// jump to main
jal main

# call exit (SYS_EXIT=93) with exit code from main (already in a0)
li   a7, 93
li   t0, SYSCALL_ADDR
csrr a6, mhartid
sw   a6, 0(t0) //写到 t0 + 0


/*
 * Interrupt handler for non-nested interrupts.
 * Only selected registers are stored/re-stored, i.e. those not preserved on function calls.
 */
#define STORE    sw
#define LOAD     lw
#define REGBYTES 4

level_0_interrupt_handler:
// store execution context on the stack (register content)
//sp 是 Stack Pointer，即栈指针，也是通用寄存器 x2
addi    sp, sp, -REGBYTES * 32
STORE	x1, 0x0(sp)
STORE	x4, 3 * REGBYTES(sp)
STORE	x5, 4 * REGBYTES(sp)
STORE	x6, 5 * REGBYTES(sp)
STORE	x7, 6 * REGBYTES(sp)
STORE	x10, 9 * REGBYTES(sp)
STORE	x11, 10 * REGBYTES(sp)
STORE	x12, 11 * REGBYTES(sp)
STORE	x13, 12 * REGBYTES(sp)
STORE	x14, 13 * REGBYTES(sp)
STORE	x15, 14 * REGBYTES(sp)
STORE	x16, 15 * REGBYTES(sp)
STORE	x17, 16 * REGBYTES(sp)
STORE	x28, 27 * REGBYTES(sp)
STORE	x29, 28 * REGBYTES(sp)
STORE	x30, 29 * REGBYTES(sp)
STORE	x31, 30 * REGBYTES(sp)

// read mcause
csrr    t2, mcause //mcause最高位为1表示异步中断，为0表示同步异常
// mcause的含义：
// 0x80000003	机器软件中断
// 0x80000007	机器定时器中断
// 0x8000000B	机器外部中断
// 0x00000002	非法指令异常
// 0x0000000B	机器模式下执行 ecall

// is interrupt
srli    t3, t2, 31 //逻辑右移31位，提取最高位
bnez    t3, handle_irq //如果 t3 不为零，说明确实是中断，于是跳转到 handle_irq

// is syscall
li	t0, 11			// ecall machine mode
beq	t2, t0, handle_syscall
li	t0, 9			// ecall supervisor mode
beq	t2, t0, handle_syscall
li	t0, 8			// ecall user mode
beq	t2, t0, handle_syscall

// is fault
handle_fault:
// exit(1) on fault
SYS_EXIT 1
j handle_fault

handle_syscall:
// route to syscall module
li      t0, SYSCALL_ADDR
csrr    t1, mhartid
sw      t1, 0(t0)
sw      a0, 9 * REGBYTES(sp)	// save return value
// skip ecall instruction
csrr    t0, mepc
addi    t0, t0, 4
csrw    mepc, t0
j       done_trap

handle_irq:
// load interrupt/trap reason and call external C function to handle it
mv      a0, t2 //根据 RISC-V 调用约定，a0 用于传递第一个整数参数
jal     level_1_interrupt_handler

done_trap:
// re-store the saved context
LOAD	x1, 0x0(sp)
LOAD	x4, 3 * REGBYTES(sp)
LOAD	x5, 4 * REGBYTES(sp)
LOAD	x6, 5 * REGBYTES(sp)
LOAD	x7, 6 * REGBYTES(sp)
LOAD	x10, 9 * REGBYTES(sp)
LOAD	x11, 10 * REGBYTES(sp)
LOAD	x12, 11 * REGBYTES(sp)
LOAD	x13, 12 * REGBYTES(sp)
LOAD	x14, 13 * REGBYTES(sp)
LOAD	x15, 14 * REGBYTES(sp)
LOAD	x16, 15 * REGBYTES(sp)
LOAD	x17, 16 * REGBYTES(sp)
LOAD	x28, 27 * REGBYTES(sp)
LOAD	x29, 28 * REGBYTES(sp)
LOAD	x30, 29 * REGBYTES(sp)
LOAD	x31, 30 * REGBYTES(sp)
addi	sp, sp, REGBYTES * 32
mret

