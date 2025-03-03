/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

///
/// @brief KeyValueStorage unit test
///

#include "key_value_storage/kvs_impl.h"
#include "key_value_storage/kvs_type.h"
#include "persistency/persistency.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/key_value_storage/mock_kvs_impl.h"
#include "tests/mocks/persistency/mock_persistency.h"
#include "tests/mocks/persistency/mock_persistency_helper.h"
#include "tests/mocks/utils/mock_deserializer.h"
#include "tests/mocks/utils/mock_serializer.h"
#include "utils/serializer.h"

#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"

#include "ara/core/vector.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <stdio.h>

#include <algorithm>
#include <fstream>
#include <iostream>
#include <list>
#include <type_traits>

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using ara::per::PerErrc;

using ara::core::String;

using namespace key_value_storage;

///
/// @brief magic value that will result in "kKeyNotFound" error
///
static constexpr const uint16_t KEY_NOT_FOUND_TYPE = 0xfffe;

///
/// @brief magic value that will result in empty type
///
static constexpr const uint16_t KEY_EMPTY_TYPE = 0xffff;

///
/// @brief global variable to hold the writable attribute of the KVS
///
static bool mockIsKvsReadable;

namespace ara
{
namespace per
{

///
/// @brief mock class for KeyValueStorage
///
class KeyValueStorageMock : public KeyValueStorage
{
public:
    ///
    /// @brief mock method needed to simulate behaviour
    ///
    MOCK_CONST_METHOD0(switchResult, uint16_t());
    ///
    /// @brief mock to check if "SetValueToRamtableCalled" was called
    ///
    MOCK_CONST_METHOD0(SetValueToRamtableCalled, uint16_t());

    ///
    /// @brief replacement method needed to test
    ///
    /// @param[in] StringView stringview
    /// @param[out] kvs_type returned type
    /// @return vector of bytes, filled if "switchResult" returns no magic
    virtual ara::core::Result<ara::core::Vector<uint8_t>>
    FetchValueFromRamtable(ara::core::StringView, uint16_t& kvs_type) const noexcept override
    {
        ara::core::Vector<uint8_t> return_value;
        auto result = switchResult();
        switch (result)
        {
            case KEY_NOT_FOUND_TYPE:
                return ara::core::Result<ara::core::Vector<uint8_t>>::FromError(ara::per::PerErrc::kKeyNotFound);
            case KEY_EMPTY_TYPE:
                kvs_type = 0U;
                break;
            default:
                // push result that is big enough, that means sizeof(double) bytes
                for (unsigned int i = 0; i < sizeof(double); ++i)
                {
                    return_value.push_back(0);
                }
                kvs_type = result;
                break;
        }
        return ara::core::Result<ara::core::Vector<uint8_t>>::FromValue(return_value);
    }

    ///
    /// @brief replacement method needed to test
    ///
    virtual void
    SetValueToRamtable(ara::core::StringView, const ara::core::Vector<uint8_t>&, uint16_t&) noexcept override
    {
        SetValueToRamtableCalled();
    }

    virtual ara::core::Result<ara::core::Vector<ara::core::String>>
    GetAllKeys() const noexcept
    {
        return ara::core::Result<ara::core::Vector<ara::core::String>>(ara::core::Vector<ara::core::String>());
    }

    virtual ara::core::Result<bool>
    KeyExists(ara::core::StringView) const noexcept
    {
        return ara::core::Result<bool>(false);
    }

    virtual ara::core::Result<void>
    RemoveKey(ara::core::StringView) noexcept
    {
        return ara::core::Result<void>();
    }

    virtual ara::core::Result<void>
    RecoverKey(ara::core::StringView) noexcept
    {
        return ara::core::Result<void>();
    }

    virtual ara::core::Result<void>
    ResetKey(ara::core::StringView) noexcept
    {
        return ara::core::Result<void>();
    }

    virtual ara::core::Result<void>
    RemoveAllKeys() noexcept
    {
        return ara::core::Result<void>();
    }

    virtual ara::core::Result<void>
    SyncToStorage() noexcept
    {
        return ara::core::Result<void>();
    }

    virtual ara::core::Result<void>
    DiscardPendingChanges() noexcept
    {
        return ara::core::Result<void>();
    }

