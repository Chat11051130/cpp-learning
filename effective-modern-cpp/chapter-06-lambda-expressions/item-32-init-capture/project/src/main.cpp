#include <iostream>
#include <memory>

int main() {
    auto owner = std::make_unique<int>(42);
    auto read = [value = std::move(owner)] {
        return *value;
    };
    std::cout << read() << '\n';
    return 0;
}
