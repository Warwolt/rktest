// rktest.h - v1.0.0 - public domain authored 2023 by Rasmus Källqvist
//
// RK Test is a small unit test library for C99 with an interface heavily based
// on Google Test, featuring self registering tests.
//
// Automatic test registration is implemented using compiler extensions common
// to Microsoft MSVC, AppleClang, and GCC, where data can be put in a dedicated
// memory section in the binary when compiled and retreived at run time.
//
// VERSION HISTORY
//
//   1.0.0 (2023-12-17) First release of RK Test
//
// LICENSE
//
//   See end of file for license information. RK Test is in the public domain.
//
// DEPENDENCIES
//
//    RK Test dependens on the standard math library.
//    Link to it by passing `-lm` to the compiler.
//
// USAGE
//
//   Include this file in whatever places need to refer to it. In EXACLTY ONE
//   source file, include the header with `DEFINE_RKTEST_IMPLEMENTATION` defined:
//
//      // rktest.c
//      #define DEFINE_RKTEST_IMPLEMENTATION
//      #include <rktest/rktest.h>
//
//      int main(int argc, const char* argv[]) {
//          return rktest_main(argc, argv);
//      }
//
//   This will define the implementation of RK Test.
//
// DEFINING TESTS
//
//   To define a test, create a source file e.g. `factorial_tests.c`, and
//   include `rktest.h` and use the TEST() macro.
//
//   TEST() takes two arguments, the name of the test suite (a collection of
//   tests) and the name of the current test. Typically, the test suite name
//   will be the same as the file name.
//
//      // factorial_tests.c
//      #include <rktest/rktest.h>
//
//      TEST(simple_tests, factorial_of_negative_is_one) {
//          EXPECT_EQ(factorial(-1), 1);
//          EXPECT_EQ(factorial(-42), 1);
//      }
//
//      TEST(simple_tests, factorial_of_zero_is_one) {
//          EXPECT_EQ(factorial(0), 1);
//      }
//
//      TEST(simple_tests, factorial_of_positive_numbers) {
//          EXPECT_EQ(factorial(3), 6);
//          EXPECT_EQ(factorial(4), 24);
//      }
//
//   Assuming that a file `rktest.c` defines `DEFINE_RKTEST_IMPLEMENTATION`, a
//   file `factorial.c` defines the code under test, and that the rktest header
//   is in a directory `rktest/include`, we can compile the above program with:
//
//       gcc -lm rktest.c factorial.c factorial_tests.c -Irktest/include -o unit_tests
//
// ASSERTIONS
//
//   RK Test comes with a set of assertion macros that are used in TEST() macros
//   to define what the test is testing.
//
//   Each kind of assertion comes in two flavors, EXPECT_* macros which fails
//   the test if its conditions is not met but continous running the test.
//
//   Additionally, every assertion has a *_INFO variant that allows printing a
//   user defined string on test failure.
//
//   Bool assertions:
//   | Macro name           | Assertion               |
//   | -------------------- | ----------------------- |
//   | EXPECT_TRUE(actual)  | `actual` equals `true`  |
//   | EXPECT_FALSE(actual) | `actual` equals `false` |
//
//   Integer assertions:
//   | Macro name                  | Assertion              |
//   | --------------------------- | ---------------------- |
//   | EXPECT_EQ(actual, expected) | `actual` == `expected` |
//   | EXPECT_NE(actual, expected) | `actual` != `expected` |
//   | EXPECT_LT(actual, expected) | `actual` < `expected`  |
//   | EXPECT_LE(actual, expected) | `actual `<= `expected` |
//   | EXPECT_GT(actual, expected) | `actual `> `expected`  |
//   | EXPECT_GE(actual, expected) | `actual `>= `expected` |
//
//   Long assertions:
//   | Macro name                       | Assertion              |
//   | -------------------------------- | ---------------------- |
//   | EXPECT_LONG_EQ(actual, expected) | `actual` == `expected` |
//   | EXPECT_LONG_NE(actual, expected) | `actual` != `expected` |
//   | EXPECT_LONG_LT(actual, expected) | `actual` < `expected`  |
//   | EXPECT_LONG_LE(actual, expected) | `actual `<= `expected` |
//   | EXPECT_LONG_GT(actual, expected) | `actual `> `expected`  |
//   | EXPECT_LONG_GE(actual, expected) | `actual `>= `expected` |
//
//   Pointer assertions:
//   | Macro name                      | Assertion              |
//   | ------------------------------- | ---------------------- |
//   | EXPECT_PTR_EQ(actual, expected) | `actual` == `expected` |
//   | EXPECT_PTR_NE(actual, expected) | `actual` != `expected` |
//
//   String assertions:
//   | Macro name                          | Assertion                                                     |
//   | ----------------------------------- | ------------------------------------------------------------- |
//   | EXPECT_STREQ(actual, expected)      | `actual` is the same string as `expected`                     |
//   | EXPECT_STRNE(actual, expected)      | `actual` is NOT the same string as `expected`                 |
//   | EXPECT_CASE_STREQ(actual, expected) | `actual` is the same string as `expected` (ignoring case)     |
//   | EXPECT_CASE_STRNE(actual, expected) | `actual` is NOT the same string as `expected` (ignoring case) |
//   | EXPECT_CHAR_EQ(actual, expected)    | `actual` is the same ascii character as `expected`            |
//
//   Floating point assertions:
//   | Macro name                         | Assertion                                              |
//   | ---------------------------------- | ------------------------------------------------------ |
//   | EXPECT_FLOAT_EQ(actual, expected)  | `actual` and `expected` are within 4 ULP of each other |
//   | EXPECT_DOUBLE_EQ(actual, expected) | `actual` and `expected` are within 4 ULP of each other |
//
//   NOTE: See https://randomascii.wordpress.com/2012/02/25/comparing-floating-point-numbers-2012-edition/
//   for more information about units in the last place.
//
//   Failure assertions:
//
//   | Macro name    | Assertion                                                                        |
//   | ------------- | -------------------------------------------------------------------------------- |
//   | FAIL()        | Generates a fatal failure, which returns from the current test.                  |
//   | ADD_FAILURE() | Generates a nonfatal failure, which allows the current test to continue running. |
//
//   Death tests:
//
//   | Macro name                       | Assertion                                                                              |
//   | -------------------------------- | -------------------------------------------------------------------------------------- |
//   | EXPECT_DEATH(statement, message) | Expects `statement` to result in non-zero prorgam exit with `message` as stderr output |
//
//
// OPTIONS
//
//   The unit test binary built with RK Test can take command line arguments:
//
//      -h, --help
//        Display this information.
//
//      --rktest_color=(yes|no|auto)
//        Enable/disable colored output. The default is auto.
//
//      --rktest_filter=PATTERN
//        Run only the tests that matches the globbing pattern. * matches against
//        any number of characters, and ? matches any single character.
//
//      --rktest_repeat=COUNT
//        Repeat each test suite COUNT times.
//
//      --rktest_random_seed=SEED
//        Enable shuffle of suites and tests with the given seed.
//
//      --rktest_shuffle=0
//        Disable default shuffle of suites and tests.
//
//      --rktest_print_time=0
//        Disable printing out the elapsed time for test cases and test suites.
//
//      --rktest_print_filenames=0
//        Disable printing out the filename of a test case on assert failure.

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#ifndef RKTEST_H
#define RKTEST_H

#ifdef __TINYC__     // https://repo.or.cz/tinycc.git
#undef __attribute__ // apparently need to undef this on Linux
#endif
#if !(defined(_MSC_VER) || defined(__GNUC__) || (defined(__TINYC__)))
#error Trying to compile RK Test with an unsupported compiler.
#elif !(defined(__unix__) || defined(__APPLE__) || defined(_WIN32))
#error Trying to compile RK Test on an unsupported platform.
#endif

/* Public API --------------------------------------------------------------- */
int rktest_main(int argc, const char* argv[]);

#define TEST(SUITE, NAME)                                                              \
	void SUITE##_##NAME##_impl(void);                                                  \
	const rktest_test_t SUITE##_##NAME##_data = {                                      \
		.suite_name = #SUITE,                                                          \
		.test_name = #NAME,                                                            \
		.run = &SUITE##_##NAME##_impl                                                  \
	};                                                                                 \
	ADD_TO_MEMORY_SECTION_BEGIN                                                        \
	const rktest_test_t* const SUITE##_##NAME##_data##_##ptr = &SUITE##_##NAME##_data; \
	ADD_TO_MEMORY_SECTION_END                                                          \
	void SUITE##_##NAME##_impl(void)

#define TEST_SETUP(SUITE)                                                            \
	void SUITE##_##setup(void);                                                      \
	const rktest_test_t SUITE##_##setup##_data = {                                   \
		.suite_name = #SUITE,                                                        \
		.setup = &SUITE##_##setup                                                    \
	};                                                                               \
	ADD_TO_MEMORY_SECTION_BEGIN                                                      \
	const rktest_test_t* const SUITE##_##setup##_data##_##ptr = &SUITE##_setup_data; \
	ADD_TO_MEMORY_SECTION_END                                                        \
	void SUITE##_setup(void)

