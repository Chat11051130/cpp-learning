#include <iostream>
#include <stdexcept>

double divide(double lhs, double rhs) {
    if (rhs == 0.0) {
        throw std::invalid_argument("division by zero");
    }
    return lhs / rhs;
}

int main() {
    try {
        std::cout << divide(10.0, 2.0) << '\n';
        std::cout << divide(10.0, 0.0) << '\n';
    } catch (const std::exception& error) {
        std::cout << "error: " << error.what() << '\n';
    }
    return 0;
}
