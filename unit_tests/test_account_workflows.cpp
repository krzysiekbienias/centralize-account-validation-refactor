#include "account_workflows.hpp"
#include <gtest/gtest.h>

TEST(AccountWorkflowsTest, StartsWithNoAccounts) {
    AccountWorkflows workflows;
    EXPECT_EQ(workflows.accountCount(), 0);
}

TEST(AccountWorkflowsTest, DefaultMinimumLengthIsEight) {
    AccountWorkflows workflows;
    EXPECT_EQ(workflows.minimumLength(), 8);
}

TEST(AccountWorkflowsTest, SetMinimumLengthAcceptsBoundaries) {
    AccountWorkflows workflows;
    EXPECT_TRUE(workflows.setMinimumLength(4));
    EXPECT_EQ(workflows.minimumLength(), 4);
    EXPECT_TRUE(workflows.setMinimumLength(20));
    EXPECT_EQ(workflows.minimumLength(), 20);
}

TEST(AccountWorkflowsTest, SetMinimumLengthRejectsOutOfRangeAndKeepsPreviousValue) {
    AccountWorkflows workflows;
    EXPECT_FALSE(workflows.setMinimumLength(3));
    EXPECT_FALSE(workflows.setMinimumLength(21));
    EXPECT_EQ(workflows.minimumLength(), 8);
}

// --- createAccount ---

TEST(AccountWorkflowsTest, CreateAccountRegistersValidAccount) {
    AccountWorkflows workflows;
    EXPECT_EQ(workflows.createAccount("bob", "Secret123"), "REGISTERED");
    EXPECT_EQ(workflows.accountCount(), 1);
}

TEST(AccountWorkflowsTest, CreateAccountRejectsTooShortPassword) {
    AccountWorkflows workflows;
    EXPECT_EQ(workflows.createAccount("bob", "Abcdef1"), "INVALID_PASSWORD");
    EXPECT_EQ(workflows.accountCount(), 0);
}

TEST(AccountWorkflowsTest, CreateAccountRejectsPasswordWithoutUppercase) {
    AccountWorkflows workflows;
    EXPECT_EQ(workflows.createAccount("bob", "secret123"), "INVALID_PASSWORD");
}

TEST(AccountWorkflowsTest, CreateAccountRejectsPasswordWithoutDigit) {
    AccountWorkflows workflows;
    EXPECT_EQ(workflows.createAccount("bob", "SecretPass"), "INVALID_PASSWORD");
}

TEST(AccountWorkflowsTest, CreateAccountRejectsPasswordContainingUsername) {
    AccountWorkflows workflows;
    EXPECT_EQ(workflows.createAccount("bob", "XxBOB1234"), "INVALID_PASSWORD");
    EXPECT_EQ(workflows.accountCount(), 0);
}

TEST(AccountWorkflowsTest, CreateAccountRejectsDuplicate) {
    AccountWorkflows workflows;
    ASSERT_EQ(workflows.createAccount("bob", "Secret123"), "REGISTERED");
    EXPECT_EQ(workflows.createAccount("bob", "Other4567"), "DUPLICATE");
    EXPECT_EQ(workflows.accountCount(), 1);
}

TEST(AccountWorkflowsTest, CreateAccountChecksPasswordBeforeDuplicate) {
    AccountWorkflows workflows;
    ASSERT_EQ(workflows.createAccount("bob", "Secret123"), "REGISTERED");
    EXPECT_EQ(workflows.createAccount("bob", "weak"), "INVALID_PASSWORD");
}

TEST(AccountWorkflowsTest, CreateAccountUsesChangedMinimumLength) {
    AccountWorkflows workflows;
    ASSERT_TRUE(workflows.setMinimumLength(12));
    EXPECT_EQ(workflows.createAccount("bob", "Secret123"), "INVALID_PASSWORD");
    EXPECT_EQ(workflows.createAccount("bob", "Secret123456"), "REGISTERED");
}

// --- resetPassword ---

TEST(AccountWorkflowsTest, ResetPasswordRejectsUnknownUser) {
    AccountWorkflows workflows;
    EXPECT_EQ(workflows.resetPassword("bob", "Secret123"), "UNKNOWN_USER");
}

