#include "rabin_miller.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>

// Standalone benchmark: links the existing arithmetic, PRNG and primality test.
// The timer includes seeding, candidate generation and all check_safe_prime calls.
int main(int argc, char** argv) {
    const unsigned runs = argc > 1 ? std::stoul(argv[1]) : 3;
    if (runs == 0)
        return 1;
    using Clock = std::chrono::steady_clock;
    double total = 0;
    for (unsigned run = 1; run <= runs; ++run) {
        const auto start = Clock::now();
        uint64_t attempts = 0;
        const uint512_t p = generate_safe_prime(&attempts);
        const double elapsed = std::chrono::duration<double>(Clock::now() - start).count();
        total += elapsed;
        // Formatting/output is deliberately outside the measured interval.
        std::cout << std::fixed << std::setprecision(6)
                  << "run=" << run << " bits=512 attempts=" << attempts
                  << " seconds=" << elapsed << '\n'
                  << "p=" << p.to_string() << '\n'
                  << "q=" << ((p - uint512_t(1)) >> 1).to_string()
                  << std::endl;
    }
    std::cout << "mean_seconds=" << total / runs << std::endl;
}
