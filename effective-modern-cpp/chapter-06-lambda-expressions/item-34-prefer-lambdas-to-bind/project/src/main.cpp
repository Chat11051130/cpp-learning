#include <iostream>

int main() {
    auto add = [](int lhs, int rhs) {
        return lhs + rhs;
    };
    std::cout << add(2, 3) << '\n';
    return 0;
}
