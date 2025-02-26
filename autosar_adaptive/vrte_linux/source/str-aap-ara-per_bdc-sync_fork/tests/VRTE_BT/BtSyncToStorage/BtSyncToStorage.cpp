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

class BtSyncToStorage : public testing::Test
{
public:
    static void
    SetUpTestCase() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtSyncToStorage");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtSyncToStorage");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insKvs1Res = InstanceSpecifier::Create("KeyValueStorage1");
        ASSERT_RESULT_SUCCESS(insKvs1Res);
        insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value());
    }

    static void
    TearDownTestCase() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        TestUtils::deleteExistingBtData("BtSyncToStorage");
    }

    static std::unique_ptr<InstanceSpecifier> insKvs1;
};

std::unique_ptr<InstanceSpecifier> BtSyncToStorage::insKvs1;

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
    // This should be different to the original content

    const std::string contentAfterSync = Filesystem::ReadFromFile(g_kvs1MasterFilePath);

    EXPECT_NE(originalContent, contentAfterSync);
}

int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
