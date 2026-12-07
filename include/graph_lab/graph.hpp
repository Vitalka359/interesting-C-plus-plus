#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace graph_lab {

using Vertex = std::size_t;
using EdgeId = std::size_t;
using Weight = std::int64_t;

enum class Orientation { directed, undirected };

struct Edge {
    Vertex from;
    Vertex to;
    Weight weight;
};

struct Arc {
    Vertex to;
    EdgeId id;
};

class Graph {
public:
    explicit Graph(std::size_t vertex_count, Orientation orientation = Orientation::directed);

    EdgeId add_edge(Vertex from, Vertex to, Weight weight = 1);
    [[nodiscard]] std::size_t vertex_count() const noexcept;
    [[nodiscard]] Orientation orientation() const noexcept;
    [[nodiscard]] const std::vector<Edge>& edges() const noexcept;
    [[nodiscard]] const std::vector<Arc>& outgoing(Vertex vertex) const;

private:
    Orientation orientation_;
    std::vector<std::vector<Arc>> adjacency_;
    std::vector<Edge> edges_;
};

struct Paths {
    Vertex source;
    std::vector<std::optional<Weight>> distance;
    std::vector<std::optional<Vertex>> parent;

    [[nodiscard]] std::optional<std::vector<Vertex>> path_to(Vertex target) const;
};

[[nodiscard]] Paths breadth_first(const Graph& graph, Vertex source);
[[nodiscard]] std::vector<Vertex> depth_first(const Graph& graph, Vertex source);
[[nodiscard]] Paths dijkstra(const Graph& graph, Vertex source);

struct BellmanFordResult {
    Paths paths;
    std::vector<bool> affected_by_negative_cycle;
};

[[nodiscard]] BellmanFordResult bellman_ford(const Graph& graph, Vertex source);
[[nodiscard]] std::optional<std::vector<Vertex>> topological_order(const Graph& graph);

struct Components {
    std::size_t count;
    std::vector<std::size_t> component_of;
};

struct Condensation {
    Components components;
    std::vector<std::pair<std::size_t, std::size_t>> edges;
};

[[nodiscard]] Condensation condense(const Graph& graph);

struct UndirectedConnectivity {
    std::vector<EdgeId> bridges;
    std::vector<Vertex> articulation_points;
    Components bridge_connected_components;
};

[[nodiscard]] UndirectedConnectivity undirected_connectivity(const Graph& graph);

struct SpanningForest {
    Weight total_weight;
    std::vector<EdgeId> edges;
    std::size_t component_count;
};

[[nodiscard]] SpanningForest kruskal(const Graph& graph);

struct FlowResult {
    Weight value;
    std::vector<bool> source_side;
};

[[nodiscard]] FlowResult edmonds_karp(const Graph& network, Vertex source, Vertex sink);

}
