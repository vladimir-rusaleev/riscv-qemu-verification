#define REQUIRE_XKGOST(ctx) do {             \
    if (!(ctx)->cfg_ptr->ext_xkgost) {       \
        return false;                      \
    }                                      \
} while (0)

static void gen_sbg64tau(TCGv dst, TCGv src1, TCGv src2, unsigned first_byte)
{
    TCGv res = tcg_temp_new();
    TCGv byte = tcg_temp_new();

    tcg_gen_movi_tl(res, 0);

    for (unsigned i = 0; i < 4; i++) {
        tcg_gen_extract_tl(byte, src1, (first_byte + i) * 8, 8);
        tcg_gen_deposit_tl(res, res, byte, i * 16, 8);

        tcg_gen_extract_tl(byte, src2, (first_byte + i) * 8, 8);
        tcg_gen_deposit_tl(res, res, byte, i * 16 + 8, 8);
    }

    tcg_gen_mov_tl(dst, res);
}

static void gen_sbg64tau1(TCGv dst, TCGv src1, TCGv src2)
{
    gen_sbg64tau(dst, src1, src2, 0);
}

static void gen_sbg64tau2(TCGv dst, TCGv src1, TCGv src2)
{
    gen_sbg64tau(dst, src1, src2, 4);
}

static bool trans_sbg64tau1(DisasContext *ctx, arg_sbg64tau1 *a)
{
    REQUIRE_64BIT(ctx);
    REQUIRE_XKGOST(ctx);
    return gen_arith(ctx, a, EXT_NONE, gen_sbg64tau1, NULL);
}

static bool trans_sbg64tau2(DisasContext *ctx, arg_sbg64tau2 *a)
{
    REQUIRE_64BIT(ctx);
    REQUIRE_XKGOST(ctx);
    return gen_arith(ctx, a, EXT_NONE, gen_sbg64tau2, NULL);
}

static const uint8_t xkgost_sbox[256] = {
    252, 238, 221,  17, 207, 110,  49,  22, 251, 196, 250, 218,  35, 197,   4,  77,
    233, 119, 240, 219, 147,  46, 153, 186,  23,  54, 241, 187,  20, 205,  95, 193,
    249,  24, 101,  90, 226,  92, 239,  33, 129,  28,  60,  66, 139,   1, 142,  79,
      5, 132,   2, 174, 227, 106, 143, 160,   6,  11, 237, 152, 127, 212, 211,  31,
    235,  52,  44,  81, 234, 200,  72, 171, 242,  42, 104, 162, 253,  58, 206, 204,
    181, 112,  14,  86,   8,  12, 118,  18, 191, 114,  19,  71, 156, 183,  93, 135,
     21, 161, 150,  41,  16, 123, 154, 199, 243, 145, 120, 111, 157, 158, 178, 177,
     50, 117,  25,  61, 255,  53, 138, 126, 109,  84, 198, 128, 195, 189,  13,  87,
    223, 245,  36, 169,  62, 168,  67, 201, 215, 121, 214, 246, 124,  34, 185,   3,
    224,  15, 236, 222, 122, 148, 176, 188, 220, 232,  40,  80,  78,  51,  10,  74,
    167, 151,  96, 115,  30,   0,  98,  68,  26, 184,  56, 130, 100, 159,  38,  65,
    173,  69,  70, 146,  39,  94,  85,  47, 140, 163, 165, 125, 105, 213, 149,  59,
      7,  88, 179,  64, 134, 172,  29, 247,  48,  55, 107, 228, 136, 217, 231, 137,
    225,  27, 131,  73,  76,  63, 248, 254, 141,  83, 170, 144, 202, 216, 133,  97,
     32, 113, 103, 164,  45,  43,   9,  91, 203, 155,  37, 208, 190, 229, 108,  82,
     89, 166, 116, 210, 230, 244, 180, 192, 209, 102, 175, 194,  57,  75,  99, 182,
};

