// Property-based unit test for the counting laws (fo.cardinality), built by Algorithms.slnx
// (unit_tests folder). It `import`s the C++20 modules directly and checks each predicted size
// against the actual construction — union against fo.set's ∪, product against
// fo.product, power set against fo.powerset — over many random subsets of a fixed universe,
// plus the bijection witness for equinumerosity. Runs as a TEST_METHOD under MSVC's Native
// Unit Test framework (CHECK -> Assert; see fo_test.h).

#include "fo_test.h"

import algorithms.foundation.set;
import algorithms.foundation.product;
import algorithms.foundation.powerset;
import algorithms.foundation.relation;
import algorithms.foundation.function;
import algorithms.foundation.cardinality;

namespace fo = algorithms::foundation;
using S = fo::set<int>;

namespace fo_check { void cardinality(); }

void fo_check::cardinality() {
    constexpr int N = 10;

    std::mt19937 rng(0xca4d);
    std::bernoulli_distribution coin(0.5);
    auto rand_subset = [&] {
        S s;
        for (int i = 0; i < N; ++i)
            if (coin(rng)) s.insert(i);
        return s;
    };

    constexpr int K = 400;
    for (int k = 0; k < K; ++k) {
        const S A = rand_subset(), B = rand_subset(), C = rand_subset();

        CHECK(fo::cardinality(A) == A.size());

        // inclusion–exclusion verified against the actual unions
        CHECK(fo::union_size(A, B) == (A | B).size());
        CHECK(fo::union_size(A, B, C) == (A | B | C).size());

        // product rule verified against the actual Cartesian product
        CHECK(fo::product_size(A, B) == fo::cartesian_product(A, B).size());
        CHECK(fo::product_size(A, B) == A.size() * B.size());

        // power-set law verified against the actual power set
        CHECK(fo::power_set_size(A) == fo::power_set(A).size());

        // equinumerosity mirrors equal cardinality…
        CHECK(fo::equinumerous(A, B) == (A.size() == B.size()));
        // …and when it holds, the element-order pairing is a genuine bijection A → B.
        if (fo::equinumerous(A, B)) {
            fo::relation<int, int> f;
            auto ib = B.begin();
            for (auto ia = A.begin(); ia != A.end(); ++ia, ++ib)
                f.insert(std::pair<int, int>(*ia, *ib));
            CHECK(fo::is_bijective(f, A, B));
        }
    }

    // explicit edge cases
    CHECK(fo::union_size(S{}, S{}) == 0);
    CHECK(fo::power_set_size(S{}) == 1);                 // 2^∅ = { ∅ }
    CHECK(fo::product_size(S{1, 2, 3}, S{}) == 0);       // A × ∅ = ∅
    CHECK(fo::union_size(S{1, 2}, S{2, 3}) == 3);        // overlap counted once
    CHECK(fo::union_size(S{1, 2}, S{3, 4}, S{5}) == 5);  // disjoint
    CHECK(fo::equinumerous(S{1, 2, 3}, S{7, 8, 9}));
    CHECK(!fo::equinumerous(S{1, 2}, S{9}));
}
