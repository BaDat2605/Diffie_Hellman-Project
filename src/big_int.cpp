#include "big_int.h"

// ==========================================
// Portable 128-bit Arithmetic Helpers
// ==========================================
#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_ARM64))
#include <intrin.h>
#pragma intrinsic(_umul128, _udiv128)

inline uint64_t mul64_full(uint64_t a, uint64_t b, uint64_t* high) {
    return _umul128(a, b, high);
}

inline uint64_t div128_64(uint64_t high, uint64_t low, uint64_t divisor, uint64_t* remainder) {
    return _udiv128(high, low, divisor, remainder);
}

#elif defined(__SIZEOF_INT128__)
typedef unsigned __int128 uint128_t_temp;

inline uint64_t mul64_full(uint64_t a, uint64_t b, uint64_t* high) {
    uint128_t_temp prod = (uint128_t_temp)a * b;
    *high = (uint64_t)(prod >> 64);
    return (uint64_t)prod;
}

inline uint64_t div128_64(uint64_t high, uint64_t low, uint64_t divisor, uint64_t* remainder) {
    uint128_t_temp dividend = ((uint128_t_temp)high << 64) | low;
    *remainder = (uint64_t)(dividend % divisor);
    return (uint64_t)(dividend / divisor);
}

#else
// Fallback for systems without __int128 or MSVC intrinsics
inline uint64_t mul64_full(uint64_t a, uint64_t b, uint64_t* high) {
    uint64_t a0 = a & 0xFFFFFFFF, a1 = a >> 32;
    uint64_t b0 = b & 0xFFFFFFFF, b1 = b >> 32;
    uint64_t p00 = a0 * b0;
    uint64_t p01 = a0 * b1;
    uint64_t p10 = a1 * b0;
    uint64_t p11 = a1 * b1;
    uint64_t middle = p01 + (p00 >> 32) + (p10 & 0xFFFFFFFF);
    *high = p11 + (middle >> 32) + (p10 >> 32);
    return (p00 & 0xFFFFFFFF) | (middle << 32);
}

inline uint64_t div128_64(uint64_t high, uint64_t low, uint64_t divisor, uint64_t* remainder) {
    // Slow bit-by-bit fallback for 128-bit / 64-bit division
    uint64_t q_high = 0, q_low = 0;
    uint64_t r = 0;
    for (int i = 63; i >= 0; i--) {
        r = (r << 1) | ((high >> i) & 1);
        if (r >= divisor) { r -= divisor; q_high |= (1ULL << i); }
    }
    for (int i = 63; i >= 0; i--) {
        r = (r << 1) | ((low >> i) & 1);
        if (r >= divisor) { r -= divisor; q_low |= (1ULL << i); }
    }
    *remainder = r;
    return q_low; // assuming high quotient part is 0 if fits in 64-bit
}
#endif

// ==========================================
// Constructors
// ==========================================
uint512_t::uint512_t() {
    std::memset(parts, 0, sizeof(parts));
}

uint512_t::uint512_t(uint64_t num) {
    std::memset(parts, 0, sizeof(parts));
    parts[0] = num;
}

uint512_t::uint512_t(const std::string &str) {
    std::memset(parts, 0, sizeof(parts));
    if (str.empty()) return;

    for (char c : str) {
        if (c < '0' || c > '9')
            throw std::invalid_argument("received non-number value");
        uint8_t digit = c - '0';
        uint64_t carry = 0;

        // Multiply current value by 10
        for (int i = 0; i < 8; i++) {
            uint64_t high = 0;
            uint64_t low = mul64_full(parts[i], 10, &high);
            uint64_t c_in = carry;
            carry = high;

            uint64_t sum = low + c_in;
            if (sum < low) carry++;
            parts[i] = sum;
        }
        if (carry > 0)
            throw std::overflow_error("the number exceeds 512 bits");

        // Add new digit
        uint64_t sum = parts[0] + digit;
        uint64_t carry_add = (sum < parts[0]) ? 1 : 0;
        parts[0] = sum;

        int idx = 1;
        while (carry_add > 0 && idx < 8) {
            sum = parts[idx] + carry_add;
            carry_add = (sum < parts[idx]) ? 1 : 0;
            parts[idx] = sum;
            idx++;
        }
        if (carry_add > 0)
            throw std::overflow_error("the number exceeds 512 bits");
    }
}

