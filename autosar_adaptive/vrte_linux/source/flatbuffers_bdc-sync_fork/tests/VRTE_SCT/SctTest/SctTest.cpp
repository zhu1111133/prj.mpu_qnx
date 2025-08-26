/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include <gtest/gtest.h>

class SctTest : public ::testing::Test {};

TEST_F(SctTest, S1_Test) { ASSERT_TRUE(true); }

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
