#include <algorithm>
#include <iostream>
#include <memory>

class Buffer {
public:
    explicit Buffer(int size) : size_(size), data_(std::make_unique<int[]>(size)) {}

    Buffer(const Buffer& other) : Buffer(other.size_) {
        std::copy(other.data_.get(), other.data_.get() + size_, data_.get());
    }

    Buffer& operator=(const Buffer& other) {
        if (this != &other) {
            Buffer copy(other);
            swap(copy);
        }
        return *this;
    }

    Buffer(Buffer&&) noexcept = default;
    Buffer& operator=(Buffer&&) noexcept = default;
    ~Buffer() = default;

    void set(int index, int value) {
        data_[index] = value;
    }

    int get(int index) const {
        return data_[index];
    }

    void swap(Buffer& other) noexcept {
        std::swap(size_, other.size_);
        std::swap(data_, other.data_);
    }

private:
    int size_;
    std::unique_ptr<int[]> data_;
};

int main() {
    Buffer first{3};
    first.set(0, 42);
    Buffer second = first;
    std::cout << second.get(0) << '\n';
    return 0;
}
