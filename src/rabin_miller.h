#ifndef RABIN_MILLER_H
#define RABIN_MILLER_H

#include "big_int.h"
#include <cstdint>
#include <vector>

std::vector<uint64_t> make_small_primes(uint64_t limit);
bool eliminate_some(uint512_t& n, std::vector<uint64_t>& small_primes_list);
// Tests a safe prime: both n and (n - 1) / 2 must pass primality checks.
// Large inputs use 32 Miller-Rabin rounds per number (probable primality).
bool check_safe_prime(uint512_t& n);
// Generates an exactly 512-bit probable safe prime using check_safe_prime.
// Optionally reports the number of candidates tested (for benchmarking).
uint512_t generate_safe_prime(uint64_t* attempts = nullptr);
void expression_form(uint512_t& n, uint64_t& num_square, uint512_t& base_square);
bool array_num(uint512_t& n, uint64_t& num_square,
               uint512_t& base_square, uint512_t& random_num);

#endif
