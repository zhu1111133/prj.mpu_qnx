/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

class BtFileStorage : public ::testing::Test
{ };

/// @brief FileStorage() default constructed
TEST_F(BtFileStorage, S1_FileStorageDefaultConstructed)
{
    // Check that FileStorage can not be default constructed
    EXPECT_FALSE(std::is_default_constructible<FileStorage>());
}

/// @brief FileStorage() move constructed
TEST_F(BtFileStorage, S2_FileStorageMoveConstructed)
{
    // Check that FileStorage can not be move constructed
    EXPECT_FALSE(std::is_move_constructible<FileStorage>());
}

/// @brief FileStorage() copy constructed
TEST_F(BtFileStorage, S3_FileStorageCopyConstructed)
{
    // Check that FileStorage can not be copy constructed
    EXPECT_FALSE(std::is_copy_constructible<FileStorage>());
}

/// @brief FileStorage() move assigned
TEST_F(BtFileStorage, S4_FileStorageMoveAssigned)
{
    // Check that FileStorage can not be move assigned
    EXPECT_FALSE(std::is_move_assignable<FileStorage>());
}

/// @brief FileStorage() copy assigned
TEST_F(BtFileStorage, S5_FileStorageCopyAssigned)
{
    // Check that FileStorage can not be copy assigned
    EXPECT_FALSE(std::is_copy_assignable<FileStorage>());
}

/// @brief FileStorage() destructed
TEST_F(BtFileStorage, S6_FileStorageDestructed)
{
    // Check that FileStorage can be destructed
    EXPECT_TRUE(std::is_destructible<FileStorage>());
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
