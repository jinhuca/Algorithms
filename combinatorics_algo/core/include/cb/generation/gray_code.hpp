#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of gray_code.ixx (the C++20 module), produced by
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
#include <cstdint>
#include <type_traits>

// Gray-code GENERATION: construct all 2^n subsets of {0..n-1} in binary-reflected Gray-code
// order, so CONSECUTIVE subsets differ by exactly one element (add or remove). The i-th Gray
// code is i ^ (i >> 1); its set bits are the subset. Same structures as a plain subset
// enumeration, but in minimal-change order.
namespace algorithms::combinatorics {

// Visit all 2^n subsets of {0..n-1} in Gray-code order, each a sorted vector of present
// elements. visit() may return void (continue) or bool (false = stop). n <= 63.
template <class Visit>
void for_each_gray_subset(unsigned n, Visit visit) {
    const std::uint64_t total = std::uint64_t{1} << n;
    for (std::uint64_t i = 0; i < total; ++i) {
        const std::uint64_t g = i ^ (i >> 1);        // binary-reflected Gray code of i
        std::vector<int> subset;
        for (unsigned b = 0; b < n; ++b)
            if ((g >> b) & std::uint64_t{1}) subset.push_back(static_cast<int>(b));
        if constexpr (std::is_same_v<std::invoke_result_t<Visit&, const std::vector<int>&>, bool>) {
            if (!visit(subset)) return;
        } else {
            visit(subset);
        }
    }
}

// All subsets of {0..n-1} in Gray-code order, collected (2^n of them).
[[nodiscard]] inline std::vector<std::vector<int>> all_gray_subsets(unsigned n) {
    std::vector<std::vector<int>> out;
    for_each_gray_subset(n, [&](const std::vector<int>& s) { out.push_back(s); });
    return out;
}

}  // namespace algorithms::combinatorics
