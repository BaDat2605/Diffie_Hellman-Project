#include "rabin_miller.h"
#include "prng.h"
#include "primality.h"
#include <cassert>
#include <iostream>
#include <string>

static bool trial_prime(uint64_t n) {
    if (n < 2)
        return false;
    for (uint64_t d = 2; d <= n / d; ++d) {
        if (n % d == 0)
            return false;
    }
    return true;
}

static bool trial_safe_prime(uint64_t n) {
    return trial_prime(n) && trial_prime((n - 1) / 2);
}

static void check(uint512_t n, bool expected) {
    const uint512_t original = n;
    assert(check_safe_prime(n) == expected);
    assert(n == original);
}

static void test_prng_bytes() {
    uint8_t seed[] = {1, 2, 3, 4};
    uint8_t expected[192];
    shake128(expected, sizeof(expected), seed, sizeof(seed));
    prng_ctx ctx;
    prng_seed(&ctx, seed, sizeof(seed));

    // Multiple calls also cross SHAKE128's 168-byte block boundary.
    for (int block = 0; block < 3; ++block) {
        const uint512_t actual = prng_next_u512(&ctx);
        for (int i = 0; i < 64; ++i) {
            const uint8_t byte = static_cast<uint8_t>(
                actual.parts[i / 8] >> (8 * (i % 8)));
            assert(byte == expected[block * 64 + i]);
        }
    }
}

int main() {
    test_prng_bytes();

    uint8_t seed[] = {5, 6, 7, 8};
    prng_ctx ctx;
    prng_seed(&ctx, seed, sizeof(seed));
    for (uint64_t n = 0; n <= 1000; ++n) {
        assert(miller_rabin(uint512_t(n), 32, &ctx) == trial_prime(n));
        assert(miller_rabin_base(uint512_t(n), uint512_t(2)) == trial_prime(n));
    }
    for (uint64_t n : {49729ULL, 1000003ULL, 1000033ULL,
                       1000003ULL * 1000033ULL, 1000003ULL * 1000003ULL})
        assert(miller_rabin(uint512_t(n), 32, &ctx) == trial_prime(n));
    bool rejected = false;
    try { miller_rabin(uint512_t(1000003), 0, &ctx); }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);

    for (uint64_t n = 0; n <= 1000; ++n)
        check(uint512_t(n), trial_safe_prime(n));

    for (uint64_t n : {499979ULL, 500000ULL, 500001ULL, 500009ULL,
                       1000003ULL, 1000033ULL, 561ULL, 1105ULL, 1729ULL})
        check(uint512_t(n), trial_safe_prime(n));

    for (uint64_t n : {5ULL, 7ULL, 11ULL, 23ULL, 47ULL, 59ULL})
        check(uint512_t(n), true);
    for (uint64_t n : {2ULL, 3ULL, 13ULL, 17ULL, 29ULL})
        check(uint512_t(n), false);

    // Both members exceed the sieve bound and must pass Miller-Rabin.
    // n = 2 * 4611686018427389243 + 1.
    check(uint512_t(9223372036854778487ULL), true);

    // All factors of the composite member exceed the sieve bound.
    // Prime n, but q = 1000003 * 1000121 is composite.
    check(uint512_t(2000248000727ULL), false);
    // Composite n = 1000003 * 1000193, but q is prime.
    check(uint512_t(1000196000579ULL), false);

    // Both factors exceed the small-prime table: exercise Miller-Rabin.
    check(uint512_t(1000003ULL * 1000033ULL), false);
    check(uint512_t(1000003ULL * 1000003ULL), false);

    // These primes are not safe primes.
    check(uint512_t(std::string("170141183460469231731687303715884105727")), false);
    check(uint512_t(std::string(
        "5098666829598602697273106220776298357442758111294568600379233498407819458845029440636134921896595265842259814061470307790094383223312278655311241489612483")), false);

    uint64_t attempts = 0;
    uint512_t generated = generate_safe_prime(&attempts);
    assert(attempts > 0);
    assert((generated.parts[7] >> 63) == 1);
    assert((generated.parts[0] & 3) == 3);
    assert(check_safe_prime(generated));
    const uint512_t generated_q = (generated - uint512_t(1)) >> 1;
    // Cross-check with the separate primality.cpp implementation.
    assert(miller_rabin(generated, 32, &ctx));
    assert(miller_rabin(generated_q, 32, &ctx));

    std::cout << "Safe-prime generation, primality and PRNG checks passed.\n";
}
