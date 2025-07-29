/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/key_value_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

// Path to the location where initial files should be created
const std::string locationKvs1UserData { "/opt/vrte/apps/BtOpenKeyValueStorage/var/kvs1/user_data/" };
const std::string locationKvs2UserData { "/opt/vrte/apps/BtOpenKeyValueStorage/var/kvs2/user_data/" };
const std::string locationKvs3UserData { "/opt/vrte/apps/BtOpenKeyValueStorage/var/kvs3.csv/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtOpenKeyValueStorage/per/initFiles/" };

class BtOpenKeyValueStorage : public ::testing::Test
{
protected:
    static void
    SetUpTestCase()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtOpenKeyValueStorage");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtOpenKeyValueStorage");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "init1", "Some content");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());
    }

    static void
    TearDownTestCase()
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        // Delete application data
        TestUtils::deleteExistingBtData("BtOpenKeyValueStorage");
    }
};

/// @brief Call OpenKeyValueStorage() with valid KeyValueStorages
TEST_F(BtOpenKeyValueStorage, S1_CallWithValidKeyValueStorages)
{
    // Create instance specifiers for KeyValueStorage1 and KeyValueStorage2
    Result<InstanceSpecifier> insKvs1 = InstanceSpecifier::Create("KeyValueStorage1");
    Result<InstanceSpecifier> insKvs2 = InstanceSpecifier::Create("KeyValueStorage2");
    ASSERT_RESULT_SUCCESS(insKvs1);
    ASSERT_RESULT_SUCCESS(insKvs2);

    // Open KeyValueStorage1 (Install manifest)
    Result<SharedHandle<KeyValueStorage>> kvs1Result = OpenKeyValueStorage(insKvs1.Value());
    ASSERT_RESULT_SUCCESS(kvs1Result);
    SharedHandle<KeyValueStorage> keyValueStorage1Handle = kvs1Result.Value();

    // Verify the specified key-value pairs for KeyValueStorage1 are as expected
    EXPECT_TRUE(Filesystem::PathExists(locationKvs1UserData + "master"));
    EXPECT_RESULT_ERRORCODE_EQ(keyValueStorage1Handle->GetValue<int8_t>("Key1_i8"), PerErrc::kKeyNotFound);
    EXPECT_RESULT_ERRORCODE_EQ(keyValueStorage1Handle->GetValue<int16_t>("Key2_i16"), PerErrc::kKeyNotFound);
    EXPECT_RESULT_ERRORCODE_EQ(keyValueStorage1Handle->GetValue<int32_t>("Key3_i32"), PerErrc::kKeyNotFound);
    EXPECT_RESULT_VALUE_EQ(keyValueStorage1Handle->GetValue<uint8_t>("Key4_u8"), uint8_t(255U));
    EXPECT_RESULT_VALUE_EQ(keyValueStorage1Handle->GetValue<uint16_t>("Key5_u16"), uint16_t(65535U));
    EXPECT_RESULT_VALUE_EQ(keyValueStorage1Handle->GetValue<uint32_t>("Key6_u32"), uint32_t(4294967295U));
    EXPECT_RESULT_VALUE_EQ(keyValueStorage1Handle->GetValue<float>("Key7_float"), float(100.23456F));
    EXPECT_RESULT_VALUE_EQ(keyValueStorage1Handle->GetValue<double>("Key8_double"), double(400.345647368568));
    EXPECT_RESULT_VALUE_EQ(keyValueStorage1Handle->GetValue<bool>("Key9_bool"), bool(true));
    EXPECT_RESULT_VALUE_EQ(keyValueStorage1Handle->GetValue<String>("Key10_string"), String("First Last"));

    // Open KeyValueStorage2
    Result<SharedHandle<KeyValueStorage>> kvs2Result = OpenKeyValueStorage(insKvs2.Value());
    ASSERT_RESULT_SUCCESS(kvs2Result);
    SharedHandle<KeyValueStorage> keyValueStorage2Handle = kvs2Result.Value();

    // Verify the specified key-value pairs for KeyValueStorage2 are available
    EXPECT_TRUE(Filesystem::PathExists(locationKvs2UserData + "master"));
    EXPECT_RESULT_VALUE_EQ(keyValueStorage2Handle->GetValue<uint8_t>("Key4_u8"), uint8_t(250));
    EXPECT_RESULT_VALUE_EQ(keyValueStorage2Handle->GetValue<uint16_t>("Key5_u16"), uint16_t(65000));
    EXPECT_RESULT_VALUE_EQ(keyValueStorage2Handle->GetValue<uint32_t>("Key6_u32"), uint32_t(100000));
    EXPECT_RESULT_VALUE_EQ(keyValueStorage2Handle->GetValue<Vector<uint8_t>>("Key11_vector"),
                           Vector<uint8_t>({ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 }));
}

/// @brief Call OpenKeyValueStorage() with a valid FileStorage
TEST_F(BtOpenKeyValueStorage, S2_CallWithValidFileStorage)
{
    // Create an instance specifier for FileStorage1
    Result<InstanceSpecifier> insFs1 = InstanceSpecifier::Create("FileStorage1");
    ASSERT_RESULT_SUCCESS(insFs1);

    // Check that FileStorage1 is a valid storage
    {
        ASSERT_RESULT_SUCCESS(OpenFileStorage(insFs1.Value()));
    }

    // Try to open KeyValueStorage
    Result<SharedHandle<KeyValueStorage>> result = OpenKeyValueStorage(insFs1.Value());
    EXPECT_RESULT_ERRORCODE_EQ(result, PerErrc::kStorageNotFound);
}

/// @brief Call OpenKeyValueStorage() with a non-existent KeyValueStorage
TEST_F(BtOpenKeyValueStorage, S3_CallWithNonExistentKeyValueStorage)
{
    // Create an instance specifier for a non-existent KeyValueStorage
    Result<InstanceSpecifier> instanceSpecifier = InstanceSpecifier::Create("ImaginaryKeyValueStorage");
    ASSERT_RESULT_SUCCESS(instanceSpecifier);

    // Try to open KeyValueStorage
    Result<SharedHandle<KeyValueStorage>> result = OpenKeyValueStorage(instanceSpecifier.Value());
    EXPECT_RESULT_ERRORCODE_EQ(result, PerErrc::kStorageNotFound);
}

/// @brief Call OpenKeyValueStorage() with a KeyValueStorage URI with "service:db:csv:" prefix and a ".csv" file ending
TEST_F(BtOpenKeyValueStorage, S4_CallWithOldKeyValueStorageUri)
{
    // Create an instance specifier for a non-existent KeyValueStorage
    Result<InstanceSpecifier> insKvs = InstanceSpecifier::Create("KeyValueStorage3");
    ASSERT_RESULT_SUCCESS(insKvs);

    // Try to open KeyValueStorage
    Result<SharedHandle<KeyValueStorage>> kvsResult = OpenKeyValueStorage(insKvs.Value());
    ASSERT_RESULT_SUCCESS(kvsResult);
    SharedHandle<KeyValueStorage> kvsHandle = kvsResult.Value();

    // Verify the specified key-value pair for KeyValueStorage3 is as expected
    EXPECT_TRUE(Filesystem::PathExists(locationKvs3UserData + "master"));
    EXPECT_RESULT_VALUE_EQ(kvsHandle->GetValue<int8_t>("Key1_i8"), 123);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
