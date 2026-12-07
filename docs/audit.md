# Repository audit

The starting point was commit `b43a6c5`. It contained five graph exercise programs, segment-tree exercises, and standalone sorting and string experiments. The graph programs supported separate judge problems, each with its own entry point.

| Finding | Change |
| --- | --- |
| Windows could not check out `segment tree/max(sum*min).cpp` because its name contained an asterisk. | Renamed the [source file](../segment%20tree/max-sum-times-min.cpp). Its contents are identical. |
| Recursive traversals depended on the process stack, and some solutions used fixed-size global arrays and GNU-only headers. | The graph library uses runtime-sized containers, standard C++ headers and iterative traversals. A test exercises a chain of 100,000 vertices. |
| Low-link code identified tree edges by the parent vertex. Parallel edges could be mistaken for bridges and split a component incorrectly. | Parent edge IDs distinguish parallel edges. Tests compare results with connectivity after deleting each edge or vertex. |
| The topological solution sorted DFS finish timestamps and terminated inside traversal upon finding a cycle. | Kahn’s algorithm returns an optional order in linear time. The judge still prints `-1` for a cycle. |
| Condensation stored SCC edge endpoints as an unordered pair of IDs. | The library exposes directed SCC-to-SCC edges, with duplicates removed. |
| Traversal, weighted routing, spanning forests and flow had no reusable interface. | Added graph storage, path reconstruction, BFS, DFS, Dijkstra, Bellman–Ford, Kruskal and Edmonds–Karp. |
| The graph examples had no shared build, test harness or CI. | Added CMake presets, CTest, judge regressions, and a GitHub Actions matrix. |

## Scope and limits

- The five judge entry points and task descriptions remain available. Standalone segment-tree, sorting and string programs were reviewed for scope and build portability. Their algorithmic correctness was outside this audit and they are outside CTest.
- The library targets in-memory graphs with integer weights. Edmonds–Karp is included for a clear residual-network implementation. Large flow networks may require a faster algorithm.
- The benchmark covers one seeded positive-weight graph, reports wall-clock time, and checks distance agreement. It does not characterize arbitrary graphs or peak memory.
- The repository had no license file at the audit baseline. No license was added.
