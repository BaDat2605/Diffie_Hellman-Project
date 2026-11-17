#ifndef PRNG_H
#define PRNG_H

#include "../lib/fips202.h"
#include "big_int.h"
#include <stdint.h>

typedef struct 
{
    keccak_state sponge;
}
prng_ctx;

void prng_seed (prng_ctx*, uint8_t* , size_t);
// Uniform 512-bit output; the most significant bit may be zero.
uint512_t prng_next_u512 (prng_ctx*);
// Output with exactly t significant bits (0 returns zero; t > 512 clamps to 512).
uint512_t prng_next_t_bits (prng_ctx*, uint16_t);

#endif
