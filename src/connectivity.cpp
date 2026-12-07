#include "graph_lab/graph.hpp"

#include <algorithm>
#include <queue>
#include <stdexcept>

namespace graph_lab {
namespace {

struct Frame {
    Vertex vertex;
    std::size_t next = 0;
};

}

std::optional<std::vector<Vertex>> topological_order(const Graph& graph) {
    if (graph.orientation() != Orientation::directed) {
        throw std::invalid_argument("topological order requires a directed graph");
    }
    std::vector<std::size_t> indegree(graph.vertex_count());
    for (const auto& edge : graph.edges()) {
        ++indegree[edge.to];
    }
    std::queue<Vertex> ready;
    for (Vertex vertex = 0; vertex < graph.vertex_count(); ++vertex) {
        if (indegree[vertex] == 0) {
            ready.push(vertex);
        }
    }
    std::vector<Vertex> order;
    while (!ready.empty()) {
        const auto vertex = ready.front();
        ready.pop();
        order.push_back(vertex);
        for (const auto& arc : graph.outgoing(vertex)) {
            if (--indegree[arc.to] == 0) {
                ready.push(arc.to);
            }
        }
    }
    if (order.size() != graph.vertex_count()) {
        return std::nullopt;
    }
    return order;
}

Condensation condense(const Graph& graph) {
    if (graph.orientation() != Orientation::directed) {
        throw std::invalid_argument("condensation requires a directed graph");
    }
    const auto count = graph.vertex_count();
    std::vector<std::vector<Vertex>> incoming(count);
    for (const auto& edge : graph.edges()) {
        incoming[edge.to].push_back(edge.from);
    }
    std::vector<bool> visited(count);
    std::vector<Vertex> finished;
    std::vector<Frame> stack;
    for (Vertex root = 0; root < count; ++root) {
        if (visited[root]) {
            continue;
        }
        visited[root] = true;
        stack.push_back({root});
        while (!stack.empty()) {
            auto& frame = stack.back();
            const auto& arcs = graph.outgoing(frame.vertex);
            if (frame.next == arcs.size()) {
                finished.push_back(frame.vertex);
                stack.pop_back();
                continue;
            }
            const auto to = arcs[frame.next++].to;
            if (!visited[to]) {
                visited[to] = true;
                stack.push_back({to});
            }
        }
    }
    Condensation result{{0, std::vector<std::size_t>(count, count)}, {}};
    auto& [component_count, labels] = result.components;
    std::vector<Vertex> pending;
    for (auto iter = finished.rbegin(); iter != finished.rend(); ++iter) {
        if (labels[*iter] != count) {
            continue;
        }
        labels[*iter] = component_count;
        pending.push_back(*iter);
        while (!pending.empty()) {
            const auto vertex = pending.back();
            pending.pop_back();
            for (const auto from : incoming[vertex]) {
                if (labels[from] == count) {
                    labels[from] = component_count;
                    pending.push_back(from);
                }
            }
        }
        ++component_count;
    }
    for (const auto& edge : graph.edges()) {
        if (labels[edge.from] != labels[edge.to]) {
            result.edges.emplace_back(labels[edge.from], labels[edge.to]);
        }
    }
    std::sort(result.edges.begin(), result.edges.end());
    result.edges.erase(std::unique(result.edges.begin(), result.edges.end()), result.edges.end());
    return result;
}

UndirectedConnectivity undirected_connectivity(const Graph& graph) {
    if (graph.orientation() != Orientation::undirected) {
        throw std::invalid_argument("low-link analysis requires an undirected graph");
    }
    const auto count = graph.vertex_count();
    const auto no_edge = graph.edges().size();
    std::vector<std::size_t> entered(count, count), low(count), children(count);
    std::vector<EdgeId> parent_edge(count, no_edge);
    std::vector<Vertex> parent(count, count);
    std::vector<bool> cut(count), bridge(no_edge);
    std::size_t clock = 0;
    std::vector<Frame> stack;
    for (Vertex root = 0; root < count; ++root) {
        if (entered[root] != count) {
            continue;
        }
        entered[root] = low[root] = clock++;
        stack.push_back({root});
        while (!stack.empty()) {
            auto& frame = stack.back();
            const auto vertex = frame.vertex;
            const auto& arcs = graph.outgoing(vertex);
            if (frame.next < arcs.size()) {
                const auto arc = arcs[frame.next++];
                if (arc.id == parent_edge[vertex]) {
                    continue;
                }
                if (entered[arc.to] != count) {
                    low[vertex] = std::min(low[vertex], entered[arc.to]);
                    continue;
                }
                ++children[vertex];
                parent_edge[arc.to] = arc.id;
                parent[arc.to] = vertex;
                entered[arc.to] = low[arc.to] = clock++;
                stack.push_back({arc.to});
                continue;
            }
            stack.pop_back();
            const auto ancestor = parent[vertex];
            if (ancestor == count) {
                cut[vertex] = children[vertex] > 1;
                continue;
            }
            low[ancestor] = std::min(low[ancestor], low[vertex]);
            bridge[parent_edge[vertex]] = low[vertex] > entered[ancestor];
            if (parent[ancestor] != count && low[vertex] >= entered[ancestor]) {
                cut[ancestor] = true;
            }
        }
    }

    UndirectedConnectivity result{{}, {}, {0, std::vector<std::size_t>(count, count)}};
    for (EdgeId id = 0; id < no_edge; ++id) {
        if (bridge[id]) {
            result.bridges.push_back(id);
        }
    }
    auto& [component_count, labels] = result.bridge_connected_components;
    std::vector<Vertex> pending;
    for (Vertex root = 0; root < count; ++root) {
        if (cut[root]) {
            result.articulation_points.push_back(root);
        }
        if (labels[root] != count) {
            continue;
        }
        labels[root] = component_count;
        pending.push_back(root);
        while (!pending.empty()) {
            const auto vertex = pending.back();
            pending.pop_back();
            for (const auto& arc : graph.outgoing(vertex)) {
                if (!bridge[arc.id] && labels[arc.to] == count) {
                    labels[arc.to] = component_count;
                    pending.push_back(arc.to);
                }
            }
        }
        ++component_count;
    }
    return result;
}

}
