#include <iostream>
#include <string_view>

void log_name(std::string_view name) {
    std::cout << name << '\n';
}

void log_name(int id) {
    std::cout << "id:" << id << '\n';
}

int main() {
    log_name("Ada");
    log_name(7);
    return 0;
}
