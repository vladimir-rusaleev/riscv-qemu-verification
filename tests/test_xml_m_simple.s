.text
.globl _start

_start:
    li t0, 20
    li t1, 4

divide:
    div t2, t0, t1

done:
    j done
