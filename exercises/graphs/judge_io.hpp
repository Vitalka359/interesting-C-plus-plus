#pragma once

#include "graph_lab/graph.hpp"

#include <iostream>
#include <stdexcept>

inline graph_lab::Graph read_graph(graph_lab::Orientation orientation) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t vertex_count = 0;
    std::size_t edge_count = 0;
    if (!(std::cin >> vertex_count >> edge_count)) {
        throw std::invalid_argument("expected vertex and edge counts");
    }
    graph_lab::Graph graph(vertex_count, orientation);
    for (std::size_t index = 0; index < edge_count; ++index) {
        graph_lab::Vertex from = 0;
        graph_lab::Vertex to = 0;
        if (!(std::cin >> from >> to) || from == 0 || to == 0) {
            throw std::invalid_argument("expected a pair of one-based vertices");
        }
        graph.add_edge(from - 1, to - 1);
    }
    return graph;
}

inline void print_one_based(const std::vector<std::size_t>& values) {
    const char* separator = "";
    for (const auto value : values) {
        std::cout << separator << value + 1;
        separator = " ";
    }
    std::cout << '\n';
}
