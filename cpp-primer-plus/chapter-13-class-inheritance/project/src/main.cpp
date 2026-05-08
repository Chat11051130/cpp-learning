#include <iostream>
#include <memory>
#include <vector>

class Account {
public:
    virtual ~Account() = default;
    virtual double yearly_fee() const = 0;
};

class SavingsAccount : public Account {
public:
    double yearly_fee() const override {
        return 0.0;
    }
};

int main() {
    std::vector<std::unique_ptr<Account>> accounts;
    accounts.push_back(std::make_unique<SavingsAccount>());

    for (const auto& account : accounts) {
        std::cout << "fee: " << account->yearly_fee() << '\n';
    }
    return 0;
}
