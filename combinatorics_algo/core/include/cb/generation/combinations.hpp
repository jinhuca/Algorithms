#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of combinations.ixx (the C++20 module), produced by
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

// Enumerating combinations (k-subsets) of a finite sequence of DISTINCT elements, and k-
// multisets (combinations with repetition). Generators are callback-first; visit() may return
// void (always continue) or bool (return false to STOP early). all_*() wrappers collect for
// convenience and tests. Counts are C(n,k) / C(n+k-1,k) in the enumeration.counting module.
namespace algorithms::combinatorics {
  // Visit every k-combination (k-subset) of `seq` in increasing element order, each emitted as a
  // vector of k elements in `seq` order. C(n,k) outputs; k > n yields none; k == 0 yields one.
  template <class T, class Visit>
  void for_each_combination(const std::vector<T>& seq, std::size_t k, Visit visit) {
    const std::size_t n = seq.size();
    if(k > n) return;
    std::vector<bool> sel(n, false);
    std::fill(sel.begin(), sel.begin() + static_cast<std::ptrdiff_t>(k), true);  // {0..k-1} first
    std::vector<T> comb(k);
    do {
      std::size_t j = 0;
      for(std::size_t i = 0; i < n; ++i)
        if(sel[i]) comb[j++] = seq[i];
      if constexpr(std::is_same_v<std::invoke_result_t<Visit&, const std::vector<T>&>, bool>) {
        if(!visit(comb)) return;
      }
      else {
        visit(comb);
      }
    } while(std::prev_permutation(sel.begin(), sel.end()));   // increasing-index combinations
  }

  // All k-combinations of `seq`, collected (C(n,k) of them).
  template <class T>
  [[nodiscard]] std::vector<std::vector<T>> all_combinations(const std::vector<T>& seq, std::size_t k) {
    std::vector<std::vector<T>> out;
    for_each_combination(seq, k, [&](const std::vector<T>& c) { out.push_back(c); });
    return out;
  }

  // Visit every k-combination WITH repetition (k-multiset) of `seq`, each a nondecreasing vector
  // of k elements (elements may repeat). C(n+k-1, k) outputs. k == 0 yields one; n == 0 with
  // k > 0 yields none. visit() may return bool to stop early.
  template <class T, class Visit>
  void for_each_combination_with_repetition(const std::vector<T>& seq, std::size_t k, Visit visit) {
    const std::size_t n = seq.size();
    // `visit_one` returns false to stop; named carefully — `emit` is a Qt keyword-macro, so a
    // local of that name breaks when this twin is #included in the Qt studio.
    auto visit_one = [&](const std::vector<T>& c) {
      if constexpr(std::is_same_v<std::invoke_result_t<Visit&, const std::vector<T>&>, bool>)
        return visit(c);
      else { visit(c); return true; }
    };
    if(k == 0) { visit_one(std::vector<T>{}); return; }
    if(n == 0) return;
    std::vector<std::size_t> idx(k, 0);          // nondecreasing indices into seq (an odometer)
    std::vector<T> comb(k);
    while(true) {
      for(std::size_t i = 0; i < k; ++i) comb[i] = seq[idx[i]];
      if(!visit_one(comb)) return;
      std::size_t i = k - 1;                   // find the rightmost index that can advance
      while(true) {
        if(idx[i] + 1 < n) {
          const std::size_t v = idx[i] + 1;
          for(std::size_t j = i; j < k; ++j) idx[j] = v;   // reset the tail to keep it sorted
          break;
        }
        if(i == 0) return;                  // every position saturated → done
        --i;
      }
    }
  }

  // All k-combinations with repetition of `seq`, collected (C(n+k-1, k) of them).
  template <class T>
  [[nodiscard]] std::vector<std::vector<T>> all_combinations_with_repetition(const std::vector<T>& seq, std::size_t k) {
    std::vector<std::vector<T>> out;
    for_each_combination_with_repetition(seq, k, [&](const std::vector<T>& c) { out.push_back(c); });
    return out;
  }

}  // namespace algorithms::combinatorics
