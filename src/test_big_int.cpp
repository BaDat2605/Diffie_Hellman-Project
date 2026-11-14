#include <iostream>
#include <cassert>
#include <string>
#include "big_int.h"

void print_separator(const std::string &title) {
    std::cout << "\n========================================\n";
    std::cout << " " << title << "\n";
    std::cout << "========================================\n";
}

void test_constructors_and_display() {
    print_separator("TEST 1: Constructors & String Parsing");

    uint512_t default_val;
    std::cout << "[Default Constructor] -> is_zero: " << (default_val.is_zero() ? "true" : "false")
              << " | Dec: ";
    default_val.print_dec();
    std::cout << "\n";

    uint64_t raw_num = 18446744073709551615ULL; // Max uint64_t
    uint512_t val_u64(raw_num);
    std::cout << "[uint64_t Constructor] Input: " << raw_num << " | Dec: ";
    val_u64.print_dec();
    std::cout << " | Hex: ";
    val_u64.print_hex();
    std::cout << "\n";

    std::string big_str = "340282366920938463463374607431768211456"; // 2^128
    uint512_t val_str(big_str);
    std::cout << "[String Constructor] Input: " << big_str << "\n";
    std::cout << " -> Dec: ";
    val_str.print_dec();
    std::cout << "\n -> Hex: ";
    val_str.print_hex();
    std::cout << "\n";
}

void test_comparisons() {
    print_separator("TEST 2: Comparison Operators");

    uint512_t x("12345678901234567890");
    uint512_t y("98765432109876543210");
    uint512_t z("12345678901234567890");

    std::cout << "x = "; x.print_dec(); std::cout << "\n";
    std::cout << "y = "; y.print_dec(); std::cout << "\n";
    std::cout << "z = "; z.print_dec(); std::cout << " (equal to x)\n\n";

    std::cout << "x == z : " << (x == z ? "TRUE" : "FALSE") << "\n";
    std::cout << "x != y : " << (x != y ? "TRUE" : "FALSE") << "\n";
    std::cout << "x < y  : " << (x < y ? "TRUE" : "FALSE") << "\n";
    std::cout << "y > x  : " << (y > x ? "TRUE" : "FALSE") << "\n";
    std::cout << "x <= z : " << (x <= z ? "TRUE" : "FALSE") << "\n";
    std::cout << "y >= x : " << (y >= x ? "TRUE" : "FALSE") << "\n";

    assert(x == z);
    assert(x < y);
    assert(y > x);
}

void test_arithmetic() {
    print_separator("TEST 3: Arithmetic Operations (+, -, *, /, %)");

    uint512_t a("12345678901234567890");
    uint512_t b("9876543210987654321");

    std::cout << "Operand A = "; a.print_dec(); std::cout << "\n";
    std::cout << "Operand B = "; b.print_dec(); std::cout << "\n\n";

    // Addition
    uint512_t sum = a + b;
    std::cout << " [+] A + B = "; sum.print_dec(); std::cout << "\n";

    // Subtraction
    uint512_t diff = a - b;
    std::cout << " [-] A - B = "; diff.print_dec(); std::cout << "\n";

    // Multiplication
    uint512_t prod = a * b;
    std::cout << " [*] A * B = "; prod.print_dec(); std::cout << "\n";

    // Scalar Division / Modulo
    uint64_t scalar = 1000ULL;
    uint512_t s_div = a / scalar;
    uint64_t s_mod = a % scalar;
    std::cout << " [/] A / " << scalar << " = "; s_div.print_dec(); std::cout << "\n";
    std::cout << " [%] A % " << scalar << " = " << s_mod << "\n";

    // BigInt Division / Modulo
    uint512_t bi_div = a / b;
    uint512_t bi_mod = a % b;
    std::cout << " [/] A / B = "; bi_div.print_dec(); std::cout << "\n";
    std::cout << " [%] A % B = "; bi_mod.print_dec(); std::cout << "\n";
}

void test_bitwise_and_utility() {
    print_separator("TEST 4: Bitwise & Utility Operations");

    uint512_t val("123456789");
    std::cout << "Initial Value = "; val.print_dec(); std::cout << "\n";
    std::cout << "Is Odd? " << (val.is_odd() ? "YES" : "NO") << "\n\n";

    // Shift Left
    uint8_t shift_l = 10;
    uint512_t l_shifted = val << shift_l;
    std::cout << " [<<] Value << " << (int)shift_l << " =\n   Dec: ";
    l_shifted.print_dec();
    std::cout << "\n   Hex: ";
    l_shifted.print_hex();
    std::cout << "\n\n";

    // Shift Right
    uint8_t shift_r = 10;
    uint512_t r_shifted = l_shifted >> shift_r;
    std::cout << " [>>] ShiftedValue >> " << (int)shift_r << " =\n   Dec: ";
    r_shifted.print_dec();
    std::cout << "\n   Hex: ";
    r_shifted.print_hex();
    std::cout << "\n";
}

int main() {
    try {
        std::cout << "\n========================================\n";
        std::cout << "   DETAILED uint512_t TEST SUITE (LAB 01)\n";
        std::cout << "========================================\n";

        test_constructors_and_display();
        test_comparisons();
        test_arithmetic();
        test_bitwise_and_utility();

        std::cout << "\n========================================\n";
        std::cout << "   ALL DETAILED TESTS PASSED SUCCESS!   \n";
        std::cout << "========================================\n";
    } catch (const std::exception &ex) {
        std::cerr << "\n[ERROR EXCEPTION] " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
