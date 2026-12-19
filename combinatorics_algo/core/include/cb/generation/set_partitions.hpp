#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of set_partitions.ixx (the C++20 module), produced by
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
#include <cstddef>
#include <type_traits>

// Set-partition GENERATION: construct every partition of the SET {0..n-1} into nonempty,
// unlabeled blocks (Bell(n) of them). Enumerated via restricted-growth strings: assign[e] is
// the block of element e, with assign[0] = 0 and assign[i] <= 1 + max(assign[0..i-1]), which is
// a canonical form hitting each partition exactly once. The count Bell(n) lives in
// algorithms.combinatorics.enumeration.stirling.

namespace algorithms::combinatorics::detail {

// `blocks` = number of blocks used by assign[0..i-1]. visit() returns bool (false = stop).
template <class Visit>
bool set_partition_rec(std::vector<int>& assign, std::size_t i, int blocks, Visit& visit) {
    const std::size_t n = assign.size();
    if (i == n) {
        std::vector<std::vector<int>> part(static_cast<std::size_t>(blocks));
        for (std::size_t e = 0; e < n; ++e)
            part[static_cast<std::size_t>(assign[e])].push_back(static_cast<int>(e));
        return visit(part);
    }
    for (int g = 0; g <= blocks; ++g) {              // an existing block, or a brand-new one (g == blocks)
        assign[i] = g;
        if (!set_partition_rec(assign, i + 1, (g == blocks) ? blocks + 1 : blocks, visit)) return false;
    }
    return true;
}

}  // namespace algorithms::combinatorics::detail

namespace algorithms::combinatorics {

// Visit every partition of {0..n-1} as a vector of blocks (each block a sorted vector of element
// indices). Bell(n) of them. n = 0 visits once (no blocks). visit() may return void or bool.
template <class Visit>
void for_each_set_partition(unsigned n, Visit visit) {
    std::vector<int> assign(n, 0);
    if constexpr (std::is_same_v<std::invoke_result_t<Visit&, const std::vector<std::vector<int>>&>, bool>) {
        detail::set_partition_rec(assign, 0, 0, visit);
    } else {
        auto wrap = [&](const std::vector<std::vector<int>>& p) { visit(p); return true; };
        detail::set_partition_rec(assign, 0, 0, wrap);
    }
}

// All set partitions of {0..n-1}, collected (Bell(n) of them).
[[nodiscard]] inline std::vector<std::vector<std::vector<int>>> all_set_partitions(unsigned n) {
    std::vector<std::vector<std::vector<int>>> out;
    for_each_set_partition(n, [&](const std::vector<std::vector<int>>& p) { out.push_back(p); });
    return out;
}

}  // namespace algorithms::combinatorics