#define TEST_TEARDOWN(SUITE)                                                               \
	void SUITE##_##teardown(void);                                                         \
	const rktest_test_t SUITE##_##teardown##_data = {                                      \
		.suite_name = #SUITE,                                                              \
		.teardown = &SUITE##_##teardown                                                    \
	};                                                                                     \
	ADD_TO_MEMORY_SECTION_BEGIN                                                            \
	const rktest_test_t* const SUITE##_##teardown##_data##_##ptr = &SUITE##_teardown_data; \
	ADD_TO_MEMORY_SECTION_END                                                              \
	void SUITE##_teardown(void)

/* Failure macro */
#define FAIL() RKTEST_FAIL(true, " ")
#define FAIL_INFO(...) RKTEST_FAIL(true, __VA_ARGS__)
#define ADD_FAILURE() RKTEST_FAIL(false, " ")
#define ADD_FAILURE_INFO(...) RKTEST_FAIL(false, __VA_ARGS__)

/* Bool checks */
#define EXPECT_TRUE(expr) RKTEST_CHECK_BOOL(expr, true, RKTEST_CHECK_EXPECT, " ")
#define EXPECT_FALSE(lhs) RKTEST_CHECK_BOOL(lhs, false, RKTEST_CHECK_EXPECT, " ")

#define ASSERT_TRUE(expr) RKTEST_CHECK_BOOL(expr, true, RKTEST_CHECK_ASSERT, " ")
#define ASSERT_FALSE(lhs) RKTEST_CHECK_BOOL(lhs, false, RKTEST_CHECK_ASSERT, " ")

#define EXPECT_TRUE_INFO(expr, ...) RKTEST_CHECK_BOOL(expr, true, RKTEST_CHECK_EXPECT, __VA_ARGS__)
#define EXPECT_FALSE_INFO(lhs, ...) RKTEST_CHECK_BOOL(lhs, false, RKTEST_CHECK_EXPECT, __VA_ARGS__)

#define ASSERT_TRUE_INFO(expr, ...) RKTEST_CHECK_BOOL(expr, true, RKTEST_CHECK_ASSERT, __VA_ARGS__)
#define ASSERT_FALSE_INFO(lhs, ...) RKTEST_CHECK_BOOL(lhs, false, RKTEST_CHECK_ASSERT, __VA_ARGS__)

/* Integer checks */
#define EXPECT_EQ(lhs, rhs) RKTEST_CHECK_EQ(int, "%d", lhs, rhs, RKTEST_CHECK_EXPECT, " ")
#define EXPECT_NE(lhs, rhs) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, !=, RKTEST_CHECK_EXPECT, " ")
#define EXPECT_LT(lhs, rhs) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, <, RKTEST_CHECK_EXPECT, " ")
#define EXPECT_LE(lhs, rhs) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, <=, RKTEST_CHECK_EXPECT, " ")
#define EXPECT_GT(lhs, rhs) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, >, RKTEST_CHECK_EXPECT, " ")
#define EXPECT_GE(lhs, rhs) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, >=, RKTEST_CHECK_EXPECT, " ")

#define ASSERT_EQ(lhs, rhs) RKTEST_CHECK_EQ(int, "%d", lhs, rhs, RKTEST_CHECK_ASSERT, " ")
#define ASSERT_NE(lhs, rhs) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, !=, RKTEST_CHECK_ASSERT, " ")
#define ASSERT_LT(lhs, rhs) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, <, RKTEST_CHECK_ASSERT, " ")
#define ASSERT_LE(lhs, rhs) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, <=, RKTEST_CHECK_ASSERT, " ")
#define ASSERT_GT(lhs, rhs) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, >, RKTEST_CHECK_ASSERT, " ")
#define ASSERT_GE(lhs, rhs) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, >=, RKTEST_CHECK_ASSERT, " ")

#define EXPECT_EQ_INFO(lhs, rhs, ...) RKTEST_CHECK_EQ(int, "%d", lhs, rhs, RKTEST_CHECK_EXPECT, __VA_ARGS__)
#define EXPECT_NE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, !=, RKTEST_CHECK_EXPECT, __VA_ARGS__)
#define EXPECT_LT_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, <, RKTEST_CHECK_EXPECT, __VA_ARGS__)
#define EXPECT_LE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, <=, RKTEST_CHECK_EXPECT, __VA_ARGS__)
#define EXPECT_GT_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, >, RKTEST_CHECK_EXPECT, __VA_ARGS__)
#define EXPECT_GE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, >=, RKTEST_CHECK_EXPECT, __VA_ARGS__)

#define ASSERT_EQ_INFO(lhs, rhs, ...) RKTEST_CHECK_EQ(int, "%d", lhs, rhs, RKTEST_CHECK_ASSERT, __VA_ARGS__)
#define ASSERT_NE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, !=, RKTEST_CHECK_ASSERT, __VA_ARGS__)
#define ASSERT_LT_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, <, RKTEST_CHECK_ASSERT, __VA_ARGS__)
#define ASSERT_LE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, <=, RKTEST_CHECK_ASSERT, __VA_ARGS__)
#define ASSERT_GT_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, >, RKTEST_CHECK_ASSERT, __VA_ARGS__)
#define ASSERT_GE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(int, "%d", lhs, rhs, >=, RKTEST_CHECK_ASSERT, __VA_ARGS__)

/* Long checks */
#define EXPECT_LONG_EQ(lhs, rhs) RKTEST_CHECK_EQ(long, "%ld", lhs, rhs, RKTEST_CHECK_EXPECT, " ")
#define EXPECT_LONG_NE(lhs, rhs) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, !=, RKTEST_CHECK_EXPECT, " ")
#define EXPECT_LONG_LT(lhs, rhs) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, <, RKTEST_CHECK_EXPECT, " ")
#define EXPECT_LONG_LE(lhs, rhs) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, <=, RKTEST_CHECK_EXPECT, " ")
#define EXPECT_LONG_GT(lhs, rhs) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, >, RKTEST_CHECK_EXPECT, " ")
#define EXPECT_LONG_GE(lhs, rhs) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, >=, RKTEST_CHECK_EXPECT, " ")

#define ASSERT_LONG_EQ(lhs, rhs) RKTEST_CHECK_EQ(long, "%ld", lhs, rhs, RKTEST_CHECK_ASSERT, " ")
#define ASSERT_LONG_NE(lhs, rhs) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, !=, RKTEST_CHECK_ASSERT, " ")
#define ASSERT_LONG_LT(lhs, rhs) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, <, RKTEST_CHECK_ASSERT, " ")
#define ASSERT_LONG_LE(lhs, rhs) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, <=, RKTEST_CHECK_ASSERT, " ")
#define ASSERT_LONG_GT(lhs, rhs) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, >, RKTEST_CHECK_ASSERT, " ")
#define ASSERT_LONG_GE(lhs, rhs) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, >=, RKTEST_CHECK_ASSERT, " ")

#define EXPECT_LONG_EQ_INFO(lhs, rhs, ...) RKTEST_CHECK_EQ(long, "%ld", lhs, rhs, RKTEST_CHECK_EXPECT, __VA_ARGS__)
#define EXPECT_LONG_NE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, !=, RKTEST_CHECK_EXPECT, __VA_ARGS__)
#define EXPECT_LONG_LT_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, <, RKTEST_CHECK_EXPECT, __VA_ARGS__)
#define EXPECT_LONG_LE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, <=, RKTEST_CHECK_EXPECT, __VA_ARGS__)
#define EXPECT_LONG_GT_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, >, RKTEST_CHECK_EXPECT, __VA_ARGS__)
#define EXPECT_LONG_GE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, >=, RKTEST_CHECK_EXPECT, __VA_ARGS__)

#define ASSERT_LONG_EQ_INFO(lhs, rhs, ...) RKTEST_CHECK_EQ(long, "%ld", lhs, rhs, RKTEST_CHECK_ASSERT, __VA_ARGS__)
#define ASSERT_LONG_NE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, !=, RKTEST_CHECK_ASSERT, __VA_ARGS__)
#define ASSERT_LONG_LT_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, <, RKTEST_CHECK_ASSERT, __VA_ARGS__)
#define ASSERT_LONG_LE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, <=, RKTEST_CHECK_ASSERT, __VA_ARGS__)
#define ASSERT_LONG_GT_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, >, RKTEST_CHECK_ASSERT, __VA_ARGS__)
#define ASSERT_LONG_GE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(long, "%ld", lhs, rhs, >=, RKTEST_CHECK_ASSERT, __VA_ARGS__)

/* Pointer assertions */
#define EXPECT_PTR_EQ(lhs, rhs) RKTEST_CHECK_EQ(void*, "%p", (void*)(lhs), (void*)(rhs), RKTEST_CHECK_EXPECT, " ")
#define EXPECT_PTR_NE(lhs, rhs) RKTEST_CHECK_CMP(void*, "%p", (void*)(lhs), (void*)(rhs), !=, RKTEST_CHECK_EXPECT, " ")

