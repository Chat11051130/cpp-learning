#include <atomic>
#include <iostream>

int main() {
    std::atomic<int> counter{0};
    counter.fetch_add(1);
    volatile int hardware_like_value = 7;
    std::cout << counter.load() << ':' << hardware_like_value << '\n';
    return 0;
}
