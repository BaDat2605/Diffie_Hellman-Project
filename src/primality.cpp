#include "primality.h"
#include "modular_operator.h"
#include <random>

void prng_seed_from_os(prng_ctx *ctx)
{
    std::random_device rd;
    uint8_t seed[32];
    for (int i = 0; i < 32; i += 4)
    {
        uint32_t v = rd();
        for (int k = 0; k < 4; k++)
            seed[i + k] = (uint8_t)(v >> (8 * k));
    }
    prng_seed(ctx, seed, sizeof(seed));
}


static bool passes_round(const uint512_t &n, const uint512_t &n_minus_1, const uint512_t &a, const uint512_t &d, int s)
{
    uint512_t x = pow_mod(a, d, n);          
    if (x == uint512_t(1) || x == n_minus_1)
        return true;
    for (int r = 1; r < s; r++)
    {
        x = mul_mod(x, x, n);                     
        if (x == n_minus_1)
            return true;
    }
    return false;                                     
}

static void split_n_minus_1(const uint512_t &n_minus_1, uint512_t &d, int &s)
{
    d = n_minus_1;
    s = 0;
    while (!d.is_odd())
    {
        d >>= 1;
        s++;
    }
}

bool miller_rabin_base(const uint512_t &n, const uint512_t &a)
{
    if (n < uint512_t(2)) return false;
    if (n == uint512_t(2) || n == uint512_t(3)) return true;
    if (!n.is_odd()) return false;
    if (a < uint512_t(2) || a > n - uint512_t(2))
        throw std::invalid_argument("Miller-Rabin base must be in [2, n - 2]");
    uint512_t n_minus_1 = n - uint512_t(1);
    uint512_t d;
    int s;
    split_n_minus_1(n_minus_1, d, s);
    return passes_round(n, n_minus_1, a, d, s);
}


static const uint64_t small_primes[] = {
    3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73,
    79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131, 137, 139, 149, 151, 157,
    163, 167, 173, 179, 181, 191, 193, 197, 199, 211};
static const size_t num_small_primes = sizeof(small_primes) / sizeof(small_primes[0]);

bool miller_rabin(const uint512_t &n, int rounds, prng_ctx *rng)
{
    if (rounds <= 0 || rng == nullptr)
        throw std::invalid_argument("Miller-Rabin requires positive rounds and a PRNG");
    if (n < uint512_t(2)) return false;
    if (n == uint512_t(2) || n == uint512_t(3)) return true;
    if (!n.is_odd()) return false;

    for (size_t i = 0; i < num_small_primes; i++)
    {
        uint64_t p = small_primes[i];
        if (n == uint512_t(p)) return true;
        if (n % p == 0) return false;                
    }

    if (n < uint512_t(223ULL * 223ULL)) return true;

    uint512_t n_minus_1 = n - uint512_t(1);
    uint512_t d;
    int s;
    split_n_minus_1(n_minus_1, d, s);

    const uint512_t range = n - uint512_t(3);
    uint512_t max_value;
    for (auto& part : max_value.parts)
        part = UINT64_MAX;
    const uint512_t limit = max_value - (max_value % range);
    for (int i = 0; i < rounds; i++)
    {
        uint512_t r;
        do {
            r = prng_next_u512(rng);
        } while (r >= limit);
        const uint512_t a = r % range + uint512_t(2);
        if (!passes_round(n, n_minus_1, a, d, s))
            return false;                         
    }
    return true;                                      
}
