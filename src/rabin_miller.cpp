#include "rabin_miller.h"
#include "modular_operator.h"
#include "prng.h"
#include <random>

using namespace std;

vector<uint64_t> make_small_primes(uint64_t limit) {
    vector<bool> is_prime(limit + 1, true);
    is_prime[0] = false;
    is_prime[1] = false;

    for (uint64_t i = 2; i <= limit / i; i++) {
        if (is_prime[i]) {
            for (uint64_t j = i * i; j <= limit; j+=i) {
                is_prime[j] = false;
            }
        }
    }

    vector<uint64_t> primes;
    for (uint64_t i = 2; i <= limit; i++) {
        if (is_prime[i]) {
            primes.push_back(i);
        }
    }

    return primes;
}

bool eliminate_some(uint512_t &n, vector<uint64_t>& small_primes_list) {
    if (n < uint64_t(2)) {
        return false;
    }

    for (uint32_t i = 0; i < small_primes_list.size(); i++) {
        if (n == small_primes_list[i]) {
            return true;
        }

        if (n % small_primes_list[i] == 0) {
            return false;
        }
    }

    return true;
}

void expression_form(uint512_t &n, uint64_t &num_square, uint512_t &base_square) {
    if (n <= uint512_t(1)) {
        throw invalid_argument("n must be greater than 1");
    }

    num_square = 0;
    base_square = n - 1;

    while(!base_square.is_odd()) {
        num_square += 1;
        base_square >>= 1;
    }
}

bool array_num(uint512_t &n, uint64_t &num_square, uint512_t &base_square, uint512_t &random_num) {
    const uint512_t one = uint512_t(1);
    const uint512_t minus_one = n - 1;

    uint512_t base_num = pow_mod(random_num, base_square, n);
    if (base_num == one || base_num == minus_one) {
        return true;
    }

    for (uint64_t i = 1; i < num_square; i++) {
        base_num = mul_mod(base_num, base_num, n);
        if (base_num == minus_one) {
            return true;
        }

        if (base_num == one) {
            return false;
        }
    }

    return false;
}

uint512_t generate_safe_prime(uint64_t* attempts) {
    random_device rd;
    uniform_int_distribution<unsigned int> random_byte(0, 255);
    uint8_t seed[32];
    for (auto& byte : seed)
        byte = static_cast<uint8_t>(random_byte(rd));
    prng_ctx ctx;
    prng_seed(&ctx, seed, sizeof(seed));

    if (attempts)
        *attempts = 0;
    for (;;) {
        uint512_t p = prng_next_t_bits(&ctx, 512);
        // p = 4k + 3 makes both p and q = (p - 1) / 2 odd.
        p.parts[0] |= UINT64_C(3);
        if (attempts)
            ++(*attempts);
        if (check_safe_prime(p))
            return p;
    }
}

bool check_safe_prime(uint512_t &n) {
    // A safe prime requires both n and q = (n - 1) / 2 to be prime.
    if (n < uint512_t(5))
        return false;

    if (n == uint512_t(5))
        return true;

    if (!n.is_odd())
        return false;

    uint512_t q = (n - uint512_t(1)) >> 1;
    if (!q.is_odd())
        return false;

    // Filter the pair together before doing any Miller-Rabin rounds.
    static vector<uint64_t> small_primes_list = make_small_primes(500000);
    for (uint64_t p : small_primes_list) {
        if (n != uint512_t(p) && n % p == 0)
            return false;
        if (q != uint512_t(p) && q % p == 0)
            return false;
    }

    const bool n_is_small = n <= uint512_t(500000);
    const bool q_is_small = q <= uint512_t(500000);
    if (n_is_small && q_is_small)
        return true;

    // n - 1 = 2^num_square * base_square, with base_square odd.
    uint64_t num_square;
    uint512_t base_square;
    expression_form(n, num_square, base_square);
    uint64_t q_num_square;
    uint512_t q_base_square;
    expression_form(q, q_num_square, q_base_square);

    random_device rd;
    uniform_int_distribution<unsigned int> random_byte(0, 255);
    uint8_t seed[32];
    for (auto& byte : seed)
        byte = static_cast<uint8_t>(random_byte(rd));

    prng_ctx ctx;
    prng_seed(&ctx, seed, sizeof(seed));

    // Each candidate has its own sampling range and decomposition.
    const uint512_t range = n - uint512_t(3);
    const uint512_t q_range = q - uint512_t(3);
    uint512_t max_value;
    for (auto& part : max_value.parts)
        part = UINT64_MAX;
    const uint512_t limit = max_value - (max_value % range);
    const uint512_t q_limit = max_value - (max_value % q_range);

    auto sample_base = [&ctx](const uint512_t& range,
                              const uint512_t& limit) -> uint512_t {
        uint512_t r;
        do {
            r = prng_next_u512(&ctx);
        } while (r >= limit);
        return (r % range) + uint512_t(2);
    };

    const unsigned int rounds = 32;
    for (unsigned int i = 0; i < rounds; ++i) {
        // Interleave rounds and reject immediately if either fails.
        if (!q_is_small) {
            uint512_t random_num = sample_base(q_range, q_limit);
            if (!array_num(q, q_num_square, q_base_square, random_num))
                return false;
        }
        if (!n_is_small) {
            uint512_t random_num = sample_base(range, limit);
            if (!array_num(n, num_square, base_square, random_num))
                return false;
        }
    }

    // Both numbers passed: n is a probable safe prime.
    return true;
}