    virtual bool
    IsWritable() const noexcept
    {
        return mockIsKvsReadable;
    }
};
}  // namespace per
}  // namespace ara

///
/// @brief test class
///
class KeyValueStorageTest : public ::testing::Test
{
public:
    KeyValueStorageTest()
    { }

protected:
    ///
    /// @brief Test case init.
    ///
    /// This method is called before start of the tests. It allocates all needed mocks.
    ///
    static void
    SetUpTestSuite()
    {
        mockDeserializerPtr = new MockDeserializer();
        mockSerializerPtr = new MockSerializer();
        mockPersistencyPtr = new MockPersistency();
        mockPersistencyHelper = new MockPersistencyHelper();
    }

    ///
    /// @brief Test case exit.
    ///
    /// This method is called after all tests. It deallocates all mocks.
    ///
    static void
    TearDownTestSuite()
    {
        delete mockPersistencyHelper;
        delete mockPersistencyPtr;
        delete mockDeserializerPtr;
        delete mockSerializerPtr;
    }

    ///
    /// @brief Test function finish method.
    ///
    /// This method is called after each test function.
    ///  It checks if all Mock expectations are triggered.
    ///
    virtual void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockDeserializerPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockSerializerPtr));
    }
};

///
/// @brief template for get value tests for vectors
///
/// @param[in] T type to tests
/// @param[in] good_result expectecd value for kvs type if all is ok
///
template <class T>
void
testGetValueVector(uint16_t good_result)
{
    ara::per::KeyValueStorageMock kvs;
    ara::core::StringView key;
    EXPECT_CALL(kvs, switchResult())
        .WillOnce(Return(KEY_NOT_FOUND_TYPE))
        .WillOnce(Return(KEY_EMPTY_TYPE))
        .WillOnce(Return(good_result));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(4);

    // get value will return "key not found"
    auto ret = kvs.GetValue<ara::core::Vector<T>>(key);
    EXPECT_FALSE(ret);
    EXPECT_EQ(ret.Error(), ara::per::PerErrc::kKeyNotFound);

    // key too long error
    String longKey(UINT16_MAX + 1, 'a');
    ret = kvs.GetValue<ara::core::Vector<T>>(longKey);
    EXPECT_FALSE(ret);
    EXPECT_EQ(ret.Error(), PerErrc::kExtInternal);

    // get value will return wrong type
    ret = kvs.GetValue<ara::core::Vector<T>>(key);
    EXPECT_FALSE(ret);
    EXPECT_EQ(ret.Error(), ara::per::PerErrc::kDataTypeMismatch);

    // get value will return good result
    EXPECT_TRUE(kvs.GetValue<ara::core::Vector<T>>(key));
}

///
/// @brief template for get value tests for plain types
///
/// @param[in] T type to tests
/// @param[in] good_result expectecd value for kvs type if all is ok
///
template <class T>
void
testGetValue(uint16_t good_result)
{
    ara::per::KeyValueStorageMock kvs;
    ara::core::StringView key;
    EXPECT_CALL(kvs, switchResult())
        .WillOnce(Return(KEY_NOT_FOUND_TYPE))
        .WillOnce(Return(KEY_EMPTY_TYPE))
        .WillOnce(Return(good_result));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(4);

    // get value will return "key not found"
    auto ret = kvs.GetValue<T>(key);
    EXPECT_FALSE(ret);
    EXPECT_EQ(ret.Error(), ara::per::PerErrc::kKeyNotFound);

    // key too long error
    String longKey(UINT16_MAX + 1, 'a');
    ret = kvs.GetValue<T>(longKey);
    EXPECT_FALSE(ret);
    EXPECT_EQ(ret.Error(), PerErrc::kExtInternal);

    // get value will return wrong type
    ret = kvs.GetValue<T>(key);
    EXPECT_FALSE(ret);
    EXPECT_EQ(ret.Error(), ara::per::PerErrc::kDataTypeMismatch);

    // get value will return good result
    EXPECT_TRUE(kvs.GetValue<T>(key));
}

