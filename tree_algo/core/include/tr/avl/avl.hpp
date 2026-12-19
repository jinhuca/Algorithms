#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of avl.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project tree_algo --ns tr
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the tr core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "tr core requires a C++20 compiler (GCC >= 11)."
#endif

// layout supplies layout_node<T> + build_layout() for the drawable tree shape.
#include "../layout/layout.hpp"
// Header-twin include hints.
#include <memory>
#include <vector>
#include <algorithm>
#include <utility>

// Self-balancing (AVL) binary search tree over a strict-weak-ordered T. Insert / erase keep every
// node's subtree heights within 1, so height stays O(log n) — unlike the plain bst module. Set
// semantics (duplicate inserts ignored); inorder() yields sorted order.
namespace algorithms::tree {

template <class T>
class avl {
    struct node {
        T value;
        int height = 1;
        std::unique_ptr<node> left, right;
        explicit node(T v) : value(std::move(v)) {}
    };

    std::unique_ptr<node> root_;

    static int h(const std::unique_ptr<node>& n) { return n ? n->height : 0; }
    static int balance(const std::unique_ptr<node>& n) { return n ? h(n->left) - h(n->right) : 0; }
    static void retune(std::unique_ptr<node>& n) { n->height = 1 + std::max(h(n->left), h(n->right)); }

    static void rotate_right(std::unique_ptr<node>& y) {
        std::unique_ptr<node> x = std::move(y->left);
        y->left = std::move(x->right);
        retune(y);
        x->right = std::move(y);
        y = std::move(x);
        retune(y);
    }
    static void rotate_left(std::unique_ptr<node>& x) {
        std::unique_ptr<node> y = std::move(x->right);
        x->right = std::move(y->left);
        retune(x);
        y->left = std::move(x);
        x = std::move(y);
        retune(x);
    }
    static void rebalance(std::unique_ptr<node>& n) {
        retune(n);
        const int b = balance(n);
        if (b > 1) {                                   // left-heavy
            if (balance(n->left) < 0) rotate_left(n->left);
            rotate_right(n);
        } else if (b < -1) {                           // right-heavy
            if (balance(n->right) > 0) rotate_right(n->right);
            rotate_left(n);
        }
    }

    static void insert_(std::unique_ptr<node>& n, const T& v) {
        if (!n) { n = std::make_unique<node>(v); return; }
        if (v < n->value)      insert_(n->left, v);
        else if (n->value < v) insert_(n->right, v);
        else                   return;                 // duplicate
        rebalance(n);
    }
    static void erase_(std::unique_ptr<node>& n, const T& v) {
        if (!n) return;
        if (v < n->value)      erase_(n->left, v);
        else if (n->value < v) erase_(n->right, v);
        else {
            if (!n->left)       { n = std::move(n->right); }
            else if (!n->right) { n = std::move(n->left); }
            else {
                node* succ = n->right.get();
                while (succ->left) succ = succ->left.get();
                n->value = succ->value;
                erase_(n->right, n->value);
            }
        }
        if (n) rebalance(n);
    }
    static void inorder_(const node* n, std::vector<T>& o) {
        if (!n) return;
        inorder_(n->left.get(), o); o.push_back(n->value); inorder_(n->right.get(), o);
    }

public:
    void insert(const T& v) { insert_(root_, v); }
    void erase(const T& v) { erase_(root_, v); }
    [[nodiscard]] bool contains(const T& v) const {
        const node* n = root_.get();
        while (n) {
            if (v < n->value)      n = n->left.get();
            else if (n->value < v) n = n->right.get();
            else                   return true;
        }
        return false;
    }
    [[nodiscard]] std::vector<T> inorder() const { std::vector<T> o; inorder_(root_.get(), o); return o; }
    [[nodiscard]] int height() const { return h(root_); }
    [[nodiscard]] bool empty() const { return !root_; }

    // Drawable shape: each node with its in-order rank, depth and parent rank.
    [[nodiscard]] auto layout() const { return algorithms::tree::build_layout(root_.get()); }
};

}  // namespace algorithms::tree
