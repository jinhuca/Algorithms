#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of product.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project foundation_algo --ns fo
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the fo core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "fo core requires a C++20 compiler (GCC >= 11)."
#endif

#include "../set/set.hpp"
// Header-twin include hint for std::pair (set.hpp supplies the rest).
#include <utility>

namespace algorithms::foundation {

  // Cartesian product  A × B = { (a, b) : a ∈ A, b ∈ B }  as a set of ordered pairs.
  // std::pair is the ordered pair: it already has operator< (lexicographic) and ==, so
  // std::pair<A,B> is a valid algorithms::foundation::set element under the default std::less.
  template <class A, class CA, class B, class CB>
  [[nodiscard]] set<std::pair<A, B>> cartesian_product(const set<A, CA>& lhs, const set<B, CB>& rhs) {
    set<std::pair<A, B>> r;
    for(const A& a : lhs)
      for(const B& b : rhs)
        r.insert(std::pair<A, B>(a, b));
    return r;
  }

}  // namespace algorithms::foundation
