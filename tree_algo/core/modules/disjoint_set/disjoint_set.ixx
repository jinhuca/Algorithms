module;

export module algorithms.tree.disjoint_set;

import std;
// Header-twin include hints.
//#include <vector>
//#include <numeric>
//#include <cstddef>
//#include <utility>

// Disjoint-set union (union-find) over elements 0..n-1, with path halving on find and union by
// size — near-constant amortized per operation.
export namespace algorithms::tree {

  class dsu {
  public:
    explicit dsu(std::size_t n) : parent_(n), size_(n, 1), count_(n) {
      std::iota(parent_.begin(), parent_.end(), std::size_t{0});   // each element its own root
    }

    [[nodiscard]] std::size_t find(std::size_t x) {
      while(parent_[x] != x) { parent_[x] = parent_[parent_[x]]; x = parent_[x]; }
      return x;
    }

    // Merge the sets of a and b; returns false if they were already in the same set.
    bool unite(std::size_t a, std::size_t b) {
      a = find(a); b = find(b);
      if(a == b) return false;
      if(size_[a] < size_[b]) std::swap(a, b);
      parent_[b] = a;
      size_[a] += size_[b];
      --count_;
      return true;
    }

    [[nodiscard]] bool connected(std::size_t a, std::size_t b) { return find(a) == find(b); }
    [[nodiscard]] std::size_t count() const { return count_; }   // number of disjoint sets

  private:
    std::vector<std::size_t> parent_;
    std::vector<std::size_t> size_;
    std::size_t count_;
  };

}  // namespace algorithms::tree
