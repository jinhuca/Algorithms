#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of partitions.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project combinatorics_algo --ns cb
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the cb core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "cb core requires a C++20 compiler (GCC >= 11)."
#endif

// counting supplies the `count` alias (reused here so it isn't redefined).
#include "counting.hpp"
// Header-twin include hint.
#include <vector>

// Integer-partition COUNTS: how many ways to write n as an unordered sum of positive integers
// (so p(4) = 5: 4 = 3+1 = 2+2 = 2+1+1 = 1+1+1+1). Exact u64 — p(n) grows subexponentially, so
// it stays in range far longer than the factorial-scale counts. The actual partitions are
// enumerated by algorithms.combinatorics.generation.partitions.
namespace algorithms::combinatorics {

  // p(n): number of integer partitions of n. p(0) = 1. DP over allowed part sizes: dp[s] =
  // partitions of s using parts seen so far; O(n^2) time, O(n) space.
  [[nodiscard]] inline count partition_count(unsigned n) {
    std::vector<count> dp(n + 1, 0);
    dp[0] = 1;
    for(unsigned part = 1; part <= n; ++part)
      for(unsigned s = part; s <= n; ++s)
        dp[s] += dp[s - part];
    return dp[n];
  }

  // p(n, k): number of partitions of n into EXACTLY k positive parts. p(0,0)=1, p(n,0)=0 (n>0).
  // Recurrence p(n,k) = p(n-1, k-1) + p(n-k, k) (a part equal to 1, or subtract 1 from each part).
  [[nodiscard]] inline count partitions_into(unsigned n, unsigned k) {
    if(k == 0) return n == 0 ? 1 : 0;
    if(k > n) return 0;
    std::vector<std::vector<count>> dp(n + 1, std::vector<count>(k + 1, 0));
    dp[0][0] = 1;
    for(unsigned i = 1; i <= n; ++i)
      for(unsigned j = 1; j <= k && j <= i; ++j)
        dp[i][j] = dp[i - 1][j - 1] + dp[i - j][j];
    return dp[n][k];
  }

}  // namespace algorithms::combinatorics
