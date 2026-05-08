#include <iostream>
#include <string>
#include <utility>

int main() {
    std::string source = "move";
    std::string target = std::move(source);
    std::cout << target << '\n';
    return 0;
}
