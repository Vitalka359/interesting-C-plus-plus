import subprocess
import sys
from pathlib import Path


def require(condition, message):
    if not condition:
        raise ValueError(message)


def pairs(values):
    require(len(values) % 2 == 0, "expected vertex pairs")
    return list(zip(values[::2], values[1::2]))


def canonical(labels):
    first = {}
    return [first.setdefault(label, index) for index, label in enumerate(labels)]


def check_output(task, case_input, expected, actual):
    wanted = expected.split()
    received = actual.split()
    if task == "topological_sorting" and wanted != ["-1"]:
        count, _, *edges = map(int, case_input.split())
        order = list(map(int, received))
        require(sorted(order) == list(range(1, count + 1)), "order is not a vertex permutation")
        rank = {vertex: index for index, vertex in enumerate(order)}
        require(all(rank[left] < rank[right] for left, right in pairs(edges)),
                "an edge goes backward in the order")
    elif task == "edge_biconnectivity_components":
        count, *labels = map(int, received)
        require(count == int(wanted[0]), "incorrect number of components")
        require(set(labels) == set(range(1, count + 1)), "component labels must be 1..k")
        require(canonical(labels) == canonical(wanted[1:]), "incorrect vertex partition")
    elif task == "max_sum_times_min":
        score, first, last = map(int, received)
        count, *values = map(int, case_input.split())
        require(score == int(wanted[0]), "incorrect maximum score")
        require(1 <= first <= last <= count, "witness interval is out of bounds")
        segment = values[first - 1:last]
        require(sum(segment) * min(segment) == score, "witness does not attain the reported score")
    elif task == "bipartite_matching":
        size, *reported = map(int, received)
        _, _, _, *edges = map(int, case_input.split())
        matching = pairs(reported)
        require(size == int(wanted[0]) == len(matching), "incorrect size of matching")
        require(len({left for left, _ in matching}) == len({right for _, right in matching}) == size,
                "a vertex is used twice")
        require(set(matching) <= set(pairs(edges)), "matching contains an absent edge")
    else:
        require(received == wanted, "incorrect output")


def run_case(program, task, case_input, expected):
    result = subprocess.run([program], input=case_input, capture_output=True,
                            encoding="utf-8", timeout=10)
    require(result.returncode == 0, f"exit {result.returncode}: {result.stderr[:1000]}")
    try:
        check_output(task, case_input, expected, result.stdout)
    except ValueError as error:
        raise ValueError(f"{error}\nInput:\n{case_input[:1500]}\n"
                         f"Expected:\n{expected[:1500]}\nActual:\n{result.stdout[:1500]}") from error


if __name__ == "__main__":
    _, exe, name, input_file, expected_file = sys.argv
    try:
        run_case(exe, name, Path(input_file).read_text(encoding="utf-8"),
                 Path(expected_file).read_text(encoding="utf-8"))
    except (ValueError, subprocess.TimeoutExpired) as error:
        print(f"{Path(input_file).stem}: {error}", file=sys.stderr)
        sys.exit(1)