///
/// @brief template for set value tests for vectors
///
/// @param[in] T type to tests
/// @param[in] good_result expectecd value for kvs type if all is ok
///
template <class T>
void
testSetValueVector(uint16_t good_result)
{
    ara::per::KeyValueStorageMock kvs;
    ara::core::Vector<T> value;
    ara::core::StringView key;

    // check if "SetValueToRamtable" will be called
    EXPECT_CALL(kvs, switchResult()).WillOnce(Return(KEY_EMPTY_TYPE)).WillOnce(Return(good_result));
    EXPECT_CALL(kvs, SetValueToRamtableCalled()).Times(1);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(5);

    // storage is not writable : kIllegalWriteAccess error
    mockIsKvsReadable = false;
    auto ret = kvs.SetValue<ara::core::Vector<T>>(key, value);
    EXPECT_FALSE(ret);
    EXPECT_EQ(ret.Error(), ara::per::PerErrc::kIllegalWriteAccess);

    // set the storage to writable to check further cases
    mockIsKvsReadable = true;

    // try to set empty value
    ret = kvs.SetValue<ara::core::Vector<T>>(key, value);
    EXPECT_FALSE(ret);
    EXPECT_EQ(ret.Error(), PerErrc::kExtInternal);

    value.push_back(T());
    value.push_back(T());

    // key too long error
    String longKey(UINT16_MAX + 1, 'a');
    ret = kvs.SetValue<ara::core::Vector<T>>(longKey, value);
    EXPECT_FALSE(ret);
    EXPECT_EQ(ret.Error(), PerErrc::kExtInternal);

    // SetValue returns data type mismatch if the new value type is different than the stored value type
    ret = kvs.SetValue<ara::core::Vector<T>>(key, value);
    EXPECT_FALSE(ret);
    EXPECT_EQ(ret.Error(), ara::per::PerErrc::kDataTypeMismatch);

    // try to set good value
    EXPECT_TRUE(kvs.SetValue<ara::core::Vector<T>>(key, value));
}

///
/// @brief template for set value tests for plain types
///
/// @param[in] T type to tests
/// @param[in] good_result expectecd value for kvs type if all is ok
///
template <class T>
void
testSetValue(uint16_t good_result)
{
    ara::per::KeyValueStorageMock kvs;
    T value;
    ara::core::StringView key;

    // check if "SetValueToRamtable" will be called
    EXPECT_CALL(kvs, switchResult()).WillOnce(Return(KEY_EMPTY_TYPE)).WillOnce(Return(good_result));
    EXPECT_CALL(kvs, SetValueToRamtableCalled()).Times(1);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(4);

    // storage is not writable : kIllegalWriteAccess error
    mockIsKvsReadable = false;
    auto ret = kvs.SetValue<T>(key, value);
    EXPECT_FALSE(ret);
    EXPECT_EQ(ret.Error(), ara::per::PerErrc::kIllegalWriteAccess);

    // set the storage to writable to check further cases
    mockIsKvsReadable = true;

    // key too long error
    String longKey(UINT16_MAX + 1, 'a');
    ret = kvs.SetValue<T>(longKey, value);
    EXPECT_FALSE(ret);
    EXPECT_EQ(ret.Error(), PerErrc::kExtInternal);

    // SetValue returns data type mismatch if the new value type is different than the stored value type
    ret = kvs.SetValue<T>(key, value);
    EXPECT_FALSE(ret);
    EXPECT_EQ(ret.Error(), ara::per::PerErrc::kDataTypeMismatch);

    // set value has no failure path in the code, so only trsting the good path is enough
    EXPECT_TRUE(kvs.SetValue<T>(key, value));
}

namespace key_value_storage_ut
{

/// @brief Unit tests for key value storage
///
/// @page KeyValueStorageUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: KeyValueStorage
///      :id: TS_UT_KEY_VALUE_STORAGE
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  KeyValueStorage implementation together with its functions are tested.
///
///  **Test Overview**
///  Checks that the `set` and `get` methods of the KeyValueStorage class work
///  as expected with the supported types. including vectors of those types.
///
///  Then checks that KeyValueStorage aborts if `set` or `get` is called before
///  ara::per is initalized
///
/// @endverbatim
/// @}

TEST_F(KeyValueStorageTest, GetValue_int8)
{
    testGetValue<int8_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_BIT_LENGTH_8);
}

TEST_F(KeyValueStorageTest, GetValue_int16)
{
    testGetValue<int16_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_BIT_LENGTH_16);
}

TEST_F(KeyValueStorageTest, GetValue_int32)
{
    testGetValue<int32_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_BIT_LENGTH_32);
}

