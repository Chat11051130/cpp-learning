#include <iostream>
#include <limits>

int main() {
    int signed_value = 42;
    unsigned int wrapped = std::numeric_limits<unsigned int>::max();
    wrapped += 1U;

    double precise_enough = 0.1 + 0.2;
    const auto answer = signed_value;

    std::cout << "int bytes: " << sizeof(int) << '\n';
    std::cout << "unsigned wrap: " << wrapped << '\n';
    std::cout << "floating sum: " << precise_enough << '\n';
    std::cout << "answer: " << answer << '\n';
    return 0;
}
