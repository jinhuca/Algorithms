// Unit test for the cb (combinatorics) core, run under MSVC's Native Unit Test framework
// (built by Algorithms.slnx, unit_tests folder). It `import`s the C++20 modules directly, so
// it exercises the real module build. std comes from #includes (not `import std;`) to coexist
// with <CppUnitTest.h>. Checks the counting formulas against each other and against the actual
// enumerations produced by the permutation / combination generators.
#include <CppUnitTest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <set>
#include <vector>

import algorithms.combinatorics.enumeration.counting;
import algorithms.combinatorics.enumeration.stirling;
import algorithms.combinatorics.enumeration.partitions;
import algorithms.combinatorics.enumeration.ranking;
import algorithms.combinatorics.generation.permutations;
import algorithms.combinatorics.generation.combinations;
import algorithms.combinatorics.generation.partitions;
import algorithms.combinatorics.generation.set_partitions;
import algorithms.combinatorics.generation.gray_code;
import algorithms.combinatorics.generation.derangements;
import algorithms.combinatorics.generation.compositions;
import algorithms.combinatorics.search.find;
import algorithms.combinatorics.search.backtracking;
import algorithms.combinatorics.search.exact_cover;

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
#define CHECK(cond) Assert::IsTrue(static_cast<bool>(cond), _CRT_WIDE(#cond))

