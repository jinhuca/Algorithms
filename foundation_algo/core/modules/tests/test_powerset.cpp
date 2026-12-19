// Property-based unit test for the power set (algorithms::foundation::power_set), built by Algorithms.slnx
// (unit_tests folder). It `import`s the C++20 modules directly and checks the power-set
// identities over many randomly generated subsets of a fixed finite universe U, plus
// explicit edge cases (∅). Runs as a TEST_METHOD under MSVC's Native Unit Test framework (CHECK -> Assert; see fo_test.h).

#include "fo_test.h"

import algorithms.foundation.set;
import algorithms.foundation.powerset;

using S  = algorithms::foundation::set<int>;
using PS = algorithms::foundation::set<S, algorithms::foundation::set_less<int>>;

static void check_all(const S& A) {
    const PS p = algorithms::foundation::power_set(A);

    // |2^A| = 2^|A|
    CHECK(p.size() == (std::size_t{1} << A.size()));

    // ∅ ∈ 2^A  and  A ∈ 2^A
    CHECK(p.contains(S{}));
    CHECK(p.contains(A));

    // every member of 2^A is a subset of A
    for (const S& s : p)
        CHECK(s.is_subset_of(A));
}

namespace fo_check { void powerset(); }

void fo_check::powerset() {
    constexpr int N = 10;
    S U;
    for (int i = 0; i < N; ++i) U.insert(i);

    // --- randomized property check: subsets of U = {0..N-1} ---
    std::mt19937 rng(0x5eed);
    std::bernoulli_distribution coin(0.5);
    auto rand_subset = [&] {
        S s;
        for (int i = 0; i < N; ++i)
            if (coin(rng)) s.insert(i);
        return s;
    };
    constexpr int K = 500;
    for (int k = 0; k < K; ++k) {
        const S A = rand_subset();
        check_all(A);

        // monotonicity: A ⊆ B ⇒ 2^A ⊆ 2^B.  Grow A by one element to form B.
        S B = A;
        for (int i = 0; i < N; ++i)
            if (!B.contains(i)) { B.insert(i); break; }
        CHECK(algorithms::foundation::power_set(A).is_subset_of(algorithms::foundation::power_set(B)));
    }

    // --- explicit edge cases ---
    CHECK((algorithms::foundation::power_set(S{}) == PS{S{}}));              // 2^∅ = { ∅ }
    check_all(S{});
    check_all(S{7});
    check_all(S{1, 2, 3});

    // concrete 2^{1,2} = { ∅, {1}, {2}, {1,2} }
    CHECK((algorithms::foundation::power_set(S{1, 2}) == PS{S{}, S{1}, S{2}, S{1, 2}}));

}
