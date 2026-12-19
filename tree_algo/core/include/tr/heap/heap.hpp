#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of heap.ixx (the C++20 module), produced by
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
#include <functional>
#include <cstddef>
#include <utility>

// Array-backed binary heap (priority queue). Max-heap by default (top() is the largest under
// Compare); pass a different Compare for other orders. Distinct from sort_algo's heap_sort.
namespace algorithms::tree {

  template <class T, class Compare = std::less<T>>
  class heap {
  public:
    heap() = default;
    explicit heap(Compare cmp) : cmp_(std::move(cmp)) {}

    [[nodiscard]] bool empty() const { return data_.empty(); }
    [[nodiscard]] std::size_t size() const { return data_.size(); }
    [[nodiscard]] const T& top() const { return data_.front(); }   // precondition: !empty()
    // Heap array in level order — this IS the implicit binary tree (children of i at 2i+1, 2i+2).
    [[nodiscard]] const std::vector<T>& elements() const { return data_; }

    void push(const T& v) {
      data_.push_back(v);
      std::size_t i = data_.size() - 1;
      while(i > 0) {
        const std::size_t parent = (i - 1) / 2;
        if(cmp_(data_[parent], data_[i])) { std::swap(data_[parent], data_[i]); i = parent; }
        else break;
      }
    }

    void pop() {                                                   // precondition: !empty()
      data_.front() = data_.back();
      data_.pop_back();
      const std::size_t n = data_.size();
      std::size_t i = 0;
      while(true) {
        const std::size_t l = 2 * i + 1, r = 2 * i + 2;
        std::size_t best = i;
        if(l < n && cmp_(data_[best], data_[l])) best = l;
        if(r < n && cmp_(data_[best], data_[r])) best = r;
        if(best == i) break;
        std::swap(data_[i], data_[best]);
        i = best;
      }
    }

  private:
    std::vector<T> data_;
    Compare cmp_{};
  };

}  // namespace algorithms::tree