TEST_F(KeyValueStorageTest, GetValue_int64)
{
    testGetValue<int64_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_BIT_LENGTH_64);
}

TEST_F(KeyValueStorageTest, GetValue_uint8)
{
    testGetValue<uint8_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_BIT_LENGTH_8);
}

TEST_F(KeyValueStorageTest, GetValue_uint16)
{
    testGetValue<uint16_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_BIT_LENGTH_16);
}

TEST_F(KeyValueStorageTest, GetValue_uint32)
{
    testGetValue<uint32_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_BIT_LENGTH_32);
}

TEST_F(KeyValueStorageTest, GetValue_uint64)
{
    testGetValue<uint64_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_BIT_LENGTH_64);
}

TEST_F(KeyValueStorageTest, GetValue_bool)
{
    testGetValue<bool>(KVS_DATA_TYPE_BOOL);
}

TEST_F(KeyValueStorageTest, GetValue_String)
{
    EXPECT_CALL(*mockDeserializerPtr, convertByteArrayToDataString(_, _)).Times(1);
    testGetValue<ara::core::String>(KVS_DATA_TYPE_STRING);
}

TEST_F(KeyValueStorageTest, GetValue_float)
{
    testGetValue<float>(KVS_DATA_TYPE_FLOAT);
}

TEST_F(KeyValueStorageTest, GetValue_double)
{
    testGetValue<double>(KVS_DATA_TYPE_DOUBLE);
}

TEST_F(KeyValueStorageTest, SetValue_int8_t)
{
    testSetValue<int8_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_BIT_LENGTH_8);
}

TEST_F(KeyValueStorageTest, SetValue_int16_t)
{
    testSetValue<int16_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_BIT_LENGTH_16);
}

TEST_F(KeyValueStorageTest, SetValue_int32_t)
{
    testSetValue<int32_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_BIT_LENGTH_32);
}

TEST_F(KeyValueStorageTest, SetValue_int64_t)
{
    testSetValue<int64_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_BIT_LENGTH_64);
}

TEST_F(KeyValueStorageTest, SetValue_uint8_t)
{
    testSetValue<uint8_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_BIT_LENGTH_8);
}

TEST_F(KeyValueStorageTest, SetValue_uint16_t)
{
    testSetValue<uint16_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_BIT_LENGTH_16);
}

TEST_F(KeyValueStorageTest, SetValue_uint32_t)
{
    testSetValue<uint32_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_BIT_LENGTH_32);
}

TEST_F(KeyValueStorageTest, SetValue_uint64_t)
{
    testSetValue<uint64_t>(KVS_DATA_TYPE_INT | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_BIT_LENGTH_64);
}

TEST_F(KeyValueStorageTest, SetValue_bool)
{
    testSetValue<bool>(KVS_DATA_TYPE_BOOL);
}

TEST_F(KeyValueStorageTest, SetValue_String)
{
    EXPECT_CALL(*mockSerializerPtr, convertDataStringToByteArray(_, _)).Times(1);
    testSetValue<ara::core::String>(KVS_DATA_TYPE_STRING);
}

TEST_F(KeyValueStorageTest, SetValue_float)
{
    testSetValue<float>(KVS_DATA_TYPE_FLOAT);
}

TEST_F(KeyValueStorageTest, SetValue_double)
{
    testSetValue<double>(KVS_DATA_TYPE_DOUBLE);
}

// tests for vector types

TEST_F(KeyValueStorageTest, GetValue_Vec_int8_t)
{
    testGetValueVector<int8_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_INT |
                               KVS_DATA_TYPE_BIT_LENGTH_8);
}

TEST_F(KeyValueStorageTest, GetValue_Vec_int16_t)
{
    testGetValueVector<int16_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_INT |
                                KVS_DATA_TYPE_BIT_LENGTH_16);
}

TEST_F(KeyValueStorageTest, GetValue_Vec_int32_t)
{
    testGetValueVector<int32_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_INT |
                                KVS_DATA_TYPE_BIT_LENGTH_32);
}

TEST_F(KeyValueStorageTest, GetValue_Vec_int64_t)
{
    testGetValueVector<int64_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_INT |
                                KVS_DATA_TYPE_BIT_LENGTH_64);
}

