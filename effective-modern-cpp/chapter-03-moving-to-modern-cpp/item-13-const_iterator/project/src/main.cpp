#include <iostream>
#include <vector>

int main() {
    std::vector<int> values{4, 5, 6};
    auto it = values.cbegin();
    std::cout << *it << '\n';
    return 0;
}
