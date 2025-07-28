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

const std::string locationKvs2UserData { "/opt/vrte/apps/BtResetKeyValueStorage/var/kvs2/user_data/" };

class BtResetKeyValueStorage : public testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtResetKeyValueStorage");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insKvs1Res = InstanceSpecifier::Create("KeyValueStorage1");
        Result<InstanceSpecifier> insKvsUnknownRes = InstanceSpecifier::Create("KVS_unknown");
        ASSERT_RESULT_SUCCESS(insKvs1Res);
        ASSERT_RESULT_SUCCESS(insKvsUnknownRes);
        insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value());
        insKvsUnknown = std::make_unique<InstanceSpecifier>(insKvsUnknownRes.Value());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    static std::unique_ptr<InstanceSpecifier> insKvs1;
    static std::unique_ptr<InstanceSpecifier> insKvsUnknown;
};

std::unique_ptr<InstanceSpecifier> BtResetKeyValueStorage::insKvs1;
std::unique_ptr<InstanceSpecifier> BtResetKeyValueStorage::insKvsUnknown;

class BtResetKeyValueStorageIsolated : public testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtResetKeyValueStorage");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insKvs2Res = InstanceSpecifier::Create("KeyValueStorage2");
        ASSERT_RESULT_SUCCESS(insKvs2Res);
        insKvs2 = std::make_unique<InstanceSpecifier>(insKvs2Res.Value());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    static std::unique_ptr<InstanceSpecifier> insKvs2;
};

std::unique_ptr<InstanceSpecifier> BtResetKeyValueStorageIsolated::insKvs2;

/// @brief Function is called with a non-existent KVS InstanceSpecifier
TEST_F(BtResetKeyValueStorage, S1_WrongInstanceSpecifier)
{
    // Call ResetKeyValueStorage on the non-existent KSV
    EXPECT_RESULT_ERRORCODE_EQ(ResetKeyValueStorage(*insKvsUnknown), PerErrc::kStorageNotFound);
}

/// @brief Function is called while KVS is in use
TEST_F(BtResetKeyValueStorage, S2_CalledWhileKVSInUse)
{
    // Open KVS to put it in use
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(open);

    // Call ResetKeyValueStorage
    EXPECT_RESULT_ERRORCODE_EQ(ResetKeyValueStorage(*insKvs1), PerErrc::kResourceBusy);
}

/// @brief Function is called on an empty KVS
TEST_F(BtResetKeyValueStorage, S3_CalledOnEmptyKVS)
{
    // Call ResetKeyValueStorage
    ASSERT_RESULT_SUCCESS(ResetKeyValueStorage(*insKvs1));

    // Open KVS and check for initial values
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(open);

    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Check that the KVS content is as expected
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(-127));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(-32767));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(-100000));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), String("Prenom Nom"));
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<uint8_t>("Key4_u8"), PerErrc::kKeyNotFound);
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<uint16_t>("Key5_u16"), PerErrc::kKeyNotFound);
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<uint32_t>("Key6_u32"), PerErrc::kKeyNotFound);
}

/// @brief Function is called on a modified KVS
TEST_F(BtResetKeyValueStorage, S4_CalledOnModifiedKVS)
{
    {
        // Install/Open KVS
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
    }  // Close KVS

    // Call ResetKeyValueStorage
    ASSERT_RESULT_SUCCESS(ResetKeyValueStorage(*insKvs1));

    // Open KVS
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(open);

    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Check that the KVS content is as expected
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(-127));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(-32767));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(-100000));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), String("Prenom Nom"));
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<uint8_t>("Key4_u8"), PerErrc::kKeyNotFound);
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<uint16_t>("Key5_u16"), PerErrc::kKeyNotFound);
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<uint32_t>("Key6_u32"), PerErrc::kKeyNotFound);
}

/// @brief A test scenario to run separately to install KeyValueStorage2 for the next tests
TEST_F(BtResetKeyValueStorageIsolated, InstallKeyValueStorage2)
{
    // Open KeyValueStorage2 to install it
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Set new values to the key-value pairs
    ASSERT_RESULT_SUCCESS(kvs->SetValue<int8_t>("Key1_i8", int8_t(11)));
    ASSERT_RESULT_SUCCESS(kvs->SetValue<int16_t>("Key2_i16", int16_t(22)));
    ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("Key3_i32", int32_t(33)));
}

