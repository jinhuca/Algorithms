#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of function.ixx (the C++20 module), produced by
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
#include <stdexcept>

namespace algorithms::foundation {

  // A function from A to B is a single-valued, total relation: every a ∈ A is paired with
  // exactly one b. It is just an algorithms::foundation::relation, so the relational operations (domain, range,
  // inverse, compose, image — from fo.relation) apply directly; this module adds the
  // function-specific predicates and application.
  template <class T, class U>
  using function = relation<T, U>;   // = set<std::pair<T, U>>

  // single-valued (a.k.a. "functional"): no input maps to two different outputs.
  template <class T, class U>
  [[nodiscard]] bool is_single_valued(const relation<T, U>& R) {
    for(const auto& [a, b] : R)
      for(const auto& [c, d] : R)
        if(a == c && !(b == d)) return false;
    return true;
  }

  // R is a function with domain exactly A: single-valued and total on A.
  template <class T, class U>
  [[nodiscard]] bool is_function(const relation<T, U>& R, const set<T>& A) {
    return is_single_valued(R) && domain(R) == A;
  }

  // f(x): the unique image of x. Precondition: f is single-valued and x ∈ dom f;
  // throws std::out_of_range when x has no image.
  template <class T, class U>
  [[nodiscard]] U apply(const function<T, U>& f, const T& x) {
    for(const auto& [a, b] : f)
      if(a == x) return b;
    throw std::out_of_range("algorithms::foundation::apply: argument not in the function's domain");
  }

  // injective (one-to-one): distinct inputs have distinct outputs — equivalently, the
  // converse relation is single-valued.
  template <class T, class U>
  [[nodiscard]] bool is_injective(const relation<T, U>& R) {
    for(const auto& [a, b] : R)
      for(const auto& [c, d] : R)
        if(b == d && !(a == c)) return false;
    return true;
  }

  // surjective (onto B): every element of the codomain B is hit — range equals B.
  template <class T, class U>
  [[nodiscard]] bool is_surjective(const relation<T, U>& R, const set<U>& B) {
    return range(R) == B;
  }

  // bijective: a function A→B that is both injective and surjective onto B.
  template <class T, class U>
  [[nodiscard]] bool is_bijective(const relation<T, U>& R, const set<T>& A, const set<U>& B) {
    return is_function(R, A) && is_injective(R) && is_surjective(R, B);
  }

}  // namespace algorithms::foundation
