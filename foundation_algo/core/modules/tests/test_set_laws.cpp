// Property-based unit test for the algebra of sets (algorithms::foundation::laws), built by Algorithms.slnx
// (unit_tests folder). It `import`s the C++20 modules directly and checks every codified
// law over many randomly generated subsets of a fixed finite universe U, plus a few
// explicit edge cases (∅, U, singletons). Each law is checked individually so a failure
// names the offending law. Runs as a TEST_METHOD under MSVC's Native Unit Test framework (CHECK -> Assert; see fo_test.h).

#include "fo_test.h"

import algorithms.foundation.set;
import algorithms.foundation.set_laws;

using S = algorithms::foundation::set<int>;
namespace L = algorithms::foundation::laws;

// Check every law for one (A, B, C) triple over universe U (A, B, C ⊆ U).
static void check_all(const S& A, const S& B, const S& C, const S& U) {
    CHECK(L::commutative_union(A, B));
    CHECK(L::commutative_intersection(A, B));
    CHECK(L::associative_union(A, B, C));
    CHECK(L::associative_intersection(A, B, C));
    CHECK(L::distributive_union_over_intersection(A, B, C));
    CHECK(L::distributive_intersection_over_union(A, B, C));
    CHECK(L::identity_union(A));
    CHECK(L::identity_intersection(A, U));
    CHECK(L::domination_union(A, U));
    CHECK(L::domination_intersection(A));
    CHECK(L::idempotent_union(A));
    CHECK(L::idempotent_intersection(A));
    CHECK(L::complement_union(A, U));
    CHECK(L::complement_intersection(A, U));
    CHECK(L::involution(A, U));
    CHECK(L::de_morgan_union(A, B, U));
    CHECK(L::de_morgan_intersection(A, B, U));
    CHECK(L::absorption_union(A, B));
    CHECK(L::absorption_intersection(A, B));
    CHECK(L::all_hold(A, B, C, U));
}

namespace fo_check { void set_laws(); }

void fo_check::set_laws() {
    constexpr int N = 12;
    S U;
    for (int i = 0; i < N; ++i) U.insert(i);
    const S empty;

    // --- randomized property check: subsets of U = {0..N-1} ---
    std::mt19937 rng(0x5eed);
    std::bernoulli_distribution coin(0.5);
    auto rand_subset = [&] {
        S s;
        for (int i = 0; i < N; ++i)
            if (coin(rng)) s.insert(i);
        return s;
    };
    constexpr int K = 2000;
    for (int k = 0; k < K; ++k)
        check_all(rand_subset(), rand_subset(), rand_subset(), U);

    // --- explicit edge cases (∅, U, singletons) ---
    check_all(empty, empty, empty, U);
    check_all(U, U, U, U);
    check_all(empty, U, empty, U);
    check_all(S{3}, U, empty, U);
    check_all(S{0, 11}, S{5}, S{5, 6, 7}, U);

    // --- a couple of concrete complement / De Morgan spot checks ---
    const S A{1, 2, 3, 4}, B{3, 4, 5, 6};
    CHECK((A.complement(U) == S{0, 5, 6, 7, 8, 9, 10, 11}));
    CHECK(((A | B).complement(U) == (A.complement(U) & B.complement(U))));   // De Morgan, concrete

}
