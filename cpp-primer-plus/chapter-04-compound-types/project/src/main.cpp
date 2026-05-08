#include <array>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct Student {
    std::string name;
    int score;
};

int main() {
    std::array<int, 3> fixed_scores{80, 90, 100};
    std::vector<Student> students{{"Ada", fixed_scores[0]}, {"Bjarne", fixed_scores[2]}};
    auto owned_score = std::make_unique<int>(students.front().score);

    std::cout << students.front().name << ": " << *owned_score << '\n';
    std::cout << "vector size: " << students.size() << '\n';
    return 0;
}
