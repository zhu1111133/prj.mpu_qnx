/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/key_value_storage.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

class BtKeyValueStorage : public ::testing::Test
{ };

/// @brief KeyValueStorage() default constructed
TEST_F(BtKeyValueStorage, S1_KeyValueStorageDefaultConstructed)
{
    // Check that KeyValueStorage can not be default constructed
    EXPECT_FALSE(std::is_default_constructible<KeyValueStorage>());
}

/// @brief KeyValueStorage() move constructed
TEST_F(BtKeyValueStorage, S2_KeyValueStorageMoveConstructed)
{
    // Check that KeyValueStorage can not be move constructed
    EXPECT_FALSE(std::is_move_constructible<KeyValueStorage>());
}

/// @brief KeyValueStorage() copy constructed
TEST_F(BtKeyValueStorage, S3_KeyValueStorageCopyConstructed)
{
    // Check that KeyValueStorage can not be copy constructed
    EXPECT_FALSE(std::is_copy_constructible<KeyValueStorage>());
}

/// @brief KeyValueStorage() move assigned
TEST_F(BtKeyValueStorage, S4_KeyValueStorageMoveAssigned)
{
    // Check that KeyValueStorage can not be move assigned
    EXPECT_FALSE(std::is_move_assignable<KeyValueStorage>());
}

/// @brief KeyValueStorage() copy assigned
TEST_F(BtKeyValueStorage, S5_KeyValueStorageCopyAssigned)
{
    // Check that KeyValueStorage can not be copy assigned
    EXPECT_FALSE(std::is_copy_assignable<KeyValueStorage>());
}

/// @brief KeyValueStorage() destructed
TEST_F(BtKeyValueStorage, S6_KeyValueStorageDestructed)
{
    // Check that KeyValueStorage can be destructed
    EXPECT_TRUE(std::is_destructible<KeyValueStorage>());
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
