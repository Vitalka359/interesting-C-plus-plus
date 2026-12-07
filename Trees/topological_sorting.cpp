#include "judge_io.hpp"

int main() {
    const auto graph = read_graph(graph_lab::Orientation::directed);
    const auto order = graph_lab::topological_order(graph);
    if (!order) {
        std::cout << "-1\n";
        return 0;
    }
    print_one_based(*order);
}
