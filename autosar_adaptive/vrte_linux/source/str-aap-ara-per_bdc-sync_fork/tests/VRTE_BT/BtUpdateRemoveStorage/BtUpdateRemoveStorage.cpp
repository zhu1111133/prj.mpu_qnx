/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "utils/file_system_helper.h"

#include "ara/per/file_storage.h"
#include "ara/per/key_value_storage.h"
#include "ara/per/update.h"

#include "ara/core/initialization.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;
using utils::FileSystemHelper;

class BtUpdateRemoveStorage : public testing::Test
{
public:
    static void
    SetUpTestCase() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtUpdateRemoveStorage");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insKvs1Res { InstanceSpecifier::Create("KeyValueStorage1") };
        Result<InstanceSpecifier> insFs1Res { InstanceSpecifier::Create("FileStorage1") };
        ASSERT_RESULT_SUCCESS(insKvs1Res);
        ASSERT_RESULT_SUCCESS(insFs1Res);
        insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value());
        insFs1 = std::make_unique<InstanceSpecifier>(insFs1Res.Value());
    }

    static void
    TearDownTestCase() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    static std::unique_ptr<InstanceSpecifier> insKvs1;
    static std::unique_ptr<InstanceSpecifier> insFs1;
};

std::unique_ptr<InstanceSpecifier> BtUpdateRemoveStorage::insKvs1;
std::unique_ptr<InstanceSpecifier> BtUpdateRemoveStorage::insFs1;

/// @brief Verify that the storages exists for the original manifest
TEST_F(BtUpdateRemoveStorage, S1P1_StorageCreated)
{
    // Verify that open the KeyValueStorage1 succedded
    auto kvs1 = ara::per::OpenKeyValueStorage(*insKvs1);
    ASSERT_TRUE(kvs1);

    // Verify that open the FileStorage1 succedded
    auto fs1 = ara::per::OpenFileStorage(*insFs1);
    ASSERT_TRUE(fs1);
}

/// @brief Verify that existing storages are removed if PortPrototypes is missing in the updated manifest
TEST_F(BtUpdateRemoveStorage, S1P2_StorageRemoved)
{
    // Verify that open the KeyValueStorage1 failed
    EXPECT_RESULT_ERRORCODE_EQ(ara::per::OpenKeyValueStorage(*insKvs1), PerErrc::kStorageNotFound);

    // Verify that open the FileStorage1 failed
    EXPECT_RESULT_ERRORCODE_EQ(ara::per::OpenFileStorage(*insFs1), PerErrc::kStorageNotFound);

    // Verify that the FileStorage1 does not exist
    ASSERT_FALSE(Filesystem::PathExists("/opt/vrte/apps/BtUpdateRemoveStorage/var/fs1"));

    // Verify that the KeyValueStorage1 does not exist
    ASSERT_FALSE(Filesystem::PathExists("/opt/vrte/apps/BtUpdateRemoveStorage/var/kvs1"));
}

// Test execution
int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
