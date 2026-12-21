#include "account_intake.hpp"

bool AccountIntake::setMinimumLength(int length) {
    return workflows.setMinimumLength(length);
}

int AccountIntake::minimumLength() const {
    return workflows.minimumLength();
}

std::string AccountIntake::createAccount(const std::string& username, const std::string& password) {
    return workflows.createAccount(username, password);
}

std::string AccountIntake::resetPassword(const std::string& username, const std::string& password) const {
    return workflows.resetPassword(username, password);
}

std::string AccountIntake::importAccount(const std::string& username, const std::string& password) {
    return workflows.importAccount(username, password);
}

int AccountIntake::accountCount() const {
    return workflows.accountCount();
}
