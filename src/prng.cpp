#include "prng.h"

void prng_seed (prng_ctx* ctx, uint8_t* seed, size_t seed_len)
{
    shake128_absorb_once(&(ctx->sponge), seed, seed_len);
}

uint512_t prng_next_u512 (prng_ctx* ctx)
{
    uint512_t res;
    uint8_t buf[64];
    shake128_squeeze(buf, sizeof(buf), &(ctx->sponge));

    for (int i = 0; i < 8; i++)
        for (int k = 0; k < 8; k++)
            res.parts[i] |= (uint64_t)buf[i+k] << (8*k);

    return res;
}