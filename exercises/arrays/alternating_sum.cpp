#include "range_tree.hpp"

#include <cstdint>
#include <functional>
#include <iostream>

namespace {

std::int64_t signed_value(std::size_t index, std::int64_t value) {
    return index % 2 == 0 ? value : -value;
}

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count = 0;
    if (!(std::cin >> count) || count == 0) {
        return 1;
    }
    std::vector<std::int64_t> values(count);
    for (std::size_t index = 0; index < count; ++index) {
        std::int64_t value = 0;
        if (!(std::cin >> value)) {
            return 1;
        }
        values[index] = signed_value(index, value);
    }
    exercises::RangeTree tree(values, std::int64_t{0}, std::plus<std::int64_t>{});
    std::size_t operations = 0;
    if (!(std::cin >> operations)) {
        return 1;
    }
    for (std::size_t index = 0; index < operations; ++index) {
        int kind = 0;
        std::size_t first = 0;
        std::int64_t last_or_value = 0;
        if (!(std::cin >> kind >> first >> last_or_value)) {
            return 1;
        }
        --first;
        if (kind == 1) {
            const auto total = tree.fold(first, static_cast<std::size_t>(last_or_value));
            std::cout << signed_value(first, total) << '\n';
        } else {
            tree.set(first, signed_value(first, last_or_value));
        }
    }
}
