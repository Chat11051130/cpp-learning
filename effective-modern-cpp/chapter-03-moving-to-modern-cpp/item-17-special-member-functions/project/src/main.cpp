#include <iostream>
#include <string>

struct Record {
    std::string name;
    Record() = default;
    explicit Record(std::string value) : name(std::move(value)) {}
    ~Record() = default;
    Record(const Record&) = default;
    Record& operator=(const Record&) = default;
    Record(Record&&) noexcept = default;
    Record& operator=(Record&&) noexcept = default;
};

int main() {
    Record first{"alpha"};
    Record second = first;
    std::cout << second.name << '\n';
    return 0;
}
