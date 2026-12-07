# Test pack

| Location | Coverage |
| --- | --- |
| [`fixtures/`](fixtures/) | 51 named input and output pairs grouped by exercise. Includes original samples, isolated vertices, parallel edges, large sums, duplicate values and malformed plate strings. |
| [`check_generated.py`](check_generated.py) | Fixed-seed checks for all 12 exercises against direct scans, exhaustive small cases, connectivity after deletions, transitive closure, a regex or Python sorting. |
| [`run_case.py`](run_case.py) | Runs a fixture and checks output. For problems with multiple valid answers, it checks the returned order, partition, matching or interval rather than requiring the sample's exact witness. |
| [`graph_tests.cpp`](graph_tests.cpp) | Library-level checks for paths, connectivity, spanning forests and flow. |

Configure and build with the [repository instructions](../README.md#build-and-test). The full suite is `ctest --preset dev`. Use `ctest --preset dev -L '^exercise$'` for fixtures, `-L '^oracle$'` for generated checks, or `-L '^rsq$'` to run both for a single task.

To add a fixture, put matching `case-name.in` and `case-name.out` files in `fixtures/<target>/`. CMake registers the pair as an individual test. Preserve the stated output format in the expected file even where the checker accepts multiple witnesses.
