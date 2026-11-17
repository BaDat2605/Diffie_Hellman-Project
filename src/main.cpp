#include "prng.h"

int main()
{
    uint512_t a;
    uint8_t seed[32] = {};
    std::memcpy(seed, "seed", sizeof("seed"));
    prng_ctx ctx;

    prng_seed(&ctx, seed, sizeof(seed));

    for (int i = 1; i <= 512; i++)
    {
        a = prng_next_t_bits(&ctx, i);
        a.print_dec();
        printf("\n");
    }
    return 0;
}
