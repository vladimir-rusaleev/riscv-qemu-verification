#include <stdint.h>

void xkgost_lpsx(uint64_t out[8], uint64_t a[8], uint64_t b[8]);

uint64_t out[8];

__asm__(
    ".text\n"
    ".globl _start\n"
    "_start:\n"
    "    li sp, 0x81000000\n"
    "    j test\n"
);

void test(void)
{
    uint64_t a[8] = {
        0x0101010101010101ULL,
        0x0202020202020202ULL,
        0x0303030303030303ULL,
        0x0404040404040404ULL,
        0x0505050505050505ULL,
        0x0606060606060606ULL,
        0x0707070707070707ULL,
        0x0808080808080808ULL,
    };
    uint64_t b[8];

    for (unsigned i = 0; i < 8; i++) {
        b[i] = 0x0706050403020100ULL;
    }

    xkgost_lpsx(out, a, b);

    for (;;) {
    }
}