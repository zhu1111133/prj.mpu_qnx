/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "kvs_functionality.h"

#include <gtest/gtest.h>

using namespace std;
using namespace ara::per;
using namespace ara::core;

//@Keys and values stored in the database
ara::core::StringView Key_Vi8("Csv_key_Vi8");
ara::core::StringView Key_Vui8("Csv_key_Vui8");
ara::core::StringView Key_Vi16("Csv_key_Vi16");
ara::core::StringView Key_Vui16("Csv_key_Vui16");
ara::core::StringView Key_Vi32("Csv_key_Vi32");
ara::core::StringView Key_Vui32("Csv_key_Vui32");
ara::core::StringView Key_Vi64("Csv_key_Vi64");
ara::core::StringView Key_Vui64("Csv_key_Vui64");
ara::core::StringView Key_Vfloat("Csv_key_Vfloat");
ara::core::StringView Key_Vdouble("Csv_key_Vdouble");
ara::core::StringView Key_Vbyte("Csv_key_Vbyte");
ara::core::StringView Key_Vbool("Csv_key_Vbool");

ara::core::Vector<int8_t> vectorData_Vi8 = {
    INT8_MIN,      INT8_MIN / 2,  INT8_MIN / 5, INT8_MIN / 11, INT8_MIN / 17, INT8_MIN / 23, 0,  INT8_MAX / 29,
    INT8_MAX / 19, INT8_MAX / 13, INT8_MAX / 7, INT8_MAX / 3,  INT8_MAX,      -111,          122
};
ara::core::Vector<uint8_t> vectorData_Vui8 = { 0,
                                               UINT8_MAX / 29,
                                               UINT8_MAX / 23,
                                               UINT8_MAX / 19,
                                               UINT8_MAX / 17,
                                               UINT8_MAX / 13,
                                               UINT8_MAX / 11,
                                               UINT8_MAX / 7,
                                               UINT8_MAX / 5,
                                               UINT8_MAX / 3,
                                               UINT8_MAX / 2,
                                               UINT8_MAX,
                                               115 };
ara::core::Vector<int16_t> vectorData_Vi16 = {
    INT16_MIN,      INT16_MIN / 2,  INT16_MIN / 5, INT16_MIN / 11, INT16_MIN / 17, INT16_MIN / 23, 0,   INT16_MAX / 29,
    INT16_MAX / 19, INT16_MAX / 13, INT16_MAX / 7, INT16_MAX / 3,  INT16_MAX,      -7237,          6189
};
ara::core::Vector<uint16_t> vectorData_Vui16 = { 0,
                                                 UINT16_MAX / 29,
                                                 UINT16_MAX / 23,
                                                 UINT16_MAX / 19,
                                                 UINT16_MAX / 17,
                                                 UINT16_MAX / 13,
                                                 UINT16_MAX / 11,
                                                 UINT16_MAX / 7,
                                                 UINT16_MAX / 5,
                                                 UINT16_MAX / 3,
                                                 UINT16_MAX / 2,
                                                 UINT16_MAX,
                                                 2365 };
ara::core::Vector<int32_t> vectorData_Vi32 = {
    INT32_MIN, INT32_MIN / 2,  INT32_MIN / 5,  INT32_MIN / 11, INT32_MIN / 17, INT32_MIN / 23,
    0,         INT32_MAX / 29, INT32_MAX / 19, INT32_MAX / 13, INT32_MAX / 7,  INT32_MAX / 3,
    INT32_MAX, -558625671,     94356968
};
ara::core::Vector<uint32_t> vectorData_Vui32 = { 0,
                                                 UINT32_MAX / 29,
                                                 UINT32_MAX / 23,
                                                 UINT32_MAX / 19,
                                                 UINT32_MAX / 17,
                                                 UINT32_MAX / 13,
                                                 UINT32_MAX / 11,
                                                 UINT32_MAX / 7,
                                                 UINT32_MAX / 5,
                                                 UINT32_MAX / 3,
                                                 UINT32_MAX / 2,
                                                 UINT32_MAX,
                                                 166636366 };
