/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

class BtReadAccessor : public ::testing::Test
{ };

/// @brief ReadAccessor() default constructed
TEST_F(BtReadAccessor, S1_ReadAccessorDefaultConstructed)
{
    // Check that ReadAccessor can not be default constructed
    EXPECT_FALSE(std::is_default_constructible<ReadAccessor>());
}

/// @brief ReadAccessor() move constructed
TEST_F(BtReadAccessor, S2_ReadAccessorMoveConstructed)
{
    // Check that ReadAccessor can not be move constructed
    EXPECT_FALSE(std::is_move_constructible<ReadAccessor>());
}

/// @brief ReadAccessor() copy constructed
TEST_F(BtReadAccessor, S3_ReadAccessorCopyConstructed)
{
    // Check that ReadAccessor can not be copy constructed
    EXPECT_FALSE(std::is_copy_constructible<ReadAccessor>());
}

/// @brief ReadAccessor() move assigned
TEST_F(BtReadAccessor, S4_ReadAccessorMoveAssigned)
{
    // Check that ReadAccessor can not be move assigned
    EXPECT_FALSE(std::is_move_assignable<ReadAccessor>());
}

/// @brief ReadAccessor() copy assigned
TEST_F(BtReadAccessor, S5_ReadAccessorCopyAssigned)
{
    // Check that ReadAccessor can not be copy assigned
    EXPECT_FALSE(std::is_copy_assignable<ReadAccessor>());
}

/// @brief ReadAccessor() destructed
TEST_F(BtReadAccessor, S6_ReadAccessorDestructed)
{
    // Check that ReadAccessor can be destructed
    EXPECT_TRUE(std::is_destructible<ReadAccessor>());
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