TEST_F(KeyValueStorageTest, GetValue_Vec_uint8_t)
{
    testGetValueVector<uint8_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_INT |
                                KVS_DATA_TYPE_BIT_LENGTH_8);
}

TEST_F(KeyValueStorageTest, GetValue_Vec_uint16_t)
{
    testGetValueVector<uint16_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_INT |
                                 KVS_DATA_TYPE_BIT_LENGTH_16);
}

TEST_F(KeyValueStorageTest, GetValue_Vec_uint32_t)
{
    testGetValueVector<uint32_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_INT |
                                 KVS_DATA_TYPE_BIT_LENGTH_32);
}

TEST_F(KeyValueStorageTest, GetValue_Vec_uint64_t)
{
    testGetValueVector<uint64_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_INT |
                                 KVS_DATA_TYPE_BIT_LENGTH_64);
}

TEST_F(KeyValueStorageTest, GetValue_Vec_bool)
{
    testGetValueVector<bool>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_BOOL);
}

TEST_F(KeyValueStorageTest, GetValue_Vec_float)
{
    testGetValueVector<float>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_FLOAT);
}

TEST_F(KeyValueStorageTest, GetValue_Vec_double)
{
    testGetValueVector<double>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_DOUBLE);
}

TEST_F(KeyValueStorageTest, GetValue_Vec_byte)
{
    testGetValueVector<ara::core::Byte>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_BYTE);
}

TEST_F(KeyValueStorageTest, SetValue_Vec_int8_t)
{
    testSetValueVector<int8_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_INT |
                               KVS_DATA_TYPE_BIT_LENGTH_8);
}

TEST_F(KeyValueStorageTest, SetValue_Vec_int16_t)
{
    testSetValueVector<int16_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_INT |
                                KVS_DATA_TYPE_BIT_LENGTH_16);
}

TEST_F(KeyValueStorageTest, SetValue_Vec_int32_t)
{
    testSetValueVector<int32_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_INT |
                                KVS_DATA_TYPE_BIT_LENGTH_32);
}

TEST_F(KeyValueStorageTest, SetValue_Vec_int64_t)
{
    testSetValueVector<int64_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_SIGNED | KVS_DATA_TYPE_INT |
                                KVS_DATA_TYPE_BIT_LENGTH_64);
}

TEST_F(KeyValueStorageTest, SetValue_Vec_uint8_t)
{
    testSetValueVector<uint8_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_INT |
                                KVS_DATA_TYPE_BIT_LENGTH_8);
}

TEST_F(KeyValueStorageTest, SetValue_Vec_uint16_t)
{
    testSetValueVector<uint16_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_INT |
                                 KVS_DATA_TYPE_BIT_LENGTH_16);
}

TEST_F(KeyValueStorageTest, SetValue_Vec_uint32_t)
{
    testSetValueVector<uint32_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_INT |
                                 KVS_DATA_TYPE_BIT_LENGTH_32);
}

TEST_F(KeyValueStorageTest, SetValue_Vec_uint64_t)
{
    testSetValueVector<uint64_t>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_UNSIGNED | KVS_DATA_TYPE_INT |
                                 KVS_DATA_TYPE_BIT_LENGTH_64);
}

TEST_F(KeyValueStorageTest, SetValue_Vec_bool)
{
    testSetValueVector<bool>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_BOOL);
}

TEST_F(KeyValueStorageTest, SetValue_Vec_float)
{
    testSetValueVector<float>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_FLOAT);
}

TEST_F(KeyValueStorageTest, SetValue_Vec_double)
{
    testSetValueVector<double>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_DOUBLE);
}

TEST_F(KeyValueStorageTest, SetValue_Vec_byte)
{
    testSetValueVector<ara::core::Byte>(KVS_DATA_TYPE_VECTOR | KVS_DATA_TYPE_BYTE);
}

/// @brief Test fixture to verify that Key Value Storage API aborts if ara::per is not initialized
/// @param T Types to be tested
template <typename T>
class KeyValueStorage_Abort_T : public ::testing::Test
{
protected:
    /// @brief Constructor
    KeyValueStorage_Abort_T() noexcept
    {
        mockPersistencyPtr = new MockPersistency();
        mockPersistencyHelper = new MockPersistencyHelper();
    }

    /// @brief Destructor
    ~KeyValueStorage_Abort_T() noexcept
    {
        delete mockPersistencyHelper;
        delete mockPersistencyPtr;
    }

