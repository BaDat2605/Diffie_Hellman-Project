#ifndef PRIMALITY_H
#define PRIMALITY_H

#include "big_int.h"
#include "prng.h"

void prng_seed_from_os(prng_ctx *ctx);

bool miller_rabin_base(const uint512_t &n, const uint512_t &a);

bool miller_rabin(const uint512_t &n, int rounds, prng_ctx *rng);

bool is_safe_prime(const uint512_t &n, int rounds, prng_ctx *rng);

#endif