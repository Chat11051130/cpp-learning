#include <iostream>
#include <string>
#include <type_traits>

template <typename T>
void print_integral(T value) requires std::is_integral_v<T> {
    std::cout << value << '\n';
}

int main() {
    print_integral(42);
    return 0;
}
