#include "account_workflows.hpp"

bool AccountWorkflows::validForRegistration(const std::string& password) const {
    bool upper = false, digit = false;
    for (char ch : password) {
        upper = upper || (ch >= 'A' && ch <= 'Z');
        digit = digit || (ch >= '0' && ch <= '9');
    }
    return static_cast<int>(password.size()) >= minimum && upper && digit;
}

bool AccountWorkflows::validForReset(const std::string& password) const {
    bool upper = false, digit = false;
    for (char ch : password) {
        upper = upper || (ch >= 'A' && ch <= 'Z');
        digit = digit || (ch >= '0' && ch <= '9');
    }
    return static_cast<int>(password.size()) >= minimum && upper && digit;
}

bool AccountWorkflows::validForImport(const std::string& password) const {
    bool upper = false, digit = false;
    for (char ch : password) {
        upper = upper || (ch >= 'A' && ch <= 'Z');
        digit = digit || (ch >= '0' && ch <= '9');
    }
    return static_cast<int>(password.size()) >= minimum && upper && digit;
}

bool AccountWorkflows::setMinimumLength(int length) {
    if (length < 4 || length > 20)
        return false;
    minimum = length;
    return true;
}

int AccountWorkflows::minimumLength() const {
    return minimum;
}

std::string AccountWorkflows::createAccount(const std::string& username, const std::string& password) {
    if (!validForRegistration(password))
        return "INVALID_PASSWORD";
    if (accounts.count(username) > 0)
        return "DUPLICATE";
    accounts.insert(username);
    return "REGISTERED";
}

std::string AccountWorkflows::resetPassword(const std::string& username, const std::string& password) const {
    if (accounts.count(username) == 0)
        return "UNKNOWN_USER";
    return validForReset(password) ? "RESET" : "INVALID_PASSWORD";
}

std::string AccountWorkflows::importAccount(const std::string& username, const std::string& password) {
    if (!validForImport(password))
        return "INVALID_PASSWORD";
    if (accounts.count(username) > 0)
        return "DUPLICATE";
    accounts.insert(username);
    return "IMPORTED";
}

int AccountWorkflows::accountCount() const {
    return static_cast<int>(accounts.size());
}
