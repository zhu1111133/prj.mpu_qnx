/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include <gtest/gtest.h>

#include <iostream>

class SctCrc : public ::testing::Test {};

TEST_F(SctCrc, S1_Test) { ASSERT_TRUE(true); }

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
