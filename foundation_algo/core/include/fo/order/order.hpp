#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of order.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project foundation_algo --ns fo
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the fo core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "fo core requires a C++20 compiler (GCC >= 11)."
#endif

#include "../set/set.hpp"
#include "../relation/relation.hpp"
// Header-twin include hints (set.hpp / relation.hpp supply the fo types).
#include <utility>
#include <vector>

namespace algorithms::foundation {

  // Order theory over a PARTIAL ORDER R on a carrier X: a ≤ b means (a,b) ∈ R, with R
  // assumed reflexive, antisymmetric and transitive on X (see algorithms::foundation::is_partial_order). These
  // read the order structure out of R; results are returned as algorithms::foundation::set<T> (set-valued, so
  // "may not exist" is just the empty set), except the linear extension which is a sequence.

  // minimal elements: nothing in X is strictly below them.
  template <class T>
  [[nodiscard]] set<T> minimal_elements(const relation<T, T>& R, const set<T>& X) {
    set<T> m;
    for(const T& x : X) {
      bool minimal = true;
      for(const T& y : X)
        if(!(y == x) && R.contains(std::pair<T, T>(y, x))) { minimal = false; break; }
      if(minimal) m.insert(x);
    }
    return m;
  }

  // maximal elements: nothing in X is strictly above them.
  template <class T>
  [[nodiscard]] set<T> maximal_elements(const relation<T, T>& R, const set<T>& X) {
    set<T> m;
    for(const T& x : X) {
      bool maximal = true;
      for(const T& y : X)
        if(!(y == x) && R.contains(std::pair<T, T>(x, y))) { maximal = false; break; }
      if(maximal) m.insert(x);
    }
    return m;
  }

  // least element: the (unique, if any) x ≤ every element of X. Returned as ∅ or a singleton.
  template <class T>
  [[nodiscard]] set<T> least_element(const relation<T, T>& R, const set<T>& X) {
    for(const T& x : X) {
      bool below_all = true;
      for(const T& y : X)
        if(!R.contains(std::pair<T, T>(x, y))) { below_all = false; break; }
      if(below_all) return set<T>{x};
    }
    return set<T>{};
  }

  // greatest element: the (unique, if any) x ≥ every element of X.
  template <class T>
  [[nodiscard]] set<T> greatest_element(const relation<T, T>& R, const set<T>& X) {
    for(const T& x : X) {
      bool above_all = true;
      for(const T& y : X)
        if(!R.contains(std::pair<T, T>(y, x))) { above_all = false; break; }
      if(above_all) return set<T>{x};
    }
    return set<T>{};
  }

  // upper bounds of S within X: every u ∈ X with s ≤ u for all s ∈ S.
  template <class T>
  [[nodiscard]] set<T> upper_bounds(const relation<T, T>& R, const set<T>& X, const set<T>& S) {
    set<T> u;
    for(const T& x : X) {
      bool bounds = true;
      for(const T& s : S)
        if(!R.contains(std::pair<T, T>(s, x))) { bounds = false; break; }
      if(bounds) u.insert(x);
    }
    return u;
  }

  // lower bounds of S within X: every l ∈ X with l ≤ s for all s ∈ S.
  template <class T>
  [[nodiscard]] set<T> lower_bounds(const relation<T, T>& R, const set<T>& X, const set<T>& S) {
    set<T> l;
    for(const T& x : X) {
      bool bounds = true;
      for(const T& s : S)
        if(!R.contains(std::pair<T, T>(x, s))) { bounds = false; break; }
      if(bounds) l.insert(x);
    }
    return l;
  }

  // chain: every two elements of S are comparable.
  template <class T>
  [[nodiscard]] bool is_chain(const relation<T, T>& R, const set<T>& S) {
    for(const T& a : S)
      for(const T& b : S)
        if(!R.contains(std::pair<T, T>(a, b)) && !R.contains(std::pair<T, T>(b, a)))
          return false;
    return true;
  }

  // antichain: no two DISTINCT elements of S are comparable.
  template <class T>
  [[nodiscard]] bool is_antichain(const relation<T, T>& R, const set<T>& S) {
    for(const T& a : S)
      for(const T& b : S)
        if(!(a == b) &&
          (R.contains(std::pair<T, T>(a, b)) || R.contains(std::pair<T, T>(b, a))))
          return false;
    return true;
  }

  // A linear extension of R: a total order on X, as a sequence, that respects R (if a ≤ b
  // in R then a appears no later than b). Kahn-style — repeatedly emit a minimal element of
  // the remainder (the smallest-valued one, for a deterministic result).
  template <class T>
  [[nodiscard]] std::vector<T> linear_extension(const relation<T, T>& R, const set<T>& X) {
    std::vector<T> order;
    set<T> remaining = X;
    while(!remaining.empty()) {
      const set<T> mins = minimal_elements(R, remaining);
      const T next = *mins.begin();   // sets iterate in order ⇒ smallest minimal
      order.push_back(next);
      remaining.erase(next);
    }
    return order;
  }

}  // namespace algorithms::foundation
