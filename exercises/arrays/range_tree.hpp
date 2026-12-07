#pragma once

#include <cstddef>
#include <vector>

namespace exercises {

template<class Value, class Combine>
class RangeTree {
public:
    RangeTree(const std::vector<Value>& values, Value identity, Combine combine)
        : size_(values.size()), nodes_(size_ * 2, identity), identity_(identity), combine_(combine) {
        for (std::size_t index = 0; index < size_; ++index) {
            nodes_[size_ + index] = values[index];
        }
        for (auto node = size_; node > 1;) {
            --node;
            nodes_[node] = combine_(nodes_[node * 2], nodes_[node * 2 + 1]);
        }
    }

    void set(std::size_t index, Value value) {
        auto node = size_ + index;
        nodes_[node] = value;
        while (node > 1) {
            node /= 2;
            nodes_[node] = combine_(nodes_[node * 2], nodes_[node * 2 + 1]);
        }
    }

    [[nodiscard]] Value fold(std::size_t first, std::size_t last) const {
        auto left = identity_;
        auto right = identity_;
        for (first += size_, last += size_; first < last; first /= 2, last /= 2) {
            if (first % 2 != 0) {
                left = combine_(left, nodes_[first++]);
            }
            if (last % 2 != 0) {
                right = combine_(nodes_[--last], right);
            }
        }
        return combine_(left, right);
    }

private:
    std::size_t size_;
    std::vector<Value> nodes_;
    Value identity_;
    Combine combine_;
};

}
