# centralize-account-validation-refactor

## Refactoring notes

**Before:** `AccountWorkflows` violated DRY. It had three identical password checks (`validForRegistration`, `validForReset`, `validForImport`), and it stored the minimum length itself. Any change to the rules had to be made in three places.

**After:** All password rules live in one `PasswordPolicy` class: minimum length (default 8, range 4–20), at least one uppercase letter, at least one digit, and the new rule that the password must not contain the username (case-insensitive). `createAccount`, `resetPassword` and `importAccount` delegate to `PasswordPolicy::isValid()`. Public method signatures and the check order are unchanged.

## Class diagram

Generated with `make uml` (requires clang-uml: `add-apt-repository ppa:bkryza/clang-uml && apt install clang-uml`).

<!-- uml:start -->
<!-- uml:end -->
