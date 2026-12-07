# Exercise catalog

Every target is a standalone program. It reads standard input and emits the answer on standard output. The [test pack](../tests/README.md) includes sample and edge-case files for every target.

| Topic | Target | Task | Cases |
| --- | --- | --- | --- |
| Graphs | `topological_sorting` | Find a valid order or report a cycle | [Fixtures](../tests/fixtures/topological_sorting/) |
| Graphs | `bridges` | Find edges whose removal disconnects a component | [Fixtures](../tests/fixtures/bridges/) |
| Graphs | `articulation_points` | Find vertices whose removal increases the component count | [Fixtures](../tests/fixtures/articulation_points/) |
| Graphs | `graph_condensation` | Count distinct edges between strongly connected components | [Fixtures](../tests/fixtures/graph_condensation/) |
| Graphs | `edge_biconnectivity_components` | Partition vertices after deleting all bridges | [Fixtures](../tests/fixtures/edge_biconnectivity_components/) |
| Graphs | `bipartite_matching` | Find a maximum matching and print its pairs | [Fixtures](../tests/fixtures/bipartite_matching/) |
| Arrays | `rmq` | Point assignment and range minimum | [Fixtures](../tests/fixtures/rmq/) |
| Arrays | `rsq` | Point assignment and range sum | [Fixtures](../tests/fixtures/rsq/) |
| Arrays | `alternating_sum` | Point assignment and alternating range sum | [Fixtures](../tests/fixtures/alternating_sum/) |
| Arrays | `max_sum_times_min` | Maximize sum times minimum over a contiguous range | [Fixtures](../tests/fixtures/max_sum_times_min/) |
| Strings | `plate_dfa` | Recognize a fixed plate-shaped ASCII language | [Fixtures](../tests/fixtures/plate_dfa/) |
| Sorting | `sort_array` | Compare three hand-written sorting algorithms against the same contract | [Fixtures](../tests/fixtures/sort_array/) |

Original statements are available in Russian for [graphs](graphs/TASKS.md) and [arrays](arrays/TASKS.md).

## Additional input formats

- **Bipartite matching.** Read `left_count right_count edge_count` and then `edge_count` pairs of one-based vertex IDs. Print the maximum cardinality followed by one pair per line. Parallel edges are allowed. The recursive Kuhn implementation is intended for practice graphs with up to 2,000 vertices per side.
- **Plate DFA.** Read one line and print `ACCEPT` or `REJECT`. The toy pattern is two letters, three ASCII digits and one letter. Allowed letters are `ABEKMHOPCTXY`. Case and spaces are significant.
- **Sorting.** Read `quick`, `merge` or `selection`, then the array length and that many signed 32-bit integers. Print the values in nondecreasing order. Length zero prints an empty line. Quick and selection sort have quadratic worst-case time.

## Run an exercise

```sh
cmake --build --preset dev --target bridges
./build/dev/exercises/bridges < tests/fixtures/bridges/sample.in
```

For a Visual Studio build, the executable is in `build/msvc/exercises/Debug/`. In PowerShell, use `Get-Content tests/fixtures/bridges/sample.in | .\build\msvc\exercises\Debug\bridges.exe`.
