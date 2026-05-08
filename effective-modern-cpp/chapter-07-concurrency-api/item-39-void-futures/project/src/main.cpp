#include <future>
#include <iostream>

int main() {
    std::promise<void> ready;
    auto signal = ready.get_future();
    ready.set_value();
    signal.wait();
    std::cout << "ready\n";
    return 0;
}
