#include "prng.h"
#include "rabin_miller.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>

// Standalone benchmark: links the existing arithmetic, PRNG and primality test.
// The timer includes seeding, candidate generation and all check_prime calls.
int main(int argc, char** argv) {
    const unsigned runs = argc > 1 ? std::stoul(argv[1]) : 3;
    if (runs == 0)
        return 1;
    using Clock = std::chrono::steady_clock;
    double total = 0;
    for (unsigned run = 1; run <= runs; ++run) {
        const auto start = Clock::now();
        std::random_device rd;
        std::uniform_int_distribution<unsigned> byte(0, 255);
        uint8_t seed[32];
        for (auto& b : seed)
            b = static_cast<uint8_t>(byte(rd));
        prng_ctx ctx;
        prng_seed(&ctx, seed, sizeof(seed));
        uint64_t attempts = 0;
        auto last_report = start;
        uint512_t p;
        for (;;) {
            p = prng_next_u512(&ctx);
            p.parts[7] |= UINT64_C(1) << 63; // Exactly 512 bits.
            p.parts[0] |= UINT64_C(3);       // p % 4 == 3; q is odd.
            ++attempts;
            if (check_prime(p))
                break;
            const auto now = Clock::now();
            if (std::chrono::duration<double>(now - last_report).count() >= 10) {
                std::cerr << "run=" << run << " attempts=" << attempts
                          << " elapsed_seconds="
                          << std::chrono::duration<double>(now - start).count()
                          << std::endl;
                last_report = now;
            }
        }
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
