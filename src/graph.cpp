#include "graph_lab/graph.hpp"

#include <algorithm>
#include <functional>
#include <limits>
#include <numeric>
#include <queue>
#include <stdexcept>

namespace graph_lab {
namespace {

Weight checked_add(Weight left, Weight right) {
    if ((right > 0 && left > std::numeric_limits<Weight>::max() - right) ||
        (right < 0 && left < std::numeric_limits<Weight>::min() - right)) {
        throw std::overflow_error("graph weight exceeds int64_t");
    }
    return left + right;
}

Paths start_paths(const Graph& graph, Vertex source) {
    Paths paths{source, {}, {}};
    paths.distance.resize(graph.vertex_count());
    paths.parent.resize(graph.vertex_count());
    paths.distance.at(source) = 0;
    return paths;
}

bool relax(Paths& paths, Vertex from, Vertex to, Weight weight) {
    if (!paths.distance[from]) {
        return false;
    }
    const auto candidate = checked_add(*paths.distance[from], weight);
    if (paths.distance[to] && *paths.distance[to] <= candidate) {
        return false;
    }
    paths.distance[to] = candidate;
    paths.parent[to] = from;
    return true;
}

}

Graph::Graph(std::size_t vertex_count, Orientation orientation)
    : orientation_(orientation), adjacency_(vertex_count) {}

EdgeId Graph::add_edge(Vertex from, Vertex to, Weight weight) {
    auto& from_arcs = adjacency_.at(from);
    auto& to_arcs = adjacency_.at(to);
    const auto id = edges_.size();
    edges_.push_back({from, to, weight});
    try {
        from_arcs.push_back({to, id});
        if (orientation_ == Orientation::undirected && from != to) {
            try {
                to_arcs.push_back({from, id});
            } catch (...) {
                from_arcs.pop_back();
                throw;
            }
        }
    } catch (...) {
        edges_.pop_back();
        throw;
    }
    return id;
}

std::size_t Graph::vertex_count() const noexcept {
    return adjacency_.size();
}

Orientation Graph::orientation() const noexcept {
    return orientation_;
}

const std::vector<Edge>& Graph::edges() const noexcept {
    return edges_;
}

const std::vector<Arc>& Graph::outgoing(Vertex vertex) const {
    return adjacency_.at(vertex);
}

std::optional<std::vector<Vertex>> Paths::path_to(Vertex target) const {
    if (!distance.at(target)) {
        return std::nullopt;
    }
    std::vector<Vertex> path{target};
    while (path.back() != source) {
        path.push_back(parent[path.back()].value());
    }
    std::reverse(path.begin(), path.end());
    return path;
}

Paths breadth_first(const Graph& graph, Vertex source) {
    auto paths = start_paths(graph, source);
    std::queue<Vertex> pending;
    pending.push(source);
    while (!pending.empty()) {
        const auto from = pending.front();
        pending.pop();
        for (const auto& arc : graph.outgoing(from)) {
            if (!paths.distance[arc.to] && relax(paths, from, arc.to, 1)) {
                pending.push(arc.to);
            }
        }
    }
    return paths;
}

std::vector<Vertex> depth_first(const Graph& graph, Vertex source) {
    std::vector<Vertex> order;
    std::vector<bool> visited(graph.vertex_count());
    visited.at(source) = true;
    order.push_back(source);
    std::vector<std::pair<Vertex, std::size_t>> stack{{source, 0}};
    while (!stack.empty()) {
        auto& [vertex, next] = stack.back();
        const auto& arcs = graph.outgoing(vertex);
        if (next == arcs.size()) {
            stack.pop_back();
            continue;
        }
        const auto to = arcs[next++].to;
        if (!visited[to]) {
            visited[to] = true;
            order.push_back(to);
            stack.emplace_back(to, 0);
        }
    }
    return order;
}

Paths dijkstra(const Graph& graph, Vertex source) {
    auto paths = start_paths(graph, source);
    if (std::any_of(graph.edges().begin(), graph.edges().end(),
                    [](const Edge& edge) { return edge.weight < 0; })) {
        throw std::invalid_argument("Dijkstra requires nonnegative weights");
    }
    using Entry = std::pair<Weight, Vertex>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<>> pending;
    pending.emplace(0, source);
    while (!pending.empty()) {
        const auto [distance, from] = pending.top();
        pending.pop();
        if (distance != paths.distance[from]) {
            continue;
        }
        for (const auto& arc : graph.outgoing(from)) {
            if (paths.distance[arc.to] && *paths.distance[arc.to] <= distance) {
                continue;
            }
            if (relax(paths, from, arc.to, graph.edges()[arc.id].weight)) {
                pending.emplace(*paths.distance[arc.to], arc.to);
            }
        }
    }
    return paths;
}

BellmanFordResult bellman_ford(const Graph& graph, Vertex source) {
    const auto count = graph.vertex_count();
    BellmanFordResult result{start_paths(graph, source), std::vector<bool>(count)};
    auto& paths = result.paths;
    for (std::size_t pass = 1; pass < count; ++pass) {
        bool changed = false;
        for (const auto& edge : graph.edges()) {
            changed |= relax(paths, edge.from, edge.to, edge.weight);
            if (graph.orientation() == Orientation::undirected && edge.from != edge.to) {
                changed |= relax(paths, edge.to, edge.from, edge.weight);
            }
        }
        if (!changed) {
            return result;
        }
    }

    auto& affected = result.affected_by_negative_cycle;
    std::queue<Vertex> pending;
    for (Vertex from = 0; from < count; ++from) {
        if (!paths.distance[from]) {
            continue;
        }
        for (const auto& arc : graph.outgoing(from)) {
            const auto candidate = checked_add(*paths.distance[from], graph.edges()[arc.id].weight);
            if (!affected[arc.to] && candidate < paths.distance[arc.to].value()) {
                affected[arc.to] = true;
                pending.push(arc.to);
            }
        }
    }
    while (!pending.empty()) {
        const auto from = pending.front();
        pending.pop();
        paths.distance[from].reset();
        paths.parent[from].reset();
        for (const auto& arc : graph.outgoing(from)) {
            if (!affected[arc.to]) {
                affected[arc.to] = true;
                pending.push(arc.to);
            }
        }
    }
    return result;
}

SpanningForest kruskal(const Graph& graph) {
    if (graph.orientation() != Orientation::undirected) {
        throw std::invalid_argument("Kruskal requires an undirected graph");
    }
    std::vector<EdgeId> order(graph.edges().size());
    std::iota(order.begin(), order.end(), EdgeId{0});
    std::sort(order.begin(), order.end(), [&graph](EdgeId first, EdgeId second) {
        return std::pair{graph.edges()[first].weight, first} <
               std::pair{graph.edges()[second].weight, second};
    });
    std::vector<Vertex> parent(graph.vertex_count());
    std::iota(parent.begin(), parent.end(), Vertex{0});
    std::vector<std::size_t> size(graph.vertex_count(), 1);
    const auto find = [&parent](Vertex vertex) {
        while (parent[vertex] != vertex) {
            parent[vertex] = parent[parent[vertex]];
            vertex = parent[vertex];
        }
        return vertex;
    };

    SpanningForest forest{0, {}, graph.vertex_count()};
    for (const auto id : order) {
        const auto& edge = graph.edges()[id];
        auto first = find(edge.from);
        auto second = find(edge.to);
        if (first == second) {
            continue;
        }
        if (size[first] < size[second]) {
            std::swap(first, second);
        }
        parent[second] = first;
        size[first] += size[second];
        forest.total_weight = checked_add(forest.total_weight, edge.weight);
        forest.edges.push_back(id);
        --forest.component_count;
    }
    return forest;
}

FlowResult edmonds_karp(const Graph& network, Vertex source, Vertex sink) {
    if (network.orientation() != Orientation::directed || source == sink) {
        throw std::invalid_argument("flow requires a directed graph and distinct terminals");
    }
    const auto count = network.vertex_count();
    if (source >= count || sink >= count) {
        throw std::out_of_range("flow terminal outside graph");
    }
    struct ResidualArc {
        Vertex to;
        std::size_t reverse;
        Weight capacity;
    };
    std::vector<std::vector<ResidualArc>> residual(count);
    for (const auto& edge : network.edges()) {
        if (edge.weight < 0) {
            throw std::invalid_argument("flow capacities must be nonnegative");
        }
        if (edge.from == edge.to) {
            continue;
        }
        auto& outgoing = residual[edge.from];
        auto& incoming = residual[edge.to];
        const auto reverse = outgoing.size();
        outgoing.push_back({edge.to, incoming.size(), edge.weight});
        incoming.push_back({edge.from, reverse, 0});
    }

    Weight value = 0;
    std::vector<Vertex> parent(count, count);
    std::vector<std::size_t> parent_arc(count);
    std::vector<Vertex> pending;
    while (true) {
        for (const auto vertex : pending) {
            parent[vertex] = count;
        }
        pending.clear();
        pending.push_back(source);
        parent[source] = source;
        for (std::size_t next = 0; next < pending.size() && parent[sink] == count; ++next) {
            const auto from = pending[next];
            for (std::size_t index = 0; index < residual[from].size(); ++index) {
                const auto& arc = residual[from][index];
                if (arc.capacity > 0 && parent[arc.to] == count) {
                    parent[arc.to] = from;
                    parent_arc[arc.to] = index;
                    pending.push_back(arc.to);
                }
            }
        }
        if (parent[sink] == count) {
            FlowResult result{value, std::vector<bool>(count)};
            for (Vertex vertex = 0; vertex < count; ++vertex) {
                result.source_side[vertex] = parent[vertex] != count;
            }
            return result;
        }
        auto capacity = std::numeric_limits<Weight>::max();
        for (auto to = sink; to != source; to = parent[to]) {
            capacity = std::min(capacity, residual[parent[to]][parent_arc[to]].capacity);
        }
        value = checked_add(value, capacity);
        for (auto to = sink; to != source; to = parent[to]) {
            auto& arc = residual[parent[to]][parent_arc[to]];
            arc.capacity -= capacity;
            residual[to][arc.reverse].capacity += capacity;
        }
    }
}

}
