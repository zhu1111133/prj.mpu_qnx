//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/persistencyhandler_UT/persistencyhandler_UT.cpp
/// @brief     Unit tests of CPersistencyHandler class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "ara/per/mock_persistency.h"
#include "ara/per/per_error_domain.h"
#include "bosch/vrte/stm/persistency/persistencyhandler.hpp"
#include <gtest/gtest.h>

namespace ara
{
namespace per
{
ara::core::Result<SharedHandle<KeyValueStorage>> GKeyValueStorage::g_openKeyValueStorageResult =
    ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue();
}  // namespace per
}  // namespace ara

using namespace ara::per;
using ::testing::_;
using ::testing::Return;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace persistency
{

/// @brief: Test fixture
class CPersistencyHandler_UT : public ::testing::Test
{
    void SetUp() override {}
    void TearDown() override
    {
        // Reset global result variable
        ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
            ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue();
    }
};

/// <dt>Description</dt><dd>Write to persistency.</dd>
/// <dt>Expected result</dt><dd> Data is written successfully</dd>
TEST_F(CPersistencyHandler_UT, writeToFile_success)
{
    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, SetValue(ara::core::StringView{"test"}, ara::core::String("test")))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(araPerMock, KeyExists(ara::core::StringView{"test"}))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_TRUE(per.writeToFile("test", "test"));
}

/// <dt>Description</dt><dd>Write to persistency.</dd>
/// <dt>Expected result</dt><dd> SetValue operation failed</dd>
TEST_F(CPersistencyHandler_UT, writeToFile_failedToSetValue)
{
    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, SetValue(ara::core::StringView{"test"}, ara::core::String("test")))
        .WillOnce(Return(ara::core::Result<void>::FromError(
            ara::per::MakeErrorCode(ara::per::PerErrc::kPhysicalStorageFailure, 0))));

    EXPECT_CALL(araPerMock, KeyExists(ara::core::StringView{"test"}))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.writeToFile("test", "test"));
}

/// <dt>Description</dt><dd>Write to persistency.</dd>
/// <dt>Expected result</dt><dd> Provided key not found in database. Error returned in result</dd>
TEST_F(CPersistencyHandler_UT, writeToFile_keyNotFound_resultError)
{
    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, SetValue(ara::core::StringView{"test"}, _)).Times(0);

    EXPECT_CALL(araPerMock, KeyExists(ara::core::StringView{"test"}))
        .WillOnce(Return(
            ara::core::Result<bool>::FromError(ara::per::MakeErrorCode(ara::per::PerErrc::kIntegrityCorrupted, 0))));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.writeToFile("test", "test"));
}

/// <dt>Description</dt><dd>Write to persistency.</dd>
/// <dt>Expected result</dt><dd> Provided key not found in database</dd>
TEST_F(CPersistencyHandler_UT, writeToFile_keyNotFound)
{
    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, SetValue(ara::core::StringView{"test"}, _)).Times(0);

    EXPECT_CALL(araPerMock, KeyExists(ara::core::StringView{"test"}))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.writeToFile("test", "test"));
}

/// <dt>Description</dt><dd>Write to persistency.</dd>
/// <dt>Expected result</dt><dd>Invalid handle returned</dd>
TEST_F(CPersistencyHandler_UT, writeToFile_handleNull)
{

    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, SetValue(ara::core::StringView{"test"}, _)).Times(0);

    EXPECT_CALL(araPerMock, KeyExists(ara::core::StringView{"test"})).Times(0);

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue();  // Return a valid result with empty handle

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.writeToFile("test", "test"));
}

/// <dt>Description</dt><dd>Read value from persistency.</dd>
/// <dt>Expected result</dt><dd> Data read successfully</dd>
TEST_F(CPersistencyHandler_UT, readFromFile_success)
{
    std::string retValue;

    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, GetValue(ara::core::StringView{"test"}))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("testValue")));

    EXPECT_CALL(araPerMock, KeyExists(ara::core::StringView{"test"}))
        .Times(1)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_TRUE(per.readFromFile("test", retValue));
    ASSERT_STREQ("testValue", retValue.c_str());
}

/// <dt>Description</dt><dd>Read value from persistency.</dd>
/// <dt>Expected result</dt><dd> Data read successfully</dd>
TEST_F(CPersistencyHandler_UT, readFromFile_failedToGetValue)
{
    std::string retValue;

    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, GetValue(ara::core::StringView{"test"}))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(
            ara::per::MakeErrorCode(ara::per::PerErrc::kValidationFailed, 0))));

    EXPECT_CALL(araPerMock, KeyExists(ara::core::StringView{"test"}))
        .Times(1)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.readFromFile("test", retValue));
}

