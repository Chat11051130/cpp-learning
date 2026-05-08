#include <iostream>
#include <vector>

int main() {
    std::vector<int> values{1, 2, 3};
    auto total = 0;
    for (auto value : values) {
        total += value;
    }
    std::cout << total << '\n';
    return 0;
}
