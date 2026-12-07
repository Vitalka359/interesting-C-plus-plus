#include "judge_io.hpp"

int main() {
    const auto graph = read_graph(graph_lab::Orientation::undirected);
    const auto result = graph_lab::undirected_connectivity(graph);
    std::cout << result.bridge_connected_components.count << '\n';
    print_one_based(result.bridge_connected_components.component_of);
}
