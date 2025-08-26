//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/persistencyhandler_UT/persistencyhandler_UT.cpp
/// @brief     Unit tests of CPersistencyHandler class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "ara/core/mock_abort.hpp"
#include "ara/per/mock_persistency.hpp"
#include "ara/per/per_error_domain.h"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/persistency/persistencyhandler.hpp"

#include <gtest/gtest.h>

using namespace ara::per;
using ::testing::_;
using ::testing::Return;

namespace ara
{
namespace per
{
ara::core::Result<SharedHandle<KeyValueStorage>> GKeyValueStorage::g_openKeyValueStorageResult =
    ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue();
}  // namespace per
}  // namespace ara

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace persistency
{

/// @defgroup CPersistencyHandler_UT CPersistencyHandler unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CPersistencyHandler_UT
///     :id: TS_UNIT_CPersistencyHandler_UT
///     :tags: test_interface, test_boundary
///
///     Tests PersistencyHandler functions for NOK and OK scenarios.
///
///     .. doxygengroup:: CPersistencyHandler_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class CPersistencyHandler_UT : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(::testing::AnyNumber());
    }
    void TearDown() override
    {
        // Reset global result variable
        ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
            ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue();
        StateManagementTest::TearDown();
    }

    ara::per::CMockAraPerKeyValueStorage m_PerMock;
};

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: writeToFile_success**
///
/// Description:
///       Write to persistency.
/// Expected Result:
///       Data is written successfully
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, writeToFile_success)
{
    EXPECT_CALL(m_PerMock, SetValue(ara::core::StringView{"test"}, ara::core::String("test")))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(m_PerMock, KeyExists(ara::core::StringView{"test"}))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_TRUE(per.writeToFile("test", "test"));
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: writeToFile_failedToSetValue**
///
/// Description:
///        Write to persistency.
/// Expected Result:
///        SetValue operation failed
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, writeToFile_failedToSetValue)
{
    EXPECT_CALL(m_PerMock, SetValue(ara::core::StringView{"test"}, ara::core::String("test")))
        .WillOnce(Return(ara::core::Result<void>::FromError(
            ara::per::MakeErrorCode(ara::per::PerErrc::kPhysicalStorageFailure, 0))));

    EXPECT_CALL(m_PerMock, KeyExists(ara::core::StringView{"test"}))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.writeToFile("test", "test"));
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: writeToFile_keyNotFound_resultError**
///
/// Description:
///        Write to persistency.
/// Expected Result:
///        Provided key not found in database. Error returned in result
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, writeToFile_keyNotFound_resultError)
{
    EXPECT_CALL(m_PerMock, SetValue(ara::core::StringView{"test"}, _)).Times(0);

    EXPECT_CALL(m_PerMock, KeyExists(ara::core::StringView{"test"}))
        .WillOnce(Return(
            ara::core::Result<bool>::FromError(ara::per::MakeErrorCode(ara::per::PerErrc::kIntegrityCorrupted, 0))));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.writeToFile("test", "test"));
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: writeToFile_keyNotFound**
///
/// Description:
///        Write to persistency.
/// Expected Result:
///        Provided key not found in database
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, writeToFile_keyNotFound)
{
    EXPECT_CALL(m_PerMock, SetValue(ara::core::StringView{"test"}, _)).Times(0);

    EXPECT_CALL(m_PerMock, KeyExists(ara::core::StringView{"test"}))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.writeToFile("test", "test"));
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: writeToFile_handleNull**
///
/// Description:
///        Write to persistency.
/// Expected Result:
///        Invalid handle returned
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, writeToFile_handleNull)
{

    EXPECT_CALL(m_PerMock, SetValue(ara::core::StringView{"test"}, _)).Times(0);

    EXPECT_CALL(m_PerMock, KeyExists(ara::core::StringView{"test"})).Times(0);

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue();  // Return a valid result with empty handle

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.writeToFile("test", "test"));
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: readFromFile_success**
///
/// Description:
///        Read value from persistency.
/// Expected Result:
///        Data read successfully
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, readFromFile_success)
{
    bosch::vrte::stm::String retValue;

    EXPECT_CALL(m_PerMock, GetValue(ara::core::StringView{"test"}))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("testValue")));

    EXPECT_CALL(m_PerMock, KeyExists(ara::core::StringView{"test"}))
        .Times(1)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_TRUE(per.readFromFile(bosch::vrte::stm::String("test"), retValue));
    ASSERT_STREQ("testValue", retValue.c_str());
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: readFromFile_failedToGetValue**
///
/// Description:
///        Read value from persistency.
/// Expected Result:
///        Data read not successfully
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, readFromFile_failedToGetValue)
{
    bosch::vrte::stm::String retValue;

    EXPECT_CALL(m_PerMock, GetValue(ara::core::StringView{"test"}))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(
            ara::per::MakeErrorCode(ara::per::PerErrc::kValidationFailed, 0))));

    EXPECT_CALL(m_PerMock, KeyExists(ara::core::StringView{"test"}))
        .Times(1)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.readFromFile(bosch::vrte::stm::String("test"), retValue));
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: readFromFile_keyNotFound**
///
/// Description:
///        Read value from persistency.
/// Expected Result:
///        Provided key not found.
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, readFromFile_keyNotFound)
{
    bosch::vrte::stm::String retValue;

    EXPECT_CALL(m_PerMock, GetValue(ara::core::StringView{"test"})).Times(0);

    EXPECT_CALL(m_PerMock, KeyExists(ara::core::StringView{"test"}))
        .Times(1)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.readFromFile(bosch::vrte::stm::String("test"), retValue));
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: readFromFile_keyNotFound_resultError**
///
/// Description:
///        Read value from persistency.
/// Expected Result:
///        Provided key not found. Error returned in result
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, readFromFile_keyNotFound_resultError)
{
    bosch::vrte::stm::String retValue;

    EXPECT_CALL(m_PerMock, GetValue(ara::core::StringView{"test"})).Times(0);

    EXPECT_CALL(m_PerMock, KeyExists(ara::core::StringView{"test"}))
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<bool>::FromError(ara::per::MakeErrorCode(ara::per::PerErrc::kIntegrityCorrupted, 0))));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.readFromFile(bosch::vrte::stm::String("test"), retValue));
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: readFromFile_handleNull**
///
/// Description:
///        Read value from persistency.
/// Expected Result:
///        Invalid handle returned
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, readFromFile_handleNull)
{
    bosch::vrte::stm::String retValue;

    EXPECT_CALL(m_PerMock, GetValue(ara::core::StringView{"test"})).Times(0);
    EXPECT_CALL(m_PerMock, KeyExists(ara::core::StringView{"test"})).Times(0);

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue();  // return valid result with empty handle

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.readFromFile(bosch::vrte::stm::String("test"), retValue));
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: openFileStorageAndGetHandle_failedToOpenStorage**
///
/// Description:
///        Get file storage handle.
/// Expected Result:
///        Failed to open file storage
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, openFileStorageAndGetHandle_failedToOpenStorage)
{
    bosch::vrte::stm::String retValue;

    EXPECT_CALL(m_PerMock, GetValue(ara::core::StringView{"test"})).Times(0);
    EXPECT_CALL(m_PerMock, KeyExists(ara::core::StringView{"test"})).Times(0);

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromError(
            ara::per::MakeErrorCode(ara::per::PerErrc::kStorageNotFound, 0));  // return Error in result

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.readFromFile(bosch::vrte::stm::String("test"), retValue));
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: resetKey_success**
///
/// Description:
///        Reset key.
/// Expected Result:
///        Value of key set to ""
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, resetKey_success)
{
    EXPECT_CALL(m_PerMock, SetValue(ara::core::StringView{"test"}, ara::core::String("")))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(m_PerMock, KeyExists(ara::core::StringView{"test"}))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_TRUE(per.resetValue("test"));
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: flush_success**
///
/// Description:
///        Trigger sync to storage.
/// Expected Result:
///        Sync to storage successfully triggered
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, flush_success)
{
    EXPECT_CALL(m_PerMock, SyncToStorage()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    per.flush();
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: flush_failed**
///
/// Description:
///        Trigger sync to storage.
/// Expected Result:
///        Sync to storage failed with error
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, flush_failed)
{
    EXPECT_CALL(m_PerMock, SyncToStorage())
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::per::MakeErrorCode(ara::per::PerErrc::kOutOfStorageSpace, 0))));

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    per.flush();
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: flush_invalidHandle**
///
/// Description:
///        Trigger sync to storage.
/// Expected Result:
///        Invalid handle returned
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, flush_invalidHandle)
{
    EXPECT_CALL(m_PerMock, SyncToStorage()).Times(0);

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>());

    CPersistencyHandler per("test");

    per.flush();
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: isInitializedSuccess_returnTrue**
///
/// Description:
///        KVS initialization successfully
/// Expected Result:
///        Return true
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, isInitializedSuccess_returnTrue)
{

    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(
            ara::per::SharedHandle<ara::per::KeyValueStorage>(std::make_shared<ara::per::KeyValueStorageImplMock>()));

    CPersistencyHandler per("test");

    ASSERT_TRUE(per.isInitializedSuccess());
}

/// @addtogroup CPersistencyHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: isInitializedSuccess_returnFalse**
///
/// Description:
///        KVS initialization failed
/// Expected Result:
///        Return false
///
/// @endverbatim
TEST_F(CPersistencyHandler_UT, isInitializedSuccess_returnFalse)
{
    ara::per::GKeyValueStorage::g_openKeyValueStorageResult =
        ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(nullptr);

    CPersistencyHandler per("test");

    ASSERT_FALSE(per.isInitializedSuccess());
}

}  // namespace persistency
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
