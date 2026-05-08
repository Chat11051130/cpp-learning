#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> words;
    words.emplace_back(3, 'x');
    std::cout << words.front() << '\n';
    return 0;
}
