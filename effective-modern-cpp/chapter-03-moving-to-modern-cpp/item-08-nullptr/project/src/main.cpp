#include <iostream>

void handle(int) {
    std::cout << "int\n";
}

void handle(char*) {
    std::cout << "pointer\n";
}

int main() {
    handle(nullptr);
    return 0;
}
