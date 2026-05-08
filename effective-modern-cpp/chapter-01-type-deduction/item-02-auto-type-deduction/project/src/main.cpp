#include <iostream>
#include <type_traits>

int main() {
    const int value = 7;
    auto copy = value;
    auto& alias = value;
    std::cout << std::boolalpha;
    std::cout << std::is_const_v<decltype(copy)> << '\n';
    std::cout << std::is_const_v<std::remove_reference_t<decltype(alias)>> << '\n';
    return 0;
}
