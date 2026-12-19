#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of relation.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project foundation_algo --ns fo
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the fo core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "fo core requires a C++20 compiler (GCC >= 11)."
#endif

#include "../set/set.hpp"
// Header-twin include hint for std::pair (set.hpp supplies algorithms::foundation::set / algorithms::foundation::set_less).
#include <utility>

namespace algorithms::foundation {
  // A binary relation from T to U is a set of ordered pairs — a subset of T × U. Reusing
  // algorithms::foundation::set gives it set algebra (| & - ^ ⊆ …) for free; this module adds the relational
  // operations and the usual homogeneous-relation properties.
  template <class T, class U>
  using relation = set<std::pair<T, U>>;

  // ---- free operations ----

  // dom R = { a : (a,b) ∈ R }   (the set of first components)
  template <class T, class U>
  [[nodiscard]] set<T> domain(const relation<T, U>& R) {
    set<T> d;
    for(const auto& [a, b] : R) d.insert(a);
    return d;
  }

  // ran R = { b : (a,b) ∈ R }   (the set of second components)
  template <class T, class U>
  [[nodiscard]] set<U> range(const relation<T, U>& R) {
    set<U> r;
    for(const auto& [a, b] : R) r.insert(b);
    return r;
  }

  // R⁻¹ = { (b,a) : (a,b) ∈ R }   (the converse relation)
  template <class T, class U>
  [[nodiscard]] relation<U, T> inverse(const relation<T, U>& R) {
    relation<U, T> inv;
    for(const auto& [a, b] : R) inv.insert(std::pair<U, T>(b, a));
    return inv;
  }

  // Left-to-right composition  R ; S = { (a,c) : ∃b (a,b) ∈ R ∧ (b,c) ∈ S }  for
  // R ⊆ T×U and S ⊆ U×V. (Read "do R, then S"; this is the transpose of the f∘g notation.)
  template <class T, class U, class V>
  [[nodiscard]] relation<T, V> compose(const relation<T, U>& R, const relation<U, V>& S) {
    relation<T, V> comp;
    for(const auto& [a, b] : R)
      for(const auto& [c, d] : S)
        if(b == c) comp.insert(std::pair<T, V>(a, d));
    return comp;
  }

  // R[A] = { b : ∃a ∈ A (a,b) ∈ R }   (the image of a set A under R)
  template <class T, class U>
  [[nodiscard]] set<U> image(const relation<T, U>& R, const set<T>& A) {
    set<U> img;
    for(const auto& [a, b] : R)
      if(A.contains(a)) img.insert(b);
    return img;
  }

  // ---- properties of a homogeneous relation R ⊆ X×X (carrier X supplied where needed) ----

  // reflexive: ∀x ∈ X, (x,x) ∈ R
  template <class T>
  [[nodiscard]] bool is_reflexive(const relation<T, T>& R, const set<T>& X) {
    for(const T& x : X)
      if(!R.contains(std::pair<T, T>(x, x))) return false;
    return true;
  }

  // irreflexive: no element is related to itself (independent of any carrier)
  template <class T>
  [[nodiscard]] bool is_irreflexive(const relation<T, T>& R) {
    for(const auto& [a, b] : R)
      if(a == b) return false;
    return true;
  }

  // symmetric: (a,b) ∈ R ⇒ (b,a) ∈ R
  template <class T>
  [[nodiscard]] bool is_symmetric(const relation<T, T>& R) {
    for(const auto& [a, b] : R)
      if(!R.contains(std::pair<T, T>(b, a))) return false;
    return true;
  }

  // antisymmetric: (a,b) ∈ R ∧ (b,a) ∈ R ⇒ a = b
  template <class T>
  [[nodiscard]] bool is_antisymmetric(const relation<T, T>& R) {
    for(const auto& [a, b] : R)
      if(!(a == b) && R.contains(std::pair<T, T>(b, a))) return false;
    return true;
  }

