#ifndef BIG_INT_H
#define BIG_INT_H

#include <cstdint>
#include <string>
#include <cstring>
#include <stdexcept>
#include <iostream>

class uint512_t
{
private:
    uint64_t parts[8]; // 8 * 64 bits = 512 bits, little-endian (parts[0] is least significant)

public:
    uint512_t();
    uint512_t(uint64_t num);
    uint512_t(const std::string &str);

    // Comparisons
    bool operator==(const uint512_t &other) const;
    bool operator!=(const uint512_t &other) const;
    bool operator<(const uint512_t &other) const;
    bool operator>(const uint512_t &other) const;
    bool operator>=(const uint512_t &other) const;
    bool operator<=(const uint512_t &other) const;

    // Assignment
    uint512_t &operator=(const uint512_t &other);

    // Arithmetic
    uint512_t operator+(const uint512_t &other) const;
    uint512_t operator-(const uint512_t &other) const;
    uint512_t operator*(const uint512_t &other) const;
    uint512_t operator/(const uint512_t &other) const;
    uint512_t operator%(const uint512_t &other) const;

    // Scalar operations
    uint512_t operator/(const uint64_t a) const;
    uint64_t operator%(const uint64_t a) const;
    uint512_t &operator>>=(const uint8_t shift);
    uint512_t &operator<<=(const uint8_t shift);
    uint512_t operator<<(const uint8_t shift) const;
    uint512_t operator>>(const uint8_t shift) const;

    // Bitwise / utility
    uint64_t operator&(const uint64_t mask) const;
    bool is_odd() const;
    bool is_zero() const;
    void print_hex() const;
    void print_dec() const;
    std::string to_string() const;

    // Friend functions or helper accessors if needed
    const uint64_t* get_parts() const { return parts; }
};

#endif
