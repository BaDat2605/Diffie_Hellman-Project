#include "prng.h"

int main()
{
    uint512_t a;
    uint8_t seed[32];
    std::memcpy(seed, "seed", sizeof("seed"));
    prng_ctx ctx;

    prng_seed(&ctx, seed, sizeof(seed));

    for (int i = 0; i < 100; i++)
    {
        a = prng_next_u512(&ctx);
        a.print_dec();
        printf("\n");
    }
    return 0;
}