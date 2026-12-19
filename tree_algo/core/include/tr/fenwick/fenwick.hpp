#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of fenwick.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project tree_algo --ns tr
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the tr core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "tr core requires a C++20 compiler (GCC >= 11)."
#endif

// Header-twin include hints.
#include <vector>
#include <cstddef>

// Fenwick tree (binary indexed tree) over n slots with a 0-based API: point updates and
// prefix / range sums in O(log n). Values are long long.
namespace algorithms::tree {

  class fenwick {
  public:
    explicit fenwick(std::size_t n) : tree_(n + 1, 0) {}

    // Add delta to slot i.
    void add(std::size_t i, long long delta) {
      for(++i; i < tree_.size(); i += i & (~i + 1)) tree_[i] += delta;
    }

    // Sum of slots [0, i] inclusive.
    [[nodiscard]] long long prefix_sum(std::size_t i) const {
      long long s = 0;
      for(++i; i > 0; i -= i & (~i + 1)) s += tree_[i];
      return s;
    }

    // Sum of slots [l, r] inclusive (l <= r).
    [[nodiscard]] long long range_sum(std::size_t l, std::size_t r) const {
      return prefix_sum(r) - (l == 0 ? 0 : prefix_sum(l - 1));
    }

  private:
    std::vector<long long> tree_;   // 1-based internally
  };

}  // namespace algorithms::tree
