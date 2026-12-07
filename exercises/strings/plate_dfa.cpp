#include <iostream>
#include <string>
#include <string_view>

namespace {

bool accepts(std::string_view input) {
    constexpr std::string_view letters = "ABEKMHOPCTXY";
    std::size_t state = 0;
    for (const auto symbol : input) {
        if (state == 6) {
            return false;
        }
        const auto expects_digit = state >= 2 && state <= 4;
        const auto accepted = expects_digit ? symbol >= '0' && symbol <= '9'
                                            : letters.find(symbol) != std::string_view::npos;
        if (!accepted) {
            return false;
        }
        ++state;
    }
    return state == 6;
}

}

int main() {
    std::string input;
    std::getline(std::cin, input);
    if (!input.empty() && input.back() == '\r') {
        input.pop_back();
    }
    std::cout << (accepts(input) ? "ACCEPT\n" : "REJECT\n");
}
