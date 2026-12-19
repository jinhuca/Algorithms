module;

export module algorithms.foundation.product;

import std;
import algorithms.foundation.set;
// Header-twin include hint for std::pair (set.hpp supplies the rest).
//#include <utility>

export namespace algorithms::foundation {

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
