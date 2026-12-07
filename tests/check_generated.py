import random
import re
import subprocess
import sys

from run_case import run_case


def components(count, edges, deleted_vertex=-1, deleted_edges=()):
    labels = [0] * count
    groups = 0
    for root in range(count):
        if labels[root] or root == deleted_vertex:
            continue
        groups += 1
        pending = [root]
        labels[root] = groups
        for vertex in pending:
            for index, (left, right) in enumerate(edges):
                if index in deleted_edges:
                    continue
                if right == vertex:
                    left, right = right, left
                if left == vertex and right != deleted_vertex and not labels[right]:
                    labels[right] = groups
                    pending.append(right)
    return groups, labels


def reachability(count, edges):
    reachable = [[False] * count for _ in range(count)]
    for left, right in edges:
        reachable[left][right] = True
    for middle in range(count):
        for left in range(count):
            for right in range(count):
                reachable[left][right] |= reachable[left][middle] and reachable[middle][right]
    return reachable


def matching_size(edges, left_count):
    def search(left, used):
        if left == left_count:
            return 0
        best = search(left + 1, used)
        for candidate, right in edges:
            if candidate == left and right not in used:
                best = max(best, 1 + search(left + 1, used | {right}))
        return best

    return search(0, set())


def graph_cases(task, rng):
    for index in range(12):
        count = rng.randint(1, 7)
        right_count = rng.randint(1, 6)
        limit = right_count if task == "bipartite_matching" else count
        edges = [(rng.randrange(count), rng.randrange(limit)) for _ in range(rng.randrange(16))]
        if task == "topological_sorting" and index % 2 == 0:
            edges = [(left, right) for left, right in edges if left < right]
        header = [count, len(edges)]
        if task == "bipartite_matching":
            header.insert(1, right_count)
            expected = [matching_size(edges, count)]
        elif task in {"topological_sorting", "graph_condensation"}:
            reachable = reachability(count, edges)
            if task == "topological_sorting":
                expected = [-1] if any(reachable[v][v] for v in range(count)) else [1]
            else:
                labels = [
                    min(other for other in range(count)
                        if vertex == other or reachable[vertex][other] and reachable[other][vertex])
                    for vertex in range(count)
                ]
                expected = [len({(labels[left], labels[right]) for left, right in edges
                                 if labels[left] != labels[right]})]
        else:
            initial, _ = components(count, edges)
            bridges = [idx for idx in range(len(edges))
                       if components(count, edges, deleted_edges=(idx,))[0] > initial]
            if task == "bridges":
                expected = [len(bridges)] + [idx + 1 for idx in bridges]
            elif task == "articulation_points":
                cut = [v + 1 for v in range(count) if components(count, edges, v)[0] > initial]
                expected = [len(cut)] + cut
            else:
                groups, labels = components(count, edges, deleted_edges=bridges)
                expected = [groups] + labels
        case_input = " ".join(map(str, header)) + "\n"
        case_input += "".join(f"{left + 1} {right + 1}\n" for left, right in edges)
        yield case_input, " ".join(map(str, expected))


def range_cases(task, rng):
    size = 37
    limit = {"rmq": 10**9, "rsq": 10**15, "alternating_sum": 10**4}[task]
    lower = 0 if task == "alternating_sum" else -limit
    values = [rng.randint(lower, limit) for _ in range(size)]
    lines = [str(size), " ".join(map(str, values))]
    operations = 280
    if task == "alternating_sum":
        lines.append(str(operations))
    expected = []
    set_op, query_op = {"rmq": ("set", "min"), "rsq": ("set", "sum"),
                        "alternating_sum": ("0", "1")}[task]
    for turn in range(operations):
        first = rng.randrange(size)
        if turn % 3 == 0:
            value = rng.randint(max(lower, 1) if lower == 0 else lower, limit)
            values[first] = value
            lines.append(f"{set_op} {first + 1} {value}")
        else:
            last = rng.randrange(first, size)
            segment = values[first:last + 1]
            if task == "rmq":
                expected.append(min(segment))
            elif task == "rsq":
                expected.append(sum(segment))
            else:
                expected.append(sum(segment[::2]) - sum(segment[1::2]))
            lines.append(f"{query_op} {first + 1} {last + 1}")
    yield "\n".join(lines) + "\n", " ".join(map(str, expected))


def max_cases(rng):
    for _ in range(16):
        values = [rng.randrange(10) for _ in range(rng.randint(1, 14))]
        slices = (values[start:end] for start in range(len(values))
                  for end in range(start + 1, len(values) + 1))
        score = max(sum(segment) * min(segment) for segment in slices)
        yield f"{len(values)}\n{' '.join(map(str, values))}\n", str(score)


def plate_cases(rng):
    letters = "ABEKMHOPCTXY"
    digits = "0123456789"
    pattern = re.compile(f"[{letters}]{{2}}[0-9]{{3}}[{letters}]")
    for index in range(12):
        plate = "".join(rng.choice(alphabet) for alphabet in [letters] * 2 + [digits] * 3 + [letters])
        if index % 2:
            position = rng.randrange(len(plate) + 1)
            plate = plate[:position] + rng.choice("z0B9 ") + plate[position:]
        yield plate + "\n", "ACCEPT" if pattern.fullmatch(plate) else "REJECT"


def sort_cases(rng):
    for method in ("quick", "merge", "selection"):
        for size in (1, 24, 97):
            values = [rng.randint(-30, 30) for _ in range(size)]
            yield (f"{method} {size}\n{' '.join(map(str, values))}\n",
                   " ".join(map(str, sorted(values))))


if __name__ == "__main__":
    _, exe, task = sys.argv
    generator = random.Random(2026)
    if task in {"rmq", "rsq", "alternating_sum"}:
        cases = range_cases(task, generator)
    elif task == "max_sum_times_min":
        cases = max_cases(generator)
    elif task == "plate_dfa":
        cases = plate_cases(generator)
    elif task == "sort_array":
        cases = sort_cases(generator)
    else:
        cases = graph_cases(task, generator)
    for case_number, (case_input, expected) in enumerate(cases, 1):
        try:
            run_case(exe, task, case_input, expected)
        except (ValueError, subprocess.TimeoutExpired) as error:
            print(f"{task}, seed 2026, case {case_number}: {error}", file=sys.stderr)
            sys.exit(1)