  // transitive: (a,b) ∈ R ∧ (b,c) ∈ R ⇒ (a,c) ∈ R
  template <class T>
  [[nodiscard]] bool is_transitive(const relation<T, T>& R) {
    for(const auto& [a, b] : R)
      for(const auto& [c, d] : R)
        if(b == c && !R.contains(std::pair<T, T>(a, d))) return false;
    return true;
  }

  // equivalence relation: reflexive (on X) + symmetric + transitive
  template <class T>
  [[nodiscard]] bool is_equivalence(const relation<T, T>& R, const set<T>& X) {
    return is_reflexive(R, X) && is_symmetric(R) && is_transitive(R);
  }

  // partial order: reflexive (on X) + antisymmetric + transitive
  template <class T>
  [[nodiscard]] bool is_partial_order(const relation<T, T>& R, const set<T>& X) {
    return is_reflexive(R, X) && is_antisymmetric(R) && is_transitive(R);
  }

  // The partition of X induced by an equivalence relation R: the set of equivalence
  // classes [x] = { y : (x,y) ∈ R }. Keyed by algorithms::foundation::set_less (classes are themselves sets).
  // Meaningful only when R is an equivalence relation on X.
  template <class T>
  [[nodiscard]] set<set<T>, set_less<T>> equivalence_classes(const relation<T, T>& R, const set<T>& X) {
    set<set<T>, set_less<T>> classes;
    for(const T& x : X) {
      set<T> cls;
      for(const auto& [a, b] : R)
        if(a == x) cls.insert(b);
      classes.insert(cls);
    }
    return classes;
  }

  // ---- closures: the smallest relation containing R that has the named property ----

  // reflexive closure: R ∪ { (x,x) : x ∈ X } — add every self-loop over the carrier.
  template <class T>
  [[nodiscard]] relation<T, T> reflexive_closure(const relation<T, T>& R, const set<T>& X) {
    relation<T, T> r = R;
    for(const T& x : X) r.insert(std::pair<T, T>(x, x));
    return r;
  }

  // symmetric closure: R ∪ R⁻¹ — add the reverse of every pair.
  template <class T>
  [[nodiscard]] relation<T, T> symmetric_closure(const relation<T, T>& R) {
    return R | inverse(R);
  }

  // transitive closure R⁺: the smallest transitive relation containing R. Computed by
  // adding (a,c) whenever (a,b) and (b,c) are present, iterated to a fixpoint (no carrier
  // needed — only the pairs already reachable matter).
  template <class T>
  [[nodiscard]] relation<T, T> transitive_closure(const relation<T, T>& R) {
    relation<T, T> r = R;
    for(bool grew = true; grew; ) {
      grew = false;
      relation<T, T> added;
      for(const auto& [a, b] : r)
        for(const auto& [c, d] : r)
          if(b == c && !r.contains(std::pair<T, T>(a, d)))
            added.insert(std::pair<T, T>(a, d));
      if(!added.empty()) { r = r | added; grew = true; }
    }
    return r;
  }

  // reflexive-transitive closure R* = (R⁺) with every self-loop over X added.
  template <class T>
  [[nodiscard]] relation<T, T> reflexive_transitive_closure(const relation<T, T>& R, const set<T>& X) {
    return reflexive_closure(transitive_closure(R), X);
  }

  // The equivalence relation of a partition: relate two elements iff they share a block.
  // Inverse of equivalence_classes — equivalence_classes(partition_to_relation(P), ⋃P) == P
  // for any partition P (a set of non-empty, pairwise-disjoint blocks).
  template <class T>
  [[nodiscard]] relation<T, T> partition_to_relation(const set<set<T>, set_less<T>>& partition) {
    relation<T, T> r;
    for(const set<T>& block : partition)
      for(const T& a : block)
        for(const T& b : block)
          r.insert(std::pair<T, T>(a, b));
    return r;
  }

}  // namespace algorithms::foundation