static const uint8_t xkgost_inverse_sbox[256] = {
    165,  45,  50, 143,  14,  48,  56, 192,  84, 230, 158,  57,  85, 126,  82, 145,
    100,   3,  87,  90,  28,  96,   7,  24,  33, 114, 168, 209,  41, 198, 164,  63,
    224,  39, 141,  12, 130, 234, 174, 180, 154,  99,  73, 229,  66, 228,  21, 183,
    200,   6, 112, 157,  65, 117,  25, 201, 170, 252,  77, 191,  42, 115, 132, 213,
    195, 175,  43, 134, 167, 177, 178,  91,  70, 211, 159, 253, 212,  15, 156,  47,
    155,  67, 239, 217, 121, 182,  83, 127, 193, 240,  35, 231,  37,  94, 181,  30,
    162, 223, 166, 254, 172,  34, 249, 226,  74, 188,  53, 202, 238, 120,   5, 107,
     81, 225,  89, 163, 242, 113,  86,  17, 106, 137, 148, 101, 140, 187, 119,  60,
    123,  40, 171, 210,  49, 222, 196,  95, 204, 207, 118,  44, 184, 216,  46,  54,
    219, 105, 179,  20, 149, 190,  98, 161,  59,  22, 102, 233,  92, 108, 109, 173,
     55,  97,  75, 185, 227, 186, 241, 160, 133, 131, 218,  71, 197, 176,  51, 250,
    150, 111, 110, 194, 246,  80, 255,  93, 169, 142,  23,  27, 151, 125, 236,  88,
    247,  31, 251, 124,   9,  13, 122, 103,  69, 135, 220, 232,  79,  29,  78,   4,
    235, 248, 243,  62,  61, 189, 138, 136, 221, 205,  11,  19, 152,   2, 147, 128,
    144, 208,  36,  52, 203, 237, 244, 206, 153,  16,  68,  64, 146,  58,   1,  38,
     18,  26,  72, 104, 245, 129, 139, 199, 214,  32,  10,   8,   0,  76, 215, 116,
};

static void gen_xkgost_substitute(TCGv dst, TCGv src, const uint8_t *table)
{
    TCGv result = tcg_temp_new();
    TCGv byte = tcg_temp_new();
    TCGv_ptr base = tcg_constant_ptr(table);
    TCGv_ptr addr = tcg_temp_new_ptr();

    tcg_gen_movi_tl(result, 0);

    for (unsigned shift = 0; shift < 64; shift += 8) {
        tcg_gen_extract_tl(byte, src, shift, 8);
        tcg_gen_trunc_i64_ptr(addr, byte);
        tcg_gen_add_ptr(addr, base, addr);
        tcg_gen_ld8u_tl(byte, addr, 0);
        tcg_gen_deposit_tl(result, result, byte, shift, 8);
    }

    tcg_gen_mov_tl(dst, result);
}

static void gen_kuzn64esx(TCGv dst, TCGv src1, TCGv src2)
{
    TCGv mixed = tcg_temp_new();

    tcg_gen_xor_tl(mixed, src1, src2);
    gen_xkgost_substitute(dst, mixed, xkgost_sbox);
}

static void gen_kuzn64dsx(TCGv dst, TCGv src1, TCGv src2)
{
    TCGv substituted = tcg_temp_new();

    gen_xkgost_substitute(substituted, src1, xkgost_inverse_sbox);
    tcg_gen_xor_tl(dst, substituted, src2);
}

static bool trans_kuzn64dsx(DisasContext *ctx, arg_kuzn64dsx *a)
{
    REQUIRE_64BIT(ctx);
    REQUIRE_XKGOST(ctx);
    return gen_arith(ctx, a, EXT_NONE, gen_kuzn64dsx, NULL);
}

static bool trans_kuzn64esx(DisasContext *ctx, arg_kuzn64esx *a)
{
    REQUIRE_64BIT(ctx);
    REQUIRE_XKGOST(ctx);
    return gen_arith(ctx, a, EXT_NONE, gen_kuzn64esx, NULL);
}

static const uint64_t xkgost_l_rows[64] = {
    0x8e20faa72ba0b470ULL, 0x47107ddd9b505a38ULL,
    0xad08b0e0c3282d1cULL, 0xd8045870ef14980eULL,
    0x6c022c38f90a4c07ULL, 0x3601161cf205268dULL,
    0x1b8e0b0e798c13c8ULL, 0x83478b07b2468764ULL,
    0xa011d380818e8f40ULL, 0x5086e740ce47c920ULL,
    0x2843fd2067adea10ULL, 0x14aff010bdd87508ULL,
    0x0ad97808d06cb404ULL, 0x05e23c0468365a02ULL,
    0x8c711e02341b2d01ULL, 0x46b60f011a83988eULL,
    0x90dab52a387ae76fULL, 0x486dd4151c3dfdb9ULL,
    0x24b86a840e90f0d2ULL, 0x125c354207487869ULL,
    0x092e94218d243cbaULL, 0x8a174a9ec8121e5dULL,
    0x4585254f64090fa0ULL, 0xaccc9ca9328a8950ULL,
    0x9d4df05d5f661451ULL, 0xc0a878a0a1330aa6ULL,
    0x60543c50de970553ULL, 0x302a1e286fc58ca7ULL,
    0x18150f14b9ec46ddULL, 0x0c84890ad27623e0ULL,
    0x0642ca05693b9f70ULL, 0x0321658cba93c138ULL,
    0x86275df09ce8aaa8ULL, 0x439da0784e745554ULL,
    0xafc0503c273aa42aULL, 0xd960281e9d1d5215ULL,
    0xe230140fc0802984ULL, 0x71180a8960409a42ULL,
    0xb60c05ca30204d21ULL, 0x5b068c651810a89eULL,
    0x456c34887a3805b9ULL, 0xac361a443d1c8cd2ULL,
    0x561b0d22900e4669ULL, 0x2b838811480723baULL,
    0x9bcf4486248d9f5dULL, 0xc3e9224312c8c1a0ULL,
    0xeffa11af0964ee50ULL, 0xf97d86d98a327728ULL,
    0xe4fa2054a80b329cULL, 0x727d102a548b194eULL,
    0x39b008152acb8227ULL, 0x9258048415eb419dULL,
    0x492c024284fbaec0ULL, 0xaa16012142f35760ULL,
    0x550b8e9e21f7a530ULL, 0xa48b474f9ef5dc18ULL,
    0x70a6a56e2440598eULL, 0x3853dc371220a247ULL,
    0x1ca76e95091051adULL, 0x0edd37c48a08a6d8ULL,
    0x07e095624504536cULL, 0x8d70c431ac02a736ULL,
    0xc83862965601dd1bULL, 0x641c314b2b8ee083ULL,
};

