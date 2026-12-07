# Repository audit

The starting point was commit `b43a6c5`. It contained five graph exercise programs, segment-tree exercises, and standalone sorting and string experiments. The graph programs supported separate judge problems, each with its own entry point.

| Finding | Change |
| --- | --- |
| Windows could not check out `segment tree/max(sum*min).cpp` because its name contained an asterisk. | Renamed the original file. The [current solution](../exercises/arrays/max_sum_times_min.cpp) lives with the other array exercises. |
| Recursive traversals depended on the process stack, and some solutions used fixed-size global arrays and GNU-only headers. | The graph library uses runtime-sized containers, standard C++ headers and iterative traversals. A test exercises a chain of 100,000 vertices. |
| Low-link code identified tree edges by the parent vertex. Parallel edges could be mistaken for bridges and split a component incorrectly. | Parent edge IDs distinguish parallel edges. Tests compare results with connectivity after deleting each edge or vertex. |
| The topological solution sorted DFS finish timestamps and terminated inside traversal upon finding a cycle. | Kahn’s algorithm returns an optional order in linear time. The judge still prints `-1` for a cycle. |
| Condensation stored SCC edge endpoints as an unordered pair of IDs. | The library exposes directed SCC-to-SCC edges, with duplicates removed. |
| Traversal, weighted routing, spanning forests and flow had no reusable interface. | Added graph storage, path reconstruction, BFS, DFS, Dijkstra, Bellman–Ford, Kruskal and Edmonds–Karp. |
| The graph examples had no shared build, test harness or CI. | Added CMake presets, CTest, judge regressions, and a GitHub Actions matrix. |

## Exercise pack follow-up

| Finding | Change |
| --- | --- |
| The maximum sum-times-minimum program allocated the array without reading its elements. | Read the complete array and use prefix sums with a monotone stack in O(n) time. Validate both the score and the reported interval. |
| Range sums parsed elements and updates as `int`, despite inputs up to 10¹⁸. Internal sums can also exceed the signed 64-bit limit when a requested sum fits. | Parse signed 64-bit inputs and combine subtree sums modulo 2⁶⁴. Decode the result only after querying a range whose answer fits the task contract. |
| An unrecognized DFA character left the old state active, so a malformed string could be accepted. | Reject the whole input on the first invalid transition. |
| Matching and sorting programs were interactive timing demos. | Give them deterministic standard-input and standard-output protocols. Preserve the matching exercise as Kuhn's augmenting-path algorithm and retain quick, merge, and selection sort. |
| Fixtures were embedded in a single script and several programs had no tests. | Keep reviewable files per task and add deterministic reference checks for all 12 programs. |

## Scope and limits

- The original judge task descriptions are in the [exercise catalog](../exercises/README.md). The matching, DFA, and sorting exercises use newly documented console protocols.
- The library targets in-memory graphs with integer weights. Edmonds–Karp is included for a clear residual-network implementation. Large flow networks may require a faster algorithm.
- The benchmark covers one seeded positive-weight graph, reports wall-clock time, and checks distance agreement. It does not characterize arbitrary graphs or peak memory.
- The repository had no license file at the audit baseline. No license was added.
