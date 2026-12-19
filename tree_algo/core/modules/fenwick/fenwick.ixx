module;

export module algorithms.tree.fenwick;

import std;
// Header-twin include hints.
//#include <vector>
//#include <cstddef>

// Fenwick tree (binary indexed tree) over n slots with a 0-based API: point updates and
// prefix / range sums in O(log n). Values are long long.
export namespace algorithms::tree {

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
