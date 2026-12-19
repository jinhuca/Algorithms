// Unit test for the ga core, run under MSVC's Native Unit Test framework (built by
// Algorithms.slnx, unit_tests folder). Unlike the header-based core/tests/test_core.cpp
// (which the MinGW/CMake build compiles against the generated .hpp), this one `import`s the
// C++20 modules directly, so it exercises the real module build (core + family static libs
// via references). std comes from #includes (not `import std;`) to coexist with
// <CppUnitTest.h>.
#include <CppUnitTest.h>

#include <vector>

import algorithms.graph.graph;
import algorithms.graph.trace;
import algorithms.graph.basic_algo.bfs;
import algorithms.graph.basic_algo.dfs;
import algorithms.graph.short_paths.dijkstra;
import algorithms.graph.short_paths.bellman_ford;
import algorithms.graph.mst.kruskal;
import algorithms.graph.mst.prim;

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
#define CHECK(cond) Assert::IsTrue(static_cast<bool>(cond), _CRT_WIDE(#cond))

// Small weighted, undirected graph:  0 --1-- 1 --1-- 2 ,  0 --4-- 2
static algorithms::graph::graph<double> make_graph() {
    algorithms::graph::graph<double> g(3);
    g.add_edge(0, 1, 1.0);
    g.add_edge(1, 2, 1.0);
    g.add_edge(0, 2, 4.0);
    return g;
}

namespace algorithms::graph {

TEST_CLASS(GraphTests) {
public:
    TEST_METHOD(Bfs) {
        // BFS from 0 reaches every vertex; the tree roots at the source.
        const algorithms::graph::graph<double> g = make_graph();
        const std::vector<algorithms::graph::vertex> bt = algorithms::graph::bfs(g, 0);
        CHECK(bt[0] == 0);
        CHECK(bt[1] != algorithms::graph::nil);
        CHECK(bt[2] != algorithms::graph::nil);
    }
    TEST_METHOD(Dfs) {
        // DFS from 0 reaches every vertex too.
        const algorithms::graph::graph<double> g = make_graph();
        const std::vector<algorithms::graph::vertex> dt = algorithms::graph::dfs(g, 0);
        CHECK(dt[1] != algorithms::graph::nil);
        CHECK(dt[2] != algorithms::graph::nil);
    }
    TEST_METHOD(Dijkstra) {
        // Dijkstra: shortest 0->2 is 0-1-2 (cost 2), not the direct edge (cost 4).
        const algorithms::graph::graph<double> g = make_graph();
        std::vector<algorithms::graph::vertex> dpar;
        const std::vector<double> dist = algorithms::graph::dijkstra(g, 0, &dpar);
        CHECK(dist[0] == 0.0);
        CHECK(dist[1] == 1.0);
        CHECK(dist[2] == 2.0);
    }
    TEST_METHOD(BellmanFord) {
        // Bellman-Ford agrees and reports no negative cycle.
        const algorithms::graph::graph<double> g = make_graph();
        std::vector<algorithms::graph::vertex> bpar;
        bool ok = false;
        const std::vector<double> bdist = algorithms::graph::bellman_ford(g, 0, &bpar, &ok);
        CHECK(ok);
        CHECK(bdist[2] == 2.0);
    }
    TEST_METHOD(Mst) {
        // MST: tree is 0-1(1) + 1-2(1) = weight 2; the 0-2(4) edge is rejected.
        const algorithms::graph::graph<double> g = make_graph();
        CHECK(algorithms::graph::kruskal(g) == 2.0);
        CHECK(algorithms::graph::prim(g, 0) == 2.0);
    }
};

}  // namespace algorithms::graph
