#include <iostream>
#include <mutex>

class Counter {
public:
    void increment() {
        std::lock_guard<std::mutex> lock(mutex_);
        ++value_;
    }

    int value() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return value_;
    }

private:
    mutable std::mutex mutex_;
    int value_{0};
};

int main() {
    Counter counter;
    counter.increment();
    std::cout << counter.value() << '\n';
    return 0;
}
