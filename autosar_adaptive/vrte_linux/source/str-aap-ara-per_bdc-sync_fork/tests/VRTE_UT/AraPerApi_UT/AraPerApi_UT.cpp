/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// SUT
#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>
#include <ara/per/recovery.h>
#include <ara/per/update.h>

// mocks
#include "tests/mocks/mock_config_file_storage.h"
#include "tests/mocks/mock_config_key_value_storage.h"
#include "tests/mocks/mock_iversion_persistency.h"
#include "tests/mocks/mock_logging.h"
#include "tests/mocks/mock_persistency.h"
#include "tests/mocks/mock_persistency_callback.h"
#include "tests/mocks/mock_persistency_container.h"
#include "tests/mocks/mock_persistency_file_storage.h"
#include "tests/mocks/mock_persistency_helper.h"
#include "tests/mocks/mock_persistency_keyvalue_storage.h"

using ara::per::PerErrc;
using persistency::make_FileStorage;
using persistency::make_KvsStorage;
using persistency::PersistencyContainer;
using update_and_install::cleanUpPersistencyStorageInfo;

using ::testing::_;
using ::testing::An;
using ::testing::InSequence;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

class PersistencyApi_UT : public ::testing::Test
{
public:

protected:
    /// @brief Run once before first test case in suite.
    static void
    SetUpTestCase()
    {
        mockIVersionPersistencyPtr = new MockIVersionPersistency();
        mockPersistencyFileStoragePtr = new MockPersistencyFileStorage();
        mockPersistencyKvsStoragePtr = new MockPersistencyKvsStorage();
        mockPersistencyCallbackPtr = new MockPersistencyCallback();
        mockPersistencyContainerPtr = new MockPersistencyContainer();
        mockPersistencyPtr = new MockPersistency();
        mockPersistencyHelper = new MockPersistencyHelper();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
    }

    /// @brief Run once after last test case in suite.
    static void
    TearDownTestCase()
    {
        mockConfigKeyValueStoragePtr.reset();
        mockConfigFileStoragePtr.reset();
        delete mockPersistencyHelper;
        delete mockIVersionPersistencyPtr;
        delete mockPersistencyKvsStoragePtr;
        delete mockPersistencyFileStoragePtr;
        delete mockPersistencyCallbackPtr;
        delete mockPersistencyContainerPtr;
        delete mockPersistencyPtr;
    }

    /// @brief Run once after each test case in suite.
    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClear(mockIVersionPersistencyPtr));
        ASSERT_TRUE(Mock::VerifyAndClear(mockPersistencyKvsStoragePtr));
        ASSERT_TRUE(Mock::VerifyAndClear(mockPersistencyFileStoragePtr));
        ASSERT_TRUE(Mock::VerifyAndClear(mockPersistencyCallbackPtr));
        ASSERT_TRUE(Mock::VerifyAndClear(mockPersistencyContainerPtr));
        ASSERT_TRUE(Mock::VerifyAndClear(mockPersistencyPtr));
        ASSERT_TRUE(Mock::VerifyAndClear(mockConfigFileStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClear(mockConfigKeyValueStoragePtr.get()));
    }

    static void
    callback(const ara::core::InstanceSpecifier&, ara::core::String)
    { }

    static void
    callbackRecovery(const ara::core::InstanceSpecifier&,
                     ara::per::RecoveryReportKind,
                     ara::core::Vector<ara::core::String>,
                     ara::core::Vector<uint8_t>) noexcept
    { }

    const InstanceSpecifier iSpecLongKvs[3] = { InstanceSpecifier("proc/kvs0"),
                                                InstanceSpecifier("proc/kvs1"),
                                                InstanceSpecifier("proc/kvs2") };
    const InstanceSpecifier iSpecLongFs[3] = { InstanceSpecifier("proc/fs0"),
                                               InstanceSpecifier("proc/fs1"),
                                               InstanceSpecifier("proc/fs2") };
};

