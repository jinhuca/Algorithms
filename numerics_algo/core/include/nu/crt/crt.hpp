#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of crt.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project numerics_algo --ns nu
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the nu core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "nu core requires a C++20 compiler (GCC >= 11)."
#endif

// egcd for the general (non-coprime) merge.
#include "../number_theory/number_theory.hpp"
// Header-twin include hints.
#include <cstdint>
#include <optional>
#include <vector>

// Chinese Remainder Theorem: combine congruences x ≡ aᵢ (mod mᵢ) into a single x ≡ r (mod lcm mᵢ),
// or report that they are incompatible. Works for non-coprime moduli (via egcd). Moduli are
// assumed modest enough that intermediate products fit in int64.
namespace algorithms::numerics {

struct crt_result { std::int64_t r; std::int64_t m; };   // x ≡ r (mod m), 0 <= r < m

// Merge x ≡ a1 (mod m1) and x ≡ a2 (mod m2). nullopt if incompatible.
[[nodiscard]] inline std::optional<crt_result> crt(std::int64_t a1, std::int64_t m1,
                                                   std::int64_t a2, std::int64_t m2) {
    const egcd_result e = egcd(m1, m2);          // m1*e.x + m2*e.y = g
    const std::int64_t g = e.g;
    if ((a2 - a1) % g != 0) return std::nullopt;  // no solution
    const std::int64_t lcm = m1 / g * m2;
    const std::int64_t mod = m2 / g;
    std::int64_t t = ((a2 - a1) / g % mod) * (e.x % mod) % mod;   // may be negative
    std::int64_t r = (a1 + m1 * t) % lcm;
    if (r < 0) r += lcm;
    return crt_result{ r, lcm };
}

// Merge a whole list of congruences (a[i] mod m[i]); folds pairwise. Empty → x ≡ 0 (mod 1).
[[nodiscard]] inline std::optional<crt_result> crt(const std::vector<std::int64_t>& a,
                                                   const std::vector<std::int64_t>& m) {
    crt_result acc{ 0, 1 };
    for (std::size_t i = 0; i < a.size(); ++i) {
        const auto step = crt(acc.r, acc.m, a[i], m[i]);
        if (!step) return std::nullopt;
        acc = *step;
    }
    return acc;
}

}  // namespace algorithms::numerics
