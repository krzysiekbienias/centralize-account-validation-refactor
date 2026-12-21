#pragma once

// Task: remove the three copies of password validation in AccountWorkflows (DRY).
// - Add a PasswordPolicy class that owns the minimum length and every password check,
//   including the new rule that the password must not contain the username (case-insensitive).
// - createAccount, resetPassword, and importAccount all delegate to that one policy.
// - Keep the documented check order: password before duplicate; for reset, user existence first.
// Do not modify AccountIntake or any public method signature.

#include <string>
#include <unordered_set>

class AccountWorkflows {
private:
    std::unordered_set<std::string> accounts;
    int minimum = 8;

    bool validForRegistration(const std::string& password) const;
    bool validForReset(const std::string& password) const;
    bool validForImport(const std::string& password) const;

public:
    AccountWorkflows() = default;

    bool setMinimumLength(int length);
    int minimumLength() const;

    std::string createAccount(const std::string& username, const std::string& password);
    std::string resetPassword(const std::string& username, const std::string& password) const;
    std::string importAccount(const std::string& username, const std::string& password);

    int accountCount() const;
};
