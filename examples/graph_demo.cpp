#include "graph_lab/graph.hpp"

#include <iostream>

int main() {
    graph_lab::Graph graph(5);
    graph.add_edge(0, 1, 7);
    graph.add_edge(0, 2, 2);
    graph.add_edge(2, 1, 1);
    graph.add_edge(1, 3, 2);
    graph.add_edge(2, 3, 6);
    graph.add_edge(3, 4, 2);

    const auto result = graph_lab::dijkstra(graph, 0);
    const auto path = result.path_to(4);
    if (!path) {
        return 1;
    }
    std::cout << "Shortest route: ";
    const char* separator = "";
    for (const auto vertex : *path) {
        std::cout << separator << "ABCDE"[vertex];
        separator = " -> ";
    }
    std::cout << " (cost " << result.distance[4].value() << ")\n";
}
