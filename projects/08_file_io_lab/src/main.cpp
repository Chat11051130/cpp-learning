#include <fstream>
#include <iostream>
#include <string>

int main() {
    const char* file_name = "file_io_lab.txt";
    {
        std::ofstream output(file_name);
        output << "value 42\n";
    }

    std::ifstream input(file_name);
    std::string name;
    int value = 0;
    if (input >> name >> value) {
        std::cout << name << ':' << value << '\n';
    } else {
        std::cout << "read failed\n";
    }
    return 0;
}
