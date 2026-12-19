// Property-based unit test for binary relations (algorithms::foundation::relation & its operations), built by
// Algorithms.slnx (unit_tests folder). It `import`s the C++20 modules directly, checks the
// relational-algebra identities over many random relations on a fixed carrier X, and
// verifies the homogeneous-relation predicates on constructed relations (identity, ≤,
// modular equivalence). Runs as a TEST_METHOD under MSVC's Native Unit Test framework (CHECK -> Assert; see fo_test.h).

#include "fo_test.h"

import algorithms.foundation.set;
import algorithms.foundation.product;
import algorithms.foundation.relation;

using S = algorithms::foundation::set<int>;
using R = algorithms::foundation::relation<int, int>;

namespace fo_check { void relation(); }

void fo_check::relation() {
    constexpr int N = 5;
    S X;
    for (int i = 0; i < N; ++i) X.insert(i);

    // --- randomized relational-algebra laws over relations R,S,T ⊆ X×X ---
    std::mt19937 rng(0x5eed);
    std::bernoulli_distribution coin(0.35);
    auto rand_rel = [&] {
        R r;
        for (int a = 0; a < N; ++a)
            for (int b = 0; b < N; ++b)
                if (coin(rng)) r.insert(std::pair<int, int>(a, b));
        return r;
    };
    auto rand_subset = [&] {
        S s;
        for (int i = 0; i < N; ++i)
            if (coin(rng)) s.insert(i);
        return s;
    };

    constexpr int K = 1500;
    for (int k = 0; k < K; ++k) {
        const R Ra = rand_rel(), Rb = rand_rel(), Rc = rand_rel();
        const S A = rand_subset(), B = rand_subset();

        // (R⁻¹)⁻¹ = R
        CHECK(algorithms::foundation::inverse(algorithms::foundation::inverse(Ra)) == Ra);
        // domain / range stay within X
        CHECK(algorithms::foundation::domain(Ra).is_subset_of(X));
        CHECK(algorithms::foundation::range(Ra).is_subset_of(X));
        // composition is associative: (R;S);T = R;(S;T)
        CHECK(algorithms::foundation::compose(algorithms::foundation::compose(Ra, Rb), Rc) == algorithms::foundation::compose(Ra, algorithms::foundation::compose(Rb, Rc)));
        // converse of a composition reverses it: (R;S)⁻¹ = S⁻¹ ; R⁻¹
        CHECK(algorithms::foundation::inverse(algorithms::foundation::compose(Ra, Rb)) == algorithms::foundation::compose(algorithms::foundation::inverse(Rb), algorithms::foundation::inverse(Ra)));
        // converse distributes over union
        CHECK(algorithms::foundation::inverse(Ra | Rb) == (algorithms::foundation::inverse(Ra) | algorithms::foundation::inverse(Rb)));
        // image distributes over union: R[A ∪ B] = R[A] ∪ R[B]
        CHECK(algorithms::foundation::image(Ra, A | B) == (algorithms::foundation::image(Ra, A) | algorithms::foundation::image(Ra, B)));
        // symmetric  ⇔  R equals its own converse
        CHECK(algorithms::foundation::is_symmetric(Ra) == (Ra == algorithms::foundation::inverse(Ra)));
        // reflexive on X  ⇔  the identity relation is a subset of R
        R id;
        for (const int& x : X) id.insert(std::pair<int, int>(x, x));
        CHECK(algorithms::foundation::is_reflexive(Ra, X) == id.is_subset_of(Ra));

        // --- closures: each contains R, has its property, and is a fixpoint on it ---
        const R tc = algorithms::foundation::transitive_closure(Ra);
        CHECK(Ra.is_subset_of(tc));
        CHECK(algorithms::foundation::is_transitive(tc));
        CHECK(algorithms::foundation::transitive_closure(tc) == tc);                       // idempotent
        CHECK(algorithms::foundation::is_transitive(Ra) == (tc == Ra));                    // no-op iff already transitive

        const R rc = algorithms::foundation::reflexive_closure(Ra, X);
        CHECK(Ra.is_subset_of(rc));
        CHECK(algorithms::foundation::is_reflexive(rc, X));
        CHECK(algorithms::foundation::is_reflexive(Ra, X) == (rc == Ra));

        const R sc = algorithms::foundation::symmetric_closure(Ra);
        CHECK(Ra.is_subset_of(sc));
        CHECK(algorithms::foundation::is_symmetric(sc));
        CHECK(sc == (Ra | algorithms::foundation::inverse(Ra)));
        CHECK(algorithms::foundation::is_symmetric(Ra) == (sc == Ra));

        // reflexive-transitive closure is always a preorder (reflexive + transitive)
        const R rtc = algorithms::foundation::reflexive_transitive_closure(Ra, X);
        CHECK(algorithms::foundation::is_reflexive(rtc, X) && algorithms::foundation::is_transitive(rtc));
        CHECK(tc.is_subset_of(rtc));
    }

    // --- constructed relations: property predicates ---
    R id, le, lt, mod3;
    for (int a = 0; a < N; ++a) {
        id.insert(std::pair<int, int>(a, a));
        for (int b = 0; b < N; ++b) {
            if (a <= b) le.insert(std::pair<int, int>(a, b));
            if (a <  b) lt.insert(std::pair<int, int>(a, b));
            if (a % 3 == b % 3) mod3.insert(std::pair<int, int>(a, b));
        }
    }

    // identity: equivalence AND partial order
    CHECK(algorithms::foundation::is_equivalence(id, X));
    CHECK(algorithms::foundation::is_partial_order(id, X));
    CHECK(algorithms::foundation::is_reflexive(id, X) && algorithms::foundation::is_symmetric(id) && algorithms::foundation::is_antisymmetric(id) && algorithms::foundation::is_transitive(id));

    // ≤ : partial order, not symmetric, not irreflexive
    CHECK(algorithms::foundation::is_partial_order(le, X));
    CHECK(!algorithms::foundation::is_symmetric(le));
    CHECK(!algorithms::foundation::is_irreflexive(le));
    CHECK(algorithms::foundation::is_antisymmetric(le) && algorithms::foundation::is_transitive(le));

    // < : irreflexive, antisymmetric, transitive; NOT reflexive ⇒ not a partial order here
    CHECK(algorithms::foundation::is_irreflexive(lt));
    CHECK(algorithms::foundation::is_antisymmetric(lt) && algorithms::foundation::is_transitive(lt));
    CHECK(!algorithms::foundation::is_reflexive(lt, X));
    CHECK(!algorithms::foundation::is_partial_order(lt, X));

    // ≡ (mod 3): equivalence; its classes partition X
    CHECK(algorithms::foundation::is_equivalence(mod3, X));
    const auto classes = algorithms::foundation::equivalence_classes(mod3, X);
    S cover;
    for (const S& c : classes) {
        CHECK(!c.empty());
        for (const S& d : classes)
            CHECK((c == d) || c.is_disjoint_from(d));   // distinct classes are disjoint
        cover = cover | c;
    }
    CHECK(cover == X);                                  // classes cover X
    CHECK(classes.size() == 3);                         // residues 0,1,2 over {0..4}

    // partition_to_relation inverts equivalence_classes: the equivalence relation of the
    // mod-3 partition is exactly mod3, and classing it again reproduces the partition.
    CHECK(algorithms::foundation::partition_to_relation(classes) == mod3);
    CHECK(algorithms::foundation::equivalence_classes(algorithms::foundation::partition_to_relation(classes), X) == classes);
    // reflexive-transitive closure of < over {0..4} is exactly ≤
    CHECK(algorithms::foundation::reflexive_transitive_closure(lt, X) == le);

    // concrete image / inverse spot checks on ≤ over {0..4}
    CHECK((algorithms::foundation::image(le, S{3}) == S{3, 4}));
    CHECK(algorithms::foundation::inverse(le) == ([&] { R ge; for (int a = 0; a < N; ++a) for (int b = 0; b < N; ++b) if (a >= b) ge.insert(std::pair<int, int>(a, b)); return ge; }()));

}
