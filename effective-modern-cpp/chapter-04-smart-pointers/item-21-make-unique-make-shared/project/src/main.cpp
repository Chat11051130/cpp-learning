#include <iostream>
#include <memory>
#include <string>

int main() {
    auto unique_name = std::make_unique<std::string>("unique");
    auto shared_name = std::make_shared<std::string>("shared");
    std::cout << *unique_name << ':' << *shared_name << '\n';
    return 0;
}
