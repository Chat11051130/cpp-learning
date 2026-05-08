#include <future>
#include <iostream>

int main() {
    auto result = std::async(std::launch::deferred, [] {
        return 10;
    });
    std::cout << result.get() << '\n';
    return 0;
}
