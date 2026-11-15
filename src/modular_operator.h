#ifndef MODULAR_OPERATOR_H
#define MODULAR_OPERATOR_H

#include "big_int.h"

uint512_t add_mod(uint512_t, uint512_t, uint512_t);
uint512_t add_mod_fast(uint512_t, uint512_t, uint512_t);
uint512_t mul_mod(uint512_t, uint512_t, uint512_t);
uint512_t pow_mod(uint512_t, uint512_t, uint512_t);

#endif