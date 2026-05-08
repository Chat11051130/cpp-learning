#include <iostream>
#include <string>
#include <utility>

class Person {
public:
    explicit Person(std::string name) : name_(std::move(name)) {}
    const std::string& name() const { return name_; }
private:
    std::string name_;
};

int main() {
    Person person{"Ada"};
    std::cout << person.name() << '\n';
    return 0;
}
