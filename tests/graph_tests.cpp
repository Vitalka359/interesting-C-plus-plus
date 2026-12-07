#include "graph_lab/graph.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>

namespace {

using namespace graph_lab;

void check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

template<class Exception, class Operation>
void expect_exception(Operation operation) {
    try {
        operation();
    } catch (const Exception&) {
        return;
    }
    throw std::runtime_error("expected exception was not thrown");
}

void paths() {
    Graph graph(6);
    graph.add_edge(0, 1, 7);
    graph.add_edge(0, 2, 2);
    graph.add_edge(2, 1, 1);
    graph.add_edge(1, 3, 2);
    graph.add_edge(2, 3, 6);
    graph.add_edge(3, 4, 2);
    const auto bfs = breadth_first(graph, 0);
    check(bfs.distance[4] == 3 && !bfs.distance[5], "BFS hop distance");
    check(bfs.path_to(0) == std::vector<Vertex>{0}, "path to source");
    check(depth_first(graph, 0) == std::vector<Vertex>{0, 1, 3, 4, 2}, "DFS preorder");
    const auto shortest = dijkstra(graph, 0);
    check(shortest.distance[4] == 7, "Dijkstra distance");
    check(shortest.path_to(4) == std::vector<Vertex>{0, 2, 1, 3, 4}, "Dijkstra route");
    check(!shortest.path_to(5), "unreachable path");
    check(bellman_ford(graph, 0).paths.distance == shortest.distance, "positive path agreement");
    expect_exception<std::out_of_range>([&] { (void)breadth_first(graph, 6); });
    expect_exception<std::out_of_range>([&] { graph.add_edge(0, 6); });
    check(graph.edges().size() == 6 && graph.outgoing(0).size() == 2, "invalid edge rollback");

    graph.add_edge(1, 2, -3);
    graph.add_edge(5, 5, -1);
    expect_exception<std::invalid_argument>([&] { (void)dijkstra(graph, 0); });
    const auto cyclic = bellman_ford(graph, 0);
    check(cyclic.affected_by_negative_cycle ==
          std::vector<bool>{false, true, true, true, true, false}, "negative cycle propagation");
    check(!cyclic.paths.path_to(4) && cyclic.paths.path_to(0) && !cyclic.paths.path_to(5),
          "negative cycle and unreachable path handling");
    check(bellman_ford(graph, 5).affected_by_negative_cycle[5], "negative self-loop");

    Graph negative(4);
    negative.add_edge(2, 3, 1);
    negative.add_edge(1, 2, -4);
    negative.add_edge(0, 1, 2);
    const auto result = bellman_ford(negative, 0);
    check(result.paths.distance[3] == -1 && !result.affected_by_negative_cycle[3],
          "negative edge without a cycle");
    check(result.paths.path_to(3) == std::vector<Vertex>{0, 1, 2, 3}, "Bellman-Ford route");

    Graph large(3);
    large.add_edge(0, 1, std::numeric_limits<Weight>::max());
    check(dijkstra(large, 0).distance[1] == std::numeric_limits<Weight>::max(),
          "largest int64 is a valid distance");
    large.add_edge(1, 2, 1);
    expect_exception<std::overflow_error>([&] { (void)dijkstra(large, 0); });
    expect_exception<std::overflow_error>([&] { (void)bellman_ford(large, 0); });
}

void directed_connectivity() {
    Graph graph(6);
    graph.add_edge(0, 1);
    graph.add_edge(1, 0);
    graph.add_edge(1, 2);
    graph.add_edge(0, 2);
    graph.add_edge(0, 2);
    graph.add_edge(2, 3);
    graph.add_edge(3, 2);
    graph.add_edge(3, 3);
    graph.add_edge(3, 4);
    graph.add_edge(1, 4);
    check(!topological_order(graph), "cycle detection");
    const auto result = condense(graph);
    const auto& labels = result.components.component_of;
    check(result.components.count == 4 && labels[0] == labels[1] && labels[2] == labels[3],
          "SCC partition");
    check(labels[0] != labels[2] && labels[0] != labels[4] && labels[4] != labels[5],
          "distinct SCCs");
    auto expected = std::vector<std::pair<std::size_t, std::size_t>>{
        {labels[0], labels[2]}, {labels[0], labels[4]}, {labels[2], labels[4]}};
    std::sort(expected.begin(), expected.end());
    check(result.edges == expected, "condensation deduplicates directed edges");
    Graph dag(result.components.count);
    for (const auto& [from, to] : result.edges) {
        dag.add_edge(from, to);
    }
    const auto order = topological_order(dag);
    check(order && order->size() == dag.vertex_count(), "condensation is a DAG");
    for (const auto& edge : dag.edges()) {
        check(std::find(order->begin(), order->end(), edge.from) <
              std::find(order->begin(), order->end(), edge.to), "topological constraints");
    }
    check(topological_order(Graph(0))->empty(), "empty DAG");
    check(condense(Graph(0)).components.count == 0, "empty SCC partition");
    expect_exception<std::invalid_argument>([] {
        (void)topological_order(Graph(0, Orientation::undirected));
    });
}

Components count_components(const Graph& graph, const std::vector<EdgeId>& ignored,
                            std::optional<Vertex> deleted = std::nullopt) {
    const auto count = graph.vertex_count();
    Components result{0, std::vector<std::size_t>(count, count)};
    for (Vertex root = 0; root < count; ++root) {
        if (root == deleted || result.component_of[root] != count) {
            continue;
        }
        std::vector<Vertex> pending{root};
        result.component_of[root] = result.count;
        for (std::size_t next = 0; next < pending.size(); ++next) {
            for (const auto& arc : graph.outgoing(pending[next])) {
                if (arc.to != deleted && result.component_of[arc.to] == count &&
                    std::find(ignored.begin(), ignored.end(), arc.id) == ignored.end()) {
                    result.component_of[arc.to] = result.count;
                    pending.push_back(arc.to);
                }
            }
        }
        ++result.count;
    }
    return result;
}

void multigraphs() {
    std::mt19937 generator(2929);
    for (unsigned sample = 0; sample < 200; ++sample) {
        const auto count = 1 + generator() % 8;
        Graph graph(count, Orientation::undirected);
        const auto edge_count = generator() % 21;
        for (unsigned index = 0; index < edge_count; ++index) {
            const auto from = generator() % count;
            const auto to = generator() % count;
            graph.add_edge(from, to);
        }
        const auto baseline = count_components(graph, {}).count;
        std::vector<EdgeId> expected_bridges;
        for (EdgeId id = 0; id < edge_count; ++id) {
            if (count_components(graph, {id}).count > baseline) {
                expected_bridges.push_back(id);
            }
        }
        std::vector<Vertex> expected_cut;
        for (Vertex vertex = 0; vertex < count; ++vertex) {
            if (count_components(graph, {}, vertex).count > baseline) {
                expected_cut.push_back(vertex);
            }
        }
        const auto expected_components = count_components(graph, expected_bridges);
        const auto result = undirected_connectivity(graph);
        check(result.bridges == expected_bridges, "bridge deletion oracle");
        check(result.articulation_points == expected_cut, "articulation deletion oracle");
        check(result.bridge_connected_components.count == expected_components.count &&
              result.bridge_connected_components.component_of == expected_components.component_of,
              "components after removing bridges");
    }
}

void deep_graphs() {
    constexpr std::size_t count = 100000;
    Graph directed(count);
    Graph undirected(count, Orientation::undirected);
    for (Vertex vertex = 1; vertex < count; ++vertex) {
        directed.add_edge(vertex - 1, vertex);
        undirected.add_edge(vertex - 1, vertex);
    }
    check(topological_order(directed)->size() == count, "deep DAG");
    check(condense(directed).components.count == count, "deep SCC traversal");
    check(depth_first(directed, 0).size() == count, "deep DFS");
    const auto result = undirected_connectivity(undirected);
    check(result.bridges.size() == count - 1 && result.articulation_points.size() == count - 2,
          "deep low-link traversal");
}

void spanning_forest() {
    Graph graph(6, Orientation::undirected);
    graph.add_edge(0, 1, 9);
    graph.add_edge(0, 1, 2);
    graph.add_edge(1, 2, -5);
    graph.add_edge(0, 2, 4);
    graph.add_edge(2, 2, -20);
    graph.add_edge(3, 4, 7);
    const auto result = kruskal(graph);
    check(result.total_weight == 4 && result.component_count == 3, "minimum spanning forest");
    check(result.edges == std::vector<EdgeId>{2, 1, 5}, "forest edge identities");
    expect_exception<std::invalid_argument>([] { (void)kruskal(Graph(0)); });
}

void maximum_flow() {
    Graph graph(6);
    graph.add_edge(0, 1, 16);
    graph.add_edge(0, 2, 13);
    graph.add_edge(1, 2, 10);
    graph.add_edge(2, 1, 4);
    graph.add_edge(1, 3, 12);
    graph.add_edge(3, 2, 9);
    graph.add_edge(2, 4, 14);
    graph.add_edge(4, 3, 7);
    graph.add_edge(3, 5, 20);
    graph.add_edge(4, 5, 4);
    check(edmonds_karp(graph, 0, 5).value == 23, "known flow value");
    expect_exception<std::invalid_argument>([&] { (void)edmonds_karp(graph, 0, 0); });
    expect_exception<std::out_of_range>([&] { (void)edmonds_karp(graph, 0, 6); });
    check(edmonds_karp(Graph(2), 0, 1).value == 0, "disconnected flow network");
    graph.add_edge(4, 4, -1);
    expect_exception<std::invalid_argument>([&] { (void)edmonds_karp(graph, 0, 5); });

    std::mt19937 generator(4545);
    for (unsigned sample = 0; sample < 100; ++sample) {
        Graph network(6);
        for (unsigned index = 0; index < 18; ++index) {
            const auto from = generator() % 6;
            const auto to = generator() % 6;
            network.add_edge(from, to, generator() % 10);
        }
        const auto result = edmonds_karp(network, 0, 5);
        check(result.source_side[0] && !result.source_side[5], "cut separates terminals");
        Weight min_cut = std::numeric_limits<Weight>::max();
        for (unsigned mask = 1; mask < 32; mask += 2) {
            Weight capacity = 0;
            for (const auto& edge : network.edges()) {
                if ((mask & (1u << edge.from)) && !(mask & (1u << edge.to))) {
                    capacity += edge.weight;
                }
            }
            min_cut = std::min(min_cut, capacity);
        }
        Weight reported_capacity = 0;
        for (const auto& edge : network.edges()) {
            if (result.source_side[edge.from] && !result.source_side[edge.to]) {
                reported_capacity += edge.weight;
            }
        }
        check(result.value == min_cut && result.value == reported_capacity, "exhaustive min-cut oracle");
    }
}

}

int main() {
    try {
        paths();
        directed_connectivity();
        multigraphs();
        deep_graphs();
        spanning_forest();
        maximum_flow();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
