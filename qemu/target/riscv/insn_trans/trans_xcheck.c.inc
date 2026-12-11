#define REQUIRE_XCHECK(ctx) do {            \
    if (!(ctx)->cfg_ptr->ext_xcheck) {      \
        return false;                      \
    }                                      \
} while (0)


static void gen_check(TCGv dst, TCGv src, TCGv arg1)
{
    tcg_gen_shr_tl(dst, src, arg1);
    tcg_gen_andi_tl(dst, dst, 1);
}

static bool trans_check(DisasContext *ctx, arg_check *a)
{
    REQUIRE_XCHECK(ctx);
    return gen_shift_imm_tl(ctx, a, EXT_NONE, gen_check);
}