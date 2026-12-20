## Сборка

Из корня репозитория:

```bash
mkdir -p build/binutils-install build/check-qemu

(
  cd build/binutils-install
  ../../binutils/configure --target=riscv64-linux-gnu \
    --prefix="$(realpath ../toolchain)" &&
  make -j"$(nproc)" &&
  make install
)

(
  cd build/check-qemu
  ../../qemu/configure --target-list=riscv64-softmmu \
    --disable-docs --disable-werror --disable-plugins &&
  ninja qemu-system-riscv64
)
```

## Запуск теста

```bash
./build/toolchain/bin/riscv64-linux-gnu-as \
  -march=rv64i_xkgost -mabi=lp64 -g \
  -o build/test_kuzn_magma.o tests/test_kuzn_magma.s &&
./build/toolchain/bin/riscv64-linux-gnu-ld \
  -Ttext 0x80000000 -o build/test_kuzn_magma.elf build/test_kuzn_magma.o &&
./build/check-qemu/qemu-system-riscv64 \
  -M virt -cpu rv64,xkgost=on -nographic -bios none \
  -kernel build/test_kuzn_magma.elf -S -s
```

Во втором терминале из корня репозитория запусти `gdb-multiarch build/test_kuzn_magma.elf`.

```gdb
target remote localhost:1234
break done
continue
info registers t4 t5
```
