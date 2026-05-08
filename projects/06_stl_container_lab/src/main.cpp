#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> values{3, 1, 2};
    std::sort(values.begin(), values.end());
    for (auto value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
    return 0;
}
