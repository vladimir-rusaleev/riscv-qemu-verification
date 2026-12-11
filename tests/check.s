.text
.globl _start
_start:
    li t0, 99
    li t2, 99
    li t1, 32

check_one:
    check t0, t1, 5

check_zero:
    check t2, t1, 4

done:
    j done
