#include "graph_lab/graph.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <iostream>
#include <random>

namespace {

using Clock = std::chrono::steady_clock;

double millis(Clock::time_point start, Clock::time_point stop) {
    return std::chrono::duration<double, std::milli>(stop - start).count();
}

}

int main() {
    constexpr graph_lab::Vertex vertices = 2000;
    constexpr std::size_t extra_edges = 10000;
    constexpr unsigned seed = 2026;
    constexpr std::size_t trials = 7;

    graph_lab::Graph graph(vertices);
    for (graph_lab::Vertex vertex = 1; vertex < vertices; ++vertex) {
        graph.add_edge(vertex - 1, vertex, 10);
    }
    std::mt19937 generator(seed);
    for (std::size_t index = 0; index < extra_edges; ++index) {
        const auto from = generator() % vertices;
        const auto to = generator() % vertices;
        const auto weight = 1 + generator() % 100;
        graph.add_edge(from, to, weight);
    }

    const auto expected = graph_lab::dijkstra(graph, 0).distance;
    if (graph_lab::bellman_ford(graph, 0).paths.distance != expected) {
        return 1;
    }
    std::array<double, trials> dijkstra_times{};
    std::array<double, trials> bellman_times{};
    for (std::size_t trial = 0; trial < trials; ++trial) {
        const auto time_dijkstra = [&] {
            const auto start = Clock::now();
            const auto result = graph_lab::dijkstra(graph, 0);
            dijkstra_times[trial] = millis(start, Clock::now());
            return result.distance == expected;
        };
        const auto time_bellman = [&] {
            const auto start = Clock::now();
            const auto result = graph_lab::bellman_ford(graph, 0);
            bellman_times[trial] = millis(start, Clock::now());
            return result.paths.distance == expected;
        };
        const auto correct = trial % 2 == 0
            ? time_dijkstra() && time_bellman()
            : time_bellman() && time_dijkstra();
        if (!correct) {
            return 1;
        }
    }
    std::sort(dijkstra_times.begin(), dijkstra_times.end());
    std::sort(bellman_times.begin(), bellman_times.end());
    std::cout << "V=" << vertices << " E=" << graph.edges().size() << " seed=" << seed
              << " trials=" << trials << '\n'
              << "Dijkstra median: " << dijkstra_times[trials / 2] << " ms\n"
              << "Bellman-Ford median: " << bellman_times[trials / 2] << " ms\n";
}
