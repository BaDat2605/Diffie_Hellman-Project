#include "prng.h"

void prng_seed (prng_ctx* ctx, uint8_t* seed, size_t seed_len)
{
    shake128_absorb_once(&(ctx->sponge), seed, seed_len);
}

uint512_t prng_next_u512(prng_ctx* ctx)
{
    uint512_t res(0);
    uint8_t buf[64];

    shake128_squeeze(buf, sizeof(buf), &(ctx->sponge));

    for (int i = 0; i < 8; i++)
        for (int k = 0; k < 8; k++)
            res.parts[i] |= (uint64_t)buf[i*8 + k] << (8*k);

    return res;
}

uint512_t prng_next_t_bits(prng_ctx* ctx, uint16_t t)
{
    if (t == 0) return uint512_t(0);
    if (t > 512) t = 512;
    uint512_t res = prng_next_u512(ctx);
    const size_t top = (t - 1) / 64;
    const unsigned bits = (t - 1) % 64 + 1;
    for (size_t i = top + 1; i < 8; ++i)
        res.parts[i] = 0;
    if (bits < 64)
        res.parts[top] &= (UINT64_C(1) << bits) - 1;
    res.parts[top] |= UINT64_C(1) << (bits - 1);
    return res;
}
