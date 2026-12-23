.section .text
.globl _start

_start:
    csrr t0, mstatus

    la t0, trap
    csrw mtvec, t0

    li t0, -1
    csrw pmpaddr0, t0
    li t0, 0x1f
    csrw pmpcfg0, t0

    li t0, (3 << 11)
    csrs mstatus, t0
    csrc mstatus, t0

    la t0, user
    csrw mepc, t0
    mret

user:
    addi t1, zero, 42

check_csr:
    csrr t0, mstatus

unexpected:
    j unexpected

.align 2
trap:
    csrr t2, mcause
    j trap
