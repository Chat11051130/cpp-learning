#include <iostream>

int add(int lhs, int rhs) {
    return lhs + rhs;
}

void increment_by_pointer(int* value) {
    if (value != nullptr) {
        ++(*value);
    }
}

void increment_by_reference(int& value) {
    ++value;
}

int factorial(int value) {
    return value <= 1 ? 1 : value * factorial(value - 1);
}

int main() {
    int number = 4;
    increment_by_pointer(&number);
    increment_by_reference(number);
    int (*operation)(int, int) = add;

    std::cout << "number: " << number << '\n';
    std::cout << "sum: " << operation(2, 3) << '\n';
    std::cout << "factorial: " << factorial(5) << '\n';
    return 0;
}
