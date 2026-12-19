#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of pollard_rho.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project numerics_algo --ns nu
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the nu core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "nu core requires a C++20 compiler (GCC >= 11)."
#endif

// miller_rabin supplies mul_mod + is_prime_mr; primes supplies the prime_power result type.
#include "../miller_rabin/miller_rabin.hpp"
#include "../primes/primes.hpp"
// Header-twin include hints.
#include <cstdint>
#include <vector>
#include <algorithm>

// Fast integer factorization: Pollard's rho (to split composites) recursing until the parts are
// prime (checked by Miller–Rabin). Complements the trial-division factorize() in the primes
// module — this one handles large semiprimes the trial loop would choke on.

namespace algorithms::numerics::detail {

[[nodiscard]] inline std::uint64_t gcd64(std::uint64_t a, std::uint64_t b) {
    while (b) { const std::uint64_t t = a % b; a = b; b = t; }
    return a;
}

// A nontrivial factor of composite n (n odd, n not prime).
[[nodiscard]] inline std::uint64_t pollard(std::uint64_t n) {
    if (n % 2 == 0) return 2;
    for (std::uint64_t c = 1;; ++c) {
        std::uint64_t x = 2, y = 2, d = 1;
        auto f = [&](std::uint64_t v) { return (mul_mod(v, v, n) + c) % n; };
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            const std::uint64_t diff = x > y ? x - y : y - x;
            d = diff ? gcd64(diff, n) : n;
        }
        if (d != n) return d;      // success; else retry with the next c
    }
}

inline void factor_rec(std::uint64_t n, std::vector<std::uint64_t>& out) {
    if (n == 1) return;
    if (is_prime_mr(n)) { out.push_back(n); return; }
    const std::uint64_t d = pollard(n);
    factor_rec(d, out);
    factor_rec(n / d, out);
}

}  // namespace algorithms::numerics::detail

namespace algorithms::numerics {

// Prime factorization of n as ascending {prime, exponent} pairs (Pollard's rho + Miller–Rabin).
// factorize_fast(0) and factorize_fast(1) are empty.
[[nodiscard]] inline std::vector<prime_power> factorize_fast(std::uint64_t n) {
    std::vector<prime_power> out;
    if (n < 2) return out;
    std::vector<std::uint64_t> fs;
    detail::factor_rec(n, fs);
    std::sort(fs.begin(), fs.end());
    for (std::size_t i = 0; i < fs.size();) {
        std::size_t j = i;
        while (j < fs.size() && fs[j] == fs[i]) ++j;
        out.push_back({ fs[i], static_cast<unsigned>(j - i) });
        i = j;
    }
    return out;
}

}  // namespace algorithms::numerics