/// @brief checks opmode operator
TEST_F(PersistencyApi_UT, opmode_operator)
{
    ara::per::OpenMode left = ara::per::OpenMode::kAtTheBeginning;
    ara::per::OpenMode right = ara::per::OpenMode::kAtTheEnd;
    ara::per::OpenMode check = right |= left;
    EXPECT_EQ(check, left |= right);
    left = ara::per::OpenMode::kAtTheBeginning;
    right = ara::per::OpenMode::kAtTheEnd;
    check = left;
    check |= right;
    EXPECT_EQ(right, check & right);
    EXPECT_EQ(left, check & left);
}

/// @brief checks if RegisterRecoveryReportCallback works as expected
TEST_F(PersistencyApi_UT, RegisterRecoveryReportCallback)
{
    EXPECT_CALL(*mockPersistencyCallbackPtr, RegisterRecoveryReportCallback(_)).Times(1);
    ara::per::RegisterRecoveryReportCallback(callbackRecovery);
}

/// @brief checks if RegisterApplicationDataUpdateCallback works as expected
TEST_F(PersistencyApi_UT, RegisterApplicationDataUpdateCallback)
{
    EXPECT_CALL(*mockPersistencyCallbackPtr, RegisterApplicationDataUpdateCallback(_)).Times(1);
    ara::per::RegisterApplicationDataUpdateCallback(callback);
}

/// @brief Verify that UpdatePersistency() aborts if ara::per is not initialized
TEST_F(PersistencyApi_UT, updatePersistencyAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::UpdatePersistency();
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief RegisterApplicationDataUpdateCallback called, but "loadConfig" fails
TEST_F(PersistencyApi_UT, updatePersistencyLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));
    auto result = ara::per::UpdatePersistency();

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, updatePersistencyMapsEmptySaveVersionFails)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::UpdatePersistency();

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, updatePersistencyKvsLockFails)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;
    config::KeyValueStorage kvsConfig { utils::mocked };

    // Setup
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[2].ToString()] = make_KvsStorage(kvsConfig);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(PersistencyKvsStorage::ELockRequestType::normal))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(1);

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(PersistencyApi_UT, updatePersistencyFsLockFails)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;
    config::FileStorage fsConfig { utils::mocked };
    config::KeyValueStorage kvsConfig { utils::mocked };

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(fsConfig);
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[2].ToString()] = make_KvsStorage(kvsConfig);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(PersistencyKvsStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, acquireLock(PersistencyFileStorage::ELockRequestType::normal))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(3);
    EXPECT_CALL(*mockPersistencyFileStoragePtr, releaseLock()).Times(1);

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(PersistencyApi_UT, updatePersistencyKvsUpdateFails)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;
    config::KeyValueStorage kvsConfig { utils::mocked };

    // Setup
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[2].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(kvsConfig);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(PersistencyKvsStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update())
        .WillOnce(Return(Result<void>::FromValue()))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(3);

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, updatePersistencyFsUpdateFails)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;
    config::FileStorage fsConfig { utils::mocked };

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(fsConfig);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, acquireLock(PersistencyFileStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update())
        .WillOnce(Return(Result<void>::FromValue()))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, releaseLock()).Times(3);

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, updatePersistency)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;
    config::FileStorage fsConfig { utils::mocked };
    config::KeyValueStorage kvsConfig { utils::mocked };

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(fsConfig);
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(kvsConfig);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(PersistencyKvsStorage::ELockRequestType::normal))
        .Times(2)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, acquireLock(PersistencyFileStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update()).Times(2).WillRepeatedly(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update()).Times(3).WillRepeatedly(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(2);
    EXPECT_CALL(*mockPersistencyFileStoragePtr, releaseLock()).Times(3);
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    EXPECT_TRUE(result) << "Error: " << result.Error();
}

