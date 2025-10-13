#include "gtest/gtest.h"

#include "math.hpp"

TEST(Math, Sum) {
    EXPECT_EQ(sum(1, 2), 3);
}
