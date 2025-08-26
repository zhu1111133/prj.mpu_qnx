/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"

#include "ara/core/initialization.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/core/string.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"
#include "tests/common/redundancy_helper.h"

#include <gtest/gtest.h>

using namespace ara::per;
using namespace ara::core;

const std::string locationFs1UserData = "/opt/vrte/apps/BtKvsUnderlyingStorage/var/kvs1/user_data/";

class BtKvsUnderlyingStorage : public testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtKvsUnderlyingStorage");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtKvsUnderlyingStorage");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtKvsUnderlyingStorage");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insKvs1Res = InstanceSpecifier::Create("KeyValueStorage1");
        ASSERT_RESULT_SUCCESS(insKvs1Res);
        insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Clean up SharedHandle
        kvs1 = SharedHandle<KeyValueStorage>(nullptr);

        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        // Delete application data
        TestUtils::deleteExistingBtData("BtKvsUnderlyingStorage");
    }

    static std::unique_ptr<InstanceSpecifier> insKvs1;
    static SharedHandle<KeyValueStorage> kvs1;
};

std::unique_ptr<InstanceSpecifier> BtKvsUnderlyingStorage::insKvs1;
SharedHandle<KeyValueStorage> BtKvsUnderlyingStorage::kvs1;

/// @brief Open KVS, call SyncToStorage() once, check if changes are persisted
TEST_F(BtKvsUnderlyingStorage, S1_SyncToStorageOnceChangesPersisted)
{
    tests::RedundancyHelper redundancyHelper(locationFs1UserData, "");

    // Open KeyValueStorage1
    Result<SharedHandle<KeyValueStorage>> kvs1Res = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(kvs1Res);
    kvs1 = std::move(kvs1Res.Value());

    // Get the content of the original master file
    const std::string originalMasterContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMaster());

    // Change data in KeyValueStorage1
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int8_t>("Key1_i8", 100));

    // Call SyncToStorage
    ASSERT_RESULT_SUCCESS(kvs1->SyncToStorage());

    // Check that the original master file and the modified master file have different content
    const std::string modifiedMasterContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMaster());
    EXPECT_NE(originalMasterContent, modifiedMasterContent);

    // Check that the modified master file and all redundant files exist and have the same contents
    for (int i = 1; i <= 3; ++i)
    {
        const std::string modifiedRedundantContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMOutOfN(i));
        EXPECT_EQ(modifiedMasterContent, modifiedRedundantContent);
    }
}

/// @brief Open KVS, call SyncToStorage() twice, check if changes are persisted
TEST_F(BtKvsUnderlyingStorage, S2_SyncToStorageTwiceChangesPersisted)
{
    tests::RedundancyHelper redundancyHelper(locationFs1UserData, "");

    // Open KeyValueStorage1
    Result<SharedHandle<KeyValueStorage>> kvs1Res = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(kvs1Res);
    kvs1 = std::move(kvs1Res.Value());

    // Change data in KeyValueStorage1
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int8_t>("Key1_i8", 104));

    // Call SyncToStorage
    ASSERT_RESULT_SUCCESS(kvs1->SyncToStorage());

    // Get the content of the original master file
    const std::string originalMasterContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMaster());

    // Change data in KeyValueStorage1
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int8_t>("Key1_i8", 108));

    // Call SyncToStorage
    ASSERT_RESULT_SUCCESS(kvs1->SyncToStorage());

    // Check that the original master file and the modified master file have different content
    const std::string modifiedMasterContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMaster());
    EXPECT_NE(originalMasterContent, modifiedMasterContent);

    // Check that the modified master file and all redundant files exist and have the same contents
    for (int i = 1; i <= 3; ++i)
    {
        const std::string modifiedRedundantContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMOutOfN(i));
        EXPECT_EQ(modifiedMasterContent, modifiedRedundantContent);
    }
}

/// @brief Open KVS, call DiscardPendingChanges(), check if changes are undone
TEST_F(BtKvsUnderlyingStorage, S3_DiscardPendingChangesChangesUndone)
{
    tests::RedundancyHelper redundancyHelper(locationFs1UserData, "");

    // Open KeyValueStorage1
    Result<SharedHandle<KeyValueStorage>> kvs1Res = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(kvs1Res);
    kvs1 = std::move(kvs1Res.Value());

    // Get the content of the original master file
    const std::string originalMasterContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMaster());

    // Change data in KeyValueStorage1
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int8_t>("Key1_i8", 112));

    // Call DiscardPendingChanges
    ASSERT_RESULT_SUCCESS(kvs1->DiscardPendingChanges());

    // Check that the original master file and the recent master file have the same content
    const std::string recentMasterContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMaster());
    EXPECT_EQ(originalMasterContent, recentMasterContent);

    // Check that the recent master file and all redundant files exist and have the same contents
    for (int i = 1; i <= 3; ++i)
    {
        const std::string recentRedundantContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMOutOfN(i));
        EXPECT_EQ(recentMasterContent, recentRedundantContent);
    }
}

/// @brief Open KVS, call SyncToStorage(), call DiscardPendingChanges(), check if changes are undone
TEST_F(BtKvsUnderlyingStorage, S4_SyncToStorageDiscardPendingChangesChangesUndone)
{
    tests::RedundancyHelper redundancyHelper(locationFs1UserData, "");

    // Open KeyValueStorage1
    Result<SharedHandle<KeyValueStorage>> kvs1Res = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(kvs1Res);
    kvs1 = std::move(kvs1Res.Value());

    // Change data in KeyValueStorage1
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int8_t>("Key1_i8", 116));

    // Call SyncToStorage
    ASSERT_RESULT_SUCCESS(kvs1->SyncToStorage());

    // Get the content of the original master file
    const std::string originalMasterContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMaster());

    // Change data in KeyValueStorage1
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int16_t>("Key2_i16", 120));

    // Call DiscardPendingChanges
    ASSERT_RESULT_SUCCESS(kvs1->DiscardPendingChanges());

    // Check that the original master file and the recent master file have the same content
    const std::string recentMasterContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMaster());
    EXPECT_EQ(originalMasterContent, recentMasterContent);

    // Check that the recent master file and all redundant files exist and have the same contents
    for (int i = 1; i <= 3; ++i)
    {
        const std::string recentRedundantContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMOutOfN(i));
        EXPECT_EQ(recentMasterContent, recentRedundantContent);
    }
}

/// @brief Open KVS, modify content, close KVS, check if changes are not persisted
TEST_F(BtKvsUnderlyingStorage, S5_ModifyKVSCloseKVS)
{
    tests::RedundancyHelper redundancyHelper(locationFs1UserData, "");
    std::string originalMasterContent;

    {
        // Open KeyValueStorage1
        Result<SharedHandle<KeyValueStorage>> kvs1Res = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(kvs1Res);
        kvs1 = std::move(kvs1Res.Value());

        // Get the content of the original master file
        originalMasterContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMaster());

        // Change data in KeyValueStorage1
        ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int8_t>("Key1_i8", 124));
    }  // close KeyValueStorage1

    // Check that the original master file and the recent master file have the same content
    const std::string recentMasterContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMaster());
    EXPECT_EQ(originalMasterContent, recentMasterContent);

    // Check that the recent master file and all redundant files exist and have the same contents
    for (int i = 1; i <= 3; ++i)
    {
        const std::string recentRedundantContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMOutOfN(i));
        EXPECT_EQ(recentMasterContent, recentRedundantContent);
    }
}

int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
