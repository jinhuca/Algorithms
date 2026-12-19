#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of powerset.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project foundation_algo --ns fo
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the fo core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "fo core requires a C++20 compiler (GCC >= 11)."
#endif

#include "../set/set.hpp"
// Header-twin include hints (set.hpp supplies algorithms::foundation::set itself).
#include <vector>
#include <cstddef>

namespace algorithms::foundation {

  // Power set  2^A = { S : S ⊆ A }  — the set of all subsets of A, returned as a
  // set-of-sets keyed by algorithms::foundation::set_less (a lexicographic keying order, NOT inclusion).
  // Enumerates the 2^|A| subsets with a bitmask over the elements, so |A| must be small
  // enough that 2^|A| fits in std::size_t (|A| <= 63 on a 64-bit build) — power sets grow
  // exponentially, so this is a practical limit, not a hard one.
  template <class T, class C>
  [[nodiscard]] set<set<T, C>, set_less<T, C>> power_set(const set<T, C>& s) {
    const std::vector<T> elems(s.begin(), s.end());
    const std::size_t n = elems.size();
    set<set<T, C>, set_less<T, C>> result;
    for(std::size_t mask = 0; mask < (std::size_t{1} << n); ++mask) {
      set<T, C> subset;
      for(std::size_t i = 0; i < n; ++i)
        if(mask & (std::size_t{1} << i))
          subset.insert(elems[i]);
      result.insert(subset);
    }
    return result;
  }

}  // namespace algorithms::foundation