ara::core::Vector<int64_t> vectorData_Vi64 = {
    INT64_MIN, INT64_MIN / 2,   INT64_MIN / 5,  INT64_MIN / 11, INT64_MIN / 17, INT64_MIN / 23,
    0,         INT64_MAX / 29,  INT64_MAX / 19, INT64_MAX / 13, INT64_MAX / 7,  INT64_MAX / 3,
    INT64_MAX, -52032165389227, 16785979897710
};
ara::core::Vector<uint64_t> vectorData_Vui64 = { 0,
                                                 UINT64_MAX / 29,
                                                 UINT64_MAX / 23,
                                                 UINT64_MAX / 19,
                                                 UINT64_MAX / 17,
                                                 UINT64_MAX / 13,
                                                 UINT64_MAX / 11,
                                                 UINT64_MAX / 7,
                                                 UINT64_MAX / 5,
                                                 UINT64_MAX / 3,
                                                 UINT64_MAX / 2,
                                                 UINT64_MAX,
                                                 190625898099646 };
ara::core::Vector<float> vectorData_Vfloat = { std::numeric_limits<float>::min(),
                                               std::numeric_limits<float>::min() / 2,
                                               std::numeric_limits<float>::min() / 5,
                                               std::numeric_limits<float>::min() / 11,
                                               std::numeric_limits<float>::min() / 17,
                                               std::numeric_limits<float>::min() / 23,
                                               0.0,
                                               std::numeric_limits<float>::max() / 29,
                                               std::numeric_limits<float>::max() / 19,
                                               std::numeric_limits<float>::max() / 13,
                                               std::numeric_limits<float>::max() / 7,
                                               std::numeric_limits<float>::max() / 3,
                                               std::numeric_limits<float>::max(),
                                               -74378.24344138304749,
                                               20379.78053108356141 };
ara::core::Vector<double> vectorData_Vdouble = { std::numeric_limits<double>::min(),
                                                 std::numeric_limits<double>::min() / 2,
                                                 std::numeric_limits<double>::min() / 5,
                                                 std::numeric_limits<double>::min() / 11,
                                                 std::numeric_limits<double>::min() / 17,
                                                 std::numeric_limits<double>::min() / 23,
                                                 0.0,
                                                 std::numeric_limits<double>::max() / 29,
                                                 std::numeric_limits<double>::max() / 19,
                                                 std::numeric_limits<double>::max() / 13,
                                                 std::numeric_limits<double>::max() / 7,
                                                 std::numeric_limits<double>::max() / 3,
                                                 std::numeric_limits<double>::max(),
                                                 -855784.1313873380568136799768116129,
                                                 629396.87485567005686526462465316176 };
ara::core::Vector<ara::core::Byte> vectorData_Vbyte = { ara::core::Byte { 0 },
                                                        ara::core::Byte { UINT8_MAX / 29 },
                                                        ara::core::Byte { UINT8_MAX / 23 },
                                                        ara::core::Byte { UINT8_MAX / 19 },
                                                        ara::core::Byte { UINT8_MAX / 17 },
                                                        ara::core::Byte { UINT8_MAX / 13 },
                                                        ara::core::Byte { UINT8_MAX / 11 },
                                                        ara::core::Byte { UINT8_MAX / 7 },
                                                        ara::core::Byte { UINT8_MAX / 5 },
                                                        ara::core::Byte { UINT8_MAX / 3 },
                                                        ara::core::Byte { UINT8_MAX / 2 },
                                                        ara::core::Byte { UINT8_MAX },
                                                        ara::core::Byte { 115 } };
ara::core::Vector<bool> vectorData_Vbool = { true, true, true, false, false, true, false, false };

// function reads the kvs pair from KVS and verify with the kvs pair which is already written
// input arguments:
// keyToRetrieve: key to be read(which is already written)
// valueToVerify: value of the key
// isKeyPresent :true  -> key is persisted.Hence it is expected to be read from KVS
//              :false -> key is discarded.Hence it is expected to be not read from KVS
template <typename T>
void
kvs_functionality_QT::ComplexDataGetValueHelper(const ara::core::StringView keyToRetrieve,
                                                T& valueToVerify,
                                                const bool isKeyPresent)
{
    auto result = kvs->GetValue<T>(keyToRetrieve);
    if (isKeyPresent)
    {
        EXPECT_TRUE(result) << "GetValue failed for Key: " << keyToRetrieve;
        if (result)
        {
            auto val_return = result.Value();
            EXPECT_EQ(val_return, valueToVerify) << "GetValue mismatch for Key: " << keyToRetrieve;
        }
    }
    else
    {
        EXPECT_FALSE(result) << "deleted key exist-key: " << keyToRetrieve;
        if (!result)
        {
            EXPECT_EQ(result.Error(), ara::per::PerErrc::kKeyNotFound) << "Incorrect Error code returned";
        }
    }
}

