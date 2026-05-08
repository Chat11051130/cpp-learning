#include <iostream>
#include <thread>

class JoiningThread {
public:
    explicit JoiningThread(std::thread thread) : thread_(std::move(thread)) {}
    ~JoiningThread() {
        if (thread_.joinable()) {
            thread_.join();
        }
    }
    JoiningThread(const JoiningThread&) = delete;
    JoiningThread& operator=(const JoiningThread&) = delete;
private:
    std::thread thread_;
};

int main() {
    JoiningThread worker{std::thread([] {
        std::cout << "joined\n";
    })};
    return 0;
}