#define ASSERT_PTR_EQ(lhs, rhs) RKTEST_CHECK_EQ(void*, "%p", (void*)(lhs), (void*)(rhs), RKTEST_CHECK_ASSERT, " ")
#define ASSERT_PTR_NE(lhs, rhs) RKTEST_CHECK_CMP(void*, "%p", (void*)(lhs), (void*)(rhs), !=, RKTEST_CHECK_ASSERT, " ")

#define EXPECT_PTR_EQ_INFO(lhs, rhs, ...) RKTEST_CHECK_EQ(void*, "%p", (void*)(lhs), (void*)(rhs), RKTEST_CHECK_EXPECT, __VA_ARGS__)
#define EXPECT_PTR_NE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(void*, "%p", (void*)(lhs), (void*)(rhs), !=, RKTEST_CHECK_EXPECT, __VA_ARGS__)

#define ASSERT_PTR_EQ_INFO(lhs, rhs, ...) RKTEST_CHECK_EQ(void*, "%p", (void*)(lhs), (void*)(rhs), RKTEST_CHECK_ASSERT, __VA_ARGS__)
#define ASSERT_PTR_NE_INFO(lhs, rhs, ...) RKTEST_CHECK_CMP(void*, "%p", (void*)(lhs), (void*)(rhs), !=, RKTEST_CHECK_ASSERT, __VA_ARGS__)

/* Floating point checks */
// Checks that two floats are within 4 Units in the Last Place
// (Based on the same technique used in Google Test)
// https://en.wikipedia.org/wiki/Unit_in_the_last_place
// https://randomascii.wordpress.com/2012/02/25/comparing-floating-point-numbers-2012-edition/
#define EXPECT_FLOAT_EQ(lhs, rhs) RKTEST_CHECK_FLOAT_EQ(float, lhs, rhs, rktest_floats_within_4_ulp, RKTEST_CHECK_EXPECT, " ")
#define EXPECT_FLOAT_EQ_INFO(lhs, rhs, ...) RKTEST_CHECK_FLOAT_EQ(float, lhs, rhs, rktest_floats_within_4_ulp, RKTEST_CHECK_EXPECT, __VA_ARGS__)

#define ASSERT_FLOAT_EQ(lhs, rhs) RKTEST_CHECK_FLOAT_EQ(float, lhs, rhs, rktest_floats_within_4_ulp, RKTEST_CHECK_ASSERT, " ")
#define ASSERT_FLOAT_EQ_INFO(lhs, rhs, ...) RKTEST_CHECK_FLOAT_EQ(float, lhs, rhs, rktest_floats_within_4_ulp, RKTEST_CHECK_ASSERT, __VA_ARGS__)

#define EXPECT_DOUBLE_EQ(lhs, rhs) RKTEST_CHECK_FLOAT_EQ(double, lhs, rhs, rktest_doubles_within_4_ulp, RKTEST_CHECK_EXPECT, " ")
#define EXPECT_DOUBLE_EQ_INFO(lhs, rhs, ...) RKTEST_CHECK_FLOAT_EQ(double, lhs, rhs, rktest_doubles_within_4_ulp, RKTEST_CHECK_EXPECT, __VA_ARGS__)

#define ASSERT_DOUBLE_EQ(lhs, rhs) RKTEST_CHECK_FLOAT_EQ(double, lhs, rhs, rktest_doubles_within_4_ulp, RKTEST_CHECK_ASSERT, " ")
#define ASSERT_DOUBLE_EQ_INFO(lhs, rhs, ...) RKTEST_CHECK_FLOAT_EQ(double, lhs, rhs, rktest_doubles_within_4_ulp, RKTEST_CHECK_ASSERT, __VA_ARGS__)

/* String checks */
#define EXPECT_STREQ(lhs, rhs) RKTEST_CHECK_STREQ(lhs, rhs, RKTEST_CHECK_EXPECT, RKTEST_MATCH_CASE, " ")
#define EXPECT_STRNE(lhs, rhs) RKTEST_CHECK_STRNE(lhs, rhs, RKTEST_CHECK_EXPECT, RKTEST_MATCH_CASE, " ")
#define EXPECT_CASE_STREQ(lhs, rhs) RKTEST_CHECK_STREQ(lhs, rhs, RKTEST_CHECK_EXPECT, RKTEST_CASE_INSENSETIVE, " ")
#define EXPECT_CASE_STRNE(lhs, rhs) RKTEST_CHECK_STRNE(lhs, rhs, RKTEST_CHECK_EXPECT, RKTEST_CASE_INSENSETIVE, " ")
#define EXPECT_CHAR_EQ(lhs, rhs) RKTEST_CHECK_CHAR_EQ(lhs, rhs, RKTEST_CHECK_EXPECT, " ")

#define EXPECT_STREQ_INFO(lhs, rhs, ...) RKTEST_CHECK_STREQ(lhs, rhs, RKTEST_CHECK_EXPECT, RKTEST_MATCH_CASE, __VA_ARGS__)
#define EXPECT_STRNE_INFO(lhs, rhs, ...) RKTEST_CHECK_STRNE(lhs, rhs, RKTEST_CHECK_EXPECT, RKTEST_MATCH_CASE, __VA_ARGS__)
#define EXPECT_CASE_STREQ_INFO(lhs, rhs, ...) RKTEST_CHECK_STREQ(lhs, rhs, RKTEST_CHECK_EXPECT, RKTEST_CASE_INSENSETIVE, __VA_ARGS__)
#define EXPECT_CASE_STRNE_INFO(lhs, rhs, ...) RKTEST_CHECK_STRNE(lhs, rhs, RKTEST_CHECK_EXPECT, RKTEST_CASE_INSENSETIVE, __VA_ARGS__)
#define EXPECT_CHAR_EQ_INFO(lhs, rhs, ...) RKTEST_CHECK_CHAR_EQ(lhs, rhs, RKTEST_CHECK_EXPECT, __VA_ARGS__)

#define ASSERT_STREQ(lhs, rhs) RKTEST_CHECK_STREQ(lhs, rhs, RKTEST_CHECK_ASSERT, RKTEST_MATCH_CASE, " ")
#define ASSERT_STRNE(lhs, rhs) RKTEST_CHECK_STRNE(lhs, rhs, RKTEST_CHECK_ASSERT, RKTEST_MATCH_CASE, " ")
#define ASSERT_CASE_STREQ(lhs, rhs) RKTEST_CHECK_STREQ(lhs, rhs, RKTEST_CHECK_ASSERT, RKTEST_CASE_INSENSETIVE, " ")
#define ASSERT_CASE_STRNE(lhs, rhs) RKTEST_CHECK_STRNE(lhs, rhs, RKTEST_CHECK_ASSERT, RKTEST_CASE_INSENSETIVE, " ")
#define ASSERT_CHAR_EQ(lhs, rhs) RKTEST_CHECK_CHAR_EQ(lhs, rhs, RKTEST_CHECK_ASSERT, " ")

#define ASSERT_STREQ_INFO(lhs, rhs, ...) RKTEST_CHECK_STREQ(lhs, rhs, RKTEST_CHECK_ASSERT, RKTEST_MATCH_CASE, __VA_ARGS__)
#define ASSERT_STRNE_INFO(lhs, rhs, ...) RKTEST_CHECK_STRNE(lhs, rhs, RKTEST_CHECK_ASSERT, RKTEST_MATCH_CASE, __VA_ARGS__)
#define ASSERT_CASE_STREQ_INFO(lhs, rhs, ...) RKTEST_CHECK_STREQ(lhs, rhs, RKTEST_CHECK_ASSERT, RKTEST_CASE_INSENSETIVE, __VA_ARGS__)
#define ASSERT_CASE_STRNE_INFO(lhs, rhs, ...) RKTEST_CHECK_STRNE(lhs, rhs, RKTEST_CHECK_ASSERT, RKTEST_CASE_INSENSETIVE, __VA_ARGS__)
#define ASSERT_CHAR_EQ_INFO(lhs, rhs, ...) RKTEST_CHECK_CHAR_EQ(lhs, rhs, RKTEST_CHECK_ASSERT, __VA_ARGS__)

#if defined(_WIN32)
// TODO: implement death test support on Linux / MacOS
#define EXPECT_DEATH(expr, expected_stderr) RKTEST_CHECK_DEATH(expr, expected_stderr, RKTEST_CHECK_EXPECT)
#define ASSERT_DEATH(expr, expected_stderr) RKTEST_CHECK_DEATH(expr, expected_stderr, RKTEST_CHECK_ASSERT)
#endif

/* Test runner internals ---------------------------------------------------- */
/* Test registration */
#if defined(_MSC_VER)
#define ADD_TO_MEMORY_SECTION_BEGIN         \
	__pragma(data_seg(push));               \
	__pragma(section("rktest$data", read)); \
	__declspec(allocate("rktest$data"))
