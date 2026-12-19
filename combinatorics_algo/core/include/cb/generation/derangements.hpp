#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of derangements.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project combinatorics_algo --ns cb
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the cb core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "cb core requires a C++20 compiler (GCC >= 11)."
#endif

// Derangements are the fixed-point-free permutations, so drive the permutation generator.
#include "permutations.hpp"
// Header-twin include hints.
#include <vector>
#include <cstddef>
#include <type_traits>

// Derangement GENERATION: construct every derangement of {0..n-1} — a permutation p with
// p[i] != i for all i (no element left in its original position). There are the subfactorial
// !n of them (!0 = 1, !1 = 0, !2 = 1, !3 = 2, !4 = 9, …). Built by filtering the lexicographic
// permutation generator.
namespace algorithms::combinatorics {

// Visit every derangement of {0..n-1} (lexicographic order). n = 0 visits once (the empty
// permutation); n = 1 yields none. visit() may return void (continue) or bool (false = stop).
template <class Visit>
void for_each_derangement(unsigned n, Visit visit) {
    std::vector<int> id(n);
    for (unsigned i = 0; i < n; ++i) id[i] = static_cast<int>(i);
    for_each_permutation(id, [&](const std::vector<int>& p) -> bool {
        for (std::size_t i = 0; i < p.size(); ++i)
            if (p[i] == static_cast<int>(i)) return true;    // has a fixed point: skip, keep going
        if constexpr (std::is_same_v<std::invoke_result_t<Visit&, const std::vector<int>&>, bool>)
            return visit(p);                                  // propagate an early stop
        else { visit(p); return true; }
    });
}

// All derangements of {0..n-1}, collected (!n of them).
[[nodiscard]] inline std::vector<std::vector<int>> all_derangements(unsigned n) {
    std::vector<std::vector<int>> out;
    for_each_derangement(n, [&](const std::vector<int>& p) { out.push_back(p); });
    return out;
}

}  // namespace algorithms::combinatorics
