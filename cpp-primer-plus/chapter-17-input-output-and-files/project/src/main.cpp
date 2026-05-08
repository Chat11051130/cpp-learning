#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    const char* file_name = "chapter17_sample.txt";
    {
        std::ofstream output(file_name);
        output << "alpha 10\n";
    }

    std::ifstream input(file_name);
    std::string name;
    int value = 0;
    if (input >> name >> value) {
        std::ostringstream line;
        line << name << ':' << value;
        std::cout << line.str() << '\n';
    }
    return 0;
}
