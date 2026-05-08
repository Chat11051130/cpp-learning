#include <iostream>
#include <string>
#include <utility>

class Trace {
public:
    explicit Trace(std::string name) : name_(std::move(name)) {}
    Trace(const Trace& other) : name_(other.name_) { std::cout << "copy\n"; }
    Trace(Trace&& other) noexcept : name_(std::move(other.name_)) { std::cout << "move\n"; }
    Trace& operator=(const Trace& other) {
        name_ = other.name_;
        std::cout << "copy assign\n";
        return *this;
    }
    Trace& operator=(Trace&& other) noexcept {
        name_ = std::move(other.name_);
        std::cout << "move assign\n";
        return *this;
    }
    const std::string& name() const { return name_; }
private:
    std::string name_;
};

int main() {
    Trace first{"first"};
    Trace second = first;
    Trace third = std::move(second);
    std::cout << third.name() << '\n';
    return 0;
}