TEST_F(PersistencyApi_UT, updatePersistency_cleanUpPersistencyStorageInfo_failed)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;
    config::FileStorage fsConfig { utils::mocked };
    config::KeyValueStorage kvsConfig { utils::mocked };

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(fsConfig);
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(kvsConfig);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(PersistencyKvsStorage::ELockRequestType::normal))
        .Times(2)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, acquireLock(IPersistencyFileStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update()).Times(2).WillRepeatedly(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update()).Times(3).WillRepeatedly(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(2);
    EXPECT_CALL(*mockPersistencyFileStoragePtr, releaseLock()).Times(3);

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    EXPECT_FALSE(result);
}

/// @brief Verify that ResetPersistency() aborts if ara::per is not initialized
TEST_F(PersistencyApi_UT, resetPersistencyAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::ResetPersistency();
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief resetPersistency, loadConfig fails
TEST_F(PersistencyApi_UT, resetPersistencyloadConfigFails)
{
    InSequence seq;  // Enforce check of order of EXPECT_CALL

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));

    // Call
    auto result = ara::per::ResetPersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, resetPersistencyMapsEmpty)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Enforce ordering
    InSequence seq;

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, unloadConfig()).Times(1);

    // Call
    auto result = ara::per::ResetPersistency();

    // Check
    EXPECT_TRUE(result) << "Error: " << result.Error();
}

TEST_F(PersistencyApi_UT, resetPersistencyKvsLockFails)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;
    config::KeyValueStorage kvsConfig { utils::mocked };

    // Setup
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[2].ToString()] = make_KvsStorage(kvsConfig);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Enforce ordering
    InSequence seq;

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(PersistencyKvsStorage::ELockRequestType::normal))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(1);

    // Call
    auto result = ara::per::ResetPersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(PersistencyApi_UT, resetPersistencyFsLockFails)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;
    config::FileStorage fsConfig { utils::mocked };
    config::KeyValueStorage kvsConfig { utils::mocked };

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(fsConfig);
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[2].ToString()] = make_KvsStorage(kvsConfig);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Enforce ordering
    InSequence seq;

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(PersistencyKvsStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, acquireLock(PersistencyFileStorage::ELockRequestType::normal))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(3);
    EXPECT_CALL(*mockPersistencyFileStoragePtr, releaseLock()).Times(1);

    // Call
    auto result = ara::per::ResetPersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(PersistencyApi_UT, resetPersistencyKvsRemoveFails)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;
    config::KeyValueStorage kvsConfig { utils::mocked };

    // Setup
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[2].ToString()] = make_KvsStorage(kvsConfig);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Enforce ordering
    InSequence seq;

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(PersistencyKvsStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, remove())
        .WillOnce(Return(Result<void>::FromValue()))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyPtr, unloadConfig()).Times(1);

    // Call
    auto result = ara::per::ResetPersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, resetPersistencyFsRemoveFails)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;
    config::FileStorage fsConfig { utils::mocked };

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(fsConfig);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Enforce ordering

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, acquireLock(PersistencyFileStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, remove())
        .WillOnce(Return(Result<void>::FromValue()))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyPtr, unloadConfig()).Times(1);

    // Call
    auto result = ara::per::ResetPersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, resetPersistency)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;
    config::FileStorage fsConfig { utils::mocked };
    config::KeyValueStorage kvsConfig { utils::mocked };

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(fsConfig);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(fsConfig);
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(kvsConfig);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(kvsConfig);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Enforce ordering
    InSequence seq;

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(PersistencyKvsStorage::ELockRequestType::normal))
        .Times(2)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, acquireLock(PersistencyFileStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, remove()).Times(2).WillRepeatedly(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, remove()).Times(3).WillRepeatedly(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyPtr, unloadConfig()).Times(1);

    // Call
    auto result = ara::per::ResetPersistency();

    // Check
    EXPECT_TRUE(result) << "Error: " << result.Error();
}

