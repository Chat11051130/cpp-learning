#include <iostream>
#include <memory>

class Widget {
public:
    Widget() : impl_(std::make_unique<Impl>()) {}
    int value() const { return impl_->value; }
private:
    struct Impl {
        int value{42};
    };
    std::unique_ptr<Impl> impl_;
};

int main() {
    Widget widget;
    std::cout << widget.value() << '\n';
    return 0;
}
