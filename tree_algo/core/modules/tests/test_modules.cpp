// Unit test for the tr (tree) core, run under MSVC's Native Unit Test framework (built by
// Algorithms.slnx, unit_tests folder). It `import`s the C++20 modules directly. std comes from
// #includes (not `import std;`) to coexist with <CppUnitTest.h>.
#include <CppUnitTest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <memory>
#include <string>
#include <vector>

import algorithms.tree.traversal;
import algorithms.tree.bst;
import algorithms.tree.heap;
import algorithms.tree.disjoint_set;
import algorithms.tree.fenwick;
import algorithms.tree.avl;
import algorithms.tree.segment_tree;
import algorithms.tree.trie;
import algorithms.tree.lca;
import algorithms.tree.layout;

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
#define CHECK(cond) Assert::IsTrue(static_cast<bool>(cond), _CRT_WIDE(#cond))

namespace algorithms::tree {

using V = std::vector<int>;

TEST_CLASS(TreeTests) {
public:
    TEST_METHOD(Traversal) {
        //         4
        //       /   \
        //      2     6
        //     / \   / \
        //    1   3 5   7
        using N = node<int>;
        auto root = std::make_unique<N>(4);
        root->left = std::make_unique<N>(2);
        root->right = std::make_unique<N>(6);
        root->left->left = std::make_unique<N>(1);
        root->left->right = std::make_unique<N>(3);
        root->right->left = std::make_unique<N>(5);
        root->right->right = std::make_unique<N>(7);

        CHECK((preorder(root.get())   == V{4, 2, 1, 3, 6, 5, 7}));
        CHECK((inorder(root.get())    == V{1, 2, 3, 4, 5, 6, 7}));
        CHECK((postorder(root.get())  == V{1, 3, 2, 5, 7, 6, 4}));
        CHECK((level_order(root.get()) == V{4, 2, 6, 1, 3, 5, 7}));
        CHECK(inorder<int>(nullptr).empty());
    }

    TEST_METHOD(Bst) {
        bst<int> t;
        for (int v : {5, 3, 8, 1, 4, 7, 9, 2, 3}) t.insert(v);   // 3 twice → dedup
        CHECK((t.inorder() == V{1, 2, 3, 4, 5, 7, 8, 9}));       // sorted, unique
        CHECK(t.contains(7));
        CHECK(!t.contains(6));

        t.erase(3);                                              // erase an internal node
        CHECK(!t.contains(3));
        CHECK((t.inorder() == V{1, 2, 4, 5, 7, 8, 9}));          // still sorted
        t.erase(100);                                            // erasing absent is a no-op
        CHECK((t.inorder() == V{1, 2, 4, 5, 7, 8, 9}));
    }

    TEST_METHOD(Heap) {
        heap<int> h;                                             // max-heap
        CHECK(h.empty());
        const V in{5, 3, 8, 1, 9, 2, 7, 9};
        for (int v : in) h.push(v);
        CHECK(h.size() == in.size());
        CHECK(h.top() == 9);

        V out;
        while (!h.empty()) { out.push_back(h.top()); h.pop(); }
        V desc = in;
        std::sort(desc.begin(), desc.end(), std::greater<int>());
        CHECK(out == desc);                                      // pops in descending order
    }

    TEST_METHOD(DisjointSet) {
        dsu d(6);
        CHECK(d.count() == 6);
        CHECK(d.unite(0, 1));
        CHECK(d.unite(1, 2));
        CHECK(d.unite(3, 4));
        CHECK(!d.unite(0, 2));                                   // already together
        CHECK(d.connected(0, 2));
        CHECK(!d.connected(0, 3));
        CHECK(!d.connected(5, 0));
        CHECK(d.count() == 3);                                   // {0,1,2} {3,4} {5}
    }

    TEST_METHOD(Fenwick) {
        constexpr std::size_t n = 12;
        fenwick f(n);
        std::vector<long long> a(n, 0);
        const int deltas[][2] = {{0, 5}, {3, 2}, {7, 9}, {3, -1}, {11, 4}, {5, 6}};
        for (auto& dxy : deltas) { f.add(static_cast<std::size_t>(dxy[0]), dxy[1]); a[static_cast<std::size_t>(dxy[0])] += dxy[1]; }

        for (std::size_t i = 0; i < n; ++i) {                    // prefix sums match brute force
            long long want = 0;
            for (std::size_t j = 0; j <= i; ++j) want += a[j];
            CHECK(f.prefix_sum(i) == want);
        }
        for (std::size_t l = 0; l < n; ++l)                      // range sums too
            for (std::size_t r = l; r < n; ++r) {
                long long want = 0;
                for (std::size_t j = l; j <= r; ++j) want += a[j];
                CHECK(f.range_sum(l, r) == want);
            }
    }

    TEST_METHOD(Avl) {
        avl<int> t;
        for (int v = 1; v <= 1000; ++v) t.insert(v);        // ascending: worst case for a plain BST
        V asc(1000);
        for (int i = 0; i < 1000; ++i) asc[static_cast<std::size_t>(i)] = i + 1;
        CHECK(t.inorder() == asc);                           // sorted
        CHECK(t.contains(500));
        CHECK(!t.contains(0));
        // AVL stays balanced: height <= 1.4405 * log2(n+2)
        CHECK(t.height() <= static_cast<int>(1.4405 * std::log2(1002.0)) + 1);

        for (int v = 1; v <= 1000; v += 2) t.erase(v);       // drop the odds
        V evens;
        for (int v = 2; v <= 1000; v += 2) evens.push_back(v);
        CHECK(t.inorder() == evens);
        CHECK(!t.contains(7));
        CHECK(t.height() <= static_cast<int>(1.4405 * std::log2(502.0)) + 1);
    }

    TEST_METHOD(SegmentTree) {
        std::vector<long long> a{5, 3, 8, 1, 9, 2, 7, 4};
        auto bruteSum = [&](std::size_t l, std::size_t r) { long long s = 0; for (auto i = l; i <= r; ++i) s += a[i]; return s; };
        segment_tree<long long> sum(a);                      // default std::plus, identity 0
        for (std::size_t l = 0; l < a.size(); ++l)
            for (std::size_t r = l; r < a.size(); ++r) CHECK(sum.query(l, r) == bruteSum(l, r));
        sum.update(3, 100); a[3] = 100;
        for (std::size_t l = 0; l < a.size(); ++l)
            for (std::size_t r = l; r < a.size(); ++r) CHECK(sum.query(l, r) == bruteSum(l, r));

        struct Min { long long operator()(long long x, long long y) const { return x < y ? x : y; } };
        const long long INF = std::numeric_limits<long long>::max();
        segment_tree<long long, Min> mn(a, INF, Min{});
        auto bruteMin = [&](std::size_t l, std::size_t r) { long long m = INF; for (auto i = l; i <= r; ++i) m = std::min(m, a[i]); return m; };
        for (std::size_t l = 0; l < a.size(); ++l)
            for (std::size_t r = l; r < a.size(); ++r) CHECK(mn.query(l, r) == bruteMin(l, r));
    }

    TEST_METHOD(Trie) {
        trie t;
        for (const char* w : {"cat", "car", "card", "dog"}) t.insert(w);
        CHECK(t.size() == 4);
        CHECK(t.contains("car"));
        CHECK(!t.contains("ca"));                            // a prefix, not a word
        CHECK(!t.contains("doge"));
        CHECK(t.starts_with("ca"));
        CHECK(t.starts_with("card"));
        CHECK(!t.starts_with("dox"));
        t.insert("car");                                     // duplicate: no-op
        CHECK(t.size() == 4);

        // layout(): root first, one node per distinct prefix, word flags and parent links sane.
        const auto L = t.layout();
        CHECK(L.size() == 9);                                 // root + c,a,r,d,t + d,o,g
        CHECK(L[0].parent == -1);                             // root
        CHECK(L[0].depth == 0);
        std::size_t words = 0, roots = 0;
        for (std::size_t i = 0; i < L.size(); ++i) {
            if (L[i].parent == -1) ++roots;
            else CHECK(L[i].parent >= 0 && L[i].parent < static_cast<int>(L.size()));
            if (L[i].parent >= 0)
                CHECK(L[static_cast<std::size_t>(L[i].parent)].depth == L[i].depth - 1);
            if (L[i].word) ++words;
        }
        CHECK(roots == 1);
        CHECK(words == 4);                                    // one end-flag per distinct word
    }

    TEST_METHOD(Lca) {
        //        0
        //       / \
        //      1   2
        //     / \   \
        //    3   4   5
        //             \
        //              6
        const std::vector<int> parent{0, 0, 0, 1, 1, 2, 5};  // parent[0] = 0 → root
        lca L(parent);
        CHECK(L.depth(0) == 0);
        CHECK(L.depth(3) == 2);
        CHECK(L.depth(6) == 3);
        CHECK(L.query(3, 4) == 1);                            // common parent
        CHECK(L.query(3, 5) == 0);                            // across the root
        CHECK(L.query(5, 6) == 5);                            // ancestor
        CHECK(L.query(4, 6) == 0);
        CHECK(L.query(6, 6) == 6);                            // self
        CHECK(L.query(1, 3) == 1);
    }

    TEST_METHOD(Layout) {
        bst<int> t;
        for (int v : {5, 3, 8, 1, 4, 7, 9, 2}) t.insert(v);
        const auto L = t.layout();
        CHECK(L.size() == 8);

        // Exactly one root, and it is the first value inserted (5).
        int roots = 0, rootVal = -1;
        for (const auto& n : L)
            if (n.parent == -1) { ++roots; rootVal = n.value; }
        CHECK(roots == 1);
        CHECK(rootVal == 5);

        // In-order ranks are a permutation of 0..n-1, and ascending rank == ascending value.
        std::vector<int> byIndex(L.size(), -1);
        for (const auto& n : L) {
            CHECK(n.index >= 0 && n.index < static_cast<int>(L.size()));
            byIndex[static_cast<std::size_t>(n.index)] = n.value;
        }
        for (std::size_t i = 1; i < byIndex.size(); ++i)
            CHECK(byIndex[i - 1] < byIndex[i]);                  // sorted by in-order rank

        // Every non-root's parent rank refers to a real node; root sits at depth 0.
        for (const auto& n : L) {
            if (n.parent == -1) CHECK(n.depth == 0);
            else CHECK(n.parent >= 0 && n.parent < static_cast<int>(L.size()));
        }

        // Empty tree → empty layout.
        bst<int> e;
        CHECK(e.layout().empty());
    }
};

}  // namespace algorithms::tree
