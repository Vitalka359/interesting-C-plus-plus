#include "judge_io.hpp"

int main() {
    const auto graph = read_graph(graph_lab::Orientation::directed);
    std::cout << graph_lab::condense(graph).edges.size() << '\n';
}
