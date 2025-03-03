/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"

#include "ara/core/initialization.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/core/string.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

using namespace ara::per;
using namespace ara::core;

class BtKeyExistsAndRemoveKey : public testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtKeyExistsAndRemoveKey");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtKeyExistsAndRemoveKey");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtKeyExistsAndRemoveKey");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insKvs1Res = InstanceSpecifier::Create("KeyValueStorage1");
        ASSERT_RESULT_SUCCESS(insKvs1Res);
        insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value());
        Result<InstanceSpecifier> insKvs2Res = InstanceSpecifier::Create("KeyValueStorage2");
        ASSERT_RESULT_SUCCESS(insKvs2Res);
        insKvs2 = std::make_unique<InstanceSpecifier>(insKvs2Res.Value());

        // Open Key value storages
        Result<SharedHandle<KeyValueStorage>> kvs1Res = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(kvs1Res);
        kvs1 = std::move(kvs1Res.Value());
        Result<SharedHandle<KeyValueStorage>> kvs2Res = OpenKeyValueStorage(*insKvs2);
        ASSERT_RESULT_SUCCESS(kvs2Res);
        kvs2 = std::move(kvs2Res.Value());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Clean up SharedHandles
        kvs1 = SharedHandle<KeyValueStorage>(nullptr);
        kvs2 = SharedHandle<KeyValueStorage>(nullptr);

        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        // Delete application data
        TestUtils::deleteExistingBtData("BtKeyExistsAndRemoveKey");
    }

    static std::unique_ptr<InstanceSpecifier> insKvs1;
    static SharedHandle<KeyValueStorage> kvs1;
    static std::unique_ptr<InstanceSpecifier> insKvs2;
    static SharedHandle<KeyValueStorage> kvs2;
};

std::unique_ptr<InstanceSpecifier> BtKeyExistsAndRemoveKey::insKvs1;
SharedHandle<KeyValueStorage> BtKeyExistsAndRemoveKey::kvs1;
std::unique_ptr<InstanceSpecifier> BtKeyExistsAndRemoveKey::insKvs2;
SharedHandle<KeyValueStorage> BtKeyExistsAndRemoveKey::kvs2;

/// @brief KeyExists() is called with non existing key
TEST_F(BtKeyExistsAndRemoveKey, S1_KeyExistsCalledWithNonExistingKey)
{
    // Call KeyExists with non existing key
    auto result { kvs1->KeyExists("key_invalid") };
    ASSERT_RESULT_SUCCESS(result);
    EXPECT_FALSE(result.Value());
}

/// @brief KeyExists() is called with existing keys
TEST_F(BtKeyExistsAndRemoveKey, S2_KeyExistsCalledWithExistingKeys)
{
    // Call KeyExists with existing keys
    ASSERT_RESULT_VALUE_EQ(kvs1->KeyExists("Key1_i8"), true);
    ASSERT_RESULT_VALUE_EQ(kvs1->KeyExists("Key2_i16"), true);
    ASSERT_RESULT_VALUE_EQ(kvs1->KeyExists("Key3_i32"), true);
    ASSERT_RESULT_VALUE_EQ(kvs1->KeyExists("Key7_float"), true);
    ASSERT_RESULT_VALUE_EQ(kvs1->KeyExists("Key8_double"), true);
    ASSERT_RESULT_VALUE_EQ(kvs1->KeyExists("Key9_bool"), true);
    ASSERT_RESULT_VALUE_EQ(kvs1->KeyExists("Key10_string"), true);
}

/// @brief RemoveKey() is called with non existing key
TEST_F(BtKeyExistsAndRemoveKey, S3_RemoveKeyCalledWithNonExistingKey)
{
    // Call RemoveKey with non existing key
    auto result { kvs1->RemoveKey("key_invalid") };
    ASSERT_RESULT_ERROR(result);
    EXPECT_EQ(PerErrc::kKeyNotFound, result.Error());
}

/// @brief RemoveKey() is called with already deleted key
TEST_F(BtKeyExistsAndRemoveKey, S4_RemoveKeyCalledWithAlreadyDeletedKey)
{
    // Call RemoveKey with key "Key1_i8"
    auto result { kvs1->RemoveKey("Key1_i8") };
    ASSERT_RESULT_SUCCESS(result);

    // Call RemoveKey again with deleted key "Key1_i8"
    result = kvs1->RemoveKey("Key1_i8");
    ASSERT_RESULT_ERROR(result);
    EXPECT_EQ(PerErrc::kKeyNotFound, result.Error());
}

/// @brief RemoveKey() is called with existing keys
TEST_F(BtKeyExistsAndRemoveKey, S5_RemoveKeyCalledWithExistingKeys)
{
    // Call RemoveKey with existing keys
    ASSERT_RESULT_SUCCESS(kvs1->RemoveKey("Key2_i16"));
    ASSERT_RESULT_SUCCESS(kvs1->RemoveKey("Key3_i32"));
    ASSERT_RESULT_SUCCESS(kvs1->RemoveKey("Key7_float"));
    ASSERT_RESULT_SUCCESS(kvs1->RemoveKey("Key8_double"));
    ASSERT_RESULT_SUCCESS(kvs1->RemoveKey("Key9_bool"));
    ASSERT_RESULT_SUCCESS(kvs1->RemoveKey("Key10_string"));

    // Verify that keys were removed
    ASSERT_RESULT_VALUE_EQ(kvs1->KeyExists("Key2_i16"), false);
    ASSERT_RESULT_VALUE_EQ(kvs1->KeyExists("Key3_i32"), false);
    ASSERT_RESULT_VALUE_EQ(kvs1->KeyExists("Key7_float"), false);
    ASSERT_RESULT_VALUE_EQ(kvs1->KeyExists("Key8_double"), false);
    ASSERT_RESULT_VALUE_EQ(kvs1->KeyExists("Key9_bool"), false);
    ASSERT_RESULT_VALUE_EQ(kvs1->KeyExists("Key10_string"), false);
}

/// @brief RemoveKey() is called on a read-only KVS
TEST_F(BtKeyExistsAndRemoveKey, S6_RemoveKeyCalledOnReadOnlyStorage)
{
    // Call RemoveKey and check that the errorcode and the KeyValueStorage content is as expected
    EXPECT_RESULT_ERRORCODE_EQ(kvs2->RemoveKey("Key1_i8"), PerErrc::kIllegalWriteAccess);
    EXPECT_RESULT_VALUE_EQ(kvs2->KeyExists("Key1_i8"), true);
}

int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
