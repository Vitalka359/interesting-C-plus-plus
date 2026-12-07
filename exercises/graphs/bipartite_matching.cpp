#include <algorithm>
#include <iostream>
#include <optional>
#include <vector>

namespace {

bool augment(std::size_t left, const std::vector<std::vector<std::size_t>>& adjacency,
             std::vector<std::optional<std::size_t>>& partner, std::vector<bool>& visited) {
    if (visited[left]) {
        return false;
    }
    visited[left] = true;
    for (const auto right : adjacency[left]) {
        if (!partner[right] || augment(*partner[right], adjacency, partner, visited)) {
            partner[right] = left;
            return true;
        }
    }
    return false;
}

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t left_count = 0;
    std::size_t right_count = 0;
    std::size_t edges = 0;
    if (!(std::cin >> left_count >> right_count >> edges)) {
        return 1;
    }
    std::vector<std::vector<std::size_t>> adjacency(left_count);
    for (std::size_t index = 0; index < edges; ++index) {
        std::size_t left = 0;
        std::size_t right = 0;
        if (!(std::cin >> left >> right) || left == 0 || left > left_count ||
            right == 0 || right > right_count) {
            return 1;
        }
        adjacency[left - 1].push_back(right - 1);
    }

    std::size_t matched = 0;
    std::vector<std::optional<std::size_t>> partner(right_count);
    std::vector<bool> visited(left_count);
    for (std::size_t left = 0; left < left_count; ++left) {
        std::fill(visited.begin(), visited.end(), false);
        if (augment(left, adjacency, partner, visited)) {
            ++matched;
        }
    }
    std::cout << matched << '\n';
    for (std::size_t right = 0; right < right_count; ++right) {
        if (partner[right]) {
            std::cout << *partner[right] + 1 << ' ' << right + 1 << '\n';
        }
    }
}
