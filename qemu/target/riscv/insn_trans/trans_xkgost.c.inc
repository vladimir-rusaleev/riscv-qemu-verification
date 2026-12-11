#define REQUIRE_XKGOST(ctx) do {             \
    if (!(ctx)->cfg_ptr->ext_xkgost) {       \
        return false;                      \
    }                                      \
} while (0)

static void gen_sbg64tau1(TCGv dst, TCGv src1, TCGv src2)
{
    TCGv result = tcg_temp_new();
    TCGv byte = tcg_temp_new();

    tcg_gen_movi_tl(result, 0);

    for (unsigned i = 0; i < 4; i++) {
        tcg_gen_extract_tl(byte, src1, i * 8, 8);
        tcg_gen_deposit_tl(result, result, byte, i * 16, 8);

        tcg_gen_extract_tl(byte, src2, i * 8, 8);
        tcg_gen_deposit_tl(result, result, byte, i * 16 + 8, 8);
    }

    tcg_gen_mov_tl(dst, result);
}

static bool trans_sbg64tau1(DisasContext *ctx, arg_sbg64tau1 *a)
{
    REQUIRE_64BIT(ctx);
    REQUIRE_XKGOST(ctx);
    return gen_arith(ctx, a, EXT_NONE, gen_sbg64tau1, NULL);
}
