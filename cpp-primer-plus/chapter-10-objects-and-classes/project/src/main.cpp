#include <iostream>
#include <string>

class Counter {
public:
    explicit Counter(std::string name) : name_(std::move(name)) {}

    void increment() {
        ++value_;
    }

    int value() const {
        return value_;
    }

    const std::string& name() const {
        return name_;
    }

private:
    std::string name_;
    int value_{0};
};

int main() {
    Counter counter{"visits"};
    counter.increment();
    counter.increment();
    std::cout << counter.name() << ": " << counter.value() << '\n';
    return 0;
}
