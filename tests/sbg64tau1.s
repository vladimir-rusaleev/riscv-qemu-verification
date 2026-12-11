.text
.globl _start

_start:
    li t1, 0x0807060504030201
    li t2, 0x1817161514131211
    sbg64tau1 t0, t1, t2

done:
    j done
