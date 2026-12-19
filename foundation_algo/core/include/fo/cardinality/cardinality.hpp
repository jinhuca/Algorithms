#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of cardinality.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project foundation_algo --ns fo
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the fo core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "fo core requires a C++20 compiler (GCC >= 11)."
#endif

#include "../set/set.hpp"
// Header-twin include hint (set.hpp supplies algorithms::foundation::set and its headers).
#include <cstddef>

// Finite cardinality and the counting laws that tie the set-theory core together: the sizes
// of unions (inclusion–exclusion), products, and power sets, plus equinumerosity. The
// product / power-set laws are returned as PREDICTED sizes; the tests check them against the
// actual fo.product / fo.powerset constructions, so this module stays dependency-light
// (it only needs fo.set).
namespace algorithms::foundation {
  // |A| — the cardinality (element count) of a finite set.
  template <class T, class C>
  [[nodiscard]] std::size_t cardinality(const set<T, C>& A) {
    return A.size();
  }

  // Two finite sets are equinumerous (A ≈ B) iff |A| = |B| — equivalently, iff a bijection
  // A → B exists (algorithms::foundation::is_bijective in fo.function validates such a witness).
  // For finite sets the size test decides it; A and B may hold different element types.
  template <class T, class C1, class U, class C2>
  [[nodiscard]] bool equinumerous(const set<T, C1>& A, const set<U, C2>& B) {
    return A.size() == B.size();
  }

  // Inclusion–exclusion, two sets:  |A ∪ B| = |A| + |B| − |A ∩ B|.
  template <class T, class C>
  [[nodiscard]] std::size_t union_size(const set<T, C>& A, const set<T, C>& B) {
    return A.size() + B.size() - (A & B).size();
  }

  // Inclusion–exclusion, three sets:
  //   |A ∪ B ∪ C| = |A|+|B|+|C| − |A∩B| − |A∩C| − |B∩C| + |A∩B∩C|.
  template <class T, class C>
  [[nodiscard]] std::size_t union_size(const set<T, C>& A, const set<T, C>& B, const set<T, C>& Cset) {
    return A.size() + B.size() + Cset.size()
      - (A & B).size() - (A & Cset).size() - (B & Cset).size()
      + (A & B & Cset).size();
  }

  // Product rule:  |A × B| = |A| · |B|.
  template <class A_, class CA, class B_, class CB>
  [[nodiscard]] std::size_t product_size(const set<A_, CA>& A, const set<B_, CB>& B) {
    return A.size() * B.size();
  }

  // Power-set law:  |2^A| = 2^|A|.  (|A| must be below the bit width of std::size_t.)
  template <class T, class C>
  [[nodiscard]] std::size_t power_set_size(const set<T, C>& A) {
    return std::size_t{1} << A.size();
  }

}  // namespace algorithms::foundation
