#include <iostream>
#include <type_traits>

template <typename T>
void require_integral(T value) {
    static_assert(std::is_integral_v<T>);
    std::cout << value << '\n';
}

int main() {
    auto count = 3;
    require_integral(count);
    return 0;
}
