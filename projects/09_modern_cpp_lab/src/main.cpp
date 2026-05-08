#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <utility>

int main() {
    auto owner = std::make_unique<std::string>("modern");
    std::optional<int> count = 3;
    auto repeat = [text = std::move(owner)](int times) {
        for (int index = 0; index < times; ++index) {
            std::cout << *text << '\n';
        }
    };
    repeat(*count);
    return 0;
}
