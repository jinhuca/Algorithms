#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of counting.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project combinatorics_algo --ns cb
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the cb core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "cb core requires a C++20 compiler (GCC >= 11)."
#endif

// Header-twin include hint (only std::uint64_t is needed from the standard library).
#include <cstdint>

// Counting basics: factorials and the number of permutations / combinations. Results are exact
// unsigned 64-bit integers, so inputs must stay in range — factorial(n) requires n <= 20 (21!
// overflows u64). combinations() uses the multiplicative formula with step-wise exact
// division, so C(n,k) stays exact well past where n! would overflow. These are the COUNTS; the
// generation modules enumerate the actual arrangements.
namespace algorithms::combinatorics {

  using count = std::uint64_t;

  // n! = 1·2···n.  Precondition: n <= 20 (else u64 overflow). factorial(0) = 1.
  [[nodiscard]] constexpr count factorial(unsigned n) {
    count f = 1;
    for(unsigned i = 2; i <= n; ++i) f *= i;
    return f;
  }

  // Falling factorial (n)_k = n·(n-1)···(n-k+1): the number of ordered k-arrangements P(n,k).
  // Returns 0 when k > n.  Precondition: the product fits in u64.
  [[nodiscard]] constexpr count falling_factorial(unsigned n, unsigned k) {
    if(k > n) return 0;
    count p = 1;
    for(unsigned i = 0; i < k; ++i) p *= (n - i);
    return p;
  }

  // P(n,k): number of k-permutations of n items = n! / (n-k)!.
  [[nodiscard]] constexpr count permutations(unsigned n, unsigned k) {
    return falling_factorial(n, k);
  }

  // C(n,k): number of k-combinations of n items = n! / (k!(n-k)!). Computed by the multiplicative
  // formula over the smaller of k and n-k, dividing step-by-step so every partial result is an
  // exact integer C(n, i+1); this keeps the running value small and avoids overflowing n!.
  // Returns 0 when k > n.
  [[nodiscard]] constexpr count combinations(unsigned n, unsigned k) {
    if(k > n) return 0;
    k = (k > n - k) ? n - k : k;            // C(n,k) == C(n,n-k): iterate the smaller
    count c = 1;
    for(unsigned i = 0; i < k; ++i)
      c = c * (n - i) / (i + 1);          // exact: c·(n-i) is divisible by (i+1) at this step
    return c;
  }

  // Multiset coefficient: number of k-combinations WITH repetition from n items = C(n+k-1, k).
  [[nodiscard]] constexpr count combinations_with_repetition(unsigned n, unsigned k) {
    if(n == 0) return k == 0 ? 1 : 0;      // from an empty set only the empty multiset exists
    return combinations(n + k - 1, k);
  }

  // n-th Catalan number  Cat(n) = C(2n, n) / (n+1)  (1, 1, 2, 5, 14, 42, …).
  [[nodiscard]] constexpr count catalan(unsigned n) {
    return combinations(2 * n, n) / (n + 1);
  }

}  // namespace algorithms::combinatorics
