#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of bst.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project tree_algo --ns tr
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the tr core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "tr core requires a C++20 compiler (GCC >= 11)."
#endif

// traversal supplies node<T> and the inorder() free function reused below.
#include "../traversal/traversal.hpp"
// layout supplies layout_node<T> + build_layout() for the drawable tree shape.
#include "../layout/layout.hpp"
// Header-twin include hints.
#include <memory>
#include <vector>
#include <utility>

// Unbalanced binary search tree over a strict-weak-ordered T (uses operator< only). Set
// semantics — duplicate inserts are ignored. inorder() yields the elements in sorted order.
namespace algorithms::tree {

  template <class T>
  class bst {
  public:
    void insert(const T& v) { insert_(root_, v); }

    [[nodiscard]] bool contains(const T& v) const {
      const node<T>* n = root_.get();
      while(n) {
        if(v < n->value)      n = n->left.get();
        else if(n->value < v) n = n->right.get();
        else                   return true;
      }
      return false;
    }

    void erase(const T& v) { erase_(root_, v); }

    // Sorted elements (reuses the traversal module).
    [[nodiscard]] std::vector<T> inorder() const { return algorithms::tree::inorder(root_.get()); }
    [[nodiscard]] bool empty() const { return !root_; }

    // Drawable shape: each node with its in-order rank, depth and parent rank.
    [[nodiscard]] auto layout() const { return algorithms::tree::build_layout(root_.get()); }

  private:
    std::unique_ptr<node<T>> root_;

    static void insert_(std::unique_ptr<node<T>>& n, const T& v) {
      if(!n) { n = std::make_unique<node<T>>(v); return; }
      if(v < n->value)      insert_(n->left, v);
      else if(n->value < v) insert_(n->right, v);
      // equal → already present, ignore
    }

    static void erase_(std::unique_ptr<node<T>>& n, const T& v) {
      if(!n) return;
      if(v < n->value) { erase_(n->left, v); return; }
      if(n->value < v) { erase_(n->right, v); return; }
      // found it
      if(!n->left)       n = std::move(n->right);
      else if(!n->right) n = std::move(n->left);
      else {
        node<T>* succ = n->right.get();            // in-order successor = min of right subtree
        while(succ->left) succ = succ->left.get();
        n->value = succ->value;
        erase_(n->right, n->value);
      }
    }
  };

}  // namespace algorithms::tree