static void gen_xkgost_l(TCGv dst, TCGv src)
{
    TCGv res = tcg_temp_new();
    TCGv selected_row = tcg_temp_new();

    tcg_gen_movi_tl(res, 0);

    for (unsigned row = 0; row < 64; row++) {
        tcg_gen_sextract_tl(selected_row, src, 63 - row, 1);
        tcg_gen_andi_tl(selected_row, selected_row, xkgost_l_rows[row]);
        tcg_gen_xor_tl(res, res, selected_row);
    }

    tcg_gen_mov_tl(dst, res);
}

static void gen_sbg64lin1(TCGv dst, TCGv src1, TCGv src2)
{
    TCGv t = tcg_temp_new();

    gen_sbg64tau1(t, src1, src2);
    gen_xkgost_l(dst, t);
}

static bool trans_sbg64lin1(DisasContext *ctx, arg_sbg64lin1 *a)
{
    REQUIRE_64BIT(ctx);
    REQUIRE_XKGOST(ctx);
    return gen_arith(ctx, a, EXT_NONE, gen_sbg64lin1, NULL);
}

static void gen_sbg64lin2(TCGv dst, TCGv src1, TCGv src2)
{
    TCGv t = tcg_temp_new();

    gen_sbg64tau2(t, src1, src2);
    gen_xkgost_l(dst, t);
}

static bool trans_sbg64lin2(DisasContext *ctx, arg_sbg64lin2 *a)
{
    REQUIRE_64BIT(ctx);
    REQUIRE_XKGOST(ctx);
    return gen_arith(ctx, a, EXT_NONE, gen_sbg64lin2, NULL);
}

static const uint8_t magma_sbox[8][16] = {
    {12,  4,  6,  2, 10,  5, 11,  9, 14,  8, 13,  7,  0,  3, 15,  1},
    { 6,  8,  2,  3,  9, 10,  5, 12,  1, 14,  4,  7, 11, 13,  0, 15},
    {11,  3,  5,  8,  2, 15, 10, 13, 14,  1,  7,  4, 12,  9,  6,  0},
    {12,  8,  2,  1, 13,  4, 15,  6,  7,  0, 10,  5,  3, 14,  9, 11},
    { 7, 15,  5, 10,  8,  1,  6, 13,  0,  9,  3, 14, 11,  4,  2, 12},
    { 5, 13, 15,  6,  9,  2, 12, 10, 11,  7,  8,  1,  4,  3, 14,  0},
    { 8, 14,  2,  5,  6,  9,  1, 12, 15,  4, 11,  0, 13, 10,  3,  7},
    { 1,  7, 14, 13,  0,  5,  8,  3,  4, 15, 10,  6,  9, 12, 11,  2},
};

static void gen_magma64(TCGv dst, TCGv block, TCGv key)
{
    TCGv_i32 low = tcg_temp_new_i32();
    TCGv_i32 round_key = tcg_temp_new_i32();
    TCGv_i32 sum = tcg_temp_new_i32();
    TCGv_i32 substituted = tcg_temp_new_i32();
    TCGv_i32 nibble = tcg_temp_new_i32();
    TCGv_ptr addr = tcg_temp_new_ptr();
    TCGv high = tcg_temp_new();
    TCGv round_result = tcg_temp_new();

    tcg_gen_trunc_tl_i32(low, block);
    tcg_gen_trunc_tl_i32(round_key, key);
    tcg_gen_add_i32(sum, low, round_key);
    tcg_gen_movi_i32(substituted, 0);

    for (unsigned i = 0; i < 8; i++) {
        unsigned shift = 4 * i;
        TCGv_ptr base = tcg_constant_ptr(magma_sbox[i]);

        tcg_gen_extract_i32(nibble, sum, shift, 4);
        tcg_gen_ext_i32_ptr(addr, nibble);
        tcg_gen_add_ptr(addr, base, addr);
        tcg_gen_ld8u_i32(nibble, addr, 0);
        tcg_gen_deposit_i32(substituted, substituted, nibble, shift, 4);
    }

    tcg_gen_rotli_i32(substituted, substituted, 11);
    tcg_gen_extu_i32_tl(round_result, substituted);
    tcg_gen_extract_tl(high, block, 32, 32);
    tcg_gen_xor_tl(round_result, round_result, high);

    tcg_gen_deposit_tl(dst, round_result, block, 32, 32);
}

