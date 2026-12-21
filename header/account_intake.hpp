#pragma once

// AccountIntake is provided. Do not modify it.

#include <string>

#include "account_workflows.hpp"

class AccountIntake {
    AccountWorkflows workflows;

public:
    AccountIntake() = default;

    bool setMinimumLength(int length);
    int minimumLength() const;

    std::string createAccount(const std::string& username, const std::string& password);
    std::string resetPassword(const std::string& username, const std::string& password) const;
    std::string importAccount(const std::string& username, const std::string& password);

    int accountCount() const;
};