//--- ------------------------------- K V S  C O M P L E X  D A T A --------------------------------------

//! \brief Perform all basic operation in KVS with complex data

//! \details Invoke SetValue() api to set key value pair in the key value storage
//!          Invoke GetValue() api to retrieve key value pair in the key value storage and verify the value
//!          Invoke KeyExists() api to check if key exist in the key value storage
//!          Invoke RemoveKey() api to remove a key value pair present in the key value storage
//!          Invoke GetAllKeys() api to retrieve all the keys from key value torage
//!          = > EXPECTED : All the APIs are working as expected
TEST_F(kvs_functionality_QT, ComplexDataApis)
{
    // Remove all keys - test preparation step
    {
        SCOPED_TRACE("ComplexDataApis, test preparation step");
        ASSERT_TRUE(kvs->RemoveAllKeys());
        auto res = kvs->GetAllKeys();
        ASSERT_TRUE(res && res.Value().empty());
        ASSERT_TRUE(kvs->SyncToStorage());
    }

    // Write all the keys - step 4
    {
        SCOPED_TRACE("ComplexDataApis, write all key value pairs into KVS with SetValue() api");
        EXPECT_TRUE(kvs->SetValue(Key_Vi8, vectorData_Vi8));
        EXPECT_TRUE(kvs->SetValue(Key_Vui8, vectorData_Vui8));
        EXPECT_TRUE(kvs->SetValue(Key_Vi16, vectorData_Vi16));
        EXPECT_TRUE(kvs->SetValue(Key_Vui16, vectorData_Vui16));
        EXPECT_TRUE(kvs->SetValue(Key_Vi32, vectorData_Vi32));
        EXPECT_TRUE(kvs->SetValue(Key_Vui32, vectorData_Vui32));
        EXPECT_TRUE(kvs->SetValue(Key_Vi64, vectorData_Vi64));
        EXPECT_TRUE(kvs->SetValue(Key_Vui64, vectorData_Vui64));
        EXPECT_TRUE(kvs->SetValue(Key_Vfloat, vectorData_Vfloat));
        EXPECT_TRUE(kvs->SetValue(Key_Vdouble, vectorData_Vdouble));
        EXPECT_TRUE(kvs->SetValue(Key_Vbyte, vectorData_Vbyte));
        EXPECT_TRUE(kvs->SetValue(Key_Vbool, vectorData_Vbool));
        ASSERT_TRUE(kvs->SyncToStorage()) << "KVS Sync to storage failed";
    }

    // Read all the added keys one by one - step 6
    {
        SCOPED_TRACE("ComplexDataApis, read back the written key value pairs from KVS with GetValue() api");
        ComplexDataGetValueHelper(Key_Vi8, vectorData_Vi8);
        ComplexDataGetValueHelper(Key_Vui8, vectorData_Vui8);
        ComplexDataGetValueHelper(Key_Vi16, vectorData_Vi16);
        ComplexDataGetValueHelper(Key_Vui16, vectorData_Vui16);
        ComplexDataGetValueHelper(Key_Vi32, vectorData_Vi32);
        ComplexDataGetValueHelper(Key_Vui32, vectorData_Vui32);
        ComplexDataGetValueHelper(Key_Vi64, vectorData_Vi64);
        ComplexDataGetValueHelper(Key_Vui64, vectorData_Vui64);
        ComplexDataGetValueHelper(Key_Vfloat, vectorData_Vfloat);
        ComplexDataGetValueHelper(Key_Vdouble, vectorData_Vdouble);
        ComplexDataGetValueHelper(Key_Vbyte, vectorData_Vbyte);
        ComplexDataGetValueHelper(Key_Vbool, vectorData_Vbool);
    }

    // Try to get a value of a non existing key - step 7
    {
        SCOPED_TRACE("ComplexDataApis, try to read non existent key value pairs from KVS with GetValue() api");
        auto result = kvs->GetValue<bool>(Key_non_existent);
        EXPECT_FALSE(result) << "Error is expected";
        if (!result)
        {
            EXPECT_EQ(result.Error(), ara::per::PerErrc::kKeyNotFound) << "Incorrect Error code returned";
        }
    }

    // Check whether stored keys are present - step 8
    {
        SCOPED_TRACE("ComplexDataApis, check whether all stored keys are retrieved with KeyExistss() api");
        auto result_i8 = kvs->KeyExists(Key_Vi8);
        EXPECT_TRUE(result_i8 && result_i8.Value()) << "Key \"" << Key_Vi8 << "\" does not exist";
        auto result_ui8 = kvs->KeyExists(Key_Vui8);
        EXPECT_TRUE(result_ui8 && result_ui8.Value()) << "Key \"" << Key_Vui8 << "\" does not exist";
        auto result_i16 = kvs->KeyExists(Key_Vi16);
        EXPECT_TRUE(result_i16 && result_i16.Value()) << "Key \"" << Key_Vi16 << "\" does not exist";
        auto result_ui16 = kvs->KeyExists(Key_Vui16);
        EXPECT_TRUE(result_ui16 && result_ui16.Value()) << "Key \"" << Key_Vui16 << "\" does not exist";
        auto result_i32 = kvs->KeyExists(Key_Vi32);
        EXPECT_TRUE(result_i32 && result_i32.Value()) << "Key \"" << Key_Vi32 << "\" does not exist";
        auto result_ui32 = kvs->KeyExists(Key_Vui32);
        EXPECT_TRUE(result_ui32 && result_ui32.Value()) << "Key \"" << Key_Vui32 << "\" does not exist";
        auto result_i64 = kvs->KeyExists(Key_Vi64);
        EXPECT_TRUE(result_i64 && result_i64.Value()) << "Key \"" << Key_Vi64 << "\" does not exist";
        auto result_ui64 = kvs->KeyExists(Key_Vui64);
        EXPECT_TRUE(result_ui64 && result_ui64.Value()) << "Key \"" << Key_Vui64 << "\" does not exist";
        auto result_float = kvs->KeyExists(Key_Vfloat);
        EXPECT_TRUE(result_float && result_float.Value()) << "Key \"" << Key_Vfloat << "\" does not exist";
        auto result_double = kvs->KeyExists(Key_Vdouble);
        EXPECT_TRUE(result_double && result_double.Value()) << "Key \"" << Key_Vdouble << "\" does not exist";
        auto result_byte = kvs->KeyExists(Key_Vbyte);
        EXPECT_TRUE(result_byte && result_byte.Value()) << "Key \"" << Key_Vbyte << "\" does not exist";
        auto result_bool = kvs->KeyExists(Key_Vbool);
        EXPECT_TRUE(result_bool && result_bool.Value()) << "Key \"" << Key_Vbool << "\" does not exist";
    }

    // Check whether a non stored key is present - step 9
    {
        SCOPED_TRACE("ComplexDataApis, check a non existent key value pairs exist in KVS with KeyExists() api");
        auto result = kvs->KeyExists(Key_non_existent);
        EXPECT_TRUE(result && (result.Value() == false)) << "Key:" << Key_non_existent << " is exists";
    }

    // Check whether all the saved keys are retrieved with GetAllKeys API - step 10
    {
        SCOPED_TRACE("ComplexDataApis, check whether all stored keys are retrieved with GetAllKeys() api");
        std::vector<std::string> storedKeys;
        storedKeys.push_back(Key_Vi8.data());
        storedKeys.push_back(Key_Vui8.data());
        storedKeys.push_back(Key_Vi16.data());
        storedKeys.push_back(Key_Vui16.data());
        storedKeys.push_back(Key_Vi32.data());
        storedKeys.push_back(Key_Vui32.data());
        storedKeys.push_back(Key_Vi64.data());
        storedKeys.push_back(Key_Vui64.data());
        storedKeys.push_back(Key_Vfloat.data());
        storedKeys.push_back(Key_Vdouble.data());
        storedKeys.push_back(Key_Vbyte.data());
        storedKeys.push_back(Key_Vbool.data());

        auto result = kvs->GetAllKeys();
        EXPECT_TRUE(result) << "GetAllKeys failed";
        if (result)
        {
            auto keys = result.Value();
            EXPECT_FALSE(keys.empty()) << "Keys cannot be empty";
            for (auto& key : keys)
            {
                for (auto storedKeyIter = storedKeys.begin(); storedKeyIter != storedKeys.end(); ++storedKeyIter)
                {
                    if ((*storedKeyIter).compare(key.c_str()) == 0)
                    {
                        storedKeys.erase(storedKeyIter);
                        break;
                    }
                }
            }
            EXPECT_TRUE(storedKeys.empty()) << "Not all the keys are present in KVS";
            if (!storedKeys.empty())
            {
                for (auto storedKey : storedKeys)
                {
                    cout << "Key not found:" << storedKey << endl;
                }
            }
        }
    }

    // delete all the stored key value pairs - step 11
    {
        SCOPED_TRACE("ComplexDataApis, remove all key value pairs stored with RemoveKey() api");
        Vector<StringView> keysToRemove;
        keysToRemove.push_back(Key_Vi8);
        keysToRemove.push_back(Key_Vui8);
        keysToRemove.push_back(Key_Vi16);
        keysToRemove.push_back(Key_Vui16);
        keysToRemove.push_back(Key_Vi32);
        keysToRemove.push_back(Key_Vui32);
        keysToRemove.push_back(Key_Vi64);
        keysToRemove.push_back(Key_Vui64);
        keysToRemove.push_back(Key_Vfloat);
        keysToRemove.push_back(Key_Vdouble);
        keysToRemove.push_back(Key_Vbyte);
        keysToRemove.push_back(Key_Vbool);
        for (const auto& key : keysToRemove)
        {
            auto result = kvs->KeyExists(key);
            EXPECT_TRUE(result && result.Value()) << "Key:" << key << " is missing";
            if (result && result.Value())
            {
                EXPECT_TRUE(kvs->RemoveKey(key)) << "Failed to remove key:" << key;
                result = kvs->KeyExists(key);
                EXPECT_TRUE(result && (result.Value() == false)) << "Key:" << key << " is not removed";
            }
        }
        EXPECT_TRUE(kvs->SyncToStorage()) << "Sync to storage failed after removing all keys";
    }

    // check if GetAllKeys is empty - step 12
    {
        SCOPED_TRACE("ComplexDataApis, check if all key value pairs are removed");
        auto result = kvs->GetAllKeys();
        EXPECT_TRUE(result && result.Value().empty()) << "GetAllKeys() is not empty, some keys still exist";
    }
}

