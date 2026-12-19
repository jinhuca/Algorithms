#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of compositions.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project combinatorics_algo --ns cb
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the cb core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "cb core requires a C++20 compiler (GCC >= 11)."
#endif

// Header-twin include hints.
#include <vector>
#include <type_traits>

// Composition GENERATION: construct every composition of n — an ORDERED sequence of positive
// parts summing to n (so for n = 3: 3, 2+1, 1+2, 1+1+1). Unlike integer partitions, order
// matters. There are 2^(n-1) of them for n >= 1, and one (the empty composition) for n = 0.

namespace algorithms::combinatorics::detail {

// Choose the first part (1..remaining), then compose the rest. visit() returns bool (false = stop).
template <class Visit>
bool composition_rec(int remaining, std::vector<int>& cur, Visit& visit) {
    if (remaining == 0) return visit(cur);
    for (int first = 1; first <= remaining; ++first) {
        cur.push_back(first);
        const bool cont = composition_rec(remaining - first, cur, visit);
        cur.pop_back();
        if (!cont) return false;
    }
    return true;
}

}  // namespace algorithms::combinatorics::detail

namespace algorithms::combinatorics {

// Visit every composition of n as a vector of positive parts (in order). 2^(n-1) for n >= 1;
// n = 0 visits once (the empty composition). visit() may return void (continue) or bool (stop).
template <class Visit>
void for_each_composition(unsigned n, Visit visit) {
    std::vector<int> cur;
    if constexpr (std::is_same_v<std::invoke_result_t<Visit&, const std::vector<int>&>, bool>) {
        detail::composition_rec(static_cast<int>(n), cur, visit);
    } else {
        auto wrap = [&](const std::vector<int>& c) { visit(c); return true; };
        detail::composition_rec(static_cast<int>(n), cur, wrap);
    }
}

// All compositions of n, collected (2^(n-1) of them for n >= 1).
[[nodiscard]] inline std::vector<std::vector<int>> all_compositions(unsigned n) {
    std::vector<std::vector<int>> out;
    for_each_composition(n, [&](const std::vector<int>& c) { out.push_back(c); });
    return out;
}

}  // namespace algorithms::combinatorics
