#include "account_workflows.hpp"



bool AccountWorkflows::setMinimumLength(int length) {
    return policy_.setMinimumLength(length);
}

int AccountWorkflows::minimumLength() const {
    return policy_.getMinimumLength();
}

std::string AccountWorkflows::createAccount(const std::string& username, const std::string& password) {
    if (!policy_.isValid(username, password))
        return "INVALID_PASSWORD";
    if (accounts_.count(username) > 0)
        return "DUPLICATE";
    accounts_.insert(username);
    return "REGISTERED";
}

std::string AccountWorkflows::resetPassword(const std::string& username, const std::string& password) const {
    if (accounts_.count(username) == 0)
        return "UNKNOWN_USER";
    return policy_.isValid(username,password) ? "RESET" : "INVALID_PASSWORD";
}

std::string AccountWorkflows::importAccount(const std::string& username, const std::string& password) {
    if (!policy_.isValid(username,password))
        return "INVALID_PASSWORD";
    if (accounts_.count(username) > 0)
        return "DUPLICATE";
    accounts_.insert(username);
    return "IMPORTED";
}

int AccountWorkflows::accountCount() const {
    return static_cast<int>(accounts_.size());
}
