.text
.globl _start

_start:
    li t4, 1

    li t5, 1
    li t1, 0x64a5940000000000
    li t2, 0
    kuzn64el t2, t1, t2
    kuzn64el t1, t2, t1
    li t3, 0xd456584dd0e3e84c
    bne t1, t3, done
    li t3, 0xc3166e4b7fa2890d
    bne t2, t3, done

    li t5, 2
    li t1, 0xd456584dd0e3e84c
    li t2, 0xc3166e4b7fa2890d
    kuzn64el t2, t1, t2
    kuzn64el t1, t2, t1
    li t3, 0x79d26221b87b584c
    bne t1, t3, done
    li t3, 0xd42fbc4ffea5de9a
    bne t2, t3, done

    li t5, 3
    li t1, 0x79d26221b87b584c
    li t2, 0xd42fbc4ffea5de9a
    kuzn64el t2, t1, t2
    kuzn64el t1, t2, t1
    li t3, 0x0e93691a0cfc6040
    bne t1, t3, done
    li t3, 0x8b7b68f66b513c13
    bne t2, t3, done

    li t4, 2

    li t5, 1
    li t1, 0xd456584dd0e3e84c
    li t2, 0xc3166e4b7fa2890d
    kuzn64dl t1, t1, t2
    kuzn64dl t2, t2, t1
    li t3, 0x64a5940000000000
    bne t1, t3, done
    bnez t2, done

    li t5, 2
    li t1, 0x79d26221b87b584c
    li t2, 0xd42fbc4ffea5de9a
    kuzn64dl t1, t1, t2
    kuzn64dl t2, t2, t1
    li t3, 0xd456584dd0e3e84c
    bne t1, t3, done
    li t3, 0xc3166e4b7fa2890d
    bne t2, t3, done

    li t5, 3
    li t1, 0x0e93691a0cfc6040
    li t2, 0x8b7b68f66b513c13
    kuzn64dl t1, t1, t2
    kuzn64dl t2, t2, t1
    li t3, 0x79d26221b87b584c
    bne t1, t3, done
    li t3, 0xd42fbc4ffea5de9a
    bne t2, t3, done

    li t4, 3

    li t5, 1
    li t1, 0xb66cd8887d38e8d7
    kuzn64dsx t0, t1, zero
    li t3, 0xffeeddccbbaa9988
    bne t0, t3, done

    li t5, 2
    li t1, 0x559d8dd7bd06cbfe
    kuzn64dsx t0, t1, zero
    li t3, 0xb66cd8887d38e8d7
    bne t0, t3, done

    li t5, 3
    li t1, 0x0998ca37a7947aab
    li t2, 0x6ea276726c487ab8
    kuzn64dsx t0, t1, t2
    li t3, 0x8899aabbccddeeff
    bne t0, t3, done

    li t4, 4

    li t5, 1
    li t1, 0xfedcba9876543210
    li t2, 0xffeeddcc
    magma64 t0, t1, t2
    li t3, 0x7654321028da3b14
    bne t0, t3, done

    li t5, 2
    li t1, 0x7654321028da3b14
    li t2, 0xbbaa9988
    magma64 t0, t1, t2
    li t3, 0x28da3b14b14337a5
    bne t0, t3, done

    li t5, 3
    li t1, 0x28da3b14b14337a5
    li t2, 0x77665544
    magma64 t0, t1, t2
    li t3, 0xb14337a5633a7c68
    bne t0, t3, done

    li t4, 5

    li t5, 1
    li t1, 0xffeeddccbbaa9988
    kuzn64esx t0, t1, zero
    li t3, 0xb66cd8887d38e8d7
    bne t0, t3, done

    li t5, 2
    li t1, 0xb66cd8887d38e8d7
    kuzn64esx t0, t1, zero
    li t3, 0x559d8dd7bd06cbfe
    bne t0, t3, done

    li t5, 3
    li t1, 0x8899aabbccddeeff
    li t2, 0x6ea276726c487ab8
    kuzn64esx t0, t1, t2
    li t3, 0x0998ca37a7947aab
    bne t0, t3, done

    li t4, 0
    li t5, 0

done:
    j done
