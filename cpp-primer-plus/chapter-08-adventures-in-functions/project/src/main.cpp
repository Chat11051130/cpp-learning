#include <iostream>
#include <string>

inline int doubled(int value) {
    return value * 2;
}

void print_name(const std::string& name = "student") {
    std::cout << "name: " << name << '\n';
}

int max_value(int lhs, int rhs) {
    return lhs > rhs ? lhs : rhs;
}

double max_value(double lhs, double rhs) {
    return lhs > rhs ? lhs : rhs;
}

template <typename T>
T add(T lhs, T rhs) {
    return lhs + rhs;
}

int main() {
    int value = 10;
    int& alias = value;
    alias = doubled(alias);

    print_name();
    std::cout << "value: " << value << '\n';
    std::cout << "max: " << max_value(3, 7) << '\n';
    std::cout << "add: " << add(1.5, 2.5) << '\n';
    return 0;
}
