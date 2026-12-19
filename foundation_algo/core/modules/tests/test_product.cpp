// Property-based unit test for the Cartesian product (algorithms::foundation::cartesian_product), built by
// Algorithms.slnx (unit_tests folder). It `import`s the C++20 modules directly and checks
// the product identities over many randomly generated subsets of a fixed finite universe
// U, plus explicit edge cases (∅). Runs as a TEST_METHOD under MSVC's Native Unit Test framework (CHECK -> Assert; see fo_test.h).

#include "fo_test.h"

import algorithms.foundation.set;
import algorithms.foundation.product;

using S = algorithms::foundation::set<int>;
using P = algorithms::foundation::set<std::pair<int, int>>;

// Check every product identity for one (A, B, C) triple.
static void check_all(const S& A, const S& B, const S& C) {
    const P axb = algorithms::foundation::cartesian_product(A, B);

    // |A × B| = |A| · |B|
    CHECK(axb.size() == A.size() * B.size());

    // Every pair in A × B is drawn from A and B; and every such pair is present.
    for (const auto& [a, b] : axb) {
        CHECK(A.contains(a));
        CHECK(B.contains(b));
    }
    CHECK(A.size() * B.size() == axb.size());

    // A × ∅ = ∅  and  ∅ × A = ∅
    const S empty;
    CHECK(algorithms::foundation::cartesian_product(A, empty).size() == 0);
    CHECK(algorithms::foundation::cartesian_product(empty, A).size() == 0);

    // Distribution over union / intersection / difference (on the right operand):
    //   A × (B ∪ C) = (A × B) ∪ (A × C)
    //   A × (B ∩ C) = (A × B) ∩ (A × C)
    //   A × (B \ C) = (A × B) \ (A × C)
    CHECK((algorithms::foundation::cartesian_product(A, B | C) == (algorithms::foundation::cartesian_product(A, B) | algorithms::foundation::cartesian_product(A, C))));
    CHECK((algorithms::foundation::cartesian_product(A, B & C) == (algorithms::foundation::cartesian_product(A, B) & algorithms::foundation::cartesian_product(A, C))));
    CHECK((algorithms::foundation::cartesian_product(A, B - C) == (algorithms::foundation::cartesian_product(A, B) - algorithms::foundation::cartesian_product(A, C))));

    // Distribution on the left operand too: (A ∪ B) × C = (A × C) ∪ (B × C)
    CHECK((algorithms::foundation::cartesian_product(A | B, C) == (algorithms::foundation::cartesian_product(A, C) | algorithms::foundation::cartesian_product(B, C))));
}

namespace fo_check { void product(); }

void fo_check::product() {
    constexpr int N = 8;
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
    constexpr int K = 2000;
    for (int k = 0; k < K; ++k)
        check_all(rand_subset(), rand_subset(), rand_subset());

    // --- explicit edge cases ---
    const S empty;
    check_all(empty, empty, empty);
    check_all(U, U, U);
    check_all(S{3}, U, empty);
    check_all(S{0, 7}, S{5}, S{5, 6, 7});

    // --- a concrete spot check ---
    const S A{1, 2}, B{3, 4};
    const P axb = algorithms::foundation::cartesian_product(A, B);
    CHECK((axb == P{{1, 3}, {1, 4}, {2, 3}, {2, 4}}));
    CHECK(axb.contains(std::pair<int, int>(2, 3)));
    CHECK(!axb.contains(std::pair<int, int>(3, 2)));

}
