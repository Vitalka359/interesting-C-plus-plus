#include "judge_io.hpp"

int main() {
    const auto graph = read_graph(graph_lab::Orientation::undirected);
    const auto result = graph_lab::undirected_connectivity(graph);
    std::cout << result.articulation_points.size() << '\n';
    print_one_based(result.articulation_points);
}
