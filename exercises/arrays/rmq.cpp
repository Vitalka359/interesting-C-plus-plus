#include "range_tree.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count = 0;
    if (!(std::cin >> count) || count == 0) {
        return 1;
    }
    std::vector<int> values(count);
    for (auto& value : values) {
        if (!(std::cin >> value)) {
            return 1;
        }
    }
    exercises::RangeTree tree(values, std::numeric_limits<int>::max(),
                             [](int left, int right) { return std::min(left, right); });
    std::string operation;
    std::size_t first = 0;
    int last_or_value = 0;
    while (std::cin >> operation >> first >> last_or_value) {
        if (operation == "min") {
            std::cout << tree.fold(first - 1, static_cast<std::size_t>(last_or_value)) << '\n';
        } else {
            tree.set(first - 1, last_or_value);
        }
    }
}
