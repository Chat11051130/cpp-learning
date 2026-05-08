#include <iostream>
#include <thread>

int main() {
    std::thread worker([] {
        std::cout << "work\n";
    });
    if (worker.joinable()) {
        worker.join();
    }
    return 0;
}
