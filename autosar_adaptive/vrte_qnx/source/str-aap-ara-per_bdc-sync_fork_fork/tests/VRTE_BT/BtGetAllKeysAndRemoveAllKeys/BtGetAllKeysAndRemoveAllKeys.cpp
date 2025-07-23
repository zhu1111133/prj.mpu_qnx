/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"

#include "ara/core/initialization.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/core/string.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ara::per;
using namespace ara::core;

class BtGetAllKeysAndRemoveAllKeys : public testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtGetAllKeysAndRemoveAllKeys");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtGetAllKeysAndRemoveAllKeys");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtGetAllKeysAndRemoveAllKeys");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insKvs1Res = InstanceSpecifier::Create("KeyValueStorage1");
        ASSERT_RESULT_SUCCESS(insKvs1Res);
        insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value());
        Result<InstanceSpecifier> insKvs2Res = InstanceSpecifier::Create("KeyValueStorage2");
        ASSERT_RESULT_SUCCESS(insKvs2Res);
        insKvs2 = std::make_unique<InstanceSpecifier>(insKvs2Res.Value());
        Result<InstanceSpecifier> insKvs3Res = InstanceSpecifier::Create("KeyValueStorage3");
        ASSERT_RESULT_SUCCESS(insKvs3Res);
        insKvs3 = std::make_unique<InstanceSpecifier>(insKvs3Res.Value());

        // Open Key value storages
        Result<SharedHandle<KeyValueStorage>> kvs1Res = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(kvs1Res);
        kvs1 = std::move(kvs1Res.Value());
        Result<SharedHandle<KeyValueStorage>> kvs2Res = OpenKeyValueStorage(*insKvs2);
        ASSERT_RESULT_SUCCESS(kvs2Res);
        kvs2 = std::move(kvs2Res.Value());
        Result<SharedHandle<KeyValueStorage>> kvs3Res = OpenKeyValueStorage(*insKvs3);
        ASSERT_RESULT_SUCCESS(kvs3Res);
        kvs3 = std::move(kvs3Res.Value());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Clean up SharedHandle
        kvs1 = SharedHandle<KeyValueStorage>(nullptr);
        kvs2 = SharedHandle<KeyValueStorage>(nullptr);
        kvs3 = SharedHandle<KeyValueStorage>(nullptr);

        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        // Delete application data
        TestUtils::deleteExistingBtData("BtGetAllKeysAndRemoveAllKeys");
    }

    static std::unique_ptr<InstanceSpecifier> insKvs1;
    static std::unique_ptr<InstanceSpecifier> insKvs2;
    static std::unique_ptr<InstanceSpecifier> insKvs3;
    static SharedHandle<KeyValueStorage> kvs1;
    static SharedHandle<KeyValueStorage> kvs2;
    static SharedHandle<KeyValueStorage> kvs3;
};

std::unique_ptr<InstanceSpecifier> BtGetAllKeysAndRemoveAllKeys::insKvs1;
std::unique_ptr<InstanceSpecifier> BtGetAllKeysAndRemoveAllKeys::insKvs2;
std::unique_ptr<InstanceSpecifier> BtGetAllKeysAndRemoveAllKeys::insKvs3;
SharedHandle<KeyValueStorage> BtGetAllKeysAndRemoveAllKeys::kvs1;
SharedHandle<KeyValueStorage> BtGetAllKeysAndRemoveAllKeys::kvs2;
SharedHandle<KeyValueStorage> BtGetAllKeysAndRemoveAllKeys::kvs3;

/// @brief GetAllKeys() is called with existing keys
TEST_F(BtGetAllKeysAndRemoveAllKeys, S1_GetAllKeysCalledWithExistingKeys)
{
    // Call GetAllKeys
    auto result { kvs1->GetAllKeys() };
    ASSERT_RESULT_SUCCESS(result);
    Vector<String> keys { std::move(result.Value()) };
    EXPECT_EQ(7, keys.size());

    EXPECT_THAT(keys,
                ::testing::UnorderedElementsAre(
                    "Key1_i8", "Key2_i16", "Key3_i32", "Key7_float", "Key8_double", "Key9_bool", "Key10_string"));
}

/// @brief GetAllKeys() is called on a storage with no keys
TEST_F(BtGetAllKeysAndRemoveAllKeys, S2_GetAllKeysCalledWithExistingKeys)
{
    // Call GetAllKeys
    auto result { kvs2->GetAllKeys() };
    ASSERT_RESULT_SUCCESS(result);
    Vector<String> keys { std::move(result.Value()) };
    EXPECT_TRUE(keys.empty());
}

/// @brief RemoveAllKeys() is called with 7 existing keys
TEST_F(BtGetAllKeysAndRemoveAllKeys, S3_RemoveAllKeysCalledWith7Keys)
{
    // Call RemoveAllKeys
    auto result { kvs1->RemoveAllKeys() };
    ASSERT_RESULT_SUCCESS(result);

    // Verify that all keys are removed
    auto getAllKeysResult { kvs1->GetAllKeys() };
    ASSERT_RESULT_SUCCESS(getAllKeysResult);
    Vector<String> keys { std::move(getAllKeysResult.Value()) };
    EXPECT_TRUE(keys.empty());
}

/// @brief RemoveAllKeys() is called on a storage with no keys
TEST_F(BtGetAllKeysAndRemoveAllKeys, S4_RemoveAllKeysCalledWithExistingKeys)
{
    // Call RemoveAllKeys
    auto result { kvs2->RemoveAllKeys() };
    ASSERT_RESULT_SUCCESS(result);

    // Verify that there are no keys in storage
    auto getAllKeysResult { kvs2->GetAllKeys() };
    ASSERT_RESULT_SUCCESS(getAllKeysResult);
    Vector<String> keys { std::move(getAllKeysResult.Value()) };
    EXPECT_TRUE(keys.empty());
}

/// @brief RemoveAllKeys() is called with 5 existing keys on a read-only KVS
TEST_F(BtGetAllKeysAndRemoveAllKeys, S5_RemoveAllKeysCalledOnReadOnlyStorage)
{
    // Call RemoveAllKeys
    auto result1 { kvs3->RemoveAllKeys() };
    ASSERT_RESULT_ERROR(result1);
    EXPECT_EQ(PerErrc::kIllegalWriteAccess, result1.Error());

    // Verify that no keys were removed
    auto result2 { kvs3->GetAllKeys() };
    ASSERT_RESULT_SUCCESS(result2);
    Vector<String> keys { std::move(result2.Value()) };
    EXPECT_EQ(5, keys.size());
    EXPECT_THAT(keys, ::testing::UnorderedElementsAre("Key1_i8", "Key2_i16", "Key3_i32", "Key7_float", "Key8_double"));
}

int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