TEST_F(kvs_functionality_QT, complexdata_DiscardKeys_after_OpenKeyValueStorage)
{
    // Remove all keys - test preparation step
    {
        SCOPED_TRACE("DiscardKeys_for_complexData_after_OpenKeyValueStorage, test preparation step");
        ASSERT_TRUE(kvs->RemoveAllKeys());
        auto res = kvs->GetAllKeys();
        ASSERT_TRUE(res && res.Value().empty());
        ASSERT_TRUE(kvs->SyncToStorage());
    }
    {
        SCOPED_TRACE("DiscardKeys_for_complexData_after_OpenKeyValueStorage, write few set of keys into KVS");
        EXPECT_TRUE(kvs->SetValue(Key_Vui8, vectorData_Vui8));
        EXPECT_TRUE(kvs->SetValue(Key_Vui16, vectorData_Vui16));
        EXPECT_TRUE(kvs->SetValue(Key_Vui32, vectorData_Vui32));
        EXPECT_TRUE(kvs->SetValue(Key_Vui64, vectorData_Vui64));
    }
    {
        SCOPED_TRACE("DiscardKeys_for_complexData_after_OpenKeyValueStorage, read the keys before discarding it");
        ComplexDataGetValueHelper(Key_Vui8, vectorData_Vui8);
        ComplexDataGetValueHelper(Key_Vui16, vectorData_Vui16);
        ComplexDataGetValueHelper(Key_Vui32, vectorData_Vui32);
        ComplexDataGetValueHelper(Key_Vui64, vectorData_Vui64);
    }
    {
        SCOPED_TRACE("DiscardKeys_for_complexData_after_OpenKeyValueStorage, discard the written keys");
        ASSERT_TRUE(kvs->DiscardPendingChanges()) << "KVS DiscardPendingChanges failed";
    }
    {
        SCOPED_TRACE("DiscardKeys_for_complexData_after_OpenKeyValueStorage, read back the keys which is discarded");
        // the below keys does not found in the KVS as it is discarded
        ComplexDataGetValueHelper(
            Key_Vui8, vectorData_Vui8, false);  // pass the third argument isKeyPresent as false as the key is discarded
        ComplexDataGetValueHelper(Key_Vui16, vectorData_Vui16, false);
        ComplexDataGetValueHelper(Key_Vui32, vectorData_Vui32, false);
        ComplexDataGetValueHelper(Key_Vui64, vectorData_Vui64, false);
    }
}

