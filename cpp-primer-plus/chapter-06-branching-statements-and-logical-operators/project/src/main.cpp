#include <iostream>
#include <string>

int main() {
    int score = 87;
    bool passed = score >= 60;
    std::string grade;

    if (score >= 90) {
        grade = "A";
    } else if (score >= 80) {
        grade = "B";
    } else {
        grade = "Needs practice";
    }

    if (passed && !grade.empty()) {
        std::cout << "grade: " << grade << '\n';
    }
    return 0;
}
