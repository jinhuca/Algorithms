#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of ranking.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project combinatorics_algo --ns cb
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the cb core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "cb core requires a C++20 compiler (GCC >= 11)."
#endif

// counting supplies `count`, factorial() and combinations().
#include "counting.hpp"
// Header-twin include hints.
#include <vector>
#include <cstddef>

// Ranking & unranking: the bijection between an index in [0, count) and the structures
// themselves, computed DIRECTLY — no enumeration. unrank (nth_*) maps an index to the structure;
// rank_* maps a structure back to its index. Orders match the generation module's generators:
//   * permutations — lexicographic, over the identity {0..n-1}       (index in [0, n!))
//   * combinations — lexicographic k-subsets of {0..n-1}             (index in [0, C(n,k)))
//   * subsets      — element i is in the subset iff bit i of the index is set (index in [0, 2^n))
// Permutations use the factorial number system (Lehmer code); combinations use the combinatorial
// number system. All structures are 0-based index vectors.
namespace algorithms::combinatorics {

  // ---- permutations (factorial number system) ----

  // The r-th permutation of {0..n-1} in lexicographic order. Precondition: r < n! (and n <= 20).
  [[nodiscard]] inline std::vector<int> nth_permutation(unsigned n, count r) {
    std::vector<int> avail(n);
    for(unsigned i = 0; i < n; ++i) avail[i] = static_cast<int>(i);   // sorted candidates
    std::vector<int> out;
    out.reserve(n);
    for(unsigned i = 0; i < n; ++i) {
      const count block = factorial(n - 1 - i);     // permutations fixing the chosen prefix
      const auto idx = static_cast<std::size_t>(r / block);
      r %= block;
      out.push_back(avail[idx]);
      avail.erase(avail.begin() + static_cast<std::ptrdiff_t>(idx));
    }
    return out;
  }

  // The lexicographic rank of a permutation `p` of {0..n-1}. Inverse of nth_permutation.
  [[nodiscard]] inline count rank_permutation(const std::vector<int>& p) {
    const unsigned n = static_cast<unsigned>(p.size());
    count rank = 0;
    for(unsigned i = 0; i < n; ++i) {
      count smaller = 0;                             // how many later elements are smaller
      for(unsigned j = i + 1; j < n; ++j)
        if(p[j] < p[i]) ++smaller;
      rank += smaller * factorial(n - 1 - i);
    }
    return rank;
  }

  // ---- combinations (combinatorial number system) ----

  // The r-th k-combination of {0..n-1} in lexicographic order, as sorted indices.
  // Precondition: r < C(n,k).
  [[nodiscard]] inline std::vector<int> nth_combination(unsigned n, unsigned k, count r) {
    std::vector<int> out;
    out.reserve(k);
    unsigned x = 0;                                    // smallest element still available
    for(unsigned i = 0; i < k; ++i) {
      for(;; ++x) {
        const count block = combinations(n - 1 - x, k - 1 - i);  // combos with x chosen next
        if(r < block) { out.push_back(static_cast<int>(x)); ++x; break; }
        r -= block;
      }
    }
    return out;
  }

  // The lexicographic rank of a k-combination `c` (sorted indices in [0,n)). Inverse of
  // nth_combination for the same n.
  [[nodiscard]] inline count rank_combination(unsigned n, const std::vector<int>& c) {
    const unsigned k = static_cast<unsigned>(c.size());
    count rank = 0;
    unsigned x = 0;
    for(unsigned i = 0; i < k; ++i) {
      for(unsigned cc = x; cc < static_cast<unsigned>(c[i]); ++cc)
        rank += combinations(n - 1 - cc, k - 1 - i);
      x = static_cast<unsigned>(c[i]) + 1;
    }
    return rank;
  }

  // ---- subsets (binary / characteristic-vector order) ----

  // The subset of {0..n-1} whose characteristic vector is the bits of `r`: element i is present
  // iff bit i of r is set. Returned as sorted indices. Precondition: r < 2^n (n <= 63).
  [[nodiscard]] inline std::vector<int> nth_subset(unsigned n, count r) {
    std::vector<int> out;
    for(unsigned i = 0; i < n; ++i)
      if((r >> i) & count { 1 }) out.push_back(static_cast<int>(i));
    return out;
  }

  // The index of a subset given as indices in [0,n): the OR of (1 << e). Inverse of nth_subset.
  [[nodiscard]] inline count rank_subset(const std::vector<int>& s) {
    count r = 0;
    for(int e : s) r |= (count{1} << e);
    return r;
  }

}  // namespace algorithms::combinatorics