    using Type = T;
};

using Types =
    ::testing::Types<int8_t, int16_t, int32_t, int64_t, uint8_t, uint16_t, uint32_t, uint64_t, bool, float, double>;

TYPED_TEST_SUITE(KeyValueStorage_Abort_T, Types);

/// @brief Verify that GetValue of KeyValueStorage aborts for the specified
/// Types if ara::per is not initialized
TYPED_TEST(KeyValueStorage_Abort_T, GetValueAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        ara::core::StringView key {};
        ara::per::KeyValueStorageMock key_value_storage {};
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage.GetValue<typename TestFixture::Type>(key);
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that GetValue of KeyValueStorage aborts for ara::core::Vector
/// Types(specified above) if ara::per is not initialized
TYPED_TEST(KeyValueStorage_Abort_T, GetValueVectorAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        ara::core::StringView key {};
        ara::per::KeyValueStorageMock key_value_storage {};
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage.GetValue<ara::core::Vector<typename TestFixture::Type>>(key);
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that SetValue of KeyValueStorage aborts for specified Types if
/// ara::per is not initialized
TYPED_TEST(KeyValueStorage_Abort_T, SetValueAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        ara::core::StringView key {};
        ara::per::KeyValueStorageMock key_value_storage {};
        using ParamType = typename TestFixture::Type;
        ParamType value {};
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage.SetValue<ParamType>(key, value);
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that SetValue of KeyValueStorage aborts for ara::core::Vector
/// Types(specified above) if ara::per is not initialized
TYPED_TEST(KeyValueStorage_Abort_T, SetValueVectorAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        ara::core::StringView key {};
        ara::per::KeyValueStorageMock key_value_storage {};
        using ParamType = typename TestFixture::Type;
        ara::core::Vector<ParamType> value {};
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage.SetValue<ara::core::Vector<ParamType>>(key, value);
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that GetValue of KeyValueStorage aborts for ara::core::String
/// type if ara::per is not initialized
TEST(KeyValueStorage_UT, GetValueStringTypeAborts)
{

    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        mockPersistencyHelper = new MockPersistencyHelper();
        ara::core::StringView key {};
        ara::per::KeyValueStorageMock key_value_storage {};
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage.GetValue<ara::core::String>(key);
        delete mockPersistencyHelper;
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that SetValue of KeyValueStorage aborts for ara::core::String
/// type if ara::per is not initialized
TEST(KeyValueStorage_UT, SetValueStringTypeAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        mockPersistencyHelper = new MockPersistencyHelper();
        ara::core::StringView key {};
        ara::per::KeyValueStorageMock key_value_storage {};
        ara::core::String value {};
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage.SetValue<ara::core::String>(key, value);
        delete mockPersistencyHelper;
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that GetValue of KeyValueStorage aborts for ara::core::Byte
/// type if ara::per is not initialized
TEST(KeyValueStorage_UT, GetValueVectorByteAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        mockPersistencyHelper = new MockPersistencyHelper();
        ara::core::StringView key {};
        ara::per::KeyValueStorageMock key_value_storage {};
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage.GetValue<ara::core::Vector<ara::core::Byte>>(key);
        delete mockPersistencyHelper;
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that SetValue of KeyValueStorage aborts for ara::core::Byte
/// type if ara::per is not initialized
TEST(KeyValueStorage_UT, SetValueVectorByteAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        mockPersistencyHelper = new MockPersistencyHelper();
        ara::core::StringView key {};
        ara::per::KeyValueStorageMock key_value_storage {};
        ara::core::Vector<ara::core::Byte> value {};
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage.SetValue<ara::core::Vector<ara::core::Byte>>(key, value);
        delete mockPersistencyHelper;
    };
    EXPECT_DEATH(operation(), ".*");
}

}  // namespace key_value_storage_ut

///
/// @brief generic main for tests
///
/// @param[in] argc number of arguments
/// @param[in] argv argument list
/// @return 0 if all tests run successfully
///

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);

    // Below 5 lines of code is workaroud untill _exit / leaked MockObjects are fixed in the test cases.
    int return_testResult = RUN_ALL_TESTS();
#ifdef __CTC__
    #pragma CTC APPEND
#endif
    return return_testResult;
    // return RUN_ALL_TESTS();
}