// ==========================================
// Utility Methods
// ==========================================
bool uint512_t::is_zero() const {
    for (int i = 7; i >= 0; i--) {
        if (parts[i] != 0) return false;
    }
    return true;
}

bool uint512_t::is_odd() const {
    return (parts[0] & 1) != 0;
}

void uint512_t::print_hex() const {
    if (is_zero()) {
        std::printf("0x0");
        return;
    }
    std::printf("0x");
    bool leading = true;
    for (int i = 7; i >= 0; i--) {
        if (leading && parts[i] == 0) continue;
        if (leading) {
            std::printf("%llx", (unsigned long long)parts[i]);
            leading = false;
        } else {
            std::printf("%016llx", (unsigned long long)parts[i]);
        }
    }
}

std::string uint512_t::to_string() const {
    if (is_zero()) return "0";

    uint512_t temp = *this;
    std::string str = "";
    while (!temp.is_zero()) {
        uint64_t rem = temp % 10;
        str = (char)('0' + rem) + str;
        temp = temp / 10;
    }
    return str;
}

void uint512_t::print_dec() const {
    std::cout << to_string();
}

// ==========================================
// Comparisons
// ==========================================
bool uint512_t::operator==(const uint512_t &other) const {
    for (int i = 0; i < 8; i++) {
        if (parts[i] != other.parts[i]) return false;
    }
    return true;
}

bool uint512_t::operator!=(const uint512_t &other) const {
    return !(*this == other);
}

bool uint512_t::operator<(const uint512_t &other) const {
    for (int i = 7; i >= 0; i--) {
        if (parts[i] < other.parts[i]) return true;
        if (parts[i] > other.parts[i]) return false;
    }
    return false;
}

bool uint512_t::operator>(const uint512_t &other) const {
    return other < *this;
}

bool uint512_t::operator>=(const uint512_t &other) const {
    return !(*this < other);
}

bool uint512_t::operator<=(const uint512_t &other) const {
    return !(other < *this);
}

// ==========================================
// Assignment
// ==========================================
uint512_t &uint512_t::operator=(const uint512_t &other) {
    if (this != &other) {
        std::memcpy(parts, other.parts, sizeof(parts));
    }
    return *this;
}

// ==========================================
// Arithmetic
// ==========================================
uint512_t uint512_t::operator+(const uint512_t &other) const {
    uint512_t res;
    uint64_t carry = 0;
    for (int i = 0; i < 8; i++) {
        uint64_t sum1 = parts[i] + other.parts[i];
        uint64_t c1 = (sum1 < parts[i]) ? 1 : 0;
        uint64_t sum2 = sum1 + carry;
        uint64_t c2 = (sum2 < sum1) ? 1 : 0;
        res.parts[i] = sum2;
        carry = c1 + c2;
    }
    if (carry > 0) throw std::overflow_error("addition overflow");
    return res;
}

uint512_t uint512_t::operator-(const uint512_t &other) const {
    if (*this < other) throw std::underflow_error("subtraction underflow");
    uint512_t res;
    uint64_t borrow = 0;
    for (int i = 0; i < 8; i++) {
        uint64_t diff1 = parts[i] - other.parts[i];
        uint64_t b1 = (diff1 > parts[i]) ? 1 : 0;
        uint64_t diff2 = diff1 - borrow;
        uint64_t b2 = (diff2 > diff1) ? 1 : 0;
        res.parts[i] = diff2;
        borrow = b1 + b2;
    }
    return res;
}

uint512_t uint512_t::operator*(const uint512_t &other) const {
    uint64_t tmp[16] = {0};
    for (int i = 0; i < 8; i++) {
        uint64_t carry = 0;
        for (int j = 0; j < 8; j++) {
            uint64_t high = 0;
            uint64_t low = mul64_full(parts[i], other.parts[j], &high);
            uint64_t sum1 = tmp[i + j] + low;
            uint64_t c1 = (sum1 < tmp[i + j]) ? 1 : 0;
            uint64_t sum2 = sum1 + carry;
            uint64_t c2 = (sum2 < sum1) ? 1 : 0;
            tmp[i + j] = sum2;
            carry = high + c1 + c2;
        }
        tmp[i + 8] += carry;
    }

    for (int i = 8; i < 16; i++) {
        if (tmp[i] > 0) throw std::overflow_error("multiplication overflow");
    }

    uint512_t res;
    std::memcpy(res.parts, tmp, sizeof(res.parts));
    return res;
}

