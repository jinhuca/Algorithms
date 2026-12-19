module;

// Depth-first search from a source vertex.
//
// Returns the DFS tree as a parent array (parent[src] == src). Emits trace
// steps so a visualizer can show the recursion: every vertex on the current
// call stack is "current", descendants that have returned are "settled".
//
// Uses an EXPLICIT stack rather than call recursion: the Analyzer benchmarks
// graphs with tens of thousands of vertices, where a recursive DFS can nest ~V
// deep and overflow the (1 MB on Windows) call stack, crashing the process. The
// explicit stack grows on the heap instead. Each frame remembers how far u's
// out-edges have been scanned, so descending into a child and later resuming the
// parent reproduces the recursive trace order exactly.
export module algorithms.graph.basic_algo.dfs;
import std;

import algorithms.graph.graph;
import algorithms.graph.trace;

export namespace algorithms::graph {

  template <graph_like G>
  std::vector<vertex> dfs(const G& g, vertex src, const tracer& trace = ignore) {
    std::vector<vertex> parent(g.order(), nil);
    std::vector<char> seen(g.order(), 0);   // 0 = unseen, 1 = on stack, 2 = finished

    struct frame { vertex u; std::size_t i; };   // vertex + next out-edge to scan
    std::vector<frame> stack;

    // Mirror the recursive descent's entry steps: discover, then visit, then push.
    auto enter = [&](vertex u) {
      seen[u] = 1;
      trace({evt::discover_vertex, u});
      trace({evt::visit_vertex, u});
      stack.push_back({u, 0});
    };

    parent[src] = src;
    enter(src);
    while(!stack.empty()) {
      const vertex u = stack.back().u;
      const auto& edges = g.out(u);
      if(stack.back().i < edges.size()) {
        const auto& e = edges[stack.back().i];
        ++stack.back().i;                   // advance BEFORE enter() (it may realloc `stack`)
        trace({evt::examine_edge, u, e.to});
        if(seen[e.to] == 0) {
          parent[e.to] = u;
          trace({evt::tree_edge, u, e.to});
          enter(e.to);                      // "recurse": resumes u when this subtree finishes
        }
        else {
          trace({evt::skip_edge, u, e.to});   // back / cross / forward edge
        }
      }
      else {                                // all of u's edges scanned — u is done
        seen[u] = 2;
        trace({evt::finish_vertex, u});
        stack.pop_back();
      }
    }
    return parent;
  }

}  // namespace algorithms::graph
