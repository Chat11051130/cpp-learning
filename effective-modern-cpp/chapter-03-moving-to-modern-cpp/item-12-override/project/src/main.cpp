#include <iostream>

class Base {
public:
    virtual ~Base() = default;
    virtual int value() const {
        return 1;
    }
};

class Derived : public Base {
public:
    int value() const override {
        return 2;
    }
};

int main() {
    Derived object;
    const Base& base = object;
    std::cout << base.value() << '\n';
    return 0;
}