/// <dt>Description</dt><dd>Read value from persistency.</dd>
/// <dt>Expected result</dt><dd>Provided key not found.</dd>
TEST_F(CPersistencyHandler_UT, readFromFile_keyNotFound)
{
    std::string retValue;

    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, GetValue(ara::core::StringView{"test"})).Times(0);

    EXPECT_CALL(araPerMock, KeyExists(ara::core::StringView{"test"}))
        .Times(1)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.readFromFile("test", retValue));
}
/// <dt>Description</dt><dd>Read value from persistency.</dd>
/// <dt>Expected result</dt><dd>Provided key not found. Error returned in result</dd>
TEST_F(CPersistencyHandler_UT, readFromFile_keyNotFound_resultError)
{
    std::string retValue;

    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, GetValue(ara::core::StringView{"test"})).Times(0);

    EXPECT_CALL(araPerMock, KeyExists(ara::core::StringView{"test"}))
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<bool>::FromError(ara::per::MakeErrorCode(ara::per::PerErrc::kIntegrityCorrupted, 0))));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.readFromFile("test", retValue));
}

/// <dt>Description</dt><dd>Read value from persistency.</dd>
/// <dt>Expected result</dt><dd> Invalid handle returned</dd>
TEST_F(CPersistencyHandler_UT, readFromFile_handleNull)
{
    std::string retValue;

    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, GetValue(ara::core::StringView{"test"})).Times(0);
    EXPECT_CALL(araPerMock, KeyExists(ara::core::StringView{"test"})).Times(0);

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue();  // return valid result with empty handle

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.readFromFile("test", retValue));
}

/// <dt>Description</dt><dd>Get file storage handle.</dd>
/// <dt>Expected result</dt><dd>Failed to open file storage</dd>
TEST_F(CPersistencyHandler_UT, openFileStorageAndGetHandle_failedToOpenStorage)
{
    std::string retValue;

    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, GetValue(ara::core::StringView{"test"})).Times(0);
    EXPECT_CALL(araPerMock, KeyExists(ara::core::StringView{"test"})).Times(0);

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromError(
            ara::per::MakeErrorCode(ara::per::PerErrc::kStorageNotFound, 0));  // return Error in result

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.readFromFile("test", retValue));
}

/// <dt>Description</dt><dd>Reset key.</dd>
/// <dt>Expected result</dt><dd>Value of key set to ""</dd>
TEST_F(CPersistencyHandler_UT, resetKey_success)
{
    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, SetValue(ara::core::StringView{"test"}, ara::core::String("")))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(araPerMock, KeyExists(ara::core::StringView{"test"}))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_TRUE(per.resetValue("test"));
}

/// <dt>Description</dt><dd>Trigger sync to storage.</dd>
/// <dt>Expected result</dt><dd>Sync to storage successfully triggered</dd>
TEST_F(CPersistencyHandler_UT, flush_success)
{
    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, SyncToStorage()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    per.flush();
}

/// <dt>Description</dt><dd>Trigger sync to storage.</dd>
/// <dt>Expected result</dt><dd>Sync to storage failed with error</dd>
TEST_F(CPersistencyHandler_UT, flush_failed)
{
    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, SyncToStorage())
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::per::MakeErrorCode(ara::per::PerErrc::kOutOfStorageSpace, 0))));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    per.flush();
}

/// <dt>Description</dt><dd>Trigger sync to storage.</dd>
/// <dt>Expected result</dt><dd>Invalid handle returned</dd>
TEST_F(CPersistencyHandler_UT, flush_invalidHandle)
{
    CMockAraPerKeyValueStorage araPerMock;
    EXPECT_CALL(araPerMock, SyncToStorage()).Times(0);

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>());

    CPersistencyHandler per("test");

    per.flush();
}

/// <dt>Description</dt><dd>KVS initialization successfully</dd>
/// <dt>Expected result</dt><dd>Return true</dd>
TEST_F(CPersistencyHandler_UT, isInitializedSuccess_returnTrue)
{
    CMockAraPerKeyValueStorage araPerMock;

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_TRUE(per.isInitializedSuccess());
}

/// <dt>Description</dt><dd>KVS initialization failed</dd>
/// <dt>Expected result</dt><dd>Return false</dd>
TEST_F(CPersistencyHandler_UT, isInitializedSuccess_returnFalse)
{
    CMockAraPerKeyValueStorage araPerMock;

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(nullptr);

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.isInitializedSuccess());
}

}  // namespace persistency
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
