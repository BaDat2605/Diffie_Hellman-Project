#include "prng.h"
#include "big_int.h"
#include "modular_operator.h"
#include "rabin_miller.h"
#include <random>

uint512_t generate_private_key (uint512_t p) {
    std::random_device rd;
    std::uniform_int_distribution<unsigned int> random_byte(0, 255);
    uint8_t seed[32];
    for (auto& byte : seed)
        byte = static_cast<uint8_t>(random_byte(rd));
    prng_ctx ctx;
    prng_seed(&ctx, seed, sizeof(seed));

    uint512_t m1 = prng_next_u512(&ctx);
    uint512_t m2 = prng_next_u512(&ctx);

    return mul_mod(m1, m2, p-3) + 2;
}

int main()
{
    uint512_t p = generate_safe_prime();
    printf("p = ");
    p.print_dec();

    // generate private key for alice and bob
    uint512_t a = generate_private_key(p);
    uint512_t b = generate_private_key(p);

    printf("\na = ");
    a.print_dec();
    printf("\nb = ");
    b.print_dec();

    // calculate public key for alice and bob with generator = 2
    uint512_t g(2);
    uint512_t A = pow_mod(g, a, p);
    uint512_t B = pow_mod(g, b, p);
    
    printf("\nA = ");
    A.print_dec();
    printf("\nB = ");
    B.print_dec();

    // calculate shared secret from each other
    uint512_t abss = pow_mod(A, b, p);
    uint512_t bass = pow_mod(B, a, p);

    printf("\nalice bob shared secret = ");
    abss.print_dec();
    printf("\nbob alice shared secret = ");
    bass.print_dec();

    if (abss - bass == 0)
        printf("\nshared secrets are the same!");
    else
        printf("\nshared secrets are NOT the same!");
    return 0;
}
