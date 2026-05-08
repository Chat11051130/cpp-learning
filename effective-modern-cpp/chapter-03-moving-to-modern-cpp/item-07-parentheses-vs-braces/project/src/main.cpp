#include <iostream>
#include <vector>

int main() {
    std::vector<int> repeated(3, 1);
    std::vector<int> listed{3, 1};
    std::cout << repeated.size() << ':' << listed.size() << '\n';
    return 0;
}
