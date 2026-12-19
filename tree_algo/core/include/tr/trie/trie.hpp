#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of trie.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project tree_algo --ns tr
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the tr core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "tr core requires a C++20 compiler (GCC >= 11)."
#endif

// Header-twin include hints.
#include <array>
#include <memory>
#include <string_view>
#include <cstddef>
#include <vector>

// Prefix tree (trie) over lowercase-ASCII strings 'a'..'z': whole-word membership and prefix
// queries. Each node has 26 child slots; a flag marks word ends.
namespace algorithms::tree {

// A drawable trie node: the edge character into it, its depth, a horizontal position (x), the
// index of its parent in the returned list (-1 for the root), and whether a word ends here.
// Layout is "tidy": leaves take successive columns and each parent is centred over its children.
struct trie_view {
  char label;
  int depth;
  double x;
  int parent;
  bool word;
};

class trie {
    struct node {
        std::array<std::unique_ptr<node>, 26> kids;
        bool end = false;
    };
    node root_;
    std::size_t size_ = 0;

    static int idx(char c) { return c - 'a'; }

    // Append node n (reached by edge `label`) and its subtree to `out` in pre-order, assigning
    // each a tidy x; returns n's index in `out`.
    static int build_view(const node* n, char label, int depth, int parent,
                          double& counter, std::vector<trie_view>& out) {
        const int me = static_cast<int>(out.size());
        out.push_back({label, depth, 0.0, parent, n->end});
        double first = 0.0, last = 0.0;
        bool any = false;
        for (int k = 0; k < 26; ++k) {
            if (n->kids[static_cast<std::size_t>(k)]) {
                const int child = build_view(n->kids[static_cast<std::size_t>(k)].get(),
                                             static_cast<char>('a' + k), depth + 1, me, counter, out);
                if (!any) { first = out[static_cast<std::size_t>(child)].x; any = true; }
                last = out[static_cast<std::size_t>(child)].x;
            }
        }
        if (any) out[static_cast<std::size_t>(me)].x = 0.5 * (first + last);  // centre over children
        else { out[static_cast<std::size_t>(me)].x = counter; counter += 1.0; }  // leaf: next column
        return me;
    }
    const node* walk(std::string_view s) const {
        const node* n = &root_;
        for (char c : s) {
            const int k = idx(c);
            if (k < 0 || k >= 26 || !n->kids[static_cast<std::size_t>(k)]) return nullptr;
            n = n->kids[static_cast<std::size_t>(k)].get();
        }
        return n;
    }

public:
    // Insert a word (lowercase a-z assumed). Re-inserting an existing word is a no-op.
    void insert(std::string_view s) {
        node* n = &root_;
        for (char c : s) {
            auto& p = n->kids[static_cast<std::size_t>(idx(c))];
            if (!p) p = std::make_unique<node>();
            n = p.get();
        }
        if (!n->end) { n->end = true; ++size_; }
    }

    [[nodiscard]] bool contains(std::string_view s) const { const node* n = walk(s); return n && n->end; }
    [[nodiscard]] bool starts_with(std::string_view prefix) const { return walk(prefix) != nullptr; }
    [[nodiscard]] std::size_t size() const { return size_; }   // number of distinct words

    // Drawable shape of the whole trie (root first); see trie_view. Safe on an empty trie
    // (returns just the root).
    [[nodiscard]] std::vector<trie_view> layout() const {
        std::vector<trie_view> out;
        double counter = 0.0;
        build_view(&root_, '\0', 0, -1, counter, out);
        return out;
    }

};

}  // namespace algorithms::tree
