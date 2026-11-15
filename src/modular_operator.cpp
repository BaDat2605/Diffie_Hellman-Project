#include "modular_operator.h"

uint512_t add_mod (uint512_t a, uint512_t b, uint512_t p)
{
    a = a % p;
    b = b % p;
    if (a >= p - b)
        return a - (p - b);
    return a + b;
}

uint512_t add_mod_fast (uint512_t a, uint512_t b, uint512_t p)
{
    if (a >= p - b)
        return a - (p - b);
    return a + b;
}

uint512_t mul_mod(uint512_t a, uint512_t b, uint512_t p)
{
    a = a % p;
    b = b % p;
    uint512_t res;
    while (b > 0) 
    {
        if (b.is_odd())
            res = add_mod_fast(res, a, p);
        a = add_mod(a, a, p);
        b >>= 1;
    }    a = a % p;
    b = b % p;
    return res;
}

uint512_t pow_mod(uint512_t a, uint512_t e, uint512_t p)
{
    a = a % p;
    uint512_t res(1);
    while (e > 0)
    {
        if (e.is_odd())
            res = mul_mod(res, a, p);
        a = mul_mod(a, a, p);
        e >>= 1;
    }
    return res;
}