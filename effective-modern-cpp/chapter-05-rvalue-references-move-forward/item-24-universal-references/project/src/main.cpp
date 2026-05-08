#include <iostream>
#include <type_traits>

template <typename T>
void inspect(T&& value) {
    std::cout << std::boolalpha << std::is_lvalue_reference_v<T> << ':' << value << '\n';
}

int main() {
    int value = 5;
    inspect(value);
    inspect(6);
    return 0;
}