TEST(AccountWorkflowsTest, ResetPasswordChecksUserExistenceBeforePassword) {
    AccountWorkflows workflows;
    EXPECT_EQ(workflows.resetPassword("bob", "weak"), "UNKNOWN_USER");
}

TEST(AccountWorkflowsTest, ResetPasswordAcceptsValidPassword) {
    AccountWorkflows workflows;
    ASSERT_EQ(workflows.createAccount("bob", "Secret123"), "REGISTERED");
    EXPECT_EQ(workflows.resetPassword("bob", "NewPass456"), "RESET");
}

TEST(AccountWorkflowsTest, ResetPasswordRejectsInvalidPassword) {
    AccountWorkflows workflows;
    ASSERT_EQ(workflows.createAccount("bob", "Secret123"), "REGISTERED");
    EXPECT_EQ(workflows.resetPassword("bob", "short1A"), "INVALID_PASSWORD");
    EXPECT_EQ(workflows.resetPassword("bob", "nouppercase1"), "INVALID_PASSWORD");
    EXPECT_EQ(workflows.resetPassword("bob", "NoDigitsHere"), "INVALID_PASSWORD");
}

TEST(AccountWorkflowsTest, ResetPasswordRejectsPasswordContainingUsername) {
    AccountWorkflows workflows;
    ASSERT_EQ(workflows.createAccount("bob", "Secret123"), "REGISTERED");
    EXPECT_EQ(workflows.resetPassword("bob", "MyBob12345"), "INVALID_PASSWORD");
}

TEST(AccountWorkflowsTest, ResetPasswordDoesNotChangeAccountCount) {
    AccountWorkflows workflows;
    ASSERT_EQ(workflows.createAccount("bob", "Secret123"), "REGISTERED");
    workflows.resetPassword("bob", "NewPass456");
    EXPECT_EQ(workflows.accountCount(), 1);
}

// --- importAccount ---

TEST(AccountWorkflowsTest, ImportAccountImportsValidAccount) {
    AccountWorkflows workflows;
    EXPECT_EQ(workflows.importAccount("alice", "Secret123"), "IMPORTED");
    EXPECT_EQ(workflows.accountCount(), 1);
}

TEST(AccountWorkflowsTest, ImportAccountRejectsInvalidPassword) {
    AccountWorkflows workflows;
    EXPECT_EQ(workflows.importAccount("alice", "secret"), "INVALID_PASSWORD");
    EXPECT_EQ(workflows.accountCount(), 0);
}

TEST(AccountWorkflowsTest, ImportAccountRejectsPasswordContainingUsername) {
    AccountWorkflows workflows;
    EXPECT_EQ(workflows.importAccount("alice", "ALICE12345"), "INVALID_PASSWORD");
}

TEST(AccountWorkflowsTest, ImportAccountRejectsDuplicateOfRegisteredAccount) {
    AccountWorkflows workflows;
    ASSERT_EQ(workflows.createAccount("alice", "Secret123"), "REGISTERED");
    EXPECT_EQ(workflows.importAccount("alice", "Other4567"), "DUPLICATE");
    EXPECT_EQ(workflows.accountCount(), 1);
}

TEST(AccountWorkflowsTest, ImportAccountChecksPasswordBeforeDuplicate) {
    AccountWorkflows workflows;
    ASSERT_EQ(workflows.importAccount("alice", "Secret123"), "IMPORTED");
    EXPECT_EQ(workflows.importAccount("alice", "weak"), "INVALID_PASSWORD");
}

TEST(AccountWorkflowsTest, CreateAccountRejectsDuplicateOfImportedAccount) {
    AccountWorkflows workflows;
    ASSERT_EQ(workflows.importAccount("alice", "Secret123"), "IMPORTED");
    EXPECT_EQ(workflows.createAccount("alice", "Other4567"), "DUPLICATE");
}

// --- shared policy ---

TEST(AccountWorkflowsTest, AllWorkflowsApplyTheSameMinimumLength) {
    AccountWorkflows workflows;
    ASSERT_TRUE(workflows.setMinimumLength(4));
    EXPECT_EQ(workflows.createAccount("bob", "Ab12"), "REGISTERED");
    EXPECT_EQ(workflows.importAccount("eve", "Cd34"), "IMPORTED");
    EXPECT_EQ(workflows.resetPassword("bob", "Ef56"), "RESET");
}
