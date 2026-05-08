#include <initializer_list>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

template <typename... Args>
auto make_text(Args&&... args) {
    return std::make_unique<std::string>(std::forward<Args>(args)...);
}

int main() {
    auto text = make_text(3, 'x');
    std::initializer_list<int> values{1, 2, 3};
    std::cout << *text << ':' << values.size() << '\n';
    return 0;
}
