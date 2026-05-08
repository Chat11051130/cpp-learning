#include <iostream>
#include <type_traits>

template <typename T>
void inspect(T value) {
    std::cout << std::boolalpha << std::is_integral_v<T> << ':' << value << '\n';
}

int main() {
    const int number = 42;
    inspect(number);
    return 0;
}
