#include "password_policy.hpp"
#include <gtest/gtest.h>

TEST(PasswordPolicyTest, DefaultMinimumLengthIsEight) {
    PasswordPolicy policy;
    EXPECT_EQ(policy.getMinimumLength(), 8);
}

TEST(PasswordPolicyTest, AcceptsPasswordMeetingAllRules) {
    PasswordPolicy policy;
    EXPECT_TRUE(policy.isValid("bob", "Secret123"));
}

TEST(PasswordPolicyTest, AcceptsPasswordExactlyAtMinimumLength) {
    PasswordPolicy policy;
    EXPECT_TRUE(policy.isValid("bob", "Abcdefg1"));
}

TEST(PasswordPolicyTest, RejectsPasswordOneCharBelowMinimumLength) {
    PasswordPolicy policy;
    EXPECT_FALSE(policy.isValid("bob", "Abcdef1"));
}

TEST(PasswordPolicyTest, RejectsPasswordWithoutUppercase) {
    PasswordPolicy policy;
    EXPECT_FALSE(policy.isValid("bob", "secret123"));
}

TEST(PasswordPolicyTest, RejectsPasswordWithoutDigit) {
    PasswordPolicy policy;
    EXPECT_FALSE(policy.isValid("bob", "SecretPass"));
}

TEST(PasswordPolicyTest, RejectsPasswordEqualToUsername) {
    PasswordPolicy policy;
    EXPECT_FALSE(policy.isValid("Johnny123", "Johnny123"));
}

TEST(PasswordPolicyTest, RejectsPasswordContainingUsername) {
    PasswordPolicy policy;
    EXPECT_FALSE(policy.isValid("bob", "Xxbob1234"));
}

TEST(PasswordPolicyTest, RejectsPasswordContainingUsernameCaseInsensitive) {
    PasswordPolicy policy;
    EXPECT_FALSE(policy.isValid("bob", "XxBOB1234"));
    EXPECT_FALSE(policy.isValid("BoB", "Xxbob1234"));
}

TEST(PasswordPolicyTest, AcceptsPasswordContainingOnlyPartOfUsername) {
    PasswordPolicy policy;
    EXPECT_TRUE(policy.isValid("bobby", "XxBob1234"));
}

TEST(PasswordPolicyTest, SetMinimumLengthAcceptsBoundaries) {
    PasswordPolicy policy;
    EXPECT_TRUE(policy.setMinimumLength(4));
    EXPECT_EQ(policy.getMinimumLength(), 4);
    EXPECT_TRUE(policy.setMinimumLength(20));
    EXPECT_EQ(policy.getMinimumLength(), 20);
}

TEST(PasswordPolicyTest, SetMinimumLengthRejectsOutOfRangeAndKeepsPreviousValue) {
    PasswordPolicy policy;
    EXPECT_FALSE(policy.setMinimumLength(3));
    EXPECT_FALSE(policy.setMinimumLength(21));
    EXPECT_EQ(policy.getMinimumLength(), 8);
}

TEST(PasswordPolicyTest, LoweredMinimumLengthAllowsShorterPassword) {
    PasswordPolicy policy;
    ASSERT_TRUE(policy.setMinimumLength(4));
    EXPECT_TRUE(policy.isValid("bob", "Ab12"));
    EXPECT_FALSE(policy.isValid("bob", "Ab1"));
}

TEST(PasswordPolicyTest, RaisedMinimumLengthRejectsPreviouslyValidPassword) {
    PasswordPolicy policy;
    ASSERT_TRUE(policy.isValid("bob", "Secret123"));
    ASSERT_TRUE(policy.setMinimumLength(12));
    EXPECT_FALSE(policy.isValid("bob", "Secret123"));
    EXPECT_TRUE(policy.isValid("bob", "Secret123456"));
}
