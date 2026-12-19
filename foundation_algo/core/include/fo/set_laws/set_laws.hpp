#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of set_laws.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project foundation_algo --ns fo
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the fo core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "fo core requires a C++20 compiler (GCC >= 11)."
#endif

#include "../set/set.hpp"

// The algebra of sets, codified: each classical identity is a reusable predicate that
// reports whether the law holds for the given operands. Complement is relative to a
// supplied universe U (see algorithms::foundation::set::complement), so laws involving complement require
// the operands to be subsets of U. Every check is exact (LHS == RHS) via algorithms::foundation::set's
// extensional equality — useful both as executable documentation and as oracles for
// the property-based tests (see foundation_algo_tests/test_set_laws.cpp).
//
// Naming: `C` is the set's comparator; set operands are A, B, D (avoiding the name C),
// and U is the universe. "empty" is simply set<T, C>{}.
namespace algorithms::foundation::laws {

  // ---- commutativity:  A∪B = B∪A,  A∩B = B∩A ----
  template <class T, class C> [[nodiscard]] bool commutative_union(const set<T, C>& A, const set<T, C>& B) {
    return (A | B) == (B | A);
  }
  template <class T, class C> [[nodiscard]] bool commutative_intersection(const set<T, C>& A, const set<T, C>& B) {
    return (A & B) == (B & A);
  }

  // ---- associativity:  (A∪B)∪D = A∪(B∪D),  (A∩B)∩D = A∩(B∩D) ----
  template <class T, class C> [[nodiscard]] bool associative_union(const set<T, C>& A, const set<T, C>& B, const set<T, C>& D) {
    return ((A | B) | D) == (A | (B | D));
  }
  template <class T, class C> [[nodiscard]] bool associative_intersection(const set<T, C>& A, const set<T, C>& B, const set<T, C>& D) {
    return ((A & B) & D) == (A & (B & D));
  }

  // ---- distributivity:  A∪(B∩D) = (A∪B)∩(A∪D),  A∩(B∪D) = (A∩B)∪(A∩D) ----
  template <class T, class C> [[nodiscard]] bool distributive_union_over_intersection(const set<T, C>& A, const set<T, C>& B, const set<T, C>& D) {
    return (A | (B & D)) == ((A | B) & (A | D));
  }
  template <class T, class C> [[nodiscard]] bool distributive_intersection_over_union(const set<T, C>& A, const set<T, C>& B, const set<T, C>& D) {
    return (A & (B | D)) == ((A & B) | (A & D));
  }

  // ---- identity:  A∪∅ = A,  A∩U = A ----
  template <class T, class C> [[nodiscard]] bool identity_union(const set<T, C>& A) {
    return (A | set<T, C>{}) == A;
  }
  template <class T, class C> [[nodiscard]] bool identity_intersection(const set<T, C>& A, const set<T, C>& U) {
    return (A & U) == A;
  }

  // ---- domination:  A∪U = U,  A∩∅ = ∅ ----
  template <class T, class C> [[nodiscard]] bool domination_union(const set<T, C>& A, const set<T, C>& U) {
    return (A | U) == U;
  }
  template <class T, class C> [[nodiscard]] bool domination_intersection(const set<T, C>& A) {
    return (A & set<T, C>{}) == set<T, C>{};
  }

  // ---- idempotence:  A∪A = A,  A∩A = A ----
  template <class T, class C> [[nodiscard]] bool idempotent_union(const set<T, C>& A) { return (A | A) == A; }
  template <class T, class C> [[nodiscard]] bool idempotent_intersection(const set<T, C>& A) { return (A & A) == A; }

  // ---- complement:  A∪Aᶜ = U,  A∩Aᶜ = ∅ ----
  template <class T, class C> [[nodiscard]] bool complement_union(const set<T, C>& A, const set<T, C>& U) {
    return (A | A.complement(U)) == U;
  }
  template <class T, class C> [[nodiscard]] bool complement_intersection(const set<T, C>& A, const set<T, C>& U) {
    return (A & A.complement(U)) == set<T, C>{};
  }

  // ---- involution (double complement):  (Aᶜ)ᶜ = A   (requires A ⊆ U) ----
  template <class T, class C> [[nodiscard]] bool involution(const set<T, C>& A, const set<T, C>& U) {
    return A.complement(U).complement(U) == A;
  }

  // ---- De Morgan:  (A∪B)ᶜ = Aᶜ∩Bᶜ,  (A∩B)ᶜ = Aᶜ∪Bᶜ ----
  template <class T, class C> [[nodiscard]] bool de_morgan_union(const set<T, C>& A, const set<T, C>& B, const set<T, C>& U) {
    return (A | B).complement(U) == (A.complement(U) & B.complement(U));
  }
  template <class T, class C> [[nodiscard]] bool de_morgan_intersection(const set<T, C>& A, const set<T, C>& B, const set<T, C>& U) {
    return (A & B).complement(U) == (A.complement(U) | B.complement(U));
  }

  // ---- absorption:  A∪(A∩B) = A,  A∩(A∪B) = A ----
  template <class T, class C> [[nodiscard]] bool absorption_union(const set<T, C>& A, const set<T, C>& B) {
    return (A | (A & B)) == A;
  }
  template <class T, class C> [[nodiscard]] bool absorption_intersection(const set<T, C>& A, const set<T, C>& B) {
    return (A & (A | B)) == A;
  }

  // Convenience: every law above for one (A, B, D, U) tuple (A, B, D assumed ⊆ U).
  template <class T, class C>
  [[nodiscard]] bool all_hold(const set<T, C>& A, const set<T, C>& B, const set<T, C>& D, const set<T, C>& U) {
    return commutative_union(A, B) && commutative_intersection(A, B)
      && associative_union(A, B, D) && associative_intersection(A, B, D)
      && distributive_union_over_intersection(A, B, D) && distributive_intersection_over_union(A, B, D)
      && identity_union(A) && identity_intersection(A, U)
      && domination_union(A, U) && domination_intersection(A)
      && idempotent_union(A) && idempotent_intersection(A)
      && complement_union(A, U) && complement_intersection(A, U)
      && involution(A, U)
      && de_morgan_union(A, B, U) && de_morgan_intersection(A, B, U)
      && absorption_union(A, B) && absorption_intersection(A, B);
  }

}  // namespace algorithms::foundation::laws
