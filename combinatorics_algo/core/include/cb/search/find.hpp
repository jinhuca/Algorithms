#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of find.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project combinatorics_algo --ns cb
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the cb core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "cb core requires a C++20 compiler (GCC >= 11)."
#endif

// The predicate finders early-exit the generation generators.
#include "../generation/permutations.hpp"
#include "../generation/combinations.hpp"
#include "../generation/partitions.hpp"
// Header-twin include hints.
#include <optional>
#include <vector>
#include <cstddef>

// Combinatorial SEARCH: find at least one structure of a given type satisfying a predicate, if
// one exists — returning std::nullopt otherwise. The predicate finders drive the generation
// generators and stop at the first hit (the bool-returning visitor form). subset_sum is a
// self-contained backtracking search with pruning.

namespace algorithms::combinatorics::detail {
  // Backtracking over items i.. with `remaining` left to make; `suffix[i]` = sum of weights[i..].
  // Assumes nonnegative weights. Appends chosen indices to `chosen`; returns true once solved.
  template <class W>
  bool subset_sum_rec(const std::vector<W>& w, std::size_t i, W remaining,
    const std::vector<W>& suffix, std::vector<std::size_t>& chosen) {
    if(remaining == W{}) return true;                    // target met (empty remainder)
    if(i >= w.size() || suffix[i] < remaining) return false;   // prune: not enough left
    if(w[i] <= remaining) {                              // try taking item i
      chosen.push_back(i);
      if(subset_sum_rec(w, i + 1, remaining - w[i], suffix, chosen)) return true;
      chosen.pop_back();
    }
    return subset_sum_rec(w, i + 1, remaining, suffix, chosen);  // or skip it
  }
}  // namespace algorithms::combinatorics::detail

namespace algorithms::combinatorics {
  // First permutation of `seq` satisfying `pred`, else nullopt.
  template <class T, class Pred>
  [[nodiscard]] std::optional<std::vector<T>> find_permutation(const std::vector<T>& seq, Pred pred) {
    std::optional<std::vector<T>> found;
    for_each_permutation(seq, [&](const std::vector<T>& p) {
      if(pred(p)) { found = p; return false; }   // stop at the first hit
      return true;
    });
    return found;
  }

  // First ordered length-k arrangement of `seq` satisfying `pred`, else nullopt.
  template <class T, class Pred>
  [[nodiscard]] std::optional<std::vector<T>> find_k_permutation(const std::vector<T>& seq, std::size_t k, Pred pred) {
    std::optional<std::vector<T>> found;
    for_each_k_permutation(seq, k, [&](const std::vector<T>& p) {
      if(pred(p)) { found = p; return false; }
      return true;
    });
    return found;
  }

  // First k-combination (k-subset) of `seq` satisfying `pred`, else nullopt.
  template <class T, class Pred>
  [[nodiscard]] std::optional<std::vector<T>> find_combination(const std::vector<T>& seq, std::size_t k, Pred pred) {
    std::optional<std::vector<T>> found;
    for_each_combination(seq, k, [&](const std::vector<T>& c) {
      if(pred(c)) { found = c; return false; }
      return true;
    });
    return found;
  }

  // Any subset of `seq` (over all sizes k = 0..n) satisfying `pred`, else nullopt.
  template <class T, class Pred>
  [[nodiscard]] std::optional<std::vector<T>> find_subset(const std::vector<T>& seq, Pred pred) {
    for(std::size_t k = 0; k <= seq.size(); ++k) {
      std::optional<std::vector<T>> hit;
      for_each_combination(seq, k, [&](const std::vector<T>& c) {
        if(pred(c)) { hit = c; return false; }
        return true;
      });
      if(hit) return hit;
    }
    return std::nullopt;
  }

  // First integer partition of n satisfying `pred` (parts nonincreasing), else nullopt.
  template <class Pred>
  [[nodiscard]] std::optional<std::vector<int>> find_partition(unsigned n, Pred pred) {
    std::optional<std::vector<int>> found;
    for_each_partition(n, [&](const std::vector<int>& p) {
      if(pred(p)) { found = p; return false; }
      return true;
    });
    return found;
  }

  // A subset of `weights` (nonnegative) summing exactly to `target`, as chosen indices in
  // increasing order, else nullopt. Backtracking with a suffix-sum bound; target = 0 returns the
  // empty subset.
  template <class W>
  [[nodiscard]] std::optional<std::vector<std::size_t>> subset_sum(const std::vector<W>& weights, W target) {
    const std::size_t n = weights.size();
    std::vector<W> suffix(n + 1, W{});
    for(std::size_t i = n; i-- > 0;) suffix[i] = suffix[i + 1] + weights[i];
    std::vector<std::size_t> chosen;
    if(detail::subset_sum_rec(weights, std::size_t{0}, target, suffix, chosen))
      return chosen;
    return std::nullopt;
  }
}  // namespace algorithms::combinatorics
