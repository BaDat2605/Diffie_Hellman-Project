#include "primality.h"
#include "modular_operator.h"
#include <random>
#include <stdexcept>
#include <vector>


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

static const uint64_t SIEVE_LIMIT = 3000;

struct SmallPrimes
{
    std::vector<bool> is_prime; // tra cứu nhanh cho n
    std::vector<uint64_t> odd;  // các số nguyên tố lẻ

    SmallPrimes() : is_prime(SIEVE_LIMIT + 1, true)
    {
        is_prime[0] = is_prime[1] = false;
        for (uint64_t i = 2; i * i <= SIEVE_LIMIT; i++)
            if (is_prime[i])
                for (uint64_t j = i * i; j <= SIEVE_LIMIT; j += i)
                    is_prime[j] = false;
        for (uint64_t i = 3; i <= SIEVE_LIMIT; i += 2)
            if (is_prime[i])
                odd.push_back(i);
    }
};

static const SmallPrimes &small_primes()
{
    static const SmallPrimes sp; // khởi tạo an toàn, chỉ một lần
    return sp;
}



// n % p, với p nhỏ. operator%(uint64_t) trả về thẳng uint64_t.
static inline uint64_t mod_u64(const uint512_t &n, uint64_t p)
{
    return n % p;
}


static int bit_length(const uint512_t &n)
{
    for (int i = 7; i >= 0; i--)
    {
        if (n.parts[i] != 0)
        {
            int b = 0;
            for (uint64_t v = n.parts[i]; v != 0; v >>= 1)
                b++;
            return i * 64 + b;
        }
    }
    return 0;
}

static uint512_t random_base(const uint512_t &n, prng_ctx *rng)
{
    const uint512_t range = n - uint512_t(3);
    const int bits = bit_length(range - uint512_t(1));
    const int full_words = bits / 64;
    const int remaining_bits = bits % 64;

    while (true)
    {
        uint512_t candidate = prng_next_u512(rng);
        const int first_unused_word = full_words + (remaining_bits != 0 ? 1 : 0);
        for (int i = first_unused_word; i < 8; i++)
            candidate.parts[i] = 0;
        if (remaining_bits != 0)
            candidate.parts[full_words] &= (uint64_t(1) << remaining_bits) - 1;

        if (candidate < range)
            return candidate + uint512_t(2);
    }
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
        if (x == uint512_t(1)) // căn không tầm thường của 1 => hợp số
            return false;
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

// Một vòng Miller-Rabin với cơ số a cho trước (n lẻ, n > 3).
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


static int trial_division(const uint512_t &n)
{
    const SmallPrimes &sp = small_primes();

    if (n <= uint512_t(SIEVE_LIMIT))
        return sp.is_prime[(size_t)n.parts[0]] ? 1 : 0;

    if (!n.is_odd())
        return 0;
    for (uint64_t p : sp.odd)
        if (mod_u64(n, p) == 0)
            return 0;

    if (n < uint512_t(SIEVE_LIMIT * SIEVE_LIMIT))
        return 1;
    return 2;
}

static bool miller_rabin_after_trial_division(const uint512_t &n, int rounds, prng_ctx *rng)
{
    uint512_t n_minus_1 = n - uint512_t(1);
    uint512_t d;
    int s;
    split_n_minus_1(n_minus_1, d, s);

    for (int i = 0; i < rounds; i++)
    {
        uint512_t a = random_base(n, rng);
        if (!passes_round(n, n_minus_1, a, d, s))
            return false;
    }
    return true;
}

bool miller_rabin(const uint512_t &n, int rounds, prng_ctx *rng)
{
    if (rounds < 1 || rng == nullptr)
        throw std::invalid_argument("Miller-Rabin requires positive rounds and a PRNG");

    int tdv = trial_division(n);
    if (tdv != 2)
        return tdv == 1;

    return miller_rabin_after_trial_division(n, rounds, rng);
}

bool is_safe_prime(const uint512_t &n, int rounds, prng_ctx *rng)
{
    if (rounds < 1 || rng == nullptr)
        throw std::invalid_argument("Safe-prime test requires positive rounds and a PRNG");
    if (n < uint512_t(5))
        return false;
    if (!n.is_odd())
        return false;

    uint512_t q = (n - uint512_t(1)) >> 1;
    if (q == uint512_t(2))
        return true;
    if (!q.is_odd())
        return false;

    const SmallPrimes &sp = small_primes();
    if (n <= uint512_t(SIEVE_LIMIT))
        return sp.is_prime[(size_t)n.parts[0]] &&
               sp.is_prime[(size_t)q.parts[0]];

    for (uint64_t p : sp.odd)
    {
        const uint64_t remainder = mod_u64(n, p);
        if (remainder == 0)
            return false;
        if (remainder == 1 && q != uint512_t(p))
            return false;
    }

    if (n < uint512_t(SIEVE_LIMIT * SIEVE_LIMIT))
        return true;

    if (q >= uint512_t(SIEVE_LIMIT * SIEVE_LIMIT) &&
        !miller_rabin_after_trial_division(q, rounds, rng))
        return false;

    return miller_rabin_after_trial_division(n, rounds, rng);
}
