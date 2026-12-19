#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of backtracking.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project combinatorics_algo --ns cb
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the cb core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "cb core requires a C++20 compiler (GCC >= 11)."
#endif

// Header-twin include hints.
#include <optional>
#include <vector>
#include <cstddef>

// Constraint-satisfaction SEARCH by backtracking: build a partial solution one choice at a
// time, prune as soon as a constraint is violated, and return the first complete solution if
// one exists (std::nullopt otherwise). Classic examples: the n-queens placement and a proper
// k-coloring of a graph. (subset-sum lives with the predicate finders in search.find.)

namespace algorithms::combinatorics::detail {
  // n-queens: is a queen at (row r, column c) safe against the queens already placed in rows 0..r-1?
  inline bool queens_safe(const std::vector<int>& col, int r, int c) {
    for(int i = 0; i < r; ++i) {
      const int ci = col[static_cast<std::size_t>(i)];
      if(ci == c || ci - i == c - r || ci + i == c + r) return false;   // same column or diagonal
    }
    return true;
  }

  inline bool queens_rec(std::vector<int>& col, int r, int n) {
    if(r == n) return true;
    for(int c = 0; c < n; ++c)
      if(queens_safe(col, r, c)) {
        col[static_cast<std::size_t>(r)] = c;
        if(queens_rec(col, r + 1, n)) return true;
      }
    return false;
  }

  // graph coloring: may vertex v take color c given its already-colored neighbors?
  inline bool color_ok(const std::vector<std::vector<int>>& adj, const std::vector<int>& color,
    std::size_t v, int c) {
    for(int u : adj[v])
      if(color[static_cast<std::size_t>(u)] == c) return false;
    return true;
  }

  inline bool color_rec(const std::vector<std::vector<int>>& adj, std::vector<int>& color,
    std::size_t v, int k) {
    if(v == adj.size()) return true;
    for(int c = 0; c < k; ++c)
      if(color_ok(adj, color, v, c)) {
        color[v] = c;
        if(color_rec(adj, color, v + 1, k)) return true;
      }
    color[v] = -1;
    return false;
  }

}  // namespace algorithms::combinatorics::detail

namespace algorithms::combinatorics {

  // Place n non-attacking queens on an n×n board. Returns one placement as result[r] = the column
  // of the queen in row r (0-based), or nullopt when none exists (n = 2, 3). n = 0 → empty board.
  [[nodiscard]] inline std::optional<std::vector<int>> n_queens(unsigned n) {
    std::vector<int> col(n, -1);
    if(detail::queens_rec(col, 0, static_cast<int>(n))) return col;
    return std::nullopt;
  }

  // Proper k-coloring of an undirected graph given as adjacency (neighbour) lists over vertices
  // 0..adj.size()-1. Returns one coloring as result[v] in [0,k) with no edge monochromatic, or
  // nullopt when the graph is not k-colorable. k <= 0 succeeds only for the empty graph.
  [[nodiscard]] inline std::optional<std::vector<int>> graph_coloring(
    const std::vector<std::vector<int>>& adj, int k) {
    if(k <= 0)
      return adj.empty() ? std::optional<std::vector<int>>(std::vector<int>{}) : std::nullopt;
    std::vector<int> color(adj.size(), -1);
    if(detail::color_rec(adj, color, 0, k)) return color;
    return std::nullopt;
  }

}  // namespace algorithms::combinatorics
