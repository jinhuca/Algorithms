#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of stirling.ixx (the C++20 module), produced by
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
// Header-twin include hints.
#include <vector>
#include <algorithm>

// Set-partition counts: Stirling numbers and Bell numbers — how many ways to split an n-element
// SET into blocks (unlike integer partitions, the elements are labeled). Also the signless
// Stirling numbers of the first kind, which count permutations by cycle number. All exact u64;
// these grow factorially-fast, so n must stay modest (Bell overflows past n = 25).

namespace algorithms::combinatorics {
  // S(n,k) — Stirling number of the second kind: partitions of an n-set into exactly k nonempty
  // (unlabeled) blocks. S(0,0)=1, S(n,0)=0 (n>0), S(n,k)=0 for k>n.
  // Recurrence S(n,k) = k·S(n-1,k) + S(n-1,k-1).
  [[nodiscard]] inline count stirling_second(unsigned n, unsigned k) {
    if(k > n) return 0;
    std::vector<std::vector<count>> S(n + 1, std::vector<count>(k + 1, 0));
    S[0][0] = 1;
    for(unsigned i = 1; i <= n; ++i)
      for(unsigned j = 1; j <= std::min(i, k); ++j)
        S[i][j] = static_cast<count>(j) * S[i - 1][j] + S[i - 1][j - 1];
    return S[n][k];
  }

  // B(n) — Bell number: the total number of partitions of an n-set = Σ_k S(n,k). B(0)=1.
  // Built from Aitken's array (the Bell triangle) in O(n^2); B(n) is the first entry of row n.
  [[nodiscard]] inline count bell(unsigned n) {
    std::vector<count> row{1};                 // row 0 = [1], B(0) = 1
    for(unsigned i = 1; i <= n; ++i) {
      std::vector<count> next;
      next.reserve(row.size() + 1);
      next.push_back(row.back());            // row_i[0] = last entry of row_{i-1}
      for(std::size_t j = 0; j < row.size(); ++j)
        next.push_back(next.back() + row[j]);   // row_i[j+1] = row_i[j] + row_{i-1}[j]
      row = std::move(next);
    }
    return row.front();
  }

  // c(n,k) — unsigned (signless) Stirling number of the first kind: permutations of n elements
  // with exactly k cycles. c(0,0)=1; recurrence c(n,k) = (n-1)·c(n-1,k) + c(n-1,k-1).
  // Row sum Σ_k c(n,k) = n!.
  [[nodiscard]] inline count stirling_first(unsigned n, unsigned k) {
    if(k > n) return 0;
    std::vector<std::vector<count>> c(n + 1, std::vector<count>(k + 1, 0));
    c[0][0] = 1;
    for(unsigned i = 1; i <= n; ++i)
      for(unsigned j = 1; j <= std::min(i, k); ++j)
        c[i][j] = static_cast<count>(i - 1) * c[i - 1][j] + c[i - 1][j - 1];
    return c[n][k];
  }
}  // namespace algorithms::combinatorics
