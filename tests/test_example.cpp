#include "example.h"
#include <gtest/gtest.h>

TEST(ExampleTest, AddPositive) { EXPECT_EQ(example::add(2, 3), 5); }

TEST(ExampleTest, AddNegative) { EXPECT_EQ(example::add(-1, -2), -3); }

TEST(ExampleTest, AddZero) { EXPECT_EQ(example::add(0, 0), 0); }
