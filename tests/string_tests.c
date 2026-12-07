#include <rktest/rktest.h>

#ifndef RKTEST_FAILING_TESTS
const char* str1 = "hello";
const char* str2 = "world";
#else
const char* str1 = "elloh";
const char* str2 = "dlorw";
#endif

TEST(string_tests, strings_equal) {
	ASSERT_STREQ(str1, "hello");
	EXPECT_STREQ(str1, "hello");
}

TEST(string_tests, strings_equal_info) {
	ASSERT_STREQ(str2, "world", INFO("str2 = %s", str2));
	EXPECT_STREQ(str2, "world", INFO("str2 = %s", str2));
}

TEST(string_tests, strings_not_equal) {
	ASSERT_STRNE(str1, "hello123");
	EXPECT_STRNE(str1, "hello123");
}

TEST(string_tests, strings_not_equal_info) {
	ASSERT_STRNE(str2, "world123", INFO("str2 = %s", str2));
	EXPECT_STRNE(str2, "world123", INFO("str2 = %s", str2));
}

TEST(string_tests, strings_case_equal) {
	ASSERT_CASE_STREQ(str1, "Hello");
	EXPECT_CASE_STREQ(str1, "hello");
}

TEST(string_tests, strings_case_equal_info) {
	ASSERT_CASE_STREQ(str2, "World", INFO("str2 = %s", str2));
	EXPECT_CASE_STREQ(str2, "world", INFO("str2 = %s", str2));
}

TEST(string_tests, strings_case_not_equal) {
	ASSERT_CASE_STRNE(str1, "Hello123");
	EXPECT_CASE_STRNE(str1, "hello123");
}

TEST(string_tests, strings_case_not_equal_info) {
	ASSERT_CASE_STRNE(str2, "World123", INFO("str2 = %s", str2));
	EXPECT_CASE_STRNE(str2, "world123", INFO("str2 = %s", str2));
}
