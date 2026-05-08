#include <iostream>
#include <string>

class Resource {
public:
    explicit Resource(std::string name) : name_(std::move(name)) {
        std::cout << "acquire " << name_ << '\n';
    }

    ~Resource() {
        std::cout << "release " << name_ << '\n';
    }

private:
    std::string name_;
};

int main() {
    Resource resource{"handle"};
    std::cout << "using resource\n";
    return 0;
}