TEST_F(kvs_functionality_QT, complexdata_DiscardKeys_after_SyncToStorage)
{
    // Remove all keys - test preparation step
    {
        SCOPED_TRACE("DiscardKeys_for_complexData_after_SyncToStorage, test preparation step");
        ASSERT_TRUE(kvs->RemoveAllKeys());
        auto res = kvs->GetAllKeys();
        ASSERT_TRUE(res && res.Value().empty());
        ASSERT_TRUE(kvs->SyncToStorage());
    }

    {
        SCOPED_TRACE("DiscardKeys_for_complexData_after_SyncToStorage, write First set of keys into KVS and perform "
                     "SyncToStorage()");
        EXPECT_TRUE(kvs->SetValue(Key_Vui8, vectorData_Vui8));
        EXPECT_TRUE(kvs->SetValue(Key_Vui16, vectorData_Vui16));
        EXPECT_TRUE(kvs->SetValue(Key_Vui32, vectorData_Vui32));
        EXPECT_TRUE(kvs->SetValue(Key_Vui64, vectorData_Vui64));
        ASSERT_TRUE(kvs->SyncToStorage()) << "KVS Sync to storage failed";
    }

    {
        SCOPED_TRACE("DiscardKeys_for_complexData_after_SyncToStorage, write second set of keys");
        EXPECT_TRUE(kvs->SetValue(Key_Vfloat, vectorData_Vfloat));
        EXPECT_TRUE(kvs->SetValue(Key_Vdouble, vectorData_Vdouble));
        EXPECT_TRUE(kvs->SetValue(Key_Vbyte, vectorData_Vbyte));
        EXPECT_TRUE(kvs->SetValue(Key_Vbool, vectorData_Vbool));
    }
    {
        SCOPED_TRACE("DiscardKeys_for_complexData_after_SyncToStorage, read all the keys before discarding it");
        ComplexDataGetValueHelper(Key_Vui8, vectorData_Vui8);
        ComplexDataGetValueHelper(Key_Vui16, vectorData_Vui16);
        ComplexDataGetValueHelper(Key_Vui32, vectorData_Vui32);
        ComplexDataGetValueHelper(Key_Vui64, vectorData_Vui64);
        ComplexDataGetValueHelper(Key_Vfloat, vectorData_Vfloat);
        ComplexDataGetValueHelper(Key_Vdouble, vectorData_Vdouble);
        ComplexDataGetValueHelper(Key_Vbyte, vectorData_Vbyte);
        ComplexDataGetValueHelper(Key_Vbool, vectorData_Vbool);
    }
    {
        SCOPED_TRACE("DiscardKeys_for_complexData_after_SyncToStorage, discard second set of keys written");
        ASSERT_TRUE(kvs->DiscardPendingChanges()) << "KVS DiscardPendingChanges failed";
    }
    {
        SCOPED_TRACE("DiscardKeys_for_complexData_after_SyncToStorage, read back all the keys which is persisted and "
                     "discarded");
        // the below keys need to be read successfully as it is persisted before discarding
        ComplexDataGetValueHelper(Key_Vui8, vectorData_Vui8);
        ComplexDataGetValueHelper(Key_Vui16, vectorData_Vui16);
        ComplexDataGetValueHelper(Key_Vui32, vectorData_Vui32);
        ComplexDataGetValueHelper(Key_Vui64, vectorData_Vui64);
        // the below keys does not found in the KVS as it is discarded
        ComplexDataGetValueHelper(Key_Vfloat,
                                  vectorData_Vfloat,
                                  false);  // pass the third argument isKeyPresent as false as the key is discarded
        ComplexDataGetValueHelper(Key_Vdouble, vectorData_Vdouble, false);
        ComplexDataGetValueHelper(Key_Vbyte, vectorData_Vbyte, false);
        ComplexDataGetValueHelper(Key_Vbool, vectorData_Vbool, false);
    }
}