namespace algorithms::combinatorics {

using V = std::vector<int>;

// distinct count of a list of vectors
static std::size_t distinct(const std::vector<V>& xs) {
    return std::set<V>(xs.begin(), xs.end()).size();
}

// Subfactorial !n (derangement count): !0=1, !1=0, !n=(n-1)(!(n-1)+!(n-2)).
static count subfactorial(unsigned n) {
    if (n == 0) return 1;
    count a = 1, b = 0;                 // !0, !1
    for (unsigned i = 2; i <= n; ++i) { const count c = (i - 1) * (a + b); a = b; b = c; }
    return (n == 1) ? 0 : b;
}

TEST_CLASS(CombinatoricsTests) {
public:
    TEST_METHOD(Counting) {
        // factorials
        CHECK(factorial(0) == 1);
        CHECK(factorial(5) == 120);
        CHECK(factorial(10) == 3628800ull);
        CHECK(factorial(20) == 2432902008176640000ull);   // largest that fits in u64

        // P(n,k) = n!/(n-k)!
        CHECK(permutations(5, 0) == 1);
        CHECK(permutations(5, 2) == 20);
        CHECK(permutations(5, 5) == factorial(5));
        CHECK(permutations(5, 2) == factorial(5) / factorial(3));
        CHECK(permutations(5, 6) == 0);                     // k > n

        // C(n,k): edges, symmetry, Pascal's rule, row sum = 2^n
        CHECK(combinations(5, 0) == 1);
        CHECK(combinations(5, 5) == 1);
        CHECK(combinations(5, 2) == 10);
        CHECK(combinations(5, 6) == 0);
        for (unsigned n = 0; n <= 20; ++n) {
            count row = 0;
            for (unsigned k = 0; k <= n; ++k) {
                CHECK(combinations(n, k) == combinations(n, n - k));          // symmetry
                if (n > 0 && k > 0)
                    CHECK(combinations(n, k) == combinations(n - 1, k - 1) + combinations(n - 1, k));  // Pascal
                row += combinations(n, k);
            }
            CHECK(row == (count{1} << n));                                     // Σ_k C(n,k) = 2^n
        }

        // multisets and Catalan numbers
        CHECK(combinations_with_repetition(3, 2) == 6);     // C(4,2)
        CHECK(combinations_with_repetition(5, 3) == combinations(7, 3));
        const count cat[] = {1, 1, 2, 5, 14, 42, 132, 429};
        for (unsigned n = 0; n < 8; ++n) CHECK(catalan(n) == cat[n]);
    }

    TEST_METHOD(Permutations) {
        const V seq{1, 2, 3, 4};
        const auto all = all_permutations(seq);

        CHECK(all.size() == factorial(4));                  // n! of them
        CHECK(distinct(all) == all.size());                 // all distinct
        for (const V& p : all) {                            // each is a permutation of seq
            V s = p;
            std::sort(s.begin(), s.end());
            CHECK(s == seq);
        }
        CHECK(all.front() == V({1, 2, 3, 4}));              // lexicographic: ascending first
        CHECK(all.back() == V({4, 3, 2, 1}));               //                descending last

        CHECK(all_permutations(V{}).size() == 1);           // the empty permutation

        // k-permutations: P(n,k) ordered length-k arrangements
        const auto kp = all_k_permutations(seq, 2);
        CHECK(kp.size() == permutations(4, 2));             // = 12
        CHECK(distinct(kp) == kp.size());
        for (const V& p : kp) {
            CHECK(p.size() == 2);
            for (int x : p) CHECK(std::find(seq.begin(), seq.end(), x) != seq.end());
        }
        CHECK(all_k_permutations(seq, 0).size() == 1);      // one empty arrangement
    }

    TEST_METHOD(Combinations) {
        const V seq{1, 2, 3, 4, 5};
        const std::set<int> universe(seq.begin(), seq.end());

        const auto c2 = all_combinations(seq, 2);
        CHECK(c2.size() == combinations(5, 2));             // = 10
        CHECK(distinct(c2) == c2.size());
        for (const V& c : c2) {
            CHECK(c.size() == 2);
            CHECK(std::is_sorted(c.begin(), c.end()));
            for (int x : c) CHECK(universe.count(x) == 1);  // a subset of seq
        }
        CHECK(all_combinations(seq, 0).size() == 1);        // the empty subset
        CHECK(all_combinations(seq, 5).size() == 1);        // the full subset

        // Σ_k C(n,k) = 2^n: every subset appears exactly once across all k
        std::size_t total = 0;
        for (std::size_t k = 0; k <= seq.size(); ++k) total += all_combinations(seq, k).size();
        CHECK(total == (std::size_t{1} << seq.size()));     // = 32

        // combinations with repetition: C(n+k-1, k) nondecreasing k-multisets
        const auto r = all_combinations_with_repetition(V{1, 2, 3}, 2);
        CHECK(r.size() == combinations_with_repetition(3, 2));   // = 6
        for (const V& c : r) {
            CHECK(c.size() == 2);
            CHECK(std::is_sorted(c.begin(), c.end()));
        }
    }

    TEST_METHOD(SetPartitionGen) {
        for (unsigned n = 0; n <= 7; ++n) {
            const auto parts = all_set_partitions(n);
            CHECK(static_cast<count>(parts.size()) == bell(n));   // Bell(n) set partitions
            std::set<std::vector<V>> seen;
            V universe(n);
            for (unsigned i = 0; i < n; ++i) universe[i] = static_cast<int>(i);
            for (const auto& part : parts) {
                V cover;
                for (const V& block : part) {
                    CHECK(!block.empty());
                    CHECK(std::is_sorted(block.begin(), block.end()));
                    for (int e : block) cover.push_back(e);
                }
                std::sort(cover.begin(), cover.end());
                CHECK(cover == universe);                          // blocks are disjoint & cover {0..n-1}
                seen.insert(part);
            }
            CHECK(seen.size() == parts.size());                    // all distinct
        }
    }

    TEST_METHOD(GrayCode) {
        for (unsigned n = 0; n <= 6; ++n) {
            const auto subs = all_gray_subsets(n);
            CHECK(subs.size() == (std::size_t{1} << n));           // 2^n subsets
            CHECK(distinct(subs) == subs.size());                  // every subset exactly once
            for (std::size_t i = 1; i < subs.size(); ++i) {        // consecutive differ by one element
                const std::set<int> a(subs[i - 1].begin(), subs[i - 1].end());
                const std::set<int> b(subs[i].begin(), subs[i].end());
                std::size_t diff = 0;
                for (int x : a) if (!b.count(x)) ++diff;
                for (int x : b) if (!a.count(x)) ++diff;
                CHECK(diff == 1);
            }
        }
    }

    TEST_METHOD(Derangements) {
        for (unsigned n = 0; n <= 7; ++n) {
            const auto ds = all_derangements(n);
            CHECK(static_cast<count>(ds.size()) == subfactorial(n));
            CHECK(distinct(ds) == ds.size());
            for (const V& p : ds) {
                CHECK(p.size() == n);
                V s = p;
                std::sort(s.begin(), s.end());
                for (unsigned i = 0; i < n; ++i) {
                    CHECK(s[i] == static_cast<int>(i));            // a permutation of {0..n-1}
                    CHECK(p[i] != static_cast<int>(i));            // with no fixed point
                }
            }
        }
    }

    TEST_METHOD(Compositions) {
        for (unsigned n = 0; n <= 9; ++n) {
            const auto cs = all_compositions(n);
            const std::size_t expected = (n == 0) ? 1 : (std::size_t{1} << (n - 1));
            CHECK(cs.size() == expected);                          // 2^(n-1)
            CHECK(distinct(cs) == cs.size());
            for (const V& c : cs) {
                int sum = 0;
                for (int x : c) { CHECK(x >= 1); sum += x; }
                CHECK(sum == static_cast<int>(n));
            }
        }
    }

    TEST_METHOD(Partitions) {
        // p(n) small values
        const count p[] = {1, 1, 2, 3, 5, 7, 11, 15, 22, 30, 42};
        for (unsigned n = 0; n < 11; ++n) CHECK(partition_count(n) == p[n]);

        for (unsigned n = 0; n <= 14; ++n) {
            // the generator produces exactly p(n) partitions
            const auto all = all_partitions(n);
            CHECK(all.size() == partition_count(n));

            count byParts = 0;                       // Σ_k p(n,k) = p(n)
            for (unsigned k = 0; k <= n; ++k) byParts += partitions_into(n, k);
            CHECK(byParts == partition_count(n));

            for (const V& part : all) {              // each: sums to n, nonincreasing, parts >= 1
                int sum = 0;
                for (int x : part) { CHECK(x >= 1); sum += x; }
                CHECK(sum == static_cast<int>(n));
                CHECK(std::is_sorted(part.rbegin(), part.rend()));   // nonincreasing
                // the exact-k-parts count matches how many generated partitions have that size
                std::size_t withSize = 0;
                for (const V& q : all) if (q.size() == part.size()) ++withSize;
                CHECK(partitions_into(n, static_cast<unsigned>(part.size())) == withSize);
            }
        }
        CHECK(partitions_into(7, 1) == 1);           // {7}
        CHECK(partitions_into(7, 7) == 1);           // 1+1+...+1
    }

    TEST_METHOD(SetPartitions) {
        // Stirling second kind edges + a known value
        CHECK(stirling_second(0, 0) == 1);
        CHECK(stirling_second(4, 2) == 7);
        for (unsigned n = 1; n <= 12; ++n) {
            CHECK(stirling_second(n, 1) == 1);
            CHECK(stirling_second(n, n) == 1);
            count s = 0;                             // Σ_k S(n,k) = B(n)
            for (unsigned k = 0; k <= n; ++k) s += stirling_second(n, k);
            CHECK(s == bell(n));
        }

        // Bell numbers
        const count b[] = {1, 1, 2, 5, 15, 52, 203, 877, 4140, 21147, 115975};
        for (unsigned n = 0; n < 11; ++n) CHECK(bell(n) == b[n]);

        // Stirling first kind: Σ_k c(n,k) = n!,  c(n,n) = 1,  c(n,1) = (n-1)!
        for (unsigned n = 1; n <= 12; ++n) {
            count s = 0;
            for (unsigned k = 0; k <= n; ++k) s += stirling_first(n, k);
            CHECK(s == factorial(n));
            CHECK(stirling_first(n, n) == 1);
            CHECK(stirling_first(n, 1) == factorial(n - 1));
        }
    }

    TEST_METHOD(Search) {
        const V seq{1, 2, 3, 4, 5};

        // find_combination: the first 2-subset whose elements sum to 7 → {2,5} (increasing order)
        auto c = find_combination(seq, 2, [](const V& x) { return x[0] + x[1] == 7; });
        CHECK(c.has_value());
        CHECK(std::accumulate(c->begin(), c->end(), 0) == 7);
        CHECK(c->size() == 2);
        // no 2-subset of {1..5} sums to 20
        CHECK(!find_combination(seq, 2, [](const V& x) { return x[0] + x[1] == 20; }).has_value());

        // find_permutation: an always-true predicate returns the lexicographically first
        auto p = find_permutation(seq, [](const V&) { return true; });
        CHECK(p.has_value());
        CHECK(*p == V({1, 2, 3, 4, 5}));
        CHECK(!find_permutation(seq, [](const V&) { return false; }).has_value());

        // find_subset: some subset (any size) summing to 9 exists; the result does sum to 9
        auto s = find_subset(seq, [](const V& x) {
            return std::accumulate(x.begin(), x.end(), 0) == 9;
        });
        CHECK(s.has_value());
        CHECK(std::accumulate(s->begin(), s->end(), 0) == 9);

        // subset_sum: reachable target returns indices that sum to it; impossible → nullopt
        const V weights{3, 34, 4, 12, 5, 2};
        auto idx = subset_sum(weights, 9);     // 4 + 3 + 2, or 5 + 4, etc.
        CHECK(idx.has_value());
        int total = 0;
        for (std::size_t i : *idx) total += weights[i];
        CHECK(total == 9);
        CHECK(!subset_sum(weights, 1).has_value());      // nothing sums to 1
        CHECK(subset_sum(weights, 0).has_value());       // empty subset sums to 0
    }

    TEST_METHOD(Backtracking) {
        // find_partition: first partition of 6 into exactly 2 parts exists, sums to 6, size 2
        auto fp = find_partition(6, [](const V& p) { return p.size() == 2; });
        CHECK(fp.has_value());
        CHECK(fp->size() == 2);
        CHECK(std::accumulate(fp->begin(), fp->end(), 0) == 6);
        CHECK(!find_partition(6, [](const V&) { return false; }).has_value());

        // n-queens: none for n = 2, 3; solutions for 1, 4, 8 — and each is a valid placement
        CHECK(!n_queens(2).has_value());
        CHECK(!n_queens(3).has_value());
        CHECK(n_queens(1).has_value());
        for (unsigned nq : {4u, 5u, 8u}) {
            auto sol = n_queens(nq);
            CHECK(sol.has_value());
            CHECK(sol->size() == nq);
            bool ok = true;
            for (std::size_t r = 0; r < sol->size(); ++r)
                for (std::size_t s = r + 1; s < sol->size(); ++s) {
                    const int cr = (*sol)[r], cs = (*sol)[s];
                    const int dr = static_cast<int>(s - r);
                    if (cr == cs || cr - cs == dr || cs - cr == dr) ok = false;  // col / diagonal clash
                }
            CHECK(ok);
        }

        // graph coloring: a triangle K3 needs 3 colors; a 4-cycle (bipartite) needs only 2.
        const std::vector<V> k3{{1, 2}, {0, 2}, {0, 1}};
        CHECK(!graph_coloring(k3, 2).has_value());
        auto c3 = graph_coloring(k3, 3);
        CHECK(c3.has_value());
        const std::vector<V> c4{{1, 3}, {0, 2}, {1, 3}, {0, 2}};   // 0-1-2-3-0
        auto two = graph_coloring(c4, 2);
        CHECK(two.has_value());
        // verify properness: no edge joins two equal colors
        for (std::size_t v = 0; v < c4.size(); ++v)
            for (int u : c4[v]) CHECK((*two)[v] != (*two)[static_cast<std::size_t>(u)]);
    }

    TEST_METHOD(ExactCover) {
        // Knuth's 7-column example has an exact cover; verify the returned rows cover each
        // column exactly once.
        const std::vector<V> m{{0, 3, 6}, {0, 3}, {3, 4, 6}, {2, 4, 5}, {1, 2, 5, 6}, {1, 6}};
        auto cover = exact_cover(7, m);
        CHECK(cover.has_value());
        std::vector<int> hits(7, 0);
        for (int ri : *cover) for (int c : m[static_cast<std::size_t>(ri)]) ++hits[static_cast<std::size_t>(c)];
        for (int h : hits) CHECK(h == 1);                 // each column covered exactly once

        // an unsatisfiable instance (column 1 is never covered)
        CHECK(!exact_cover(2, std::vector<V>{{0}, {0}}).has_value());

        // Latin squares exist for every n and are valid
        for (int n = 1; n <= 6; ++n) {
            auto ls = latin_square(n);
            CHECK(ls.has_value());
            for (int i = 0; i < n; ++i) {
                std::set<int> row, col;
                for (int j = 0; j < n; ++j) {
                    row.insert((*ls)[static_cast<std::size_t>(i)][static_cast<std::size_t>(j)]);
                    col.insert((*ls)[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)]);
                }
                CHECK(row.size() == static_cast<std::size_t>(n));   // row is a permutation of 1..n
                CHECK(col.size() == static_cast<std::size_t>(n));
            }
        }

        // a classic Sudoku: solve, then verify givens kept and every row/col/box is 1..9
        const std::vector<V> puzzle{
            {5, 3, 0, 0, 7, 0, 0, 0, 0}, {6, 0, 0, 1, 9, 5, 0, 0, 0}, {0, 9, 8, 0, 0, 0, 0, 6, 0},
            {8, 0, 0, 0, 6, 0, 0, 0, 3}, {4, 0, 0, 8, 0, 3, 0, 0, 1}, {7, 0, 0, 0, 2, 0, 0, 0, 6},
            {0, 6, 0, 0, 0, 0, 2, 8, 0}, {0, 0, 0, 4, 1, 9, 0, 0, 5}, {0, 0, 0, 0, 8, 0, 0, 7, 9}};
        auto g = sudoku(puzzle);
        CHECK(g.has_value());
        for (int r = 0; r < 9; ++r)
            for (int c = 0; c < 9; ++c)
                if (puzzle[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] != 0)
                    CHECK((*g)[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)]
                          == puzzle[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)]);
        auto nine = [](const std::set<int>& s) { return s.size() == 9 && *s.begin() == 1 && *s.rbegin() == 9; };
        for (int r = 0; r < 9; ++r) {
            std::set<int> rowS, colS;
            for (int c = 0; c < 9; ++c) {
                rowS.insert((*g)[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)]);
                colS.insert((*g)[static_cast<std::size_t>(c)][static_cast<std::size_t>(r)]);
            }
            CHECK(nine(rowS)); CHECK(nine(colS));
        }
        for (int br = 0; br < 3; ++br)
            for (int bc = 0; bc < 3; ++bc) {
                std::set<int> box;
                for (int i = 0; i < 3; ++i)
                    for (int j = 0; j < 3; ++j)
                        box.insert((*g)[static_cast<std::size_t>(br * 3 + i)][static_cast<std::size_t>(bc * 3 + j)]);
                CHECK(nine(box));
            }
    }

    TEST_METHOD(Ranking) {
        // permutations: nth_permutation walks the same lexicographic order as the generator,
        // and rank_permutation inverts it, over all 5! = 120.
        V id5{0, 1, 2, 3, 4};
        const auto perms = all_permutations(id5);
        CHECK(perms.size() == factorial(5));
        for (count r = 0; r < factorial(5); ++r) {
            const V p = nth_permutation(5, r);
            CHECK(p == perms[static_cast<std::size_t>(r)]);
            CHECK(rank_permutation(p) == r);
        }

        // combinations: nth_combination matches the generator's lex order; rank inverts, over
        // all C(6,3) = 20.
        V id6{0, 1, 2, 3, 4, 5};
        const auto combs = all_combinations(id6, 3);
        CHECK(combs.size() == combinations(6, 3));
        for (count r = 0; r < combinations(6, 3); ++r) {
            const V c = nth_combination(6, 3, r);
            CHECK(c == combs[static_cast<std::size_t>(r)]);
            CHECK(rank_combination(6, c) == r);
        }

        // subsets: index <-> characteristic vector round-trips over all 2^5 = 32.
        for (count r = 0; r < (count{1} << 5); ++r) {
            const V s = nth_subset(5, r);
            CHECK(rank_subset(s) == r);
            CHECK(std::is_sorted(s.begin(), s.end()));
        }

        // edge cases: empty structures at index 0
        CHECK(nth_permutation(0, 0).empty());
        CHECK(nth_combination(6, 0, 0).empty());
        CHECK(nth_subset(5, 0).empty());
        CHECK(rank_subset(V{}) == 0);
    }
};

}  // namespace algorithms::combinatorics
