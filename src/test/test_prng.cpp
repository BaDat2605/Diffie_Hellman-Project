#include "prng.h"
#include <cassert>
#include <iostream>

int main()
{
    uint8_t seed[] = {1, 2, 3, 4};
    prng_ctx ctx;
    prng_seed(&ctx, seed, sizeof(seed));
    uint8_t expected[192];
    shake128(expected, sizeof(expected), seed, sizeof(seed));
    for (int block = 0; block < 3; ++block) {
        const uint512_t a = prng_next_u512(&ctx);
        for (int i = 0; i < 64; ++i)
            assert(static_cast<uint8_t>(a.parts[i / 8] >> (8 * (i % 8)))
                   == expected[block * 64 + i]);
    }

    assert(prng_next_t_bits(&ctx, 0).is_zero());
    for (unsigned bits = 1; bits <= 512; ++bits) {
        // Check all bit positions, especially byte and limb boundaries.
        const uint512_t a = prng_next_t_bits(&ctx, bits);
        assert((a.parts[(bits - 1) / 64] >> ((bits - 1) % 64)) == 1);
        for (unsigned bit = bits; bit < 512; ++bit)
            assert(((a.parts[bit / 64] >> (bit % 64)) & 1) == 0);
    }
    const uint512_t clamped = prng_next_t_bits(&ctx, 513);
    assert((clamped.parts[7] >> 63) == 1);
    std::cout << "Raw PRNG and exact bit-length checks passed.\n";
    return 0;
}
