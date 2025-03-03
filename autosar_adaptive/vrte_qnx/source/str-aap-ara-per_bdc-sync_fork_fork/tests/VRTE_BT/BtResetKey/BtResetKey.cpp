/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"

#include "ara/core/initialization.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;

using namespace ara::per;
using namespace ara::core;

class BtResetKey : public testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtResetKey");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtResetKey");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtResetKey");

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

        TestUtils::deleteExistingBtData("BtResetKey");
    }

    static std::unique_ptr<InstanceSpecifier> insKvs1;
    static std::unique_ptr<InstanceSpecifier> insKvs2;
};

std::unique_ptr<InstanceSpecifier> BtResetKey::insKvs1;
std::unique_ptr<InstanceSpecifier> BtResetKey::insKvs2;

/// @brief Function is called on an wrong key
TEST_F(BtResetKey, S1_CalledOnWrongKey)
{
    // Open KeyValueStorage
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(open);

    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Call ResetKey with wrong key
    EXPECT_RESULT_ERRORCODE_EQ(kvs->ResetKey("randomKeyName"), PerErrc::kInitValueNotAvailable);
}

/// @brief Function is called on modified Keys
TEST_F(BtResetKey, S2_CalledOnModifiedKeys)
{
    {
        // Open KeyValueStorage
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Update values
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", std::int8_t(0)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", std::int16_t(255)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", std::int32_t(0)));

        // Remove keys
        ASSERT_RESULT_SUCCESS(kvs->RemoveKey("Key7_float"));
        ASSERT_RESULT_SUCCESS(kvs->RemoveKey("Key8_double"));

        // Sync the changes
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }  // Close KeyValueStorage

    // Open KeyValueStorage
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(open);

    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Call ResetKey and check that the KeyValueStorage content is as expected
    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key1_i8"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(-127));

    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key2_i16"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(-32767));

    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key3_i32"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(-100000));

    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key7_float"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));

    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key8_double"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));

    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key9_bool"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);

    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key10_string"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), String("Prenom Nom"));

    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<uint8_t>("Key4_u8"), PerErrc::kKeyNotFound);
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<uint16_t>("Key5_u16"), PerErrc::kKeyNotFound);
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<uint32_t>("Key6_u32"), PerErrc::kKeyNotFound);

    // Sync the changes
    ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
}

/// @brief Function is called on non-modified Keys
TEST_F(BtResetKey, S3_CalledOnNonModifiedKeys)
{
    // Open KeyValueStorage
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(open);

    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Call ResetKey and check that the KeyValueStorage content is as expected
    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key1_i8"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(-127));

    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key2_i16"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(-32767));

    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key3_i32"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(-100000));

    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key7_float"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));

    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key8_double"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));

    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key9_bool"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);

    ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key10_string"));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), String("Prenom Nom"));

    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<uint8_t>("Key4_u8"), PerErrc::kKeyNotFound);
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<uint16_t>("Key5_u16"), PerErrc::kKeyNotFound);
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<uint32_t>("Key6_u32"), PerErrc::kKeyNotFound);

    // Sync the changes
    ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
}

/// @brief Function is called on a read-only KVS
TEST_F(BtResetKey, S4_CalledOnReadOnlyStorage)
{
    // Open KeyValueStorage
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_SUCCESS(open);

    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Call ResetKey and check that the errorcode and the KeyValueStorage content is as expected
    EXPECT_RESULT_ERRORCODE_EQ(kvs->ResetKey("Key1_i8"), PerErrc::kIllegalWriteAccess);
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(-127));
}

int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
