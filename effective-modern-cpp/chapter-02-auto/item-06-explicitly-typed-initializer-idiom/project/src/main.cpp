#include <iostream>
#include <vector>

int main() {
    std::vector<bool> flags{true, false};
    auto first = static_cast<bool>(flags[0]);
    std::cout << std::boolalpha << first << '\n';
    return 0;
}
