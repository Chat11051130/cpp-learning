#include <iostream>
#include <vector>

int main() {
    int limit = 3;
    std::vector<int> values{1, 4, 5};
    auto is_large = [limit](int value) {
        return value > limit;
    };
    std::cout << std::boolalpha << is_large(values.back()) << '\n';
    return 0;
}
