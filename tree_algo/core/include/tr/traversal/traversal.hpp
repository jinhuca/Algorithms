#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of traversal.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project tree_algo --ns tr
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the tr core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "tr core requires a C++20 compiler (GCC >= 11)."
#endif

// Header-twin include hints.
#include <memory>
#include <vector>
#include <queue>
#include <utility>

// Binary trees and their traversals. node<T> owns its children (unique_ptr), and the four
// classic traversals return the visited values as a vector. Shared by the bst module.
namespace algorithms::tree {

  template <class T>
  struct node {
    T value;
    std::unique_ptr<node> left;
    std::unique_ptr<node> right;
    explicit node(T v) : value(std::move(v)) {}
  };

}  // namespace algorithms::tree

namespace algorithms::tree::detail {

  template <class T> void pre(const node<T>* n, std::vector<T>& o) {
    if(!n) return;
    o.push_back(n->value); pre(n->left.get(), o); pre(n->right.get(), o);
  }
  template <class T> void in(const node<T>* n, std::vector<T>& o) {
    if(!n) return;
    in(n->left.get(), o); o.push_back(n->value); in(n->right.get(), o);
  }
  template <class T> void post(const node<T>* n, std::vector<T>& o) {
    if(!n) return;
    post(n->left.get(), o); post(n->right.get(), o); o.push_back(n->value);
  }

}  // namespace algorithms::tree::detail

namespace algorithms::tree {

  template <class T> [[nodiscard]] std::vector<T> preorder(const node<T>* root) {
    std::vector<T> o; detail::pre(root, o); return o;
  }
  template <class T> [[nodiscard]] std::vector<T> inorder(const node<T>* root) {
    std::vector<T> o; detail::in(root, o); return o;
  }
  template <class T> [[nodiscard]] std::vector<T> postorder(const node<T>* root) {
    std::vector<T> o; detail::post(root, o); return o;
  }

  // Breadth-first (level-order) traversal.
  template <class T> [[nodiscard]] std::vector<T> level_order(const node<T>* root) {
    std::vector<T> o;
    if(!root) return o;
    std::queue<const node<T>*> q;
    q.push(root);
    while(!q.empty()) {
      const node<T>* n = q.front(); q.pop();
      o.push_back(n->value);
      if(n->left) q.push(n->left.get());
      if(n->right) q.push(n->right.get());
    }
    return o;
  }

}  // namespace algorithms::tree
