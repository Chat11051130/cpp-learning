#include <iostream>
#include <limits>

int main() {
    int age = 0;
    std::cout << "Enter age: ";
    if (!(std::cin >> age)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input\n";
        return 1;
    }
    std::cout << "Age next year: " << age + 1 << '\n';
    return 0;
}
