/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/key_value_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;

using namespace ara::per;
using namespace ara::core;

const std::string g_kvs1MasterFilePath { "/opt/vrte/apps/BtSyncToStorage/var/kvs1/user_data/master" };
const std::string g_kvs2MasterFilePath { "/opt/vrte/apps/BtSyncToStorage/var/kvs2/user_data/master" };

class BtSyncToStorage : public testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtSyncToStorage");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtSyncToStorage");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtSyncToStorage");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insKvs1Res = InstanceSpecifier::Create("KeyValueStorage1");
        ASSERT_RESULT_SUCCESS(insKvs1Res);
        insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value());
        Result<InstanceSpecifier> insKvs2Res = InstanceSpecifier::Create("KeyValueStorage2");
        ASSERT_RESULT_SUCCESS(insKvs2Res);
        insKvs2 = std::make_unique<InstanceSpecifier>(insKvs2Res.Value());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        TestUtils::deleteExistingBtData("BtSyncToStorage");
    }

    static std::unique_ptr<InstanceSpecifier> insKvs1;
    static std::unique_ptr<InstanceSpecifier> insKvs2;
};

std::unique_ptr<InstanceSpecifier> BtSyncToStorage::insKvs1;
std::unique_ptr<InstanceSpecifier> BtSyncToStorage::insKvs2;

/// @brief SyncToStorage() is called on KeyValueStorage whose values have been modified
TEST_F(BtSyncToStorage, S1_CalledOnModifiedStorage)
{
    // Open KeyValueStorage
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Read the current KVS file with with non-ara::per functionality to get its unmodified content
    const std::string originalContent = Filesystem::ReadFromFile(g_kvs1MasterFilePath);

    // Update values
    ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", std::int8_t(0)));
    ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", std::int16_t(255)));
    ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", std::int32_t(0)));

    // Sync the changes
    ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());

    // Read the current kvs file with with non-ara::per functionality to get its synced content
    // This should be different to the original content

    const std::string contentAfterSync = Filesystem::ReadFromFile(g_kvs1MasterFilePath);

    EXPECT_NE(originalContent, contentAfterSync);
}

/// @brief SyncToStorage() is called on KeyValueStorage whose values have been modified, check if changes are permanent
TEST_F(BtSyncToStorage, S2_CheckIfChangesArePermanent)
{
    {
        // Open KeyValueStorage1
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);
        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Update values
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", std::int8_t(100)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", std::int16_t(200)));

        // Sync the changes
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }  // Close KeyValueStorage1

    // Open KeyValueStorage1
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Check if the changed values were changed permanently
    ASSERT_RESULT_VALUE_EQ(kvs->GetValue<std::int8_t>("Key1_i8"), std::int8_t(100));
    ASSERT_RESULT_VALUE_EQ(kvs->GetValue<std::int16_t>("Key2_i16"), std::int16_t(200));
}

/// @brief SyncToStorage() is called on a read-only KeyValueStorage
TEST_F(BtSyncToStorage, S3_CalledOnReadOnlyStorage)
{
    // Open KeyValueStorage
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Read the current KVS file with with non-ara::per functionality to get its unmodified content
    const std::string originalContent = Filesystem::ReadFromFile(g_kvs2MasterFilePath);

    // Try to update one value, check the error code
    ASSERT_RESULT_ERRORCODE_EQ(kvs->SetValue("Key1_i8", std::int8_t(0)), PerErrc::kIllegalWriteAccess);

    // Try to sync the changes, check the error code
    ASSERT_RESULT_ERRORCODE_EQ(kvs->SyncToStorage(), PerErrc::kIllegalWriteAccess);

    // Read the current kvs file with with non-ara::per functionality to get its synced content
    // This should not be different to the original content

    const std::string contentAfterSync = Filesystem::ReadFromFile(g_kvs2MasterFilePath);

    EXPECT_EQ(originalContent, contentAfterSync);
}

/// @brief SyncToStorage() is called on a reopened storage after new values were not synced
TEST_F(BtSyncToStorage, S4_UnsyncedDataShouldBeLost)
{
    {
        // Open KeyValueStorage1
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);
        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Set 0 to Key1_i8, Key2_i16 and Key3_i32
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", std::int8_t(0)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", std::int16_t(0)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", std::int32_t(0)));

        // Call SyncToStorage
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());

        // Set new values to Key1_i8, Key2_i16 and Key3_i32 without syncing
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", std::int8_t(100)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", std::int16_t(200)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", std::int32_t(300)));

    }  // Close KeyValueStorage1

    // Open KeyValueStorage1 again
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Call SyncToStorage
    ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());

    // Confirm that new values were not written to storage
    ASSERT_RESULT_VALUE_EQ(kvs->GetValue<std::int8_t>("Key1_i8"), std::int8_t(0));
    ASSERT_RESULT_VALUE_EQ(kvs->GetValue<std::int16_t>("Key2_i16"), std::int16_t(0));
    ASSERT_RESULT_VALUE_EQ(kvs->GetValue<std::int32_t>("Key3_i32"), std::int32_t(0));
}

int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
