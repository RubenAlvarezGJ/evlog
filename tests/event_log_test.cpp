#include <gtest/gtest.h>

TEST(MathTest, Addition) {
	EXPECT_EQ(2 + 2, 4);
	EXPECT_EQ(2 + (-2), 0);
}
