#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of miller_rabin.ixx (the C++20 module), produced by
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

// Deterministic Miller–Rabin primality for all 64-bit integers, with the portable modular
// multiply it needs. mul_mod uses the add-and-double (Russian-peasant) method so it never
// overflows for any modulus < 2^64 — no __int128 (which MSVC lacks).
namespace algorithms::numerics {
  // (a * b) mod m without overflow.
  [[nodiscard]] inline std::uint64_t mul_mod(std::uint64_t a, std::uint64_t b, std::uint64_t m) {
    a %= m;
    b %= m;
    std::uint64_t r = 0;
    while(b) {
      if(b & 1) r = (r < m - a) ? r + a : r - (m - a);   // r = (r + a) mod m
      a = (a < m - a) ? a + a : a - (m - a);              // a = (2a) mod m
      b >>= 1;
    }
    return r;
  }

  // base^exp mod m (full-width modulus), via mul_mod.
  [[nodiscard]] inline std::uint64_t pow_mod(std::uint64_t base, std::uint64_t exp, std::uint64_t m) {
    if(m == 1) return 0;
    std::uint64_t r = 1 % m;
    base %= m;
    while(exp) {
      if(exp & 1) r = mul_mod(r, base, m);
      base = mul_mod(base, base, m);
      exp >>= 1;
    }
    return r;
  }

  // Deterministic for all n < 2^64 using the 12 fixed SPRP witness bases {2,3,…,37}.
  [[nodiscard]] inline bool is_prime_mr(std::uint64_t n) {
    constexpr std::uint64_t bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if(n < 2) return false;
    for(std::uint64_t p : bases) if(n % p == 0) return n == p;   // small prime or multiple

    std::uint64_t d = n - 1;
    int s = 0;
    while((d & 1) == 0) { d >>= 1; ++s; }

    for(std::uint64_t a : bases) {
      std::uint64_t x = pow_mod(a, d, n);
      if(x == 1 || x == n - 1) continue;
      bool composite = true;
      for(int i = 1; i < s; ++i) {
        x = mul_mod(x, x, n);
        if(x == n - 1) { composite = false; break; }
      }
      if(composite) return false;
    }
    return true;
  }
}  // namespace algorithms::numerics