/// @brief Verify that OpenFileStorage() aborts if ara::per is not initialized
TEST_F(PersistencyApi_UT, openFileStorageAborts)
{
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::OpenFileStorage(ara::core::InstanceSpecifier("key1"));
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief call openFileStorage, but loadConfig fails
TEST_F(PersistencyApi_UT, openFileStorageLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));
    auto result = ara::per::OpenFileStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief call openFileStorage, but GetFs fails
TEST_F(PersistencyApi_UT, openFileStorageGetFsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::OpenFileStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

/// @brief call openFileStorage, but Open fails
TEST_F(PersistencyApi_UT, openFileStorageOpenFails)
{
    // Objects
    config::FileStorage fsConfig { utils::mocked };
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(fsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, Open())
        .WillOnce(Return(Result<SharedHandle<FileStorage>>::FromError(PerErrc::kResourceBusy)));

    auto result = ara::per::OpenFileStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

/// @brief call openFileStorage with success
TEST_F(PersistencyApi_UT, openFileStorageSuccessful)
{
    // Objects
    config::FileStorage fsConfig { utils::mocked };
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(fsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, Open()).WillOnce(Return(Result<SharedHandle<FileStorage>>::FromValue()));

    auto result = ara::per::OpenFileStorage(ara::core::InstanceSpecifier("key1"));

    EXPECT_TRUE(result) << "Error: " << result.Error();
}

TEST_F(PersistencyApi_UT, recoverAllFilesAborts)
{
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::RecoverAllFiles(ara::core::InstanceSpecifier("key1"));
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief call recoverAllFiles, but loadConfig fails
TEST_F(PersistencyApi_UT, recoverAllFilesLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));
    auto result = ara::per::RecoverAllFiles(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, recoverAllFilesGetFsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::RecoverAllFiles(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

TEST_F(PersistencyApi_UT, recoverAllFilesRecoverFails)
{
    // Objects
    config::FileStorage fsConfig { utils::mocked };
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(fsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, recover()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::RecoverAllFiles(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, recoverAllFilesSuccessful)
{
    // Objects
    config::FileStorage fsConfig { utils::mocked };
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(fsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, recover()).WillOnce(Return(Result<void>::FromValue()));

    auto result = ara::per::RecoverAllFiles(ara::core::InstanceSpecifier("key1"));

    EXPECT_TRUE(result) << "Error: " << result.Error();
}

TEST_F(PersistencyApi_UT, resetAllFilesAbort)
{
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::ResetAllFiles(ara::core::InstanceSpecifier("key1"));
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief call resetAllFiles, but loadConfig fails
TEST_F(PersistencyApi_UT, resetAllFilesLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));
    auto result = ara::per::ResetAllFiles(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, resetAllFilesGetFsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto fsInstSpec = ara::core::InstanceSpecifier("key1");
    auto result = ara::per::ResetAllFiles(fsInstSpec);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

TEST_F(PersistencyApi_UT, resetAllFilesResetFails)
{
    // Objects
    config::FileStorage fsConfig { utils::mocked };
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(fsConfig);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, reset()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::ResetAllFiles(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, resetAllFilesSuccessful)
{
    // Objects
    config::FileStorage fsConfig { utils::mocked };
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(fsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, reset()).WillOnce(Return(Result<void>::FromValue()));

    auto result = ara::per::ResetAllFiles(ara::core::InstanceSpecifier("key1"));

    EXPECT_TRUE(result) << "Error: " << result.Error();
}

/// @brief call GetCurrentFileStorageSize, but loadConfig fails
TEST_F(PersistencyApi_UT, GetCurrentFileStorageSizeLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::GetCurrentFileStorageSize(ara::core::InstanceSpecifier { "doesntmatter" });

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief GetCurrentFileStorageSize getFs fails
TEST_F(PersistencyApi_UT, GetCurrentFileStorageSizeGetFsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(false)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::GetCurrentFileStorageSize(ara::core::InstanceSpecifier { "doesntmatter" });

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kStorageNotFound, result.Error());
}

/// @brief GetCurrentFileStorageSize storage directory not found
TEST_F(PersistencyApi_UT, GetCurrentFileStorageSizeStorageDirectoryNotFound)
{
    // Objects
    config::FileStorage fsConfig { utils::mocked };
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(fsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(false)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, getCurrentStorageSize())
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kFileNotFound)));

    auto result = ara::per::GetCurrentFileStorageSize(ara::core::InstanceSpecifier { "doesntmatter" });

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 0U);
}

/// @brief GetCurrentFileStorageSize getFs success
TEST_F(PersistencyApi_UT, GetCurrentFileStorageSizeGetFsSuccess)
{
    // Objects
    config::FileStorage fsConfig { utils::mocked };
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(fsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(false)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, getCurrentStorageSize())
        .WillOnce(Return(Result<uint64_t>::FromValue(4711U)));

    auto result = ara::per::GetCurrentFileStorageSize(ara::core::InstanceSpecifier { "doesntmatter" });

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 4711U);
}

/// @brief call openKeyValueStorage, but loadConfig fails
TEST_F(PersistencyApi_UT, openKeyValueStorageLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));
    auto result = ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, openKeyValueStorageGetKvsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

TEST_F(PersistencyApi_UT, openKeyValueStorageOpenFails)
{
    // Objects
    config::KeyValueStorage kvsConfig { utils::mocked };
    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(kvsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, Open())
        .WillOnce(Return(Result<SharedHandle<KeyValueStorage>>::FromError(PerErrc::kResourceBusy)));

    auto result = ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(PersistencyApi_UT, openKeyValueStorageSuccessful)
{
    // Objects
    config::KeyValueStorage kvsConfig { utils::mocked };
    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(kvsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, Open()).WillOnce(Return(Result<SharedHandle<KeyValueStorage>>::FromValue()));

    auto result = ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier("key1"));

    EXPECT_TRUE(result) << "Error: " << result.Error();
}

/// @brief Verify that RecoverKeyValueStorage aborts if persistency not initialized
TEST_F(PersistencyApi_UT, RecoverKeyValueStorageAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::RecoverKeyValueStorage(ara::core::InstanceSpecifier { "instance_specifier" });
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief call RecoverKeyValueStorage, but loadConfig fails
TEST_F(PersistencyApi_UT, RecoverKeyValueStorageLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));
    auto result = ara::per::RecoverKeyValueStorage(ara::core::InstanceSpecifier { "doesntmatter" });

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief ResetKeyValueStorage test for getKvs fail
/// return kStorageNotFound
TEST_F(PersistencyApi_UT, RecoverKeyValueStorageGetKvsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto fsInstSpec = ara::core::InstanceSpecifier("key1");
    auto result = ara::per::RecoverKeyValueStorage(fsInstSpec);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

/// @brief RecoverKeyValueStorage test for reset fail
/// return kExtInternal
TEST_F(PersistencyApi_UT, RecoverKeyValueStorageRecoverFails)
{
    // Objects
    config::KeyValueStorage kvsConfig { utils::mocked };
    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(kvsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, recover()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::RecoverKeyValueStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief RecoverKeyValueStorage success test
TEST_F(PersistencyApi_UT, RecoverKeyValueStorageSuccessful)
{
    // Objects
    config::KeyValueStorage kvsConfig { utils::mocked };
    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(kvsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, recover()).WillOnce(Return(Result<void>::FromValue()));

    auto result = ara::per::RecoverKeyValueStorage(ara::core::InstanceSpecifier("key1"));

    EXPECT_TRUE(result) << "Error: " << result.Error();
}

/// @brief ResetKeyValueStorage test for loadConfig fail
/// return kExtInternal
TEST_F(PersistencyApi_UT, ResetKeyValueStorageLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));
    auto result = ara::per::ResetKeyValueStorage(ara::core::InstanceSpecifier { "doesntmatter" });

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief ResetKeyValueStorage test for getKvs fail
/// return kStorageNotFound
TEST_F(PersistencyApi_UT, ResetKeyValueStorageGetKvsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto fsInstSpec = ara::core::InstanceSpecifier("key1");
    auto result = ara::per::ResetKeyValueStorage(fsInstSpec);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

/// @brief ResetKeyValueStorage test for reset fail
/// return kExtInternal
TEST_F(PersistencyApi_UT, ResetKeyValueStorageResetFails)
{
    // Objects
    config::KeyValueStorage kvsConfig { utils::mocked };
    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(kvsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, reset()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::ResetKeyValueStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief ResetKeyValueStorage success test
TEST_F(PersistencyApi_UT, ResetKeyValueStorageSuccessful)
{
    // Objects
    config::KeyValueStorage kvsConfig { utils::mocked };
    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(kvsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, reset()).WillOnce(Return(Result<void>::FromValue()));

    auto result = ara::per::ResetKeyValueStorage(ara::core::InstanceSpecifier("key1"));

    EXPECT_TRUE(result) << "Error: " << result.Error();
}

/// @brief call GetCurrentKeyValueStorageSize, but isInitialized fails
TEST_F(PersistencyApi_UT, GetCurrentKeyValueStorageSizeAborts)
{
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::GetCurrentKeyValueStorageSize(ara::core::InstanceSpecifier { "doesntmatter" });
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief call GetCurrentKeyValueStorageSize, but loadConfig fails
TEST_F(PersistencyApi_UT, GetCurrentKeyValueStorageSizeLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::GetCurrentKeyValueStorageSize(ara::core::InstanceSpecifier { "doesntmatter" });

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief GetCurrentKeyValueStorageSize getKvs fails
TEST_F(PersistencyApi_UT, GetCurrentKeyValueStorageSizeGetKvsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(false)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::GetCurrentKeyValueStorageSize(ara::core::InstanceSpecifier { "doesntmatter" });

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kStorageNotFound, result.Error());
}

/// @brief GetCurrentKeyValueStorageSize storage directory not found
TEST_F(PersistencyApi_UT, GetCurrentKeyValueStorageSizeStorageDirectoryNotFound)
{
    // Objects
    config::KeyValueStorage kvsConfig { utils::mocked };
    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(kvsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(false)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, getCurrentStorageSize())
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kFileNotFound)));

    auto result = ara::per::GetCurrentKeyValueStorageSize(ara::core::InstanceSpecifier { "doesntmatter" });

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 0U);
}

/// @brief GetCurrentKeyValueStorageSize success
TEST_F(PersistencyApi_UT, GetCurrentKeyValueStorageSizeGetKvsSuccess)
{
    // Objects
    config::KeyValueStorage kvsConfig { utils::mocked };
    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(kvsConfig);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig(_)).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, getCurrentStorageSize()).WillOnce(Return(Result<uint64_t>::FromValue(4711U)));
    auto result = ara::per::GetCurrentKeyValueStorageSize(ara::core::InstanceSpecifier { "doesntmatter" });

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 4711U);
}

/// @brief Verify that GetCurrentFileStorageSize aborts if ara::per is not initialized
TEST_F(PersistencyApi_UT, GetCurrentFileStorageSizeAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::GetCurrentFileStorageSize(ara::core::InstanceSpecifier { "instance_specifier" });
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that OpenKeyValueStorage aborts if ara::per is not initialized
TEST_F(PersistencyApi_UT, openKeyValueStorageAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier { "instance_specifier" });
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that ResetKeyValueStorage aborts if ara::per is not initialized
TEST_F(PersistencyApi_UT, ResetKeyValueStorageAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::ResetKeyValueStorage(ara::core::InstanceSpecifier { "instance_specifier" });
    };
    EXPECT_DEATH(operation(), ".*");
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