// ==========================================
// Shifts
// ==========================================
uint512_t &uint512_t::operator>>=(const uint8_t shift) {
    if (shift == 0) return *this;
    if (shift >= 512) {
        std::memset(parts, 0, sizeof(parts));
        return *this;
    }
    uint8_t word_shift = shift / 64;
    uint8_t bit_shift = shift % 64;

    for (int i = 0; i < 8; i++) {
        int src_idx = i + word_shift;
        uint64_t val = 0;
        if (src_idx < 8) val = parts[src_idx] >> bit_shift;
        if (bit_shift > 0 && src_idx + 1 < 8) {
            val |= parts[src_idx + 1] << (64 - bit_shift);
        }
        parts[i] = val;
    }
    return *this;
}

uint512_t &uint512_t::operator<<=(const uint8_t shift) {
    if (shift == 0) return *this;
    if (shift >= 512) {
        std::memset(parts, 0, sizeof(parts));
        return *this;
    }
    uint8_t word_shift = shift / 64;
    uint8_t bit_shift = shift % 64;

    for (int i = 7; i >= 0; i--) {
        int src_idx = i - word_shift;
        uint64_t val = 0;
        if (src_idx >= 0) val = parts[src_idx] << bit_shift;
        if (bit_shift > 0 && src_idx - 1 >= 0) {
            val |= parts[src_idx - 1] >> (64 - bit_shift);
        }
        parts[i] = val;
    }
    return *this;
}

uint512_t uint512_t::operator<<(const uint8_t shift) const {
    uint512_t res = *this;
    res <<= shift;
    return res;
}

uint512_t uint512_t::operator>>(const uint8_t shift) const {
    uint512_t res = *this;
    res >>= shift;
    return res;
}

uint64_t uint512_t::operator&(const uint64_t mask) const {
    return parts[0] & mask;
}

// ==========================================
// Scalar Division & Modulo (by uint64_t)
// ==========================================
uint512_t uint512_t::operator/(const uint64_t a) const {
    if (a == 0) throw std::domain_error("division by zero");
    uint512_t res;
    uint64_t rem = 0;
    for (int i = 7; i >= 0; i--) {
        uint64_t quotient_part = div128_64(rem, parts[i], a, &rem);
        res.parts[i] = quotient_part;
    }
    return res;
}

uint64_t uint512_t::operator%(const uint64_t a) const {
    if (a == 0) throw std::domain_error("modulo by zero");
    uint64_t rem = 0;
    for (int i = 7; i >= 0; i--) {
        div128_64(rem, parts[i], a, &rem);
    }
    return rem;
}

// ==========================================
// Full Division & Modulo (by uint512_t)
// ==========================================
uint512_t uint512_t::operator/(const uint512_t &other) const {
    if (other.is_zero()) throw std::domain_error("division by zero");
    if (*this < other) return uint512_t(0);

    uint512_t q = 0, r = 0;
    for (int i = 511; i >= 0; i--) {
        r <<= 1;
        uint8_t bit = (parts[i / 64] >> (i % 64)) & 1;
        r.parts[0] |= bit;

        if (r >= other) {
            r = r - other;
            q.parts[i / 64] |= (1ULL << (i % 64));
        }
    }
    return q;
}

uint512_t uint512_t::operator%(const uint512_t &other) const {
    if (other.is_zero()) throw std::domain_error("modulo by zero");
    if (*this < other) return *this;

    uint512_t r = 0;
    for (int i = 511; i >= 0; i--) {
        r <<= 1;
        uint8_t bit = (parts[i / 64] >> (i % 64)) & 1;
        r.parts[0] |= bit;

        if (r >= other) {
            r = r - other;
        }
    }
    return r;
}
