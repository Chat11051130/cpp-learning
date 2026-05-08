#include <array>
#include <iostream>
#include <utility>

int main() {
    std::array<int, 3> values{1, 2, 3};
    auto moved = std::move(values);
    std::cout << moved.size() << ':' << moved[0] << '\n';
    return 0;
}