/// @brief Function is called on a KVS where the crc file is removed before opening the storage
TEST_F(BtResetKeyValueStorageIsolated, S5_RemoveCrcFileBeforeOpen)
{
    // Delete the CRC file on the filesystem using a non-ara::per function
    std::string crcFilePath { locationKvs2UserData + "crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Attempt to open KeyValueStorage2
    Result<SharedHandle<KeyValueStorage>> kvsRes = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_ERRORCODE_EQ(kvsRes, PerErrc::kIntegrityCorrupted);

    // Reset KeyValueStorage2 and check if original data is restored after corruption
    ASSERT_RESULT_SUCCESS(ResetKeyValueStorage(*insKvs2));

    // Open KeyValueStorage2 to verify that it has been reset
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Check that the KVS content is as expected
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(1));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(2));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(3));
}

/// @brief Function is called on a KVS where the crc file is removed after opening the storage
TEST_F(BtResetKeyValueStorageIsolated, S6_RemoveCrcFileAfterOpen)
{
    {
        // Open KeyValueStorage2 to install it
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
        ASSERT_RESULT_SUCCESS(open);
        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Set new values to the key-value pairs
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int8_t>("Key1_i8", int8_t(11)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int16_t>("Key2_i16", int16_t(22)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("Key3_i32", int32_t(33)));
    }  // Close KeyValueStorage2

    // Delete the CRC file on the filesystem using a non-ara::per function
    std::string crcFilePath { locationKvs2UserData + "crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Reset KeyValueStorage2 and check if original data is restored after corruption
    ASSERT_RESULT_SUCCESS(ResetKeyValueStorage(*insKvs2));

    // Open KeyValueStorage2 to verify that it has been reset
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Check that the KVS content is as expected
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(1));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(2));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(3));
}

/// @brief Function is called on a KVS where the user_data directory is removed before opening the storage
TEST_F(BtResetKeyValueStorageIsolated, S7_RemoveUserDataBeforeOpen)
{
    // Delete the user_data directory on the filesystem using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationKvs2UserData));

    // Attempt to open KeyValueStorage2
    Result<SharedHandle<KeyValueStorage>> kvsRes = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_ERRORCODE_EQ(kvsRes, PerErrc::kIntegrityCorrupted);

    // Reset KeyValueStorage2 and check if original data is restored after corruption
    ASSERT_RESULT_SUCCESS(ResetKeyValueStorage(*insKvs2));

    // Open KeyValueStorage2 to verify that it has been reset
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Check that the KVS content is as expected
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(1));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(2));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(3));
}

/// @brief Function is called on a KVS where the user_data directory is removed after opening the storage
TEST_F(BtResetKeyValueStorageIsolated, S8_RemoveUserDataAfterOpen)
{
    {
        // Open KeyValueStorage2 to install it
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
        ASSERT_RESULT_SUCCESS(open);
        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Set new values to the key-value pairs
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int8_t>("Key1_i8", int8_t(11)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int16_t>("Key2_i16", int16_t(22)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("Key3_i32", int32_t(33)));
    }  // Close KeyValueStorage2

    // Delete the user_data directory on the filesystem using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationKvs2UserData));

    // Open KeyValueStorage2 to check it returns error when deleted
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_ERRORCODE_EQ(open, PerErrc::kIntegrityCorrupted);

    // Reset KeyValueStorage2 and check if original data is restored after corruption
    ASSERT_RESULT_SUCCESS(ResetKeyValueStorage(*insKvs2));

    // Open KeyValueStorage2 to verify that it has been reset
    Result<SharedHandle<KeyValueStorage>> open2 = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_SUCCESS(open2);
    SharedHandle<KeyValueStorage> kvs = open2.Value();

    // Check that the KVS content is as expected
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(1));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(2));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(3));
}

int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
