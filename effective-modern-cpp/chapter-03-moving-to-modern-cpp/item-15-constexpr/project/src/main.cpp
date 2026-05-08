#include <iostream>

constexpr int square(int value) {
    return value * value;
}

int main() {
    constexpr int result = square(6);
    std::cout << result << '\n';
    return 0;
}
