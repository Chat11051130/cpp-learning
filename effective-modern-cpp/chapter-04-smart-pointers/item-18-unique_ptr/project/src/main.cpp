#include <iostream>
#include <memory>

int main() {
    auto owner = std::make_unique<int>(42);
    std::cout << *owner << '\n';
    return 0;
}
