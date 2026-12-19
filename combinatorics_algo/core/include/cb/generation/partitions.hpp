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

// Header-twin include hints.
#include <vector>
#include <algorithm>
#include <cstddef>
#include <type_traits>

// Integer-partition GENERATION: construct each partition of n as a nonincreasing list of
// positive parts. Callback-first with an all_*() collector; the counts p(n) / p(n,k) live in
// algorithms.combinatorics.enumeration.partitions.

namespace algorithms::combinatorics::detail {
  // Recurse over nonincreasing parts; visit() returns bool (false = stop). Returns false to
  // unwind a stop request up the recursion.
  template <class Visit>
  bool partition_rec(int remaining, int maxPart, std::vector<int>& cur, Visit& visit) {
    if(remaining == 0) return visit(cur);
    for(int p = std::min(maxPart, remaining); p >= 1; --p) {
      cur.push_back(p);
      const bool cont = partition_rec(remaining - p, p, cur, visit);
      cur.pop_back();
      if(!cont) return false;
    }
    return true;
  }

}  // namespace algorithms::combinatorics::detail

namespace algorithms::combinatorics {

  // Visit each partition of n as a nonincreasing vector of parts (p(n) of them). n = 0 visits
  // once (the empty partition). visit() may return void (always continue) or bool (false = stop).
  template <class Visit>
  void for_each_partition(unsigned n, Visit visit) {
    std::vector<int> cur;
    if constexpr(std::is_same_v<std::invoke_result_t<Visit&, const std::vector<int>&>, bool>) {
      detail::partition_rec(static_cast<int>(n), static_cast<int>(n), cur, visit);
    }
    else {
      auto wrap = [&](const std::vector<int>& p) { visit(p); return true; };
      detail::partition_rec(static_cast<int>(n), static_cast<int>(n), cur, wrap);
    }
  }

  // All partitions of n, collected (p(n) of them).
  [[nodiscard]] inline std::vector<std::vector<int>> all_partitions(unsigned n) {
    std::vector<std::vector<int>> out;
    for_each_partition(n, [&](const std::vector<int>& p) { out.push_back(p); });
    return out;
  }

}  // namespace algorithms::combinatorics
