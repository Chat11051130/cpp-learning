#include <iostream>
#include <sstream>
#include <vector>

int main() {
    std::vector<int> values{1, 2, 3, 4, 5};
    int sum = 0;

    for (int value : values) {
        sum += value;
    }

    std::istringstream input{"10 20 stop"};
    int parsed = 0;
    int count = 0;
    while (input >> parsed) {
        ++count;
    }

    std::cout << "sum: " << sum << '\n';
    std::cout << "parsed values: " << count << '\n';
    return 0;
}
