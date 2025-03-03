/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "kvs_functionality.h"

#include "tests/common/PersistencyElementSetup.h"

#include <gtest/gtest.h>
using namespace std;
using namespace ara::per;
using namespace ara::core;

//@Keys and values stored in the database
static_assert(INT8_MIN == -128, "INT8_MIN is not -128");
static_assert(INT8_MAX == 127, "INT8_MAX is not 127");
ara::core::Map<ara::core::StringView, int8_t> Map_i8 = {
    {"Csv_key_1_i8", INT8_MIN},
    {"Csv_key_2_i8",        0},
    {"Csv_key_3_i8", INT8_MAX}
};

static_assert(UINT8_MAX == 255, "UINT8_MAX is not 255");
ara::core::Map<ara::core::StringView, uint8_t> Map_ui8 = {
    {"Csv_key_1_ui8",             0},
    {"Csv_key_2_ui8", UINT8_MAX / 2},
    {"Csv_key_3_ui8",     UINT8_MAX}
};

static_assert(INT16_MIN == -32768, "INT16_MIN is not -32768");
static_assert(INT16_MAX == 32767, "INT16_MAX is not 32767");
ara::core::Map<ara::core::StringView, int16_t> Map_i16 = {
    {"Csv_key_1_i16", INT16_MIN},
    {"Csv_key_2_i16",         0},
    {"Csv_key_3_i16", INT16_MAX}
};

static_assert(UINT16_MAX == 65535, "UINT16_MAX is not 65535");
ara::core::Map<ara::core::StringView, uint16_t> Map_ui16 = {
    {"Csv_key_1_ui16",              0},
    {"Csv_key_2_ui16", UINT16_MAX / 2},
    {"Csv_key_3_ui16",     UINT16_MAX}
};

static_assert(INT32_MIN == -2147483648, "INT32_MIN is not -2147483648");
static_assert(INT32_MAX == 2147483647, "INT32_MAX is not 2147483647");
ara::core::Map<ara::core::StringView, int32_t> Map_i32 = {
    {"Csv_key_1_i32", INT32_MIN},
    {"Csv_key_2_i32",         0},
    {"Csv_key_3_i32", INT32_MAX}
};

static_assert(UINT32_MAX == 4294967295, "UINT32_MAX is not 4294967295");
ara::core::Map<ara::core::StringView, uint32_t> Map_ui32 = {
    {"Csv_key_1_ui32",              0},
    {"Csv_key_2_ui32", UINT32_MAX / 2},
    {"Csv_key_3_ui32",     UINT32_MAX}
};

// INT64_C & UINT64_C are helpers macros in <stdint.h> to add the correct suffix to constant based on 32 or 64 bits
// trying to check INT64_MIN against -9223372036854775808 causes compiler warnings, used the same method present in
//  <stdint.h> to define this limit number
static_assert(INT64_MIN == (INT64_C(-9223372036854775807) - INT64_C(1)), "INT64_MIN is not -9223372036854775808");
static_assert(INT64_MAX == INT64_C(9223372036854775807), "INT64_MAX is not 9223372036854775807");
ara::core::Map<ara::core::StringView, int64_t> Map_i64 = {
    {"Csv_key_1_i64", INT64_MIN},
    {"Csv_key_2_i64",         0},
    {"Csv_key_3_i64", INT64_MAX}
};

static_assert(UINT64_MAX == UINT64_C(18446744073709551615), "UINT64_MAX is not 18446744073709551615");
ara::core::Map<ara::core::StringView, uint64_t> Map_ui64 = {
    {"Csv_key_1_ui64",              0},
    {"Csv_key_2_ui64", UINT64_MAX / 2},
    {"Csv_key_3_ui64",     UINT64_MAX}
};

