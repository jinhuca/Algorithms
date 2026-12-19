#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of lca.ixx (the C++20 module), produced by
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
#include <utility>

// Lowest common ancestor on a rooted forest via binary lifting: O(n log n) to build, O(log n)
// per query. Built from a parent array over vertices 0..n-1, where a root is its own parent
// (parent[r] == r) or -1.
namespace algorithms::tree {

class lca {
public:
    explicit lca(const std::vector<int>& parent) {
        const int n = static_cast<int>(parent.size());
        log_ = 1;
        while ((1 << log_) < (n > 0 ? n : 1)) ++log_;
        up_.assign(static_cast<std::size_t>(log_) + 1, std::vector<int>(static_cast<std::size_t>(n), -1));
        depth_.assign(static_cast<std::size_t>(n), -1);

        for (int v = 0; v < n; ++v)
            up_[0][static_cast<std::size_t>(v)] = (parent[static_cast<std::size_t>(v)] == v) ? -1
                                                 : parent[static_cast<std::size_t>(v)];

        for (int v = 0; v < n; ++v) set_depth(v);     // memoized climb to a known ancestor

        for (int k = 1; k <= log_; ++k)
            for (int v = 0; v < n; ++v) {
                const int mid = up_[static_cast<std::size_t>(k - 1)][static_cast<std::size_t>(v)];
                up_[static_cast<std::size_t>(k)][static_cast<std::size_t>(v)] =
                    (mid == -1) ? -1 : up_[static_cast<std::size_t>(k - 1)][static_cast<std::size_t>(mid)];
            }
    }

    [[nodiscard]] int depth(int v) const { return depth_[static_cast<std::size_t>(v)]; }

    [[nodiscard]] int query(int u, int v) const {
        if (depth_[static_cast<std::size_t>(u)] < depth_[static_cast<std::size_t>(v)]) std::swap(u, v);
        int diff = depth_[static_cast<std::size_t>(u)] - depth_[static_cast<std::size_t>(v)];
        for (int k = 0; k <= log_; ++k)
            if ((diff >> k) & 1) u = up_[static_cast<std::size_t>(k)][static_cast<std::size_t>(u)];
        if (u == v) return u;
        for (int k = log_; k >= 0; --k)
            if (up_[static_cast<std::size_t>(k)][static_cast<std::size_t>(u)] !=
                up_[static_cast<std::size_t>(k)][static_cast<std::size_t>(v)]) {
                u = up_[static_cast<std::size_t>(k)][static_cast<std::size_t>(u)];
                v = up_[static_cast<std::size_t>(k)][static_cast<std::size_t>(v)];
            }
        return up_[0][static_cast<std::size_t>(u)];
    }

private:
    int log_ = 1;
    std::vector<std::vector<int>> up_;   // up_[k][v] = 2^k-th ancestor of v (-1 past the root)
    std::vector<int> depth_;

    void set_depth(int v) {
        std::vector<int> chain;
        int c = v;
        while (c != -1 && depth_[static_cast<std::size_t>(c)] == -1) {
            chain.push_back(c);
            c = up_[0][static_cast<std::size_t>(c)];
        }
        int base = (c == -1) ? -1 : depth_[static_cast<std::size_t>(c)];
        for (std::size_t i = chain.size(); i-- > 0;)
            depth_[static_cast<std::size_t>(chain[i])] = ++base;
    }
};

}  // namespace algorithms::tree
