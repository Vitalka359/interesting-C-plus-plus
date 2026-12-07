# Algorithm reference

`V` is the number of vertices and `E` is the number of input edges. Space includes results and per-call working storage. The shared adjacency list takes O(V + E) storage.

| API | Graph and result | Time | Extra space |
| --- | --- | --- | --- |
| `breadth_first` | Either orientation. Hop distances and predecessors. | O(V + E) | O(V) |
| `depth_first` | Either orientation. Iterative preorder from one source. | O(V + E) | O(V) |
| `dijkstra` | Either orientation with nonnegative weights. Distances and predecessors. The heap can contain stale entries. | O(V + E log(E + 1)) | O(V + E) |
| `bellman_ford` | Either orientation with signed weights. Distances, predecessors and flags for vertices reachable from a reachable negative cycle. | O(V + VE) | O(V) |
| `topological_order` | Directed. Kahn’s queue of zero-indegree vertices. A cycle returns `std::nullopt`. | O(V + E) | O(V) |
| `condense` | Directed. Iterative Kosaraju passes, then sorted and deduplicated inter-component edges. | O(V + E log(E + 1)) | O(V + E) |
| `undirected_connectivity` | Undirected. Iterative low-link search finds bridges and articulation points. A traversal skipping bridges labels the remaining components. | O(V + E) | O(V + E) |
| `kruskal` | Undirected with signed weights. Minimum spanning forest, including isolated vertices. Union by size and path compression. | O(V + E log(E + 1)) | O(V + E) |
| `edmonds_karp` | Directed network with nonnegative capacities. BFS over residual edges yields the maximum flow and a minimum cut. | O(V + VE²) | O(V + E) |

## Input and result conventions

- Vertices range from `0` to `vertex_count() - 1`. Edge IDs start at zero and follow insertion order. An undirected edge shares its ID between both directions.
- The graph accepts parallel edges and self-loops. Low-link analysis skips the incoming **edge ID**, which leaves parallel edges available as back edges. Bridge IDs and articulation vertex IDs are returned in ascending order.
- `Paths::distance` and `path_to` use `std::nullopt` for unreachable vertices. Bellman–Ford also clears the distance and path for vertices affected by a reachable negative cycle. Consult `affected_by_negative_cycle` to distinguish the two cases. On an undirected graph, traversing a reachable negative edge in both directions forms a negative walk.
- Edge weights, capacities, distances and totals use signed 64-bit integers. An evaluated sum outside that range throws `std::overflow_error`. Out-of-range vertex IDs throw `std::out_of_range`. Invalid orientations, negative Dijkstra weights or flow capacities, and equal flow terminals throw `std::invalid_argument`.
- Component IDs are zero-based. Condensation edges are directed pairs of component IDs. The components returned for undirected graphs are the connected components after deleting all bridges.
- For maximum flow, `source_side` marks vertices reachable from the source in the final residual network. The input graph remains available for another run.

## Worked example

The [demo graph](../examples/graph_demo.cpp) starts at A. Each row lists the distance improvements made while visiting the next vertex with the smallest tentative distance.

| Visit | Improved distances from A |
| --- | --- |
| A at 0 | B = 7, C = 2 |
| C at 2 | B = 3, D = 8 |
| B at 3 | D = 5 |
| D at 5 | E = 7 |
| E at 7 | Route complete |

Following predecessors backward from E yields E, D, B, C, A. Reversing them produces the route shown in the [diagram](assets/shortest-path.svg).

## Original judge programs

The five original targets under [`exercises/graphs/`](../exercises/graphs/TASKS.md) read `n m` followed by `m` one-based vertex pairs from standard input. The following prints one bridge with input edge ID `3`.

```sh
printf '3 3\n1 2\n1 2\n2 3\n' | ./build/dev/exercises/bridges
```
