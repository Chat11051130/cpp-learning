#include <iostream>

int square(int value);

int main() {
    int value = 6;
    std::cout << "value = " << value << std::endl;
    std::cout << "square = " << square(value) << std::endl;
    return 0;
}

int square(int value) {
    return value * value;
}
