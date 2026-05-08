#include <iostream>
#include <type_traits>

int main() {
    using LRef = int&;
    using Collapsed = LRef&&;
    static_assert(std::is_lvalue_reference_v<Collapsed>);
    int value = 1;
    Collapsed alias = value;
    alias = 2;
    std::cout << value << '\n';
    return 0;
}
