#include <iostream>

enum class Status {
    ready,
    done
};

int main() {
    Status status = Status::ready;
    std::cout << static_cast<int>(status) << '\n';
    return 0;
}
