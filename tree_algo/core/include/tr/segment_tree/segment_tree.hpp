#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of segment_tree.ixx (the C++20 module), produced by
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

// Iterative segment tree over a fixed-size array: point update and range query in O(log n). The
// combine operation and its identity are template parameters — sum by default, but min/max/etc.
// work by passing a Combine functor and the matching identity. query(l, r) is inclusive.
namespace algorithms::tree {

template <class T, class Combine = std::plus<T>>
class segment_tree {
public:
    explicit segment_tree(std::size_t n, T identity = T{}, Combine combine = Combine{})
        : n_(n), id_(identity), comb_(combine), tree_(2 * n, identity) {}

    explicit segment_tree(const std::vector<T>& a, T identity = T{}, Combine combine = Combine{})
        : n_(a.size()), id_(identity), comb_(combine), tree_(2 * a.size(), identity) {
        for (std::size_t i = 0; i < n_; ++i) tree_[n_ + i] = a[i];
        for (std::size_t i = n_; i-- > 1;) tree_[i] = comb_(tree_[2 * i], tree_[2 * i + 1]);
    }

    // Set element i to v.
    void update(std::size_t i, T v) {
        for (tree_[i += n_] = v; i > 1; i >>= 1)
            tree_[i >> 1] = comb_(tree_[i & ~std::size_t{1}], tree_[i | 1]);
    }

    // Combine of elements [l, r] inclusive. l > r returns the identity.
    [[nodiscard]] T query(std::size_t l, std::size_t r) const {
        T resl = id_, resr = id_;
        for (l += n_, r += n_ + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) resl = comb_(resl, tree_[l++]);
            if (r & 1) resr = comb_(tree_[--r], resr);
        }
        return comb_(resl, resr);
    }

private:
    std::size_t n_;
    T id_;
    Combine comb_;
    std::vector<T> tree_;   // tree_[1..] implicit heap; leaves at [n_, 2n_)
};

}  // namespace algorithms::tree
