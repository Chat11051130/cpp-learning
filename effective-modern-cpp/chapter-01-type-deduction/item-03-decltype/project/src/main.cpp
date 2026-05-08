#include <iostream>
#include <type_traits>

int main() {
    int value = 10;
    decltype((value)) alias = value;
    alias = 20;
    static_assert(std::is_lvalue_reference_v<decltype(alias)>);
    std::cout << value << '\n';
    return 0;
}