#elif defined(__APPLE__)
#define ADD_TO_MEMORY_SECTION_BEGIN __attribute__((used, section("__DATA,rktest")))
#else
#define ADD_TO_MEMORY_SECTION_BEGIN __attribute__((used, section("rktest")))
#endif

#if defined(_MSC_VER)
#define ADD_TO_MEMORY_SECTION_END __pragma(data_seg(pop));
#else
#define ADD_TO_MEMORY_SECTION_END
#endif

// Collects all the information from a TEST() macro
//
// Instances of the struct are stored locally in the unit test files. Pointers
// to instances of this struct are collected and stored in the `rktest$data`
// memory section.
typedef struct {
	const char* suite_name;
	const char* test_name;
	void (*run)(void);
	void (*setup)(void);
	void (*teardown)(void);
	bool is_disabled;
} rktest_test_t;

/* Assertions */
#define RKTEST_CHECK_EXPECT false
#define RKTEST_CHECK_ASSERT true

#define RKTEST_CASE_INSENSETIVE false
#define RKTEST_MATCH_CASE true

void rktest_fail_current_test(void);
bool rktest_string_is_number(const char* str);
int rktest_strcasecmp(const char* lhs, const char* rhs);
bool rktest_floats_within_4_ulp(float lhs, float rhs);
bool rktest_doubles_within_4_ulp(double lhs, double rhs);

#if defined(_WIN32)
// TODO: implement death test support on Linux / MacOS
bool rktest_run_death_test(const char* test_file, int test_line, const char* expected_stderr);
#endif

#define RKTEST_FAIL(is_assert, ...)                 \
	do {                                            \
		if (rktest_filenames_enabled()) {           \
			printf("%s(%d): ", __FILE__, __LINE__); \
		}                                           \
		printf("Failed\n");                         \
		printf(__VA_ARGS__);                        \
		printf("\n");                               \
		rktest_fail_current_test();                 \
		if (is_assert) {                            \
			return;                                 \
		}                                           \
	} while (0)

