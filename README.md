# centralize-account-validation-refactor

## Refactoring notes

**Before:** `AccountWorkflows` violated DRY. It had three identical password checks (`validForRegistration`, `validForReset`, `validForImport`), and it stored the minimum length itself. Any change to the rules had to be made in three places.

**After:** All password rules live in one `PasswordPolicy` class: minimum length (default 8, range 4–20), at least one uppercase letter, at least one digit, and the new rule that the password must not contain the username (case-insensitive). `createAccount`, `resetPassword` and `importAccount` delegate to `PasswordPolicy::isValid()`. Public method signatures and the check order are unchanged.

## Class diagram

Generated with `make uml` (requires clang-uml: `add-apt-repository ppa:bkryza/clang-uml && apt install clang-uml`).

<!-- uml:start -->
```mermaid
classDiagram
    class C_0007786760624635931529["PasswordPolicy"]
    class C_0007786760624635931529 {
        +getMinimumLength() [const] int
        +isValid(const string & username, const string & password) [const] bool
        -lowerAscii(string text) string$
        +setMinimumLength(int lenght) bool
        -min_length_ : int
    }
    class C_0000713994093682247178["AccountWorkflows"]
    class C_0000713994093682247178 {
        +AccountWorkflows() [default] void
        +accountCount() [const] int
        +createAccount(const std::string & username, const std::string & password) std::string
        +importAccount(const std::string & username, const std::string & password) std::string
        +minimumLength() [const] int
        +resetPassword(const std::string & username, const std::string & password) [const] std::string
        +setMinimumLength(int length) bool
        -accounts_ : std::unordered_set&lt;std::string&gt;
        -policy_ : PasswordPolicy
    }
    class C_0010328358549035368006["AccountIntake"]
    class C_0010328358549035368006 {
        +AccountIntake() [default] void
        +accountCount() [const] int
        +createAccount(const std::string & username, const std::string & password) std::string
        +importAccount(const std::string & username, const std::string & password) std::string
        +minimumLength() [const] int
        +resetPassword(const std::string & username, const std::string & password) [const] std::string
        +setMinimumLength(int length) bool
        -workflows : AccountWorkflows
    }
    C_0000713994093682247178 o-- C_0007786760624635931529 : -policy_
    C_0010328358549035368006 o-- C_0000713994093682247178 : -workflows
```
<!-- uml:end -->
