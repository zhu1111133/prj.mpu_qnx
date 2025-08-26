/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"

#include "ara/core/initialization.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/utility.h"
#include "ara/core/vector.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <thread>

using namespace ara::per;
using namespace ara::core;

class BtGetValueAndSetValue : public testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtGetValueAndSetValue");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtGetValueAndSetValue");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtGetValueAndSetValue");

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
        Result<SharedHandle<KeyValueStorage>> kvsRes1 = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(kvsRes1);
        kvs1 = std::move(kvsRes1.Value());
        Result<SharedHandle<KeyValueStorage>> kvsRes2 = OpenKeyValueStorage(*insKvs2);
        ASSERT_RESULT_SUCCESS(kvsRes2);
        kvs2 = std::move(kvsRes2.Value());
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
        TestUtils::deleteExistingBtData("BtGetValueAndSetValue");
    }

    static std::unique_ptr<InstanceSpecifier> insKvs1;
    static std::unique_ptr<InstanceSpecifier> insKvs2;
    static SharedHandle<KeyValueStorage> kvs1;
    static SharedHandle<KeyValueStorage> kvs2;
};

std::unique_ptr<InstanceSpecifier> BtGetValueAndSetValue::insKvs1;
std::unique_ptr<InstanceSpecifier> BtGetValueAndSetValue::insKvs2;
SharedHandle<KeyValueStorage> BtGetValueAndSetValue::kvs1;
SharedHandle<KeyValueStorage> BtGetValueAndSetValue::kvs2;

/// @brief GetValue() is called for non existing key
TEST_F(BtGetValueAndSetValue, S1_GetValueCalledWithNonExistingKey)
{
    // Call GetValue for non existing key
    auto result { kvs1->GetValue<std::int8_t>("non_existing_key") };
    ASSERT_RESULT_ERROR(result);
    EXPECT_EQ(PerErrc::kKeyNotFound, result.Error());
}

/// @brief GetValue() is called with incorrect data type for an existing key
TEST_F(BtGetValueAndSetValue, S2_GetValueCalledWithIncorrectDataTypeForExistingKey)
{
    // Call GetValue with incorrect data type for "Key1_i8"
    auto result { kvs1->GetValue<std::int16_t>("Key1_i8") };
    ASSERT_RESULT_ERROR(result);
    EXPECT_EQ(PerErrc::kDataTypeMismatch, result.Error());
}

/// @brief SetValue() is called for non existing key
TEST_F(BtGetValueAndSetValue, S3_SetValueCalledWithNonExistingKey)
{
    // Call SetValue for non existing key
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int8_t>("key_new", 123));

    // Call GetValue for newly added key
    ASSERT_RESULT_VALUE_EQ(kvs1->GetValue<std::int8_t>("key_new"), std::int8_t(123));
}

/// @brief SetValue() is called for existing key
TEST_F(BtGetValueAndSetValue, S4_SetValueCalledWithExistingKey)
{
    // Call GetValue for the key to get the initial value
    ASSERT_RESULT_VALUE_EQ(kvs1->GetValue<std::int8_t>("Key1_i8"), std::int8_t(-127));

    // Call SetValue for the key
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int8_t>("Key1_i8", 123));

    // Call GetValue for the key
    ASSERT_RESULT_VALUE_EQ(kvs1->GetValue<std::int8_t>("Key1_i8"), std::int8_t(123));
}

/// @brief SetValue() is called with incorrect data type for an existing key
TEST_F(BtGetValueAndSetValue, S5_SetValueCalledWithIncorrectDataTypeForExistingKey)
{
    // Call SetValue with incorrect data type for "Key1_i8"
    auto result { kvs1->SetValue<float>("Key1_i8", float(123.456)) };
    ASSERT_RESULT_ERROR(result);
    EXPECT_EQ(PerErrc::kDataTypeMismatch, result.Error());
}

