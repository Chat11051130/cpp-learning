#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> words{"modern", "cpp", "stl"};
    std::sort(words.begin(), words.end());

    auto length = [](const std::string& word) {
        return word.size();
    };

    auto owner = std::make_unique<std::string>("resource");
    for (const auto& word : words) {
        std::cout << word << ": " << length(word) << '\n';
    }
    std::cout << *owner << '\n';
    return 0;
}
