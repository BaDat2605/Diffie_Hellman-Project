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
uint512_t prng_next_u512 (prng_ctx*, uint16_t t);
uint512_t prng_next_t_bits (prng_ctx*, uint16_t);

#endif