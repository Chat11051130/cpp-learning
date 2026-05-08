#include <iostream>

class Token {
public:
    Token() = default;
    Token(const Token&) = delete;
    Token& operator=(const Token&) = delete;
};

int main() {
    Token token;
    std::cout << "token created\n";
    (void)token;
    return 0;
}
