#include <iostream>

template <typename T>
T max_value(T lhs, T rhs) {
    return lhs > rhs ? lhs : rhs;
}

template <typename T>
class Box {
public:
    explicit Box(T value) : value_(value) {}
    const T& value() const { return value_; }
private:
    T value_;
};

int main() {
    Box<int> box{max_value(3, 7)};
    std::cout << box.value() << '\n';
    return 0;
}
