#include <iostream>

namespace lesson {
int next_id() {
    static int id = 0;
    return ++id;
}
}

int main() {
    std::cout << "id: " << lesson::next_id() << '\n';
    std::cout << "id: " << lesson::next_id() << '\n';
    return 0;
}
