#include <iomanip>
#include <iostream>
#include <limits>

int main() {
    int value = 42;
    const double sum = 0.1 + 0.2;
    std::cout << "sizeof int: " << sizeof(value) << '\n';
    std::cout << "int max: " << std::numeric_limits<int>::max() << '\n';
    std::cout << "address: " << &value << '\n';
    std::cout << std::setprecision(17) << "sum: " << sum << '\n';
    return 0;
}
