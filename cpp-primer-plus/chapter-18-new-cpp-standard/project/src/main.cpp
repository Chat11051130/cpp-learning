#include <functional>
#include <iostream>
#include <memory>
#include <optional>
#include <string>

enum class Mode {
    learning,
    practice
};

int main() {
    auto message = std::make_unique<std::string>("modern cpp");
    std::optional<int> score = 100;
    std::function<int(int)> double_value = [](int value) {
        return value * 2;
    };

    Mode mode = Mode::learning;
    std::cout << *message << '\n';
    std::cout << "score: " << double_value(*score) << '\n';
    std::cout << "mode: " << static_cast<int>(mode) << '\n';
    return 0;
}
