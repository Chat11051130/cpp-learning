#include <iostream>
#include <memory>

int main() {
    std::weak_ptr<int> observer;
    {
        auto shared = std::make_shared<int>(9);
        observer = shared;
        if (auto locked = observer.lock()) {
            std::cout << *locked << '\n';
        }
    }
    std::cout << std::boolalpha << observer.expired() << '\n';
    return 0;
}
