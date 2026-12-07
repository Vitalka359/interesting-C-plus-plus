#include "range_tree.hpp"

#include <cstdint>
#include <functional>
#include <iostream>
#include <limits>
#include <string>

namespace {

std::int64_t signed_sum(std::uint64_t total) {
    constexpr auto signed_max = static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max());
    if (total <= signed_max) {
        return static_cast<std::int64_t>(total);
    }
    if (total == signed_max + 1) {
        return std::numeric_limits<std::int64_t>::min();
    }
    return -static_cast<std::int64_t>(std::uint64_t{0} - total);
}

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count = 0;
    if (!(std::cin >> count) || count == 0) {
        return 1;
    }
    std::vector<std::uint64_t> values(count);
    for (auto& value : values) {
        std::int64_t input = 0;
        if (!(std::cin >> input)) {
            return 1;
        }
        value = static_cast<std::uint64_t>(input);
    }
    exercises::RangeTree tree(values, std::uint64_t{0}, std::plus<std::uint64_t>{});
    std::string operation;
    std::size_t first = 0;
    std::int64_t last_or_value = 0;
    while (std::cin >> operation >> first >> last_or_value) {
        if (operation == "sum") {
            const auto total = tree.fold(first - 1, static_cast<std::size_t>(last_or_value));
            std::cout << signed_sum(total) << '\n';
        } else {
            tree.set(first - 1, static_cast<std::uint64_t>(last_or_value));
        }
    }
}