ara::core::Map<ara::core::StringView, bool> Map_bool = {
    {"Csv_key_1_bool", false},
    {"Csv_key_2_bool",  true}
};
ara::core::Map<ara::core::StringView, float> Map_float = {
    {"Csv_key_1_float", std::numeric_limits<float>::min()},
    {"Csv_key_2_float",                               0.0},
    {"Csv_key_3_float", std::numeric_limits<float>::max()}
};
ara::core::Map<ara::core::StringView, double> Map_double = {
    {"Csv_key_1_double", std::numeric_limits<double>::min()},
    {"Csv_key_2_double",                                0.0},
    {"Csv_key_3_double", std::numeric_limits<double>::max()}
};
ara::core::Map<ara::core::StringView, ara::core::String> Map_string = {
    {"Csv_key_1_string",                                                  "a"},
    {"Csv_key_2_string",                                       "Hello World!"},
    {"Csv_key_3_string", "This is a long string.\nAnd it contains a newline!"}
};

intmax_t fileSize = 0;

// kvs_functionality_QT member function definition
template <typename T>
void
kvs_functionality_QT::SimpleDataSetValueHelper(const ara::core::Map<ara::core::StringView, T>& keyValuePairsToSave)
{
    for (const auto& iter : keyValuePairsToSave)
    {
        EXPECT_TRUE(kvs->SetValue(iter.first, iter.second))
            << "SetValue failed for Key: " << iter.first << " Value: " << iter.second;
        auto result = kvs->KeyExists(iter.first);
        EXPECT_TRUE(result && result.Value()) << "Key: " << iter.first << " not present after set";
    }
}

// function reads the kvs pair from KVS and verify with the kvs pair which is already written
// input arguments:
// keyValuePairsToVerify: passing kvs pair which is already written to verify with the current read
// isKeyPresent:true  -> key persisted.Hence it is expected to be read from KVS
//             :false -> key is discarded from the RAM copy.Hence it is expected to be not exist in KVS
template <typename T>
void
kvs_functionality_QT::SimpleDataGetValueHelper(const ara::core::Map<ara::core::StringView, T>& keyValuePairsToVerify,
                                               const bool isKeyPresent)
{
    for (const auto& iter : keyValuePairsToVerify)
    {
        auto result = kvs->GetValue<T>(iter.first);
        if (isKeyPresent)
        {
            EXPECT_TRUE(result) << "GetValue failed for Key: " << iter.first << " Value: " << iter.second;
            if (result)
            {
                auto val_return = result.Value();
                EXPECT_EQ(val_return, iter.second)
                    << "GetValue mismatch for Key: " << iter.first << " expected value: " << iter.second;
            }
        }
        else
        {
            EXPECT_FALSE(result) << "deleted key exist-key: " << iter.first;
            if (!result)
            {
                EXPECT_EQ(result.Error(), ara::per::PerErrc::kKeyNotFound) << "Incorrect Error code returned";
            }
        }
    }
}

void
kvs_functionality_QT::SimpleDataKeyExistsHelper(const ara::core::Vector<ara::core::StringView>& keysToCheck)
{
    for (const auto& iter : keysToCheck)
    {
        auto result = kvs->KeyExists(iter);
        EXPECT_TRUE(result && result.Value()) << "Key \"" << iter << "\" does not exist";
    }
}

// other helper
template <typename U, typename T>
void
AddKeysToList(U& keysList, const ara::core::Map<ara::core::StringView, T>& mapToExtractKey)
{
    for (const auto& iter : mapToExtractKey)
    {
        keysList.push_back(iter.first.data());
    }
}

TEST_F(kvs_functionality_QT, maxKeyLength)
{
    ASSERT_TRUE(kvs->RemoveAllKeys());
    auto res = kvs->GetAllKeys();
    ASSERT_TRUE(res && res.Value().empty());
    ASSERT_TRUE(kvs->SyncToStorage());

    static const char alphanum[] = "0123456789"
                                   "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                                   "abcdefghijklmnopqrstuvwxyz";

    int len = UINT16_MAX;
    String str;
    str.reserve(len);

    // srand((unsigned)time(NULL));
    for (int i = 0; i < len; i++)
    {
        str += alphanum[rand() % (sizeof(alphanum) - 1)];
    }

    EXPECT_TRUE(kvs->SetValue(str, int(345)));
    ASSERT_TRUE(kvs->SyncToStorage());

    auto r = kvs->GetValue<int32_t>(str);
    ASSERT_TRUE(r);

    // key length exceeds limit
    str.push_back('a');

    auto ans = kvs->SetValue(str, int(345));
    EXPECT_FALSE(ans);
    ASSERT_TRUE(kvs->SyncToStorage());

    r = kvs->GetValue<int32_t>(str);
    EXPECT_FALSE(r);
}