/// @brief SetValue() and GetValue() are called for a variety of key-value pairs
TEST_F(BtGetValueAndSetValue, S6_SetValueCalledWithVarietyOfKeyValuePairs)
{
    // Set the value of a variety of key-value pairs
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int8_t>("Key_i8_lower", INT8_MIN));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int8_t>("Key_i8_mid", 0));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int8_t>("Key_i8_upper", INT8_MAX));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int16_t>("Key_i16_lower", INT16_MIN));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int16_t>("Key_i16_mid", 0));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int16_t>("Key_i16_upper", INT16_MAX));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int32_t>("Key_i32_lower", INT32_MIN));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int32_t>("Key_i32_mid", 0));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int32_t>("Key_i32_upper", INT32_MAX));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int64_t>("Key_i64_lower", INT64_MIN));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int64_t>("Key_i64_mid", 0));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int64_t>("Key_i64_upper", INT64_MAX));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::uint8_t>("Key_u8_lower", 0));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::uint8_t>("Key_u8_mid", 127U));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::uint8_t>("Key_u8_upper", UINT8_MAX));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::uint16_t>("Key_u16_lower", 0));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::uint16_t>("Key_u16_mid", 32767U));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::uint16_t>("Key_u16_upper", UINT16_MAX));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::uint32_t>("Key_u32_lower", 0));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::uint32_t>("Key_u32_mid", 2147483647U));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::uint32_t>("Key_u32_upper", UINT32_MAX));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::uint64_t>("Key_u64_lower", 0));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::uint64_t>("Key_u64_mid", 9223372036854775807U));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::uint64_t>("Key_u64_upper", UINT64_MAX));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<float>("Key_float_lower", FLT_MIN));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<float>("Key_float_mid", 0.0));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<float>("Key_float_upper", FLT_MAX));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<double>("Key_double_lower", DBL_MIN));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<double>("Key_double_mid", 0.0));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<double>("Key_double_upper", DBL_MAX));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<bool>("Key_bool_lower", false));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<bool>("Key_bool_upper", true));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<String>("Key_string_empty", ""));
    // Construct as String(1, '\0') because String("\0") would construct an empty string
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<String>("Key_string_null_terminator", String(1, '\0')));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<String>("Key_string_text", "Test String"));
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<Vector<Byte>>(
        "Key_byte_vector",
        Vector<Byte> { Byte { 0 }, Byte { 1 }, Byte { 127 }, Byte { 128 }, Byte { 254 }, Byte { 255 } }));

    // Get the value of the key-value pairs
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::int8_t>("Key_i8_lower"), INT8_MIN);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::int8_t>("Key_i8_mid"), 0);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::int8_t>("Key_i8_upper"), INT8_MAX);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::int16_t>("Key_i16_lower"), INT16_MIN);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::int16_t>("Key_i16_mid"), 0);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::int16_t>("Key_i16_upper"), INT16_MAX);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::int32_t>("Key_i32_lower"), INT32_MIN);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::int32_t>("Key_i32_mid"), 0);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::int32_t>("Key_i32_upper"), INT32_MAX);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::int64_t>("Key_i64_lower"), INT64_MIN);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::int64_t>("Key_i64_mid"), 0);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::int64_t>("Key_i64_upper"), INT64_MAX);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::uint8_t>("Key_u8_lower"), 0U);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::uint8_t>("Key_u8_mid"), 127U);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::uint8_t>("Key_u8_upper"), UINT8_MAX);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::uint16_t>("Key_u16_lower"), 0U);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::uint16_t>("Key_u16_mid"), 32767U);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::uint16_t>("Key_u16_upper"), UINT16_MAX);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::uint32_t>("Key_u32_lower"), 0U);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::uint32_t>("Key_u32_mid"), 2147483647U);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::uint32_t>("Key_u32_upper"), UINT32_MAX);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::uint64_t>("Key_u64_lower"), 0U);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::uint64_t>("Key_u64_mid"), 9223372036854775807U);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::uint64_t>("Key_u64_upper"), UINT64_MAX);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<float>("Key_float_lower"), FLT_MIN);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<float>("Key_float_mid"), 0.0);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<float>("Key_float_upper"), FLT_MAX);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<double>("Key_double_lower"), DBL_MIN);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<double>("Key_double_mid"), 0.0);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<double>("Key_double_upper"), DBL_MAX);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<bool>("Key_bool_lower"), false);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<bool>("Key_bool_upper"), true);
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<String>("Key_string_empty"), String(""));
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<String>("Key_string_null_terminator"), String(1, '\0'));
    EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<String>("Key_string_text"), String("Test String"));
    EXPECT_RESULT_VALUE_EQ(
        kvs1->GetValue<Vector<Byte>>("Key_byte_vector"),
        Vector<Byte>({ Byte { 0 }, Byte { 1 }, Byte { 127 }, Byte { 128 }, Byte { 254 }, Byte { 255 } }));
}

/// @brief SetValue() is called, and GetValue() is called in another thread
TEST_F(BtGetValueAndSetValue, S7_GetValueCalledFromAnotherThread)
{
    // Call SetValue to set a value for key "Key0"
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int8_t>("Key0", 123));

    // Call GetValue in another thread for the key "Key0"
    auto getValueFn = [&]() {
        EXPECT_RESULT_VALUE_EQ(kvs1->GetValue<std::int8_t>("Key0"), 123);
    };
    std::thread getValueThread(getValueFn);
    getValueThread.join();
}

/// @brief SetValue() is called on a read-only KeyValueStorage
TEST_F(BtGetValueAndSetValue, S8_SetValueCalledOnReadOnlyStorage)
{
    // Call SetValue for the key
    auto result { kvs2->SetValue<std::int8_t>("Key1_i8", 123) };
    ASSERT_RESULT_ERROR(result);
    EXPECT_EQ(PerErrc::kIllegalWriteAccess, result.Error());
}

/// @brief Create and insert a key from an array using a struct with arrays
TEST_F(BtGetValueAndSetValue, S9_CreateKeyFromStructAndArray)
{
    // create test data and key - the test data might seem complicated but this was always failing with the wrong implementation
    // and always passing with the good implementation
    struct arrays
    {
        std::array<uint8_t, 4> m_Array1;
        std::array<uint8_t, 4> m_Array2;
    };

    arrays testArrays;
    testArrays.m_Array1 = { '0', '1', '2', '3' };
    ara::core::StringView key { reinterpret_cast<const char*>(testArrays.m_Array1.data()),
                                testArrays.m_Array1.size() * sizeof(testArrays.m_Array1.front()) };

    // insert the key in the KVS
    ASSERT_RESULT_SUCCESS(kvs1->SetValue<std::int8_t>(key, 123));

    // check if the key was inserted correctly
    auto result { kvs1->GetAllKeys() };
    ASSERT_RESULT_SUCCESS(result);
    Vector<String> keys { std::move(result.Value()) };

    bool keyFound = false;
    for (auto currentKey : keys)
    {
        if (currentKey == key)
        {
            keyFound = true;
            break;
        }
    }
    EXPECT_EQ(keyFound, true);
}

int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
