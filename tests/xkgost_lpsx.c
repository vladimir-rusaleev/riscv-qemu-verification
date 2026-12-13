#include <stdint.h>

void xkgost_lpsx(uint64_t out[8], const uint64_t a[8], const uint64_t b[8])
{
    uint64_t rows[8];
    uint64_t pairs[2][4];

    for (unsigned i = 0; i < 8; i++) {
        __asm__("kuzn64esx %0, %1, %2"
                : "=r"(rows[i]) : "r"(a[i]), "r"(b[i]));
    }

    for (unsigned i = 0; i < 4; i++) {
        __asm__("sbg64tau1 %0, %1, %2"
                : "=r"(pairs[0][i]) : "r"(rows[i]), "r"(rows[i + 4]));
        __asm__("sbg64tau2 %0, %1, %2"
                : "=r"(pairs[1][i]) : "r"(rows[i]), "r"(rows[i + 4]));
    }

    for (unsigned half = 0; half < 2; half++) {
        uint64_t even_lo, odd_lo, even_hi, odd_hi;
        unsigned col = half * 4;

        __asm__("sbg64tau1 %0, %1, %2"
                : "=r"(even_lo) : "r"(pairs[half][0]), "r"(pairs[half][2]));
        __asm__("sbg64tau1 %0, %1, %2"
                : "=r"(odd_lo) : "r"(pairs[half][1]), "r"(pairs[half][3]));
        __asm__("sbg64tau2 %0, %1, %2"
                : "=r"(even_hi) : "r"(pairs[half][0]), "r"(pairs[half][2]));
        __asm__("sbg64tau2 %0, %1, %2"
                : "=r"(odd_hi) : "r"(pairs[half][1]), "r"(pairs[half][3]));

        __asm__("sbg64lin1 %0, %1, %2"
                : "=r"(out[col]) : "r"(even_lo), "r"(odd_lo));
        __asm__("sbg64lin2 %0, %1, %2"
                : "=r"(out[col + 1]) : "r"(even_lo), "r"(odd_lo));
        __asm__("sbg64lin1 %0, %1, %2"
                : "=r"(out[col + 2]) : "r"(even_hi), "r"(odd_hi));
        __asm__("sbg64lin2 %0, %1, %2"
                : "=r"(out[col + 3]) : "r"(even_hi), "r"(odd_hi));
    }
}