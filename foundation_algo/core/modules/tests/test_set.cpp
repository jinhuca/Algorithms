// Module-based unit test for algorithms::foundation::set, built by Algorithms.slnx (unit_tests folder).
// It `import`s the C++20 module directly (via a ProjectReference to set.vcxproj), so it
// exercises the real module build rather than the generated header twin.

#include "fo_test.h"

import algorithms.foundation.set;

namespace fo_check { void set(); }

void fo_check::set() {
    const algorithms::foundation::set<int> a{1, 2, 3, 4};
    const algorithms::foundation::set<int> b{3, 4, 5, 6};

    // --- membership & cardinality ---
    CHECK(a.size() == 4);
    CHECK(a.contains(2));
    CHECK(!a.contains(9));
    CHECK(algorithms::foundation::set<int>{}.empty());

    // --- set algebra ---
    CHECK((a | b).size() == 6);                                             // union {1..6}
    { const auto i = a & b; CHECK(i.size() == 2 && i.contains(3) && i.contains(4)); }       // intersection {3,4}
    { const auto d = a - b; CHECK(d.size() == 2 && d.contains(1) && d.contains(2) && !d.contains(3)); } // difference {1,2}
    { const auto s = a ^ b; CHECK(s.size() == 4 && s.contains(1) && s.contains(6) && !s.contains(3)); } // sym diff {1,2,5,6}

    // --- relations ---
    const algorithms::foundation::set<int> sub{1, 2};
    CHECK(sub.is_subset_of(a));
    CHECK(sub.is_proper_subset_of(a));
    CHECK(a.is_superset_of(sub));
    CHECK(!a.is_subset_of(sub));
    CHECK(algorithms::foundation::set<int>({7, 8}).is_disjoint_from(algorithms::foundation::set<int>({9, 10})));
    CHECK(!a.is_disjoint_from(b));

    // --- extensional (order-independent) equality ---
    CHECK(a == algorithms::foundation::set<int>({4, 3, 2, 1}));
    CHECK(a != b);

    // --- element mutation ---
    algorithms::foundation::set<int> m;
    CHECK(m.insert(5));
    CHECK(!m.insert(5));   // already present
    CHECK(m.size() == 1);
    CHECK(m.erase(5));
    CHECK(!m.erase(5));    // already absent
    CHECK(m.empty());

    // --- compound operators ---
    algorithms::foundation::set<int> c{1, 2};
    c |= algorithms::foundation::set<int>({2, 3});
    CHECK(c.size() == 3);
    c &= algorithms::foundation::set<int>({2, 3, 4});
    CHECK(c.size() == 2 && c.contains(2) && c.contains(3));

    // --- iteration visits elements in Compare order (ascending by default) ---
    std::vector<int> out;
    for (int x : (a | b)) out.push_back(x);
    CHECK((out == std::vector<int>{1, 2, 3, 4, 5, 6}));

    // --- custom comparator (descending) ---
    const algorithms::foundation::set<int, std::greater<int>> g{1, 2, 3};
    std::vector<int> go;
    for (int x : g) go.push_back(x);
    CHECK((go == std::vector<int>{3, 2, 1}));

}
