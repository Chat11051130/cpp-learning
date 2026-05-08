#include <iostream>
#include <string>
#include <vector>

template <typename T>
class Stack {
public:
    void push(T value) {
        values_.push_back(std::move(value));
    }

    const T& top() const {
        return values_.back();
    }

private:
    std::vector<T> values_;
};

class Course {
public:
    explicit Course(std::string title) : title_(std::move(title)) {}
    const std::string& title() const { return title_; }
private:
    std::string title_;
};

int main() {
    Stack<Course> courses;
    courses.push(Course{"C++"});
    std::cout << courses.top().title() << '\n';
    return 0;
}
