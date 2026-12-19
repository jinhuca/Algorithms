#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of layout.ixx (the C++20 module), produced by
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
#include <unordered_map>
#include <type_traits>

// A drawable layout of a binary tree, independent of how the tree stores its nodes: any node
// type with `value`, `left` and `right` (unique_ptr) members works. Each node is placed by its
// in-order rank (x) and its depth (y), with a link back to its parent's rank — exactly what a
// 2-D tree diagram needs. bst and avl expose this via their layout() methods.
namespace algorithms::tree {

  template <class T>
  struct layout_node {
    T value;
    int depth;   // 0 at the root
    int index;   // in-order rank → horizontal position
    int parent;  // in-order rank of the parent, -1 for the root
  };

  namespace detail {

    template <class Node>
    void layout_inorder(const Node* n, std::vector<const Node*>& order) {
      if(!n) return;
      layout_inorder(n->left.get(), order);
      order.push_back(n);
      layout_inorder(n->right.get(), order);
    }

    template <class Node, class T>
    void layout_emit(const Node* n, int depth, int parent,
                     const std::unordered_map<const Node*, int>& idx,
                     std::vector<layout_node<T>>& out) {
      if(!n) return;
      const int me = idx.at(n);
      out.push_back({n->value, depth, me, parent});
      layout_emit<Node, T>(n->left.get(), depth + 1, me, idx, out);
      layout_emit<Node, T>(n->right.get(), depth + 1, me, idx, out);
    }

  }  // namespace detail

  // Flatten a binary tree into drawable nodes (x = in-order rank, y = depth). Safe on an empty
  // tree (returns {}). The element type T is deduced from the node's `value` member.
  template <class Node>
  [[nodiscard]] auto build_layout(const Node* root) {
    using T = std::remove_cvref_t<decltype(root->value)>;
    std::vector<const Node*> order;
    detail::layout_inorder(root, order);
    std::unordered_map<const Node*, int> idx;
    for(int i = 0; i < static_cast<int>(order.size()); ++i) idx[order[i]] = i;
    std::vector<layout_node<T>> out;
    out.reserve(order.size());
    detail::layout_emit<Node, T>(root, 0, -1, idx, out);
    return out;
  }

}  // namespace algorithms::tree
