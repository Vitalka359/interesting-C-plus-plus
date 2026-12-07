#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace {

std::size_t partition(std::vector<int>& values, std::size_t first, std::size_t last) {
    const auto pivot = values[last - 1];
    auto divider = first;
    for (auto index = first; index < last - 1; ++index) {
        if (values[index] < pivot) {
            std::swap(values[index], values[divider++]);
        }
    }
    std::swap(values[divider], values[last - 1]);
    return divider;
}

void quick_sort(std::vector<int>& values, std::size_t first, std::size_t last) {
    while (last - first > 1) {
        const auto pivot = partition(values, first, last);
        if (pivot - first < last - pivot - 1) {
            quick_sort(values, first, pivot);
            first = pivot + 1;
        } else {
            quick_sort(values, pivot + 1, last);
            last = pivot;
        }
    }
}

void merge_sort(std::vector<int>& values, std::vector<int>& buffer,
                std::size_t first, std::size_t last) {
    if (last - first < 2) {
        return;
    }
    const auto middle = first + (last - first) / 2;
    merge_sort(values, buffer, first, middle);
    merge_sort(values, buffer, middle, last);

    auto left = first;
    auto right = middle;
    for (auto index = first; index < last; ++index) {
        if (left < middle && (right == last || values[left] <= values[right])) {
            buffer[index] = values[left++];
        } else {
            buffer[index] = values[right++];
        }
    }
    for (auto index = first; index < last; ++index) {
        values[index] = buffer[index];
    }
}

void selection_sort(std::vector<int>& values) {
    for (std::size_t first = 0; first < values.size(); ++first) {
        auto minimum = first;
        for (auto index = first + 1; index < values.size(); ++index) {
            if (values[index] < values[minimum]) {
                minimum = index;
            }
        }
        std::swap(values[first], values[minimum]);
    }
}

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string algorithm;
    std::size_t count = 0;
    if (!(std::cin >> algorithm >> count)) {
        return 1;
    }
    std::vector<int> values(count);
    for (auto& value : values) {
        if (!(std::cin >> value)) {
            return 1;
        }
    }
    if (algorithm == "quick") {
        quick_sort(values, 0, values.size());
    } else if (algorithm == "merge") {
        std::vector<int> buffer(count);
        merge_sort(values, buffer, 0, values.size());
    } else if (algorithm == "selection") {
        selection_sort(values);
    } else {
        return 1;
    }
    const char* separator = "";
    for (const auto value : values) {
        std::cout << separator << value;
        separator = " ";
    }
    std::cout << '\n';
}