//---------------------------------- K V S  S I M P L E  D A T A --------------------------------------
//! \brief Perform all basic operation in KVS with simple data

//! \details Invoke SetValue() api to set key value pair in the key value storage
//!          Invoke GetValue() api to retrieve key value pair in the key value storage and verify the value
//!          Invoke GetValue() api to retrieve key value pair in the key value storage and verify doesn't exist
//!          Invoke KeyExists() api to check if key exist in the key value storage
//!          Invoke KeyExists() api to check if key doesn't exist in the key value storage
//!          Invoke RemoveKey() api to remove a key value pair present in the key value storage
//!          Invoke GetAllKeys() api to retrieve all the keys from key value storage
//!          Invoke RemoveAllKeys() api to remove all key-value pairs and associated values from this key value storage.
//!          Invoke GetAllKeys() api to retrieve all the keys from key value storage and it returns
//!          = > EXPECTED : All the APIs are working as expected
TEST_F(kvs_functionality_QT, simpleDataApis)
{
    // Remove all keys - test preparation step
    {
        SCOPED_TRACE("SimpleDataApis, test preparation step");
        ASSERT_TRUE(kvs->RemoveAllKeys());
        auto res = kvs->GetAllKeys();
        ASSERT_TRUE(res && res.Value().empty());
        ASSERT_TRUE(kvs->SyncToStorage());
    }

    // Write all the keys
    {
        SCOPED_TRACE("SimpleDataApis, write all key value pairs into KVS with SetValue() api");
        SimpleDataSetValueHelper(Map_i8);
        SimpleDataSetValueHelper(Map_ui8);
        SimpleDataSetValueHelper(Map_i16);
        SimpleDataSetValueHelper(Map_ui16);
        SimpleDataSetValueHelper(Map_i32);
        SimpleDataSetValueHelper(Map_ui32);
        SimpleDataSetValueHelper(Map_i64);
        SimpleDataSetValueHelper(Map_ui64);
        SimpleDataSetValueHelper(Map_float);
        SimpleDataSetValueHelper(Map_double);
        SimpleDataSetValueHelper(Map_string);
        SimpleDataSetValueHelper(Map_bool);
        ASSERT_TRUE(kvs->SyncToStorage()) << "KVS Sync to storage failed";
    }

    // Read all the added keys one by one
    {
        SCOPED_TRACE("SimpleDataApis, read back the written key value pairs from KVS with GetValue() api");
        SimpleDataGetValueHelper(Map_i8);
        SimpleDataGetValueHelper(Map_ui8);
        SimpleDataGetValueHelper(Map_i16);
        SimpleDataGetValueHelper(Map_ui16);
        SimpleDataGetValueHelper(Map_i32);
        SimpleDataGetValueHelper(Map_ui32);
        SimpleDataGetValueHelper(Map_i64);
        SimpleDataGetValueHelper(Map_ui64);
        SimpleDataGetValueHelper(Map_float);
        SimpleDataGetValueHelper(Map_double);
        SimpleDataGetValueHelper(Map_string);
        SimpleDataGetValueHelper(Map_bool);
    }

    // Try to get a value of a non existing key
    {
        SCOPED_TRACE("SimpleDataApis, try to read non existent key value pairs from KVS with GetValue() api");
        auto result = kvs->GetValue<bool>(Key_non_existent);
        EXPECT_FALSE(result) << "Error is expected";
        if (!result)
        {
            EXPECT_EQ(result.Error(), ara::per::PerErrc::kKeyNotFound) << "Incorrect Error code returned";
        }
    }

    // Check whether stored keys are present
    {
        SCOPED_TRACE("SimpleDataApis, check whether all stored keys are retrieved with KeyExistss() api");
        Vector<StringView> keysToCheck;
        AddKeysToList(keysToCheck, Map_i8);
        AddKeysToList(keysToCheck, Map_ui8);
        AddKeysToList(keysToCheck, Map_i16);
        AddKeysToList(keysToCheck, Map_ui16);
        AddKeysToList(keysToCheck, Map_i32);
        AddKeysToList(keysToCheck, Map_ui32);
        AddKeysToList(keysToCheck, Map_i64);
        AddKeysToList(keysToCheck, Map_ui64);
        AddKeysToList(keysToCheck, Map_string);
        AddKeysToList(keysToCheck, Map_float);
        AddKeysToList(keysToCheck, Map_double);
        AddKeysToList(keysToCheck, Map_bool);
        SimpleDataKeyExistsHelper(keysToCheck);
    }

    // Check whether a non stored key is present
    {
        SCOPED_TRACE("SimpleDataApis, check a non existent key value pairs exist in KVS with KeyExists() api");
        auto result = kvs->KeyExists(Key_non_existent);
        EXPECT_TRUE(result && (result.Value() == false)) << "Key:" << Key_non_existent << " is exists";
    }

    // Check whether all the saved keys are retrieved with GetAllKeys API
    {
        SCOPED_TRACE("SimpleDataApis, check whether all stored keys are retrieved with GetAllKeys() api");
        std::vector<std::string> storedKeys;
        AddKeysToList(storedKeys, Map_i8);
        AddKeysToList(storedKeys, Map_ui8);
        AddKeysToList(storedKeys, Map_i16);
        AddKeysToList(storedKeys, Map_ui16);
        AddKeysToList(storedKeys, Map_i32);
        AddKeysToList(storedKeys, Map_ui32);
        AddKeysToList(storedKeys, Map_i64);
        AddKeysToList(storedKeys, Map_ui64);
        AddKeysToList(storedKeys, Map_string);
        AddKeysToList(storedKeys, Map_float);
        AddKeysToList(storedKeys, Map_double);
        AddKeysToList(storedKeys, Map_bool);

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

    // delete all the stored key value pairs
    {
        SCOPED_TRACE("SimpleDataApis, remove all key value pairs stored with RemoveKey() api");
        Vector<StringView> keysToRemove;
        AddKeysToList(keysToRemove, Map_i8);
        AddKeysToList(keysToRemove, Map_ui8);
        AddKeysToList(keysToRemove, Map_i16);
        AddKeysToList(keysToRemove, Map_ui16);
        AddKeysToList(keysToRemove, Map_i32);
        AddKeysToList(keysToRemove, Map_ui32);
        AddKeysToList(keysToRemove, Map_i64);
        AddKeysToList(keysToRemove, Map_ui64);
        AddKeysToList(keysToRemove, Map_string);
        AddKeysToList(keysToRemove, Map_float);
        AddKeysToList(keysToRemove, Map_double);
        AddKeysToList(keysToRemove, Map_bool);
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

    // check if GetAllKeys is empty
    {
        SCOPED_TRACE("SimpleDataApis, check if all key value pairs are removed");
        auto result = kvs->GetAllKeys();
        EXPECT_TRUE(result && result.Value().empty()) << "GetAllKeys() is not empty, some keys are still exist";
    }
}

TEST_F(kvs_functionality_QT, simpleData_DiscardKeys_after_OpenKeyValueStorage)
{
    // Remove all keys - test preparation step
    {
        SCOPED_TRACE("DiscardKeys_after_OpenKeyValueStorage, test preparation step");
        ASSERT_TRUE(kvs->RemoveAllKeys());
        auto res = kvs->GetAllKeys();
        ASSERT_TRUE(res && res.Value().empty());
        ASSERT_TRUE(kvs->SyncToStorage());
    }
    {
        SCOPED_TRACE("DiscardKeys_after_OpenKeyValueStorage, write few set of keys into KVS");
        SimpleDataSetValueHelper(Map_ui8);
        SimpleDataSetValueHelper(Map_ui16);
        SimpleDataSetValueHelper(Map_ui32);
        SimpleDataSetValueHelper(Map_ui64);
    }
    {
        SCOPED_TRACE("DiscardKeys_after_OpenKeyValueStorage, read the keys before discarding it");
        SimpleDataGetValueHelper(Map_ui8);
        SimpleDataGetValueHelper(Map_ui16);
        SimpleDataGetValueHelper(Map_ui32);
        SimpleDataGetValueHelper(Map_ui64);
    }
    {
        SCOPED_TRACE("DiscardKeys_after_OpenKeyValueStorage, discard the written keys");
        ASSERT_TRUE(kvs->DiscardPendingChanges()) << "KVS DiscardPendingChanges failed";
    }
    {
        SCOPED_TRACE("DiscardKeys_after_OpenKeyValueStorage, read back the keys which is discarded");
        // the below keys does not found in the KVS as it is discarded
        SimpleDataGetValueHelper(Map_ui8,
                                 false);  // pass the third argument isKeyPresent as false as the key is discarded
        SimpleDataGetValueHelper(Map_ui16, false);
        SimpleDataGetValueHelper(Map_ui32, false);
        SimpleDataGetValueHelper(Map_ui64, false);
    }
}

TEST_F(kvs_functionality_QT, simpleData_DiscardKeys_after_SyncToStorage)
{
    // Remove all keys - test preparation step
    {
        SCOPED_TRACE("DiscardKeys_after_SyncToStorage, test preparation step");
        ASSERT_TRUE(kvs->RemoveAllKeys());
        auto res = kvs->GetAllKeys();
        ASSERT_TRUE(res && res.Value().empty());
        ASSERT_TRUE(kvs->SyncToStorage());
    }

    {
        SCOPED_TRACE("DiscardKeys_after_SyncToStorage, write First set of keys into KVS and perform SyncToStorage()");
        SimpleDataSetValueHelper(Map_ui8);
        SimpleDataSetValueHelper(Map_ui16);
        SimpleDataSetValueHelper(Map_ui32);
        SimpleDataSetValueHelper(Map_ui64);
        ASSERT_TRUE(kvs->SyncToStorage()) << "KVS Sync to storage failed";
    }

    {
        SCOPED_TRACE("DiscardKeys_after_SyncToStorage, write second set of keys");
        SimpleDataSetValueHelper(Map_float);
        SimpleDataSetValueHelper(Map_double);
        SimpleDataSetValueHelper(Map_string);
        SimpleDataSetValueHelper(Map_bool);
    }
    {
        SCOPED_TRACE("DiscardKeys_after_SyncToStorage, read all the keys before discarding it");
        SimpleDataGetValueHelper(Map_ui8);
        SimpleDataGetValueHelper(Map_ui16);
        SimpleDataGetValueHelper(Map_ui32);
        SimpleDataGetValueHelper(Map_ui64);
        SimpleDataGetValueHelper(Map_float);
        SimpleDataGetValueHelper(Map_double);
        SimpleDataGetValueHelper(Map_string);
        SimpleDataGetValueHelper(Map_bool);
    }
    {
        SCOPED_TRACE("DiscardKeys_after_SyncToStorage, discard second set of keys written");
        ASSERT_TRUE(kvs->DiscardPendingChanges()) << "KVS DiscardPendingChanges failed";
    }
    {
        SCOPED_TRACE("DiscardKeys_after_SyncToStorage, read back all the keys which is persisted and discarded");
        // the below keys need to be read successfully as it is persisted before discarding
        SimpleDataGetValueHelper(Map_ui8);
        SimpleDataGetValueHelper(Map_ui16);
        SimpleDataGetValueHelper(Map_ui32);
        SimpleDataGetValueHelper(Map_ui64);
        // the below keys does not found in the KVS as it is discarded
        SimpleDataGetValueHelper(Map_float,
                                 false);  // pass the third argument isKeyPresent as false as the key is discarded
        SimpleDataGetValueHelper(Map_double, false);
        SimpleDataGetValueHelper(Map_string, false);
        SimpleDataGetValueHelper(Map_bool, false);
    }
}
