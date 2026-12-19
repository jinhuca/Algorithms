// Property-based unit test for functions (algorithms::foundation::function & its predicates), built by
// Algorithms.slnx (unit_tests folder). It `import`s the C++20 modules directly and checks
// the function identities over many randomly generated functions A → {0..M-1}, plus
// constructed bijections / constant maps. Runs as a TEST_METHOD under MSVC's Native Unit Test framework (CHECK -> Assert; see fo_test.h).

#include "fo_test.h"

import algorithms.foundation.set;
import algorithms.foundation.relation;
import algorithms.foundation.function;

using S = algorithms::foundation::set<int>;
using F = algorithms::foundation::function<int, int>;

namespace fo_check { void function(); }

void fo_check::function() {
    constexpr int N = 6;   // |domain A| = {0..N-1}
    constexpr int M = 6;   // images drawn from {0..M-1}
    S A, Cod;
    for (int i = 0; i < N; ++i) A.insert(i);
    for (int i = 0; i < M; ++i) Cod.insert(i);

    std::mt19937 rng(0x5eed);
    std::uniform_int_distribution<int> pick(0, M - 1);
    auto rand_fn = [&] {
        F f;
        for (int a = 0; a < N; ++a) f.insert(std::pair<int, int>(a, pick(rng)));
        return f;
    };

    constexpr int K = 3000;
    for (int k = 0; k < K; ++k) {
        const F f = rand_fn();

        // Built total & single-valued over A, so it is a function with domain A.
        CHECK(algorithms::foundation::is_single_valued(f));
        CHECK(algorithms::foundation::is_function(f, A));
        CHECK(algorithms::foundation::domain(f) == A);

        // apply agrees with the stored pair, for every a ∈ A
        for (const auto& [a, b] : f)
            CHECK(algorithms::foundation::apply(f, a) == b);

        const S img = algorithms::foundation::range(f);
        CHECK(img.is_subset_of(Cod));
        CHECK(img.size() <= A.size());                       // |f(A)| ≤ |A|
        CHECK(algorithms::foundation::is_surjective(f, img));                    // onto its own range

        // injective ⇔ no collapse of the domain ⇔ |f(A)| = |A|
        CHECK(algorithms::foundation::is_injective(f) == (img.size() == A.size()));
        // bijective onto its range ⇔ injective
        CHECK(algorithms::foundation::is_bijective(f, A, img) == algorithms::foundation::is_injective(f));

        if (algorithms::foundation::is_injective(f)) {
            // a bijection A → img: its inverse is a function img → A, and the two
            // compositions are the identities on A and on img respectively.
            const F inv = algorithms::foundation::inverse(f);
            CHECK(algorithms::foundation::is_function(inv, img));
            F idA;   for (const int& x : A)   idA.insert(std::pair<int, int>(x, x));
            F idImg; for (const int& x : img) idImg.insert(std::pair<int, int>(x, x));
            CHECK(algorithms::foundation::compose(f, inv) == idA);
            CHECK(algorithms::foundation::compose(inv, f) == idImg);
        }

        // composition with a second random function g : Cod → Cod is again a function
        // on A, and (f;g)(a) = g(f(a)).
        const F g = rand_fn();
        const F fg = algorithms::foundation::compose(f, g);
        CHECK(algorithms::foundation::is_function(fg, A));
        for (const int& a : A)
            CHECK(algorithms::foundation::apply(fg, a) == algorithms::foundation::apply(g, algorithms::foundation::apply(f, a)));
        // composing two injections yields an injection
        if (algorithms::foundation::is_injective(f) && algorithms::foundation::is_injective(g))
            CHECK(algorithms::foundation::is_injective(fg));
    }

    // --- constructed edge cases over A = {0..5} ---
    // doubling is injective but (into {0..5}) not surjective onto Cod
    F dbl; for (int x = 0; x < N; ++x) dbl.insert(std::pair<int, int>(x, (2 * x) % M));
    CHECK(algorithms::foundation::is_function(dbl, A));

    // constant map: a function, surjective onto {3}, not injective (N > 1)
    F cst; for (int x = 0; x < N; ++x) cst.insert(std::pair<int, int>(x, 3));
    CHECK(algorithms::foundation::is_function(cst, A));
    CHECK(algorithms::foundation::is_surjective(cst, S{3}));
    CHECK(!algorithms::foundation::is_injective(cst));

    // identity on A: a bijection onto A
    F id; for (int x = 0; x < N; ++x) id.insert(std::pair<int, int>(x, x));
    CHECK(algorithms::foundation::is_bijective(id, A, A));
    CHECK(algorithms::foundation::apply(id, 4) == 4);

    // not a function: 0 ↦ 1 and 0 ↦ 2 is not single-valued, and a missing input is not total
    F bad; bad.insert(std::pair<int, int>(0, 1)); bad.insert(std::pair<int, int>(0, 2));
    CHECK(!algorithms::foundation::is_single_valued(bad));
    CHECK(!algorithms::foundation::is_function(bad, S{0}));
    F partial; partial.insert(std::pair<int, int>(0, 0));
    CHECK(!algorithms::foundation::is_function(partial, A));                      // domain {0} ≠ A

}
