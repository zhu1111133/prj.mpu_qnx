/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include <gtest/gtest.h>

class DummyUT : public ::testing::Test
{ };

TEST_F(DummyUT, test)
{
    ASSERT_TRUE(1);
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
