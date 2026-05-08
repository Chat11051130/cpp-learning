#include <iostream>

int by_value(int value) {
    return value + 1;
}

void by_pointer(int* value) {
    if (value != nullptr) {
        *value += 1;
    }
}

void by_reference(int& value) {
    value += 1;
}

int main() {
    int value = 1;
    value = by_value(value);
    by_pointer(&value);
    by_reference(value);
    std::cout << value << '\n';
    return 0;
}
