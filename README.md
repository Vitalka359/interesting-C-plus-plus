![Graph Algorithms Lab. A C++ portfolio on routes, connectivity, spanning forests and flow.](docs/assets/cover.svg)

# Graph Algorithms Lab

A C++17 portfolio project that turns graph problems into a reusable library, runnable examples, and testable command-line solutions. Find a route, detect a single point of failure, schedule dependencies, or compute a network’s maximum throughput.

[Русская версия](README.ru.md) · [Build and test](#build-and-test) · [Algorithm reference](docs/algorithms.md) · [Repository audit](docs/audit.md) · [CI runs](https://github.com/Vitalka359/interesting-C-plus-plus/actions/workflows/ci.yml)

## Find a route

![Dijkstra’s shortest route from A through C, B and D to E has total cost 7.](docs/assets/shortest-path.svg)

The direct edge from A to B costs 7. Reaching B through C costs 3, which brings the full route to E down to 7. The demo reconstructs that route from the predecessor table.

```text
Shortest route: A -> C -> B -> D -> E (cost 7)
```

See the [runnable example](examples/graph_demo.cpp) and the [step-by-step trace](docs/algorithms.md#worked-example).

## What’s inside

| Problem | Implementations |
| --- | --- |
| Search and reachability | BFS with hop counts and paths, iterative DFS preorder |
| Weighted routing | Dijkstra, Bellman–Ford with reachable negative-cycle propagation |
| Directed structure | Kahn’s topological sort with cycle detection, Kosaraju SCCs and the condensation DAG |
| Failure analysis | Bridges, articulation points, and components after removing bridges |
| Minimum-cost networks | Kruskal’s minimum spanning forest with a disjoint-set union |
| Network throughput | Edmonds–Karp maximum flow and the source side of a minimum cut |

![A bridge between two triangles. Removing edge 3–4 splits the graph, and vertices 3 and 4 are articulation points.](docs/assets/bridge.svg)

The public interface is in [`include/graph_lab/graph.hpp`](include/graph_lab/graph.hpp). An adjacency list keeps stable insertion-order edge IDs, so parallel edges remain distinguishable. Graph storage uses zero-based vertex IDs. The five original [judge programs](Trees/TASKS.md) keep their one-based input and output.

## Build and test

Requires CMake 3.25+ and a C++17 compiler. There are no third-party C++ dependencies.

**Linux or macOS with Ninja**

```sh
git clone https://github.com/Vitalka359/interesting-C-plus-plus.git
cd interesting-C-plus-plus
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
./build/dev/graph_demo
```

**Windows with Visual Studio 2022 and the Desktop development with C++ workload**

```powershell
cmake -S . -B build/msvc -G "Visual Studio 17 2022" -A x64
cmake --build build/msvc --config Debug
ctest --test-dir build/msvc -C Debug --output-on-failure
.\build\msvc\Debug\graph_demo.exe
```

CTest runs the library suite, the routing demonstration and all five judge applications. The suite checks a 100,000-vertex chain, seeded multigraphs against a deletion oracle, and flow values against exhaustive minimum cuts on small networks. GitHub Actions is configured for GCC, Clang with AddressSanitizer and UndefinedBehaviorSanitizer, and MSVC.

## Measure locally

Run [`graph_benchmark`](examples/graph_benchmark.cpp) from a Release build. With Ninja, use `cmake --preset release`, `cmake --build --preset release`, then `./build/release/graph_benchmark`. With Visual Studio, build with `--config Release` and run `.\build\msvc\Release\graph_benchmark.exe`. It generates a fixed graph, verifies that both algorithms agree and prints medians from seven timed runs per algorithm. Graph construction and result validation are outside the timed intervals. Results depend on the machine and compiler.

## Original collection

The repository still includes the [segment-tree exercises](segment%20tree/TASKS.md), [sorting experiments](sort_by_hands.cpp), [manual regex implementation](regex_by_hands.cpp) and [string parsing experiment](parsoch.cpp). These standalone programs sit outside the graph build. See the [audit](docs/audit.md) for the scope of the migration and remaining limitations.
