#include <iostream>
#include <utility>
#include <vector>

template <typename Container, typename Index>
decltype(auto) access(Container&& container, Index index) {
    return std::forward<Container>(container)[index];
}

int main() {
    std::vector<int> values{1, 2, 3};
    access(values, 0) = 9;
    std::cout << values.front() << '\n';
    return 0;
}
