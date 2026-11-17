#include "prng.h"

void prng_seed (prng_ctx* ctx, uint8_t* seed, size_t seed_len)
{
    shake128_absorb_once(&(ctx->sponge), seed, seed_len);
}

uint512_t prng_next_u512(prng_ctx* ctx, uint16_t t)
{
    uint512_t res(0);
    uint8_t buf[64];

    if (t == 0) return res;
    if (t > 512) t = 512;

    shake128_squeeze(buf, sizeof(buf), &(ctx->sponge));

    // Xóa mọi bit từ vị trí t trở lên
    size_t top = (t - 1) / 8;              // byte chứa bit cao nhất (bit t-1)
    unsigned r = t % 8;
    if (r) buf[top] &= (uint8_t)((1u << r) - 1);   // giữ r bit thấp của byte đó
    memset(buf + top + 1, 0, sizeof(buf) - top - 1); // xóa các byte cao hơn

    // Ép bit t-1 = 1 (số có đúng t bit)
    buf[top] |= (uint8_t)(1u << ((t - 1) % 8));

    for (int i = 0; i < 8; i++)
        for (int k = 0; k < 8; k++)
            res.parts[i] |= (uint64_t)buf[i*8 + k] << (8*k);

    return res;
}