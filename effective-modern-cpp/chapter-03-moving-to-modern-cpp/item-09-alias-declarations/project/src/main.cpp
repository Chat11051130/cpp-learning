#include <iostream>
#include <vector>

template <typename T>
using Vec = std::vector<T>;

int main() {
    Vec<int> values{1, 2, 3};
    std::cout << values.size() << '\n';
    return 0;
}
