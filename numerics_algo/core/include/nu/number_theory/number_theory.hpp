#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of number_theory.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project numerics_algo --ns nu
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the nu core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "nu core requires a C++20 compiler (GCC >= 11)."
#endif

// Header-twin include hint.
#include <cstdint>

// Elementary number theory: the Euclidean algorithm and modular arithmetic. Integer results are
// exact. mod_pow / mod_inverse require the modulus to be below 2^32 so each intermediate product
// fits in u64 (keeps it portable — no __int128, which MSVC lacks).
namespace algorithms::numerics {
  // gcd(a, b) by Euclid's algorithm (gcd(0,0) = 0).
  [[nodiscard]] constexpr std::uint64_t gcd(std::uint64_t a, std::uint64_t b) {
    while(b) { const std::uint64_t t = a % b; a = b; b = t; }
    return a;
  }

  // lcm(a, b); 0 if either is 0. Precondition: (a / gcd) * b fits in u64.
  [[nodiscard]] constexpr std::uint64_t lcm(std::uint64_t a, std::uint64_t b) {
    return (a == 0 || b == 0) ? 0 : a / gcd(a, b) * b;
  }

  // Extended Euclid: {g, x, y} with a*x + b*y = g = gcd(|a|,|b|), g >= 0.
  struct egcd_result { std::int64_t g, x, y; };
  [[nodiscard]] constexpr egcd_result egcd(std::int64_t a, std::int64_t b) {
    std::int64_t old_r = a, r = b, old_s = 1, s = 0, old_t = 0, t = 1;
    while(r != 0) {
      const std::int64_t q = old_r / r;
      std::int64_t tmp;
      tmp = old_r - q * r; old_r = r; r = tmp;
      tmp = old_s - q * s; old_s = s; s = tmp;
      tmp = old_t - q * t; old_t = t; t = tmp;
    }
    if(old_r < 0) { old_r = -old_r; old_s = -old_s; old_t = -old_t; }   // normalize g >= 0
    return {old_r, old_s, old_t};
  }

  // base^exp mod m. Precondition: m < 2^32. (m == 1 gives 0.)
  [[nodiscard]] constexpr std::uint64_t mod_pow(std::uint64_t base, std::uint64_t exp, std::uint64_t m) {
    if(m <= 1) return 0;
    std::uint64_t result = 1;
    base %= m;
    while(exp) {
      if(exp & 1) result = (result * base) % m;
      base = (base * base) % m;
      exp >>= 1;
    }
    return result;
  }

  // Modular inverse of a mod m (m < 2^32), in [0, m); 0 when gcd(a, m) != 1 (no inverse exists).
  [[nodiscard]] constexpr std::uint64_t mod_inverse(std::uint64_t a, std::uint64_t m) {
    if(m <= 1) return 0;
    const egcd_result e = egcd(static_cast<std::int64_t>(a % m), static_cast<std::int64_t>(m));
    if(e.g != 1) return 0;
    std::int64_t x = e.x % static_cast<std::int64_t>(m);
    if(x < 0) x += static_cast<std::int64_t>(m);
    return static_cast<std::uint64_t>(x);
  }
}  // namespace algorithms::numerics