#define RKTEST_CHECK_BOOL(actual, expected, is_assert, ...)            \
	do {                                                               \
		const bool actual_val = actual;                                \
		const bool expected_val = expected;                            \
		if (actual_val != expected_val) {                              \
			if (rktest_filenames_enabled()) {                          \
				printf("%s(%d): ", __FILE__, __LINE__);                \
			}                                                          \
			printf("error: Value of: `%s`:\n", #actual);               \
			printf("  Actual: %s\n", actual_val ? "true" : "false");   \
			printf("Expected: %s\n", expected_val ? "true" : "false"); \
			printf(__VA_ARGS__);                                       \
			printf("\n");                                              \
			rktest_fail_current_test();                                \
			if (is_assert) {                                           \
				return;                                                \
			}                                                          \
		}                                                              \
	} while (0)

#define RKTEST_CHECK_EQ(type, fmt, lhs, rhs, is_assert, ...)           \
	do {                                                               \
		const type lhs_val = lhs;                                      \
		const type rhs_val = rhs;                                      \
		if (lhs_val != rhs_val) {                                      \
			if (rktest_filenames_enabled()) {                          \
				printf("%s(%d): ", __FILE__, __LINE__);                \
			}                                                          \
			printf("error: Expected equality of these values:\n");     \
			printf("  %s\n", #lhs);                                    \
			const bool lhs_is_literal = rktest_string_is_number(#lhs); \
			if (!lhs_is_literal)                                       \
				printf("    Which is: " fmt "\n", lhs_val);            \
			printf("  %s\n", #rhs);                                    \
			const bool rhs_is_literal = rktest_string_is_number(#rhs); \
			if (!rhs_is_literal)                                       \
				printf("    Which is: " fmt "\n", rhs_val);            \
			printf(__VA_ARGS__);                                       \
			printf("\n");                                              \
			rktest_fail_current_test();                                \
			if (is_assert) {                                           \
				return;                                                \
			}                                                          \
		}                                                              \
	} while (0)

#define RKTEST_CHECK_CMP(type, fmt, lhs, rhs, op, is_assert, ...)                                                    \
	do {                                                                                                             \
		const type lhs_val = lhs;                                                                                    \
		const type rhs_val = rhs;                                                                                    \
		if (!(lhs_val op rhs_val)) {                                                                                 \
			if (rktest_filenames_enabled()) {                                                                        \
				printf("%s(%d): ", __FILE__, __LINE__);                                                              \
			}                                                                                                        \
			printf("error: Expected (%s) %s (%s), actual: " fmt " vs " fmt "\n", #lhs, #op, #rhs, lhs_val, rhs_val); \
			printf(__VA_ARGS__);                                                                                     \
			printf("\n");                                                                                            \
			rktest_fail_current_test();                                                                              \
			if (is_assert) {                                                                                         \
				return;                                                                                              \
			}                                                                                                        \
		}                                                                                                            \
	} while (0)

#define RKTEST_CHECK_FLOAT_EQ(type, lhs, rhs, compare, is_assert, ...) \
	do {                                                               \
		const type lhs_val = lhs;                                      \
		const type rhs_val = rhs;                                      \
		if (!compare(lhs_val, rhs_val)) {                              \
			if (rktest_filenames_enabled()) {                          \
				printf("%s(%d): ", __FILE__, __LINE__);                \
			}                                                          \
			printf("error: Expected equality of these values:\n");     \
			printf("  %s\n", #lhs);                                    \
			printf("    Which is: %.8f\n", lhs_val);                   \
			printf("  %s\n", #rhs);                                    \
			printf("    Which is: %.8f\n", rhs_val);                   \
			printf(__VA_ARGS__);                                       \
			printf("\n");                                              \
			rktest_fail_current_test();                                \
			if (is_assert) {                                           \
				return;                                                \
			}                                                          \
		}                                                              \
	} while (0)

#define RKTEST_CHECK_STREQ(lhs, rhs, is_assert, match_case, ...)                                         \
	do {                                                                                                 \
		const char* lhs_val = lhs;                                                                       \
		const char* rhs_val = rhs;                                                                       \
		if (match_case ? (strcmp(lhs_val, rhs_val) != 0) : (rktest_strcasecmp(lhs_val, rhs_val) != 0)) { \
			if (rktest_filenames_enabled()) {                                                            \
				printf("%s(%d): ", __FILE__, __LINE__);                                                  \
			}                                                                                            \
			printf("error: Expected equality of these values:\n");                                       \
			printf("  %s\n", #lhs);                                                                      \
			const bool lhs_is_literal = (#lhs)[0] == '"';                                                \
			if (!lhs_is_literal)                                                                         \
				printf("    Which is: %s\n", lhs_val);                                                   \
			printf("  %s\n", #rhs);                                                                      \
			const bool rhs_is_literal = (#rhs)[0] == '"';                                                \
			if (!rhs_is_literal)                                                                         \
				printf("    Which is: %s\n", rhs_val);                                                   \
			if (!match_case)                                                                             \
				printf("Ignoring case\n");                                                               \
			printf(__VA_ARGS__);                                                                         \
			printf("\n");                                                                                \
			rktest_fail_current_test();                                                                  \
			if (is_assert) {                                                                             \
				return;                                                                                  \
			}                                                                                            \
		}                                                                                                \
	} while (0)

#define RKTEST_CHECK_STRNE(lhs, rhs, is_assert, match_case, ...)                                         \
	do {                                                                                                 \
		const char* lhs_val = lhs;                                                                       \
		const char* rhs_val = rhs;                                                                       \
		if (match_case ? (strcmp(lhs_val, rhs_val) == 0) : (rktest_strcasecmp(lhs_val, rhs_val) == 0)) { \
			if (rktest_filenames_enabled()) {                                                            \
				printf("%s(%d): ", __FILE__, __LINE__);                                                  \
			}                                                                                            \
			printf("error: Expected (%s) != (%s)", #lhs, #rhs);                                          \
			if (!match_case)                                                                             \
				printf(" (ignoring case)");                                                              \
			printf(", actual: \"%s\" vs \"%s\"\n", lhs_val, rhs_val);                                    \
			printf(__VA_ARGS__);                                                                         \
			printf("\n");                                                                                \
			rktest_fail_current_test();                                                                  \
			if (is_assert) {                                                                             \
				return;                                                                                  \
			}                                                                                            \
		}                                                                                                \
	} while (0)

#define RKTEST_CHECK_CHAR_EQ(lhs, rhs, is_assert, ...)                 \
	do {                                                               \
		const char lhs_val = lhs;                                      \
		const char rhs_val = rhs;                                      \
		if (lhs_val != rhs_val) {                                      \
			if (rktest_filenames_enabled()) {                          \
				printf("%s(%d): ", __FILE__, __LINE__);                \
			}                                                          \
			printf("error: Expected equality of these values:\n");     \
			printf("  %s\n", #lhs);                                    \
			const bool lhs_is_literal = (#lhs)[0] == '\'';             \
			if (!lhs_is_literal)                                       \
				printf("    Which is: '%c' (%d)\n", lhs_val, lhs_val); \
			printf("  %s\n", #rhs);                                    \
			const bool rhs_is_literal = (#rhs)[0] == '\'';             \
			if (!rhs_is_literal)                                       \
				printf("    Which is: '%c' (%d)\n", rhs_val, rhs_val); \
			printf(__VA_ARGS__);                                       \
			printf("\n");                                              \
			rktest_fail_current_test();                                \
			if (is_assert) {                                           \
				return;                                                \
			}                                                          \
		}                                                              \
	} while (0)

#define RKTEST_CHECK_DEATH(expr, expected_stderr, is_assert)                        \
	if (rktest_death_test_line() == __LINE__) {                                     \
		expr;                                                                       \
	} else if (rktest_death_test_line() == 0) {                                     \
		bool did_pass = rktest_run_death_test(__FILE__, __LINE__, expected_stderr); \
		if (!did_pass && is_assert) {                                               \
			return;                                                                 \
		}                                                                           \
	}

/* Logging */
bool rktest_colors_enabled(void);
bool rktest_filenames_enabled(void);
int rktest_death_test_line(void);
const char* rktest_current_suite_name(void);
const char* rktest_current_test_name(void);

#define RKTEST_COLOR_GREEN (rktest_colors_enabled() ? "\033[32m" : "")
#define RKTEST_COLOR_RED (rktest_colors_enabled() ? "\033[31m" : "")
#define RKTEST_COLOR_YELLOW (rktest_colors_enabled() ? "\033[33m" : "")
#define RKTEST_COLOR_RESET (rktest_colors_enabled() ? "\033[0m" : "")

#define rktest_printf_green(...)      \
	printf("%s", RKTEST_COLOR_GREEN), \
	printf(__VA_ARGS__),              \
	printf("%s", RKTEST_COLOR_RESET)

#define rktest_printf_red(...)      \
	printf("%s", RKTEST_COLOR_RED), \
	printf(__VA_ARGS__),            \
	printf("%s", RKTEST_COLOR_RESET)

#define rktest_printf_yellow(...)      \
	printf("%s", RKTEST_COLOR_YELLOW), \
	printf(__VA_ARGS__),               \
	printf("%s", RKTEST_COLOR_RESET)

#define rktest_log_info(prefix_str, ...) \
	rktest_printf_green(prefix_str),     \
	printf(__VA_ARGS__)

#define rktest_log_warning(prefix_str, ...) \
	rktest_printf_yellow(prefix_str),       \
	printf(__VA_ARGS__)

#define rktest_log_error(prefix_str, ...) \
	rktest_printf_red(prefix_str),        \
	printf(__VA_ARGS__)

/* RK Test implementation --------------------------------------------------- */
#ifdef DEFINE_RKTEST_IMPLEMENTATION

#include <ctype.h>
#include <float.h>
#include <math.h>
#include <memory.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#elif defined(__MACH__)
#include <mach/mach_time.h>
#else
#include <time.h>
#endif

#ifdef __GNUC__
#pragma GCC diagnostic ignored "-Wmissing-braces"
#endif

#ifdef _MSC_VER
#pragma warning(disable: 4996) // needed for strncpy
#endif

/* ------------------------- Vector implementation ------------------------- */
// Based on https://github.com/Warwolt/rkvec/blob/main/include/rkvec/rkvec.h
// Which in turn is based on https://github.com/nothings/stb/blob/master/stb_ds.h
typedef struct {
	size_t length;
	size_t capacity;
} rk_vector_header_t;

#define vec_foreach(type_ptr, iter, vec) \
	for (type_ptr iter = &(vec)[0]; iter != &(vec)[vec_len(vec)]; iter++)

#define vec_t(type) type*
#define vec_new() NULL
#define vec_free(vec) ((void)((vec) ? free(vec_header(vec)) : (void)0), (vec) = NULL)
#define vec_push(vec, ...) (vec_maybegrow(vec, 1), (vec)[vec_header(vec)->length++] = (__VA_ARGS__))
#define vec_len(vec) ((vec) ? (size_t)vec_header(vec)->length : 0)
#define vec_cap(vec) ((vec) ? vec_header(vec)->capacity : 0)
#define vec_back(vec) ((vec)[vec_header(vec)->length - 1])

#define vec_maybegrow(vec, n) ((!(vec) || vec_header(vec)->length + (n) > vec_header(vec)->capacity) ? (vec_grow(vec, n, 0), 0) : 0)
#define vec_header(t) ((rk_vector_header_t*)(t) - 1)
#define vec_grow(vec, b, c) ((vec) = vec_growf((vec), sizeof *(vec), (b), (c)))

#define vec_shuffle(vec) do { \
	typedef struct { unsigned char d[sizeof *(vec)]; } _elmtype; \
	_elmtype* _vec = (_elmtype *)(vec); \
	for (int _i = (int)vec_len(_vec) - 1; _i > 0; --_i) { \
		int _j = rand() % (_i + 1); \
		_elmtype _t = _vec[_i]; _vec[_i] = _vec[_j]; _vec[_j] = _t; \
	} \
} while (0)
static void* vec_growf(void* vec, size_t elem_size, size_t addlen, size_t min_cap) {
	void* new_vec;
	size_t min_len = vec_len(vec) + addlen;

	// compute the minimum capacity needed
	if (min_len > min_cap)
		min_cap = min_len;

	if (min_cap <= vec_cap(vec))
		return vec;

	// increase needed capacity to guarantee O(1) amortized
	if (min_cap < 2 * vec_cap(vec))
		min_cap = 2 * vec_cap(vec);
	else if (min_cap < 4)
		min_cap = 4;

	new_vec = realloc((vec) ? vec_header(vec) : 0, elem_size * min_cap + sizeof(rk_vector_header_t));
	new_vec = (char*)new_vec + sizeof(rk_vector_header_t);
	if (vec == NULL) {
		vec_header(new_vec)->length = 0;
	}
	vec_header(new_vec)->capacity = min_cap;

	return new_vec;
}

/* ------------------------- Timer implementation -------------------------- */
typedef long long rktest_usec_t;

#if defined(_WIN32)
typedef struct {
	__int64 start;
} rktest_timer_t;
#elif defined(__MACH__)
typedef struct {
	mach_timebase_info_data_t timebase_info;
	uint64_t start;
	uint64_t end;
} rktest_timer_t;
#else
typedef struct {
	struct timespec start;
	struct timespec end;
} rktest_timer_t;
#endif

#if defined(_WIN32)
rktest_timer_t rktest_timer_start(void) {
	rktest_timer_t timer;
	LARGE_INTEGER li;
	QueryPerformanceCounter(&li);
	timer.start = li.QuadPart;
	return timer;
}
#elif defined(__MACH__)
rktest_timer_t rktest_timer_start(void) {
	rktest_timer_t timer;
	mach_timebase_info(&timer.timebase_info);
	timer.start = mach_absolute_time();
	return timer;
}
#else
rktest_timer_t rktest_timer_start(void) {
	rktest_timer_t timer;
	clock_gettime(CLOCK_REALTIME, &timer.start);
	return timer;
}
#endif

#if defined(_WIN32)
rktest_usec_t rktest_timer_stop(rktest_timer_t* timer) {
	LARGE_INTEGER li;
	QueryPerformanceCounter(&li);
	const rktest_usec_t ms = (rktest_usec_t)((li.QuadPart - timer->start) / 10);
	return ms;
}
#elif defined(__MACH__)
rktest_usec_t rktest_timer_stop(rktest_timer_t* timer) {
	timer->end = mach_absolute_time();
	rktest_usec_t ms = (rktest_usec_t)((timer->end - timer->start) * timer->timebase_info.numer / timer->timebase_info.denom / 1000);
	return ms;
}
#else
rktest_usec_t rktest_timer_stop(rktest_timer_t* timer) {
	clock_gettime(CLOCK_REALTIME, &timer->end);
	rktest_usec_t ms = 0;
	ms += (rktest_usec_t)((timer->end.tv_sec - timer->start.tv_sec) * 1000000); // seconds
	ms += (rktest_usec_t)((timer->end.tv_nsec - timer->start.tv_nsec) / 1000); // microseconds
	return ms;
}
#endif

/* -------------------------- Types and constants -------------------------- */
#define RKTEST_MAX_FILTER_LENGTH 256

typedef enum {
	RKTEST_ENABLE_VTERM_ERROR_INVALID_HANDLE_VALUE,
	RKTEST_ENABLE_VTERM_ERROR_GET_CONSOLE_MODE_FAILED,
	RKTEST_ENABLE_VTERM_ERROR_ENABLE_VIRTUAL_TERMINAL_FAILED,
	RKTEST_ENABLE_VTERM_OK,
} rktest_enable_vterm_result_t;

typedef enum {
	RKTEST_COLOR_MODE_ON,
	RKTEST_COLOR_MODE_OFF,
	RKTEST_COLOR_MODE_AUTO,
} rktest_color_mode_t;

typedef struct {
	rktest_color_mode_t color_mode;
	char test_filter[RKTEST_MAX_FILTER_LENGTH];
	bool print_timestamps_enabled;
	unsigned repeat;
	unsigned shuffle_seed;
} rktest_config_t;

typedef struct {
	const char* name;
	vec_t(rktest_test_t) tests;
	size_t num_disabled_tests;
	void (*setup)(void);
	void (*teardown)(void);
} rktest_suite_t;

typedef struct {
	vec_t(rktest_suite_t) test_suites;
	size_t total_num_filtered_suites;
	size_t total_num_filtered_tests;
	size_t total_num_disabled_tests;
} rktest_environment_t;

typedef struct {
	size_t num_passed_tests;
	vec_t(rktest_test_t) failed_tests;
} rktest_report_t;

/* ---------------------------- String utility ----------------------------- */
static bool string_starts_with(const char* str, const char* prefix) {
	return strncmp(prefix, str, strlen(prefix)) == 0;
}

// Based on "EnhancedMaskTest" function in 7zip source code
// https://github.com/mcmilk/7-Zip/blob/master/CPP/Common/Wildcard.cpp
static bool string_wildcard_match(const char* str, const char* pattern) {
	while (true) {
		if (pattern[0] == 0) {
			return (str[0] == 0);
		}
		if (pattern[0] == '*') {
			if (string_wildcard_match(str, pattern + 1)) {
				return true;
			}
			if (str[0] == 0) {
				return false;
			}
		} else {
			if (pattern[0] != str[0]) {
				return false;
			}
			pattern++;
		}
		str++;
	}
}

/* ----------------------- Test case memory storage ------------------------ */
// This is based on the following article: https://christophercrouzet.com/blog/dev/rexo-part-2
#if defined(_MSC_VER)
__pragma(section("rktest$begin", read));
__pragma(section("rktest$data", read));
__pragma(section("rktest$end", read));
__declspec(allocate("rktest$begin")) extern const rktest_test_t* const test_data_begin = NULL;
__declspec(allocate("rktest$end")) extern const rktest_test_t* const test_data_end = NULL;
#elif defined(__APPLE__)
extern const rktest_test_t* const __start_rktest __asm("section$start$__DATA$rktest");
extern const rktest_test_t* const __stop_rktest __asm("section$end$__DATA$rktest");
__attribute__((used, section("__DATA,rktest"))) const rktest_test_t* const dummy = NULL;
#else
extern const rktest_test_t* const __start_rktest;
extern const rktest_test_t* const __stop_rktest;
__attribute__((used, section("rktest"))) const rktest_test_t* const dummy = NULL;
#endif

#if defined(_MSC_VER)
#define TEST_DATA_BEGIN (&test_data_begin + 1)
#define TEST_DATA_END (&test_data_end)
#else
#define TEST_DATA_BEGIN (&__start_rktest)
#define TEST_DATA_END (&__stop_rktest)
#endif

/* -------------------- Header function implementations -------------------- */
static bool g_colors_enabled = false;
static bool g_current_test_failed = false;
static bool g_filenames_enabled = true;
static int g_death_test_line = 0;
static const char* g_current_suite_name = "";
static const char* g_current_test_name = "";

bool rktest_colors_enabled(void) {
	return g_colors_enabled;
}

bool rktest_filenames_enabled(void) {
	return g_filenames_enabled;
}

int rktest_death_test_line(void) {
	return g_death_test_line;
}

const char* rktest_current_suite_name(void) {
	return g_current_suite_name;
}

const char* rktest_current_test_name(void) {
	return g_current_test_name;
}

void rktest_fail_current_test(void) {
	g_current_test_failed = true;
}

bool rktest_string_is_number(const char* str) {
	for (int i = 0; str[i] != '\0'; i++) {
		if (!isdigit(str[i])) {
			return false;
		}
	}
	return true;
}

// based on https://stackoverflow.com/a/34873406/3157744
int rktest_strcasecmp(const char* lhs, const char* rhs) {
	while (*lhs && (tolower(*lhs) == tolower(*rhs))) {
		lhs++;
		rhs++;
	}
	return *(const unsigned char*)lhs - *(const unsigned char*)rhs;
}

static float next_4_ulp_float(float x) {
	for (int i = 0; i < 4; i++) {
		x = nextafterf(x, FLT_MAX);
	}
	return x;
}

static float prev_4_ulp_float(float x) {
	for (int i = 0; i < 4; i++) {
		x = nextafterf(x, -FLT_MAX);
	}
	return x;
}

static double next_4_ulp_double(double x) {
	for (int i = 0; i < 4; i++) {
		x = nextafter(x, DBL_MAX);
	}
	return x;
}

static double prev_4_ulp_double(double x) {
	for (int i = 0; i < 4; i++) {
		x = nextafter(x, -DBL_MAX);
	}
	return x;
}

bool rktest_floats_within_4_ulp(float lhs, float rhs) {
	return prev_4_ulp_float(rhs) <= lhs && lhs <= next_4_ulp_float(rhs);
}

bool rktest_doubles_within_4_ulp(double lhs, double rhs) {
	return prev_4_ulp_double(rhs) <= lhs && lhs <= next_4_ulp_double(rhs);
}

/* ------------------------- RKTest implementation ------------------------- */
static void print_usage(void) {
	printf("\n");
	printf("This program is a unit test runner built using RK Test.\n");
	printf("\n");
	printf("Usage:\n");
	printf("\n");
	printf("  --rktest_color=(yes|no|auto)\n");
	printf("    Enable/disable colored output. The default is auto.\n");
	printf("\n");
	printf("  --rktest_filter=PATTERN\n");
	printf("    Run only the tests that matches the globbing pattern. * matches against\n");
	printf("    any number of characters, and ? matches any single character.\n");
	printf("\n");
#if 0
	printf("  --rktest_repeat=COUNT\n");
	printf("    Run each test suite COUNT times. Default is 1.\n");
	printf("\n");
	printf("  --rktest_random_seed=SEED\n");
	printf("    Enable shuffle of suites and tests with the given seed.\n");
	printf("\n");
	printf("  --rktest_shuffle=0\n");
	printf("    Disable default shuffle of suites and tests.\n");
	printf("\n");
#endif
	printf("  --rktest_print_time=0\n");
	printf("    Disable printing out the elapsed time for test cases and test suites.\n");
	printf("\n");
	printf("  --rktest_print_filenames=0\n");
	printf("    Disable printing out the filename of a test case on assert failure.\n");
}

static rktest_config_t parse_args(int argc, const char* argv[]) {
	rktest_config_t config = (rktest_config_t) { 0 };
	//rktest_timer_t tmp_timer = { 0 };
	//rktest_usec_t tmp_time_ms = rktest_timer_stop(&tmp_timer);
	config.color_mode = RKTEST_COLOR_MODE_AUTO;
	config.print_timestamps_enabled = true;
	config.repeat = 1;
	config.shuffle_seed = 0; // (unsigned)(tmp_time_ms % 100000); // shuffle by default.

	for (int i = 1; i < argc; i++) {
		const char* arg = argv[i];

		if (strcmp(arg, "--help") == 0 || strcmp(arg, "-h") == 0) {
			print_usage();
			exit(1);
		}

		else if (string_starts_with(arg, "--rktest_color=")) {
			if (strcmp(arg + strlen("--rktest_color="), "yes") == 0) {
				config.color_mode = RKTEST_COLOR_MODE_ON;
			} else if (strcmp(arg + strlen("--rktest_color="), "no") == 0) {
				config.color_mode = RKTEST_COLOR_MODE_OFF;
			} else if (strcmp(arg + strlen("--rktest_color="), "auto") == 0) {
				config.color_mode = RKTEST_COLOR_MODE_AUTO;
			} else {
				fprintf(stderr, "Error: Unrecognized argument %s\n", arg);
				print_usage();
				exit(1);
			}
		}

		else if (string_starts_with(arg, "--rktest_filter=")) {
			const char* filter_pattern = arg + strlen("--rktest_filter=");
			if (strlen(filter_pattern) > RKTEST_MAX_FILTER_LENGTH - 1) {
				fprintf(stderr, "Error: filter pattern too long. Max length is (%d)", RKTEST_MAX_FILTER_LENGTH - 1);
				fprintf(stderr, "filter pattern = \"%s\"", filter_pattern);
				exit(1);
			}
			strncpy(config.test_filter, filter_pattern, RKTEST_MAX_FILTER_LENGTH - 1);
		}

		else if (strcmp(arg, "--rktest_shuffle") == 0 || strcmp(arg, "--rktest_random_seed=0") == 0) {
			// keep time based random
		}
		else if (strcmp(arg, "--rktest_shuffle=0") == 0) {
			config.shuffle_seed = 0; // disable shuffle
		}
		else if (string_starts_with(arg, "--rktest_random_seed=")) {
			config.shuffle_seed = (unsigned)atoi(arg + strlen("--rktest_random_seed="));
		}

		else if (string_starts_with(arg, "--rktest_repeat=")) {
			config.repeat = (unsigned)atoi(arg + strlen("--rktest_repeat="));
		}

		else if (string_starts_with(arg, "--rktest_print_time=")) {
			if (strcmp(arg + strlen("--rktest_print_time="), "0") == 0) {
				config.print_timestamps_enabled = false;
			} else {
				config.print_timestamps_enabled = true;
			}
		}

		else if (string_starts_with(arg, "--rktest_print_filenames=")) {
			if (strcmp(arg + strlen("--rktest_print_filenames="), "0") == 0) {
				g_filenames_enabled = false;
			} else {
				g_filenames_enabled = true;
			}
		}

		else if (string_starts_with(arg, "--rktest_death_line=")) {
			int line_number = atoi(arg + strlen("--rktest_death_line="));
			if (line_number == 0) {
				fprintf(stderr, "Error: argument must be the line number to run the death test for, but was %s\n", arg);
				exit(1);
			}
			g_death_test_line = line_number;
		}

		else {
			fprintf(stderr, "Error: Unrecognized argument %s\n", arg);
			print_usage();
			exit(1);
		}
	}

	return config;
}

#ifdef _MSC_VER
static rktest_enable_vterm_result_t enable_windows_virtual_terminal(void) {
	// Set output mode to handle virtual terminal sequences
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	if (hOut == INVALID_HANDLE_VALUE) {
		return RKTEST_ENABLE_VTERM_ERROR_INVALID_HANDLE_VALUE;
	}

	DWORD dwMode = 0;
	if (!GetConsoleMode(hOut, &dwMode)) {
		return RKTEST_ENABLE_VTERM_ERROR_GET_CONSOLE_MODE_FAILED;
	}

	dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	if (!SetConsoleMode(hOut, dwMode)) {
		return RKTEST_ENABLE_VTERM_ERROR_ENABLE_VIRTUAL_TERMINAL_FAILED;
	}

	return RKTEST_ENABLE_VTERM_OK;
}
#endif // WIN32

static rktest_config_t initialize(int argc, const char* argv[]) {
	rktest_config_t config = parse_args(argc, argv);

	g_colors_enabled = true;
	if (config.color_mode == RKTEST_COLOR_MODE_OFF) {
		g_colors_enabled = false;
	}

#ifdef _MSC_VER
	if (g_colors_enabled) {
		switch (enable_windows_virtual_terminal()) {
			case RKTEST_ENABLE_VTERM_ERROR_INVALID_HANDLE_VALUE:
				g_colors_enabled = false;
				fprintf(stderr, "Error: GetStdHandle returned INVALID_HANDLE_VALUE\n");
				break;
			case RKTEST_ENABLE_VTERM_ERROR_GET_CONSOLE_MODE_FAILED:
				g_colors_enabled = false;
				break;
			case RKTEST_ENABLE_VTERM_ERROR_ENABLE_VIRTUAL_TERMINAL_FAILED:
				g_colors_enabled = false;
				fprintf(stderr, "Error: SetConsoleMode to ENABLE_VIRTUAL_TERMINAL_PROCESSING failed\n");
				break;
			case RKTEST_ENABLE_VTERM_OK:
				break;
		}
	}
#endif // WIN32

	return config;
}

static rktest_suite_t* find_suite_with_name(vec_t(rktest_suite_t) suites, const char* suite_name) {
	vec_foreach(rktest_suite_t*, suite, suites) {
		if (strcmp(suite->name, suite_name) == 0) {
			return suite;
		}
	}
	return NULL;
}

static bool test_matches_filter(const rktest_test_t* test, const char* pattern) {
	if (*pattern == '\0') {
		return true;
	}

	char full_test_name[128];
	snprintf(full_test_name, sizeof(full_test_name) / sizeof(char), "%s.%s", test->suite_name, test->test_name);
	return string_wildcard_match(full_test_name, pattern);
}

// Loop through the entirety of the `rkdata` memory section, including padding.
// If the iterator `it` points to null, it's padding and we skip it.
// If it's non-null, we have a test and push it into `tests`.
static rktest_environment_t setup_test_env(const rktest_config_t* config) {
	rktest_environment_t env = { 0 };

	for (const rktest_test_t* const* it = TEST_DATA_BEGIN; it != TEST_DATA_END; it++) {
		if (*it == NULL) {
			continue;
		}

		rktest_test_t test = **it;

		/* Find or add test suite */
		rktest_suite_t* suite = find_suite_with_name(env.test_suites, test.suite_name);
		if (!suite) {
			rktest_suite_t new_suite = { 0 };
			new_suite.name = test.suite_name;
			vec_push(env.test_suites, new_suite);
			suite = &vec_back(env.test_suites);
		}

		/* Check if setup/teardown */
		if (test.setup) {
			suite->setup = test.setup;
		} else if (test.teardown) {
			suite->teardown = test.teardown;
		}
		/* Else: Add test to suite */
		else if (test_matches_filter(&test, config->test_filter)) {
			if (string_starts_with(test.test_name, "DISABLED_")) {
				test.is_disabled = true;
				suite->num_disabled_tests++;
				env.total_num_disabled_tests++;
			} else {
				test.is_disabled = false;
				env.total_num_filtered_tests++;
			}

			/* Add test to suite */
			vec_push(suite->tests, test);
		}
	}

	/* Count number of suites actually containing tests*/
	vec_foreach(const rktest_suite_t*, suite, env.test_suites) {
		if (suite->num_disabled_tests < vec_len(suite->tests)) {
			env.total_num_filtered_suites++;
		}
	}

	/* Set setup/teardown pointers in tests */
	vec_foreach(const rktest_suite_t*, suite, env.test_suites) {
		vec_foreach(rktest_test_t*, test, suite->tests) {
			test->setup = suite->setup;
			test->teardown = suite->teardown;
		}
	}

	return env;
}

static bool run_test(const rktest_test_t* test, const rktest_config_t* config) {
	rktest_log_info("[ RUN      ] ", "%s.%s \n", test->suite_name, test->test_name);

	/* Set test info */
	g_current_suite_name = test->suite_name;
	g_current_test_name = test->test_name;

	/* Run setup if exists */
	if (test->setup) {
		test->setup();
	}

	/* Run test */
	rktest_timer_t test_timer = rktest_timer_start();
	test->run();
	rktest_usec_t test_time_ms = rktest_timer_stop(&test_timer);

	/* Run teardown if exists*/
	if (test->teardown) {
		test->teardown();
	}

	/* Handle test failure */
	const bool test_passed = !g_current_test_failed;
	g_current_test_failed = false;

	if (test_passed) {
		rktest_printf_green("[       OK ] ");
	} else {
		rktest_printf_red("[  FAILED  ] ");
	}
	printf("%s.%s ", test->suite_name, test->test_name);
	if (config->print_timestamps_enabled) {
		printf("(%lld ms)", test_time_ms);
	}
	printf("\n");

	return test_passed;
}

static rktest_report_t run_all_tests(rktest_environment_t* env, const rktest_config_t* config) {
	rktest_report_t report = { 0 };

	vec_foreach(rktest_suite_t*, suite, env->test_suites) {
		/* Skip suite if all cases filtered out */
		if (suite->num_disabled_tests == vec_len(suite->tests)) {
			continue;
		}

		const size_t num_filtered_tests = vec_len(suite->tests) - suite->num_disabled_tests;
		rktest_log_info("[----------] ", "%zu tests from %s\n", num_filtered_tests, suite->name);

		if (config->shuffle_seed != 0) {
			vec_shuffle(suite->tests);
		}
		rktest_timer_t suite_timer = rktest_timer_start();
		vec_foreach(const rktest_test_t*, test, suite->tests) {
			/* Check if test is disabled, skip it*/
			if (test->is_disabled) {
				rktest_log_warning("[ DISABLED ] ", "%s.%s\n", test->suite_name, test->test_name);
				continue;
			}

			/* Run non-disabled test */
			const bool test_passed = run_test(test, config);
			if (test_passed) {
				report.num_passed_tests++;
			} else {
				vec_push(report.failed_tests, *test);
			}
		}
		rktest_usec_t suite_time_ms = rktest_timer_stop(&suite_timer);
		rktest_log_info("[----------] ", "%zu tests from %s ", num_filtered_tests, suite->name);
		if (config->print_timestamps_enabled) {
			printf("(%lld ms total)", (suite_time_ms + 500) / 1000);
		}
		printf("\n\n");
	}

	return report;
}

static void print_failed_tests(rktest_report_t* report) {
	rktest_log_error("[  FAILED  ] ", "%zu tests, listed below:\n", vec_len(report->failed_tests));
	vec_foreach(const rktest_test_t*, failed_test, report->failed_tests) {
		rktest_log_error("[  FAILED  ] ", "%s.%s\n", failed_test->suite_name, failed_test->test_name);
	}
	printf("\n");
	printf(" %zu FAILED TEST%s\n", vec_len(report->failed_tests), vec_len(report->failed_tests) > 1 ? "S" : "");
}

static void free_test_report(rktest_report_t* report) {
	vec_free(report->failed_tests);
}

static void free_test_env(rktest_environment_t* env) {
	vec_foreach(rktest_suite_t*, suite, env->test_suites) {
		vec_free(suite->tests);
	}
	vec_free(env->test_suites);
}

int rktest_main(int argc, const char* argv[]) {
	rktest_config_t config = initialize(argc, argv);
	rktest_environment_t env = setup_test_env(&config);
	bool tests_failed = false;

	for (unsigned run = 0; run < config.repeat; run++) {
		if (config.repeat > 1) {
			printf("\nRepeating all tests (iteration %d) . . .\n\n", run + 1);
		}
		if (*config.test_filter) {
			rktest_printf_yellow("Note: Test filter = %s\n", config.test_filter);
		}
		if (config.shuffle_seed != 0) {
			rktest_printf_yellow("Note: Randomizing tests' orders with a seed of %u .\n", config.shuffle_seed + run);
			srand(config.shuffle_seed + run);
			vec_shuffle(env.test_suites);
		}

		rktest_log_info("[==========] ", "Running %zu tests from %zu test suites.\n", env.total_num_filtered_tests, env.total_num_filtered_suites);
		rktest_log_info("[----------] ", "Global test environment set-up.\n");

		rktest_timer_t total_time_timer = rktest_timer_start();
		rktest_report_t report = run_all_tests(&env, &config);
		rktest_usec_t total_time_ms = rktest_timer_stop(&total_time_timer);

		rktest_log_info("[----------] ", "Global test environment tear-down.\n");
		rktest_log_info("[==========] ", "%zu tests from %zu test suites ran. ", env.total_num_filtered_tests, env.total_num_filtered_suites);
		if (config.print_timestamps_enabled) {
			printf("(%lld ms total)", (total_time_ms + 500) / 1000);
		}
		printf("\n");
		rktest_log_info("[  PASSED  ] ", "%zu tests.\n", report.num_passed_tests);

		tests_failed = vec_len(report.failed_tests) > 0;
		if (tests_failed) {
			print_failed_tests(&report);
		}

		if (env.total_num_disabled_tests > 0) {
			if (!tests_failed) {
				printf("\n");
			}
			rktest_printf_yellow("  YOU HAVE %zu DISABLED TEST%s\n", env.total_num_disabled_tests, env.total_num_disabled_tests > 1 ? "S" : "");
		}

		free_test_report(&report);
	}
	free_test_env(&env);

	return tests_failed;
}

/* ---------------------- Death test implementation ------------------------ */
// TODO: implement death test support on Linux / MacOS
#if defined(_WIN32)
static void run_command(const char* command, int* exit_code, char* stderr_buf, int stderr_buf_size) {
	/* Setup pipes for stdout and stderr */
	HANDLE stderr_read = NULL;
	HANDLE stderr_write = NULL;
	SECURITY_ATTRIBUTES security_attributes = {
		.nLength = sizeof(SECURITY_ATTRIBUTES),
		.lpSecurityDescriptor = NULL,
		.bInheritHandle = TRUE,
	};
	BOOL pipe_was_created = CreatePipe(&stderr_read, &stderr_write, &security_attributes, 0);
	if (!pipe_was_created) {
		fprintf(stderr, "%s:%d CreatePipe failed\n", __FILE__, __LINE__);
		return;
	}

	/* Ensure the read handle to the pipe is not inherited. */
	SetHandleInformation(stderr_read, HANDLE_FLAG_INHERIT, 0);

	/* Create process */
	PROCESS_INFORMATION process_info = { 0 };
	STARTUPINFOA startup_info = {
		.cb = sizeof(STARTUPINFOA),
		.dwFlags = STARTF_USESTDHANDLES,
		.hStdInput = NULL,
		.hStdOutput = NULL,
		.hStdError = stderr_write,
	};
	BOOL process_was_created = CreateProcessA(
		NULL, // lpApplicationName
		(LPSTR)(command), // lpCommandLine
		NULL, // lpProcessAttributes
		NULL, // lpThreadAttributes
		TRUE, // bInheritHandles
		0, // dwCreationFlags
		NULL, // lpEnvironment
		NULL, // lpCurrentDirectory
		&startup_info, // lpStartupInfo
		&process_info // lpProcessInformation
	);

	if (!process_was_created) {
		fprintf(stderr, "%s:%d CreateProcess failed: %ld\n", __FILE__, __LINE__, GetLastError());
	}

	/* Close write end of the pipe in the parent process */
	CloseHandle(stderr_write);

	/* Read stderr output */
	if (stderr_buf && stderr_buf_size > 0) {
		DWORD bytes_read = 0;
		int total_read = 0;
		while (total_read < stderr_buf_size - 1) {
			DWORD bytes_to_read = (unsigned)(stderr_buf_size - 1 - total_read);

			if (!ReadFile(stderr_read, stderr_buf + total_read, bytes_to_read, &bytes_read, NULL) || bytes_read == 0) {
				break;
			}

			total_read += (int)bytes_read;
		}
		stderr_buf[total_read] = '\0';
	}

	/* Wait for process to finish, then get exit code */
	WaitForSingleObject(process_info.hProcess, INFINITE);
	GetExitCodeProcess(process_info.hProcess, (LPDWORD)exit_code);

	/* Cleanup */
	CloseHandle(stderr_read);
	CloseHandle(process_info.hProcess);
	CloseHandle(process_info.hThread);
}

bool rktest_run_death_test(const char* test_file, int test_line, const char* expected_stderr_in) {
	bool did_pass = true;

	/* Build command */
	char test_exe[MAX_PATH];
	GetModuleFileName(NULL, test_exe, MAX_PATH);
	char command[1024];
	snprintf(command, sizeof command, "%s --rktest_filter=\"%s.%s\" --rktest_death_line=%d", test_exe, rktest_current_suite_name(), rktest_current_test_name(), test_line);

	/* Run command */
	char actual_stderr[1024];
	int exit_code = 0;
	run_command(command, &exit_code, actual_stderr, sizeof(actual_stderr));

	/* Check that process died */
	if (exit_code == 0) {
		did_pass = false;
		rktest_fail_current_test();
		if (rktest_filenames_enabled()) {
			printf("%s(%d): ", test_file, test_line);
		}
		printf("error: death test failed.\n");
		printf("Expected non-zero exit code, but got 0\n");
		printf("\n");
	}

	/* Strip newline characters from both expected and actual */
	// Windows will output \r\n for newlines, but usually the user is just using \n.
	// To make it saner to compare stderr, we just ignore the newline characters.
	char expected_stderr[1024];
	strncpy(expected_stderr, expected_stderr_in, sizeof(expected_stderr) - 1);
	size_t actual_stderr_length = strlen(actual_stderr);
	size_t expected_stderr_length = strlen(expected_stderr);
	if (actual_stderr_length > 0 && actual_stderr[actual_stderr_length - 1] == '\n') {
		actual_stderr[actual_stderr_length - 1] = '\0';
	}
	if (actual_stderr_length > 1 && actual_stderr[actual_stderr_length - 2] == '\r') {
		actual_stderr[actual_stderr_length - 2] = '\0';
	}
	if (expected_stderr_length > 0 && expected_stderr[expected_stderr_length - 1] == '\n') {
		expected_stderr[expected_stderr_length - 1] = '\0';
	}
	if (expected_stderr_length > 1 && expected_stderr[expected_stderr_length - 2] == '\r') {
		expected_stderr[expected_stderr_length - 2] = '\0';
	}

	/* Check expected stderr */
	if (!string_wildcard_match(actual_stderr, expected_stderr)) {
		did_pass = false;
		rktest_fail_current_test();
		if (rktest_filenames_enabled()) {
			printf("%s(%d): ", test_file, test_line);
		}
		printf("error: death test failed.\n");
		printf("Expected stderr output to be:\n");
		printf("  %s\n", expected_stderr);
		printf("But received:\n");
		printf("  %s\n", actual_stderr);
		printf("\n");
	}

	return did_pass;
}
#endif // defined(_WIN32)

#endif /* DEFINE_RKTEST_IMPLEMENTATION */

#endif /* RKTEST_H */

/*
------------------------------------------------------------------------------
Public Domain (www.unlicense.org)
This is free and unencumbered software released into the public domain.
Anyone is free to copy, modify, publish, use, compile, sell, or distribute this
software, either in source code form or as a compiled binary, for any purpose,
commercial or non-commercial, and by any means.
In jurisdictions that recognize copyright laws, the author or authors of this
software dedicate any and all copyright interest in the software to the public
domain. We make this dedication for the benefit of the public at large and to
the detriment of our heirs and successors. We intend this dedication to be an
overt act of relinquishment in perpetuity of all present and future rights to
this software under copyright law.
THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
------------------------------------------------------------------------------
*/
