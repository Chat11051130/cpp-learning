#include <future>
#include <iostream>

int main() {
    auto result = std::async(std::launch::async, [] {
        return 21 * 2;
    });
    std::cout << result.get() << '\n';
    return 0;
}
