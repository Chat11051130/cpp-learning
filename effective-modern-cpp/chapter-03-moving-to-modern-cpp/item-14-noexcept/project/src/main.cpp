#include <iostream>
#include <utility>
#include <vector>

struct Buffer {
    std::vector<int> data;
};

void swap(Buffer& lhs, Buffer& rhs) noexcept {
    lhs.data.swap(rhs.data);
}

int main() {
    Buffer first{{1}};
    Buffer second{{2}};
    swap(first, second);
    std::cout << first.data.front() << '\n';
    return 0;
}
