#include <iostream>
#include <string>
#include <utility>

void consume(const std::string& value) {
    std::cout << "copy view: " << value << '\n';
}

void consume(std::string&& value) {
    std::cout << "move view: " << value << '\n';
}

template <typename T>
void relay(T&& value) {
    consume(std::forward<T>(value));
}

int main() {
    std::string text = "alpha";
    relay(text);
    relay(std::string{"beta"});
    return 0;
}
