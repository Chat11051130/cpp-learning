#include <iostream>
#include <memory>

int main() {
    auto shared = std::make_shared<int>(42);
    auto another = shared;
    std::cout << *another << ':' << shared.use_count() << '\n';
    return 0;
}
