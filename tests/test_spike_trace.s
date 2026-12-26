.text
.globl _start
_start:
    addi t0, zero, 20
    addi t1, zero, 4
    add  t2, t0, t1

done:
    j done
