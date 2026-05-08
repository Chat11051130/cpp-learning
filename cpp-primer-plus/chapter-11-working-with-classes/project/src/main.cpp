#include <iostream>

class Vec2 {
public:
    Vec2(double x, double y) : x_(x), y_(y) {}

    Vec2 operator+(const Vec2& other) const {
        return Vec2{x_ + other.x_, y_ + other.y_};
    }

    friend std::ostream& operator<<(std::ostream& out, const Vec2& value) {
        return out << '(' << value.x_ << ", " << value.y_ << ')';
    }

private:
    double x_;
    double y_;
};

int main() {
    Vec2 first{1.0, 2.0};
    Vec2 second{3.0, 4.0};
    std::cout << first + second << '\n';
    return 0;
}
