#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of permutations.ixx (the C++20 module), produced by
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

// Enumerating permutations of a finite sequence of DISTINCT elements. Generators are
// callback-first — visit() is called once per arrangement with a const ref to the current one.
// visit() may return void (always continue) or bool (return false to STOP early); the search
// module uses the bool form to "find one and quit". all_*() wrappers collect into a vector.
// Counts are P(n,k) in algorithms.combinatorics.enumeration.counting.
namespace algorithms::combinatorics {
  // Visit every permutation of `seq` in lexicographic order (by element value). O(n! · n).
  // Takes `seq` by value so the caller's vector is untouched. seq={} visits once.
  template <class T, class Visit>
  void for_each_permutation(std::vector<T> seq, Visit visit) {
    std::sort(seq.begin(), seq.end());
    do {
      if constexpr(std::is_same_v<std::invoke_result_t<Visit&, const std::vector<T>&>, bool>) {
        if(!visit(seq)) return;
      }
      else {
        visit(seq);
      }
    } while(std::next_permutation(seq.begin(), seq.end()));
  }

  // All permutations of `seq`, collected (n! of them).
  template <class T>
  [[nodiscard]] std::vector<std::vector<T>> all_permutations(const std::vector<T>& seq) {
    std::vector<std::vector<T>> out;
    for_each_permutation(seq, [&](const std::vector<T>& p) { out.push_back(p); });
    return out;
  }

  // Visit every ordered length-k arrangement (k-permutation) of `seq`: for each k-combination
  // (in increasing element order) emit each of its permutations lexicographically. P(n,k)
  // outputs; k > n yields none. visit() may return bool to stop early.
  template <class T, class Visit>
  void for_each_k_permutation(std::vector<T> seq, std::size_t k, Visit visit) {
    const std::size_t n = seq.size();
    if(k > n) return;
    std::sort(seq.begin(), seq.end());
    std::vector<bool> sel(n, false);
    std::fill(sel.begin(), sel.begin() + static_cast<std::ptrdiff_t>(k), true);  // first k chosen
    std::vector<T> chosen(k);
    do {
      std::size_t j = 0;
      for(std::size_t i = 0; i < n; ++i)
        if(sel[i]) chosen[j++] = seq[i];                 // chosen is sorted (seq sorted)
      do {
        if constexpr(std::is_same_v<std::invoke_result_t<Visit&, const std::vector<T>&>, bool>) {
          if(!visit(chosen)) return;
        }
        else {
          visit(chosen);
        }
      } while(std::next_permutation(chosen.begin(), chosen.end()));
    } while(std::prev_permutation(sel.begin(), sel.end()));  // combinations in increasing order
  }

  // All k-permutations of `seq`, collected (P(n,k) of them).
  template <class T>
  [[nodiscard]] std::vector<std::vector<T>> all_k_permutations(const std::vector<T>& seq, std::size_t k) {
    std::vector<std::vector<T>> out;
    for_each_k_permutation(seq, k, [&](const std::vector<T>& p) { out.push_back(p); });
    return out;
  }

}  // namespace algorithms::combinatorics