static bool trans_magma64(DisasContext *ctx, arg_magma64 *a)
{
    REQUIRE_64BIT(ctx);
    REQUIRE_XKGOST(ctx);
    return gen_arith(ctx, a, EXT_NONE, gen_magma64, NULL);
}

static const uint8_t xkgost_kuzn_coeffs[16] = {
    0x94, 0x20, 0x85, 0x10, 0xc2, 0xc0, 0x01, 0xfb,
    0x01, 0xc0, 0xc2, 0x10, 0x85, 0x20, 0x94, 0x01,
};

static uint8_t xkgost_kuzn_mul(uint8_t a, uint8_t b)
{
    uint8_t result = 0;

    for (unsigned i = 0; i < 8; i++) {
        uint8_t bit_mask = 0 - (b & 1);
        uint8_t high_mask = 0 - (a >> 7);

        result ^= a & bit_mask;
        a = (a << 1) ^ (0xc3 & high_mask);
        b >>= 1;
    }

    return result;
}

static uint64_t xkgost_kuzn_half(uint64_t high, uint64_t low, bool inverse)
{
    uint8_t block[16];
    uint64_t result = 0;

    for (unsigned i = 0; i < 8; i++) {
        unsigned shift = 56 - 8 * i;

        block[i] = high >> shift;
        block[i + 8] = low >> shift;
    }

    for (unsigned step = 0; step < 8; step++) {
        if (inverse) {
            uint8_t last = block[0];

            for (unsigned i = 0; i < 15; i++) {
                last ^= xkgost_kuzn_mul(block[i + 1], xkgost_kuzn_coeffs[i]);
            }

            memmove(block, block + 1, 15);
            block[15] = last;
        } else {
            uint8_t first = 0;

            for (unsigned i = 0; i < 16; i++) {
                first ^= xkgost_kuzn_mul(block[i], xkgost_kuzn_coeffs[i]);
            }

            memmove(block + 1, block, 15);
            block[0] = first;
        }
    }

    unsigned start = inverse ? 8 : 0;

    for (unsigned i = 0; i < 8; i++) {
        result = (result << 8) | block[start + i];
    }

    return result;
}

static void gen_kuzn64linear(TCGv dst, TCGv src1, TCGv src2, bool inverse)
{
    TCGv result = tcg_temp_new();
    TCGv contribution = tcg_temp_new();
    TCGv sources[2] = { src1, src2 };

    tcg_gen_movi_tl(result, 0);

    for (unsigned source = 0; source < 2; source++) {
        for (unsigned bit = 0; bit < 64; bit++) {
            uint64_t basis = UINT64_C(1) << bit;
            uint64_t row = xkgost_kuzn_half(
                source == 0 ? basis : 0,
                source == 1 ? basis : 0,
                inverse);

            tcg_gen_sextract_tl(contribution, sources[source], bit, 1);
            tcg_gen_andi_tl(contribution, contribution, row);
            tcg_gen_xor_tl(result, result, contribution);
        }
    }

    tcg_gen_mov_tl(dst, result);
}

static void gen_kuzn64el(TCGv dst, TCGv src1, TCGv src2)
{
    gen_kuzn64linear(dst, src1, src2, false);
}

static void gen_kuzn64dl(TCGv dst, TCGv src1, TCGv src2)
{
    gen_kuzn64linear(dst, src1, src2, true);
}

static bool trans_kuzn64el(DisasContext *ctx, arg_kuzn64el *a)
{
    REQUIRE_64BIT(ctx);
    REQUIRE_XKGOST(ctx);
    return gen_arith(ctx, a, EXT_NONE, gen_kuzn64el, NULL);
}

static bool trans_kuzn64dl(DisasContext *ctx, arg_kuzn64dl *a)
{
    REQUIRE_64BIT(ctx);
    REQUIRE_XKGOST(ctx);
    return gen_arith(ctx, a, EXT_NONE, gen_kuzn64dl, NULL);
}