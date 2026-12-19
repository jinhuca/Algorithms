// Property-based unit test for order theory (fo.order), built by Algorithms.slnx
// (unit_tests folder). It `import`s the C++20 modules directly and checks the order
// operations over many random partial orders — each built as the reflexive-transitive
// closure of a random DAG (edges only i→j with i<j, so antisymmetry is guaranteed) — plus
// a concrete divisibility lattice. Runs as a TEST_METHOD under MSVC's Native Unit Test framework (CHECK -> Assert; see fo_test.h).

#include "fo_test.h"

import algorithms.foundation.set;
import algorithms.foundation.relation;
import algorithms.foundation.order;

using S = algorithms::foundation::set<int>;
using R = algorithms::foundation::relation<int, int>;

namespace fo_check { void order(); }

void fo_check::order() {
    constexpr int N = 7;
    S X;
    for (int i = 0; i < N; ++i) X.insert(i);

    std::mt19937 rng(0x5eed);
    std::bernoulli_distribution coin(0.4);

    constexpr int K = 1500;
    for (int k = 0; k < K; ++k) {
        // random DAG over 0..N-1 (only i<j edges), then its reflexive-transitive closure
        // is a genuine partial order on X.
        R dag;
        for (int a = 0; a < N; ++a)
            for (int b = a + 1; b < N; ++b)
                if (coin(rng)) dag.insert(std::pair<int, int>(a, b));
        const R po = algorithms::foundation::reflexive_transitive_closure(dag, X);
        CHECK(algorithms::foundation::is_partial_order(po, X));

        const S mins = algorithms::foundation::minimal_elements(po, X);
        const S maxs = algorithms::foundation::maximal_elements(po, X);
        // a finite non-empty poset has minimal and maximal elements
        CHECK(!mins.empty());
        CHECK(!maxs.empty());
        // distinct minimal (maximal) elements are pairwise incomparable
        CHECK(algorithms::foundation::is_antichain(po, mins));
        CHECK(algorithms::foundation::is_antichain(po, maxs));

        // bounds of the whole carrier collapse to least / greatest
        CHECK(algorithms::foundation::lower_bounds(po, X, X) == algorithms::foundation::least_element(po, X));
        CHECK(algorithms::foundation::upper_bounds(po, X, X) == algorithms::foundation::greatest_element(po, X));

        // if a least element exists it is the unique minimal element
        const S least = algorithms::foundation::least_element(po, X);
        if (!least.empty()) CHECK(mins == least);
        const S greatest = algorithms::foundation::greatest_element(po, X);
        if (!greatest.empty()) CHECK(maxs == greatest);

        // every upper bound of a pair really is above both
        if (X.size() >= 2) {
            const S pair{0, 1};
            for (const int& u : algorithms::foundation::upper_bounds(po, X, pair)) {
                CHECK(po.contains(std::pair<int, int>(0, u)));
                CHECK(po.contains(std::pair<int, int>(1, u)));
            }
        }

        // linear extension: a permutation of X that respects the order
        const std::vector<int> lin = algorithms::foundation::linear_extension(po, X);
        CHECK(lin.size() == X.size());
        CHECK(S(lin.begin(), lin.end()) == X);           // it is exactly X, no repeats
        auto indexOf = [&](int v) {
            for (std::size_t i = 0; i < lin.size(); ++i) if (lin[i] == v) return static_cast<int>(i);
            return -1;
        };
        for (const auto& [a, b] : po)
            if (!(a == b)) CHECK(indexOf(a) < indexOf(b));   // a ≤ b ⇒ a comes first
    }

    // --- concrete divisibility lattice on {1,2,3,4,6,12} ---
    const S D{1, 2, 3, 4, 6, 12};
    R div;
    for (const int& a : D)
        for (const int& b : D)
            if (b % a == 0) div.insert(std::pair<int, int>(a, b));
    CHECK(algorithms::foundation::is_partial_order(div, D));
    CHECK(algorithms::foundation::least_element(div, D) == S{1});
    CHECK(algorithms::foundation::greatest_element(div, D) == S{12});
    CHECK(algorithms::foundation::minimal_elements(div, D) == S{1});
    CHECK(algorithms::foundation::maximal_elements(div, D) == S{12});
    CHECK((algorithms::foundation::upper_bounds(div, D, S{2, 3}) == S{6, 12}));   // common multiples in D
    CHECK((algorithms::foundation::lower_bounds(div, D, S{4, 6}) == S{1, 2}));    // common divisors in D
    CHECK(algorithms::foundation::is_chain(div, S{1, 2, 4, 12}));
    CHECK(algorithms::foundation::is_antichain(div, S{4, 6}));                     // neither divides the other
    CHECK(!algorithms::foundation::is_chain(div, S{2, 3}));

}
