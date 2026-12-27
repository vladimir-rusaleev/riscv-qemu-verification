.text
.globl _start

_start:
    li t0, 100000000
    li t1, 0x0807060504030201
    li t2, 0x1817161514131211

loop:
    xor t1, t1, t0
    sbg64lin1 t1, t1, t2

    addi t0, t0, -1
    bnez t0, loop

    li t0, 0x80100000
    sd t1, 0(t0)

    li t0, 0x100000
    li t1, 0x5555
    sw t1, 0(t0)

done:
    j done
