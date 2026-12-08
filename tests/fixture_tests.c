#include <rktest/rktest.h>
#include <stdlib.h>

static int g_number = 0;

TEST_SETUP(fixture_tests) {
	printf("Test Setup\n");
	g_number = 0;
}

TEST_TEARDOWN(fixture_tests) {
	printf("Test TearDown\n");
}

TEST(fixture_tests, increment_number) {
	g_number += 1;
	EXPECT_EQ(g_number, 1);
}

TEST(fixture_tests, increment_number_again) {
	g_number += 1;
	EXPECT_EQ(g_number, 1);
}

#if 0
// Array tests with struct fixture:

struct array_tests {
	int* array;
	int len;
};

TESTSUITE_SETUP(array_tests) {
	printf("ARRAY TestSuite Setup\n");
	EXPECT_PTR_NE(self, NULL); // Because TEST_F() are used.
	self->len = 1024;
	self->array = calloc(self->len, sizeof(int));
}

TESTSUITE_TEARDOWN(array_tests) {
	printf("ARRAY TestSuite TearDown \n");
	free(self->array);
}

TEST_SETUP(array_tests) {
	printf("ARRAY Test Setup\n");
	self->array[0] = 0;
}

TEST_F(array_tests, increment_number) {
	printf("ARRAY Test1 \n");
	self->array[0] += 1;
	EXPECT_EQ(self->array[0], 1);
}

TEST_F(array_tests, increment_number_again) {
	printf("ARRAY Test2\n");
	self->array[0] += 1;
	EXPECT_EQ(self->array[0], 1);
}
#endif
