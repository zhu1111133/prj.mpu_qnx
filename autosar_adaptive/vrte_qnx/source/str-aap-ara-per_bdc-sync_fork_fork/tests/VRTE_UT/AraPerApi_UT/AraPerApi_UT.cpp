/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// SUT
#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>
#include <ara/per/recovery.h>
#include <ara/per/update.h>

// mocks
#include "tests/mocks/ara/per/mock_persistency_callback.h"
#include "tests/mocks/config/mock_config_config.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/key_value_storage/mock_kvs_impl.h"
#include "tests/mocks/persistency/mock_iversion_persistency.h"
#include "tests/mocks/persistency/mock_persistency.h"
#include "tests/mocks/persistency/mock_persistency_container.h"
#include "tests/mocks/persistency/mock_persistency_file_storage.h"
#include "tests/mocks/persistency/mock_persistency_helper.h"
#include "tests/mocks/persistency/mock_persistency_keyvalue_storage.h"
#include "tests/mocks/resource_management/mock_size_observer.h"

#include "tests/mocks/mock_logging.h"

using ara::per::PerErrc;
using persistency::cleanUpPersistencyStorageInfo;
using persistency::make_FileStorage;
using persistency::make_KvsStorage;
using persistency::PersistencyContainer;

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
    SetUpTestSuite()
    {
        mockIVersionPersistencyPtr = new MockIVersionPersistency();
        mockPersistencyFileStoragePtr = new MockPersistencyFileStorage();
        mockPersistencyKvsStoragePtr = new MockPersistencyKvsStorage();
        mockPersistencyCallbackPtr = new MockPersistencyCallback();
        mockPersistencyContainerPtr = new MockPersistencyContainer();
        mockPersistencyPtr = new MockPersistency();
        mockPersistencyHelper = new MockPersistencyHelper();
        mockConfigConfigPtr = std::make_unique<MockConfigConfig>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
    }

    /// @brief Run once after last test case in suite.
    static void
    TearDownTestSuite()
    {
        mockConfigConfigPtr.reset();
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
        EXPECT_TRUE(Mock::VerifyAndClear(mockIVersionPersistencyPtr));
        EXPECT_TRUE(Mock::VerifyAndClear(mockPersistencyKvsStoragePtr));
        EXPECT_TRUE(Mock::VerifyAndClear(mockPersistencyFileStoragePtr));
        EXPECT_TRUE(Mock::VerifyAndClear(mockPersistencyCallbackPtr));
        EXPECT_TRUE(Mock::VerifyAndClear(mockPersistencyContainerPtr));
        EXPECT_TRUE(Mock::VerifyAndClear(mockPersistencyPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockConfigConfigPtr.get()));
        EXPECT_TRUE(Mock::VerifyAndClear(mockConfigFileStoragePtr.get()));
        EXPECT_TRUE(Mock::VerifyAndClear(mockConfigKeyValueStoragePtr.get()));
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

    config::FileStorage mockedFileStorage { utils::mocked };
    config::KeyValueStorage mockedKeyValueStorage { utils::mocked };

    const ara::core::InstanceSpecifier dummySpecifier = InstanceSpecifier("key1");
    const InstanceSpecifier iSpecLongKvs[3] = { InstanceSpecifier("proc/kvs0"),
                                                InstanceSpecifier("proc/kvs1"),
                                                InstanceSpecifier("proc/kvs2") };
    const InstanceSpecifier iSpecLongFs[3] = { InstanceSpecifier("proc/fs0"),
                                               InstanceSpecifier("proc/fs1"),
                                               InstanceSpecifier("proc/fs2") };
};

namespace per_api_ut
{

/// @brief A collection of unit tests for functions in the ara::per scope
///
/// @page PersistencyAPIUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PersistencyAPI
///      :id: TS_UT_PER_API
///      :status: accepted
///      :tags: test_equi_class, test_interface
///
///  **Test Goal**
///
///  Tests the following functions
///
///  * OpenMode `|=` operator
///  * RegisterRecoveryReportCallback
///  * RegisterApplicationDataUpdateCallback
///
///  **Test Details**
///
///  No additional environment setup.
///
/// @endverbatim
/// @}

/// @brief checks if the OpenMode operator works as expected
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

}  //namespace per_api_ut

namespace update_persistency_ut
{
/// @page UpdatePersistencyUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UpdatePersistency
///      :id: TS_UT_UPDATE_PER
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The UpdatePersistency function is tested.
///
///  **Test Details**
///
///  Positive test case checks the correct return is given with multiple FileStorages and KVS's.
///  Negative test cases check that the correct error result is returned when:
///
///  * Abort is called if per is not initialized.
///  * loadConfig fails.
///  * No per elements are defined.
///  * Either the KVS or FileStorage lock is not obtained.
///  * Either a KVS or FileStorage update metod fails.
///  * installStorages fails.
///  * cleanUpPersistencyStorageInfo fails.
///
/// @endverbatim
/// @}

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

/// @brief UpdatePersistency called, but "loadConfig" fails
TEST_F(PersistencyApi_UT, updatePersistencyLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));
    auto result = ara::per::UpdatePersistency();

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief UpdatePersistency called, but "installAllStorages" fails
TEST_F(PersistencyApi_UT, updatePersistencyInstallAllStoragesFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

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
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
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

    // Setup
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[2].ToString()] = make_KvsStorage(mockedKeyValueStorage);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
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

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(mockedFileStorage);
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[2].ToString()] = make_KvsStorage(mockedKeyValueStorage);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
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

    // Setup
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[2].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(mockedKeyValueStorage);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(PersistencyKvsStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, isInstalled()).Times(2).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update(_))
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

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(mockedFileStorage);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, acquireLock(PersistencyFileStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, isInstalled()).Times(2).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update(_))
        .WillOnce(Return(Result<void>::FromValue()))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, releaseLock()).Times(3);

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, updatePersistency_succeedsWithStorages)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(mockedFileStorage);
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(mockedKeyValueStorage);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(PersistencyKvsStorage::ELockRequestType::normal))
        .Times(2)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, acquireLock(PersistencyFileStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, isInstalled()).Times(2).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update(_)).Times(2).WillRepeatedly(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, isInstalled()).Times(3).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update(_)).Times(3).WillRepeatedly(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(2);
    EXPECT_CALL(*mockPersistencyFileStoragePtr, releaseLock()).Times(3);
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    EXPECT_TRUE(result) << "Error: " << result.Error();
}

TEST_F(PersistencyApi_UT, updatePersistency_succeedsWithPreInstalledStorages)
{
    // Objects
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(mockedFileStorage);
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(mockedKeyValueStorage);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(PersistencyKvsStorage::ELockRequestType::normal))
        .Times(2)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, acquireLock(PersistencyFileStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, isInstalled()).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, isInstalled()).Times(3).WillRepeatedly(Return(true));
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

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(mockedFileStorage);
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(mockedKeyValueStorage);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(PersistencyKvsStorage::ELockRequestType::normal))
        .Times(2)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, acquireLock(IPersistencyFileStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, isInstalled()).Times(2).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update(_)).Times(2).WillRepeatedly(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, isInstalled()).Times(3).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update(_)).Times(3).WillRepeatedly(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(2);
    EXPECT_CALL(*mockPersistencyFileStoragePtr, releaseLock()).Times(3);

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    EXPECT_FALSE(result);
}

}  // namespace update_persistency_ut

namespace reset_persistency_ut
{
/// @page ResetPersistencyUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ResetPersistency
///      :id: TS_UT_RESET_PER
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The ResetPersistency function is tested.
///
///  **Test Details**
///
///  Positive test case checks the correct return is given with multiple FileStorages and KVS's.
///  Negative test cases check that the correct error result is returned when:
///
///  * Abort is called if per is not initialized.
///  * loadConfig fails.
///  * No per elements are defined.
///  * Either the KVS or FileStorage lock is not obtained.
///  * installStorages fails.
///  * Calling an elements reset method fails.
///
/// @endverbatim
/// @}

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
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));

    // Call
    auto result = ara::per::ResetPersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief resetPersistency, installAllStorages fails
TEST_F(PersistencyApi_UT, resetPersistencyInstallAllStoragesFails)
{
    InSequence seq;  // Enforce check of order of EXPECT_CALL

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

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
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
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

    // Setup
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[2].ToString()] = make_KvsStorage(mockedKeyValueStorage);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Enforce ordering
    InSequence seq;

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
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

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(mockedFileStorage);
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[2].ToString()] = make_KvsStorage(mockedKeyValueStorage);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Enforce ordering
    InSequence seq;

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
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

    // Setup
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[2].ToString()] = make_KvsStorage(mockedKeyValueStorage);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Enforce ordering
    InSequence seq;

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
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

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(mockedFileStorage);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Enforce ordering

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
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

    // Setup
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[1].ToString()] = make_FileStorage(mockedFileStorage);
    fsMap[iSpecLongFs[2].ToString()] = make_FileStorage(mockedFileStorage);
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    kvsMap[iSpecLongKvs[1].ToString()] = make_KvsStorage(mockedKeyValueStorage);

    // Defaults
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Enforce ordering
    InSequence seq;

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));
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

}  // namespace reset_persistency_ut

namespace open_file_storage_ut
{
/// @page OpenFileStorageUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: OpenFileStorage
///      :id: TS_UT_OPEN_FS
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The OpenFileStorage function is tested.
///
///  **Test Details**
///
///  Positive test case checks correct return is given.
///  Negative test cases check that the correct error result is returned when:
///
///  * Abort is called if per is not initialized.
///  * loadConfig fails.
///  * installStorage fails.
///  * Cannot find the given FS.
///  * Calling an elements open method fails.
///
/// @endverbatim
/// @}

TEST_F(PersistencyApi_UT, openFileStorageAborts)
{
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::OpenFileStorage(dummySpecifier);
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief call openFileStorage, but loadConfig fails
TEST_F(PersistencyApi_UT, openFileStorageLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::OpenFileStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief call openFileStorage, but installStorage fails
TEST_F(PersistencyApi_UT, openFileStorageInstallStorageFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::OpenFileStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief call openFileStorage, but GetFs fails
TEST_F(PersistencyApi_UT, openFileStorageGetFsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::OpenFileStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

/// @brief call openFileStorage, but Open fails
TEST_F(PersistencyApi_UT, openFileStorageOpenFails)
{
    // Objects
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, Open())
        .WillOnce(Return(Result<SharedHandle<FileStorage>>::FromError(PerErrc::kResourceBusy)));

    auto result = ara::per::OpenFileStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

/// @brief call openFileStorage with success
TEST_F(PersistencyApi_UT, openFileStorageSuccessful)
{
    // Objects
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, Open()).WillOnce(Return(Result<SharedHandle<FileStorage>>::FromValue()));

    auto result = ara::per::OpenFileStorage(dummySpecifier);

    EXPECT_TRUE(result) << "Error: " << result.Error();
}

}  // namespace open_file_storage_ut

namespace recover_all_files_ut
{
/// @page RecoverAllFilesUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ResetAllFiles
///      :id: TS_UT_RECOVER_ALL_FILES
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The RecoverAllFiles function is tested.
///
///  **Test Details**
///
///  Positive test case checks correct return is given.
///  Negative test cases check that the correct error result is returned when:
///
///  * Abort is called if per is not initialized.
///  * loadConfig fails.
///  * installStorage fails.
///  * Cannot find the given FS.
///  * Calling an elements recover method fails.
///
/// @endverbatim
/// @}

TEST_F(PersistencyApi_UT, recoverAllFilesAborts)
{
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::RecoverAllFiles(dummySpecifier);
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief call recoverAllFiles, but config.fileStorage() fails
TEST_F(PersistencyApi_UT, recoverAllFilesConfigFileStorageFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(dummySpecifier)).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));

    auto result = ara::per::RecoverAllFiles(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

/// @brief call recoverAllFiles, but loadConfig fails
TEST_F(PersistencyApi_UT, recoverAllFilesLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(dummySpecifier)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::RecoverAllFiles(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief call recoverAllFiles, but installStorage fails
TEST_F(PersistencyApi_UT, recoverAllFilesInstallStorageFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(dummySpecifier)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::RecoverAllFiles(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, recoverAllFilesGetFsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(dummySpecifier)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::RecoverAllFiles(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

TEST_F(PersistencyApi_UT, recoverAllFilesRecoverFails)
{
    // Objects
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(dummySpecifier)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, recover()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::RecoverAllFiles(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, recoverAllFilesSuccessful)
{
    // Objects
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(dummySpecifier)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, recover()).WillOnce(Return(Result<void>::FromValue()));

    auto result = ara::per::RecoverAllFiles(dummySpecifier);

    EXPECT_TRUE(result) << "Error: " << result.Error();
}

}  // namespace recover_all_files_ut

namespace reset_all_files_ut
{

/// @page ResetAllFilesUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ResetAllFiles
///      :id: TS_UT_RESET_ALL_FILES
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The ResetAllFiles function is tested.
///
///  **Test Details**
///
///  Positive test case checks correct return is given.
///  Negative test cases check that the correct error result is returned when:
///
///  * Abort is called if per is not initialized.
///  * loadConfig fails.
///  * installStorage fails.
///  * Cannot find the given FS.
///  * Calling an elements reset method fails.
///
/// @endverbatim
/// @}

TEST_F(PersistencyApi_UT, resetAllFilesAbort)
{
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::ResetAllFiles(dummySpecifier);
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief call resetAllFiles, but config.fileStorage fails
TEST_F(PersistencyApi_UT, resetAllFilesConfigFileStorageFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(dummySpecifier)).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));

    auto result = ara::per::ResetAllFiles(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

/// @brief call resetAllFiles, but loadConfig fails
TEST_F(PersistencyApi_UT, resetAllFilesLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(dummySpecifier)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::ResetAllFiles(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief call resetAllFiles, but installStorage fails
TEST_F(PersistencyApi_UT, resetAllFilesInstallStorageFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(dummySpecifier)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::ResetAllFiles(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, resetAllFilesGetFsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(dummySpecifier)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto fsInstSpec = dummySpecifier;
    auto result = ara::per::ResetAllFiles(fsInstSpec);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

TEST_F(PersistencyApi_UT, resetAllFilesResetFails)
{
    // Objects
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(dummySpecifier)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, reset()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::ResetAllFiles(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, resetAllFilesSuccessful)
{
    // Objects
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(dummySpecifier)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, reset()).WillOnce(Return(Result<void>::FromValue()));

    auto result = ara::per::ResetAllFiles(dummySpecifier);

    EXPECT_TRUE(result) << "Error: " << result.Error();
}

}  // namespace reset_all_files_ut

namespace get_current_file_storage_size_ut
{
/// @page GetCurrentFileStorageSizeUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: GetCurrentFileStorageSize
///      :id: TS_UT_GET_CURRENT_FILE_STORAGE_SIZE
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The GetCurrentFileStorageSize function is tested.
///
///  **Test Details**
///
///  Positive test case checks correct return is given.
///  Negative test cases check that the correct error result is returned when:
///
///  * loadConfig fails.
///  * Cannot find the given FS directory.
///  * Cannot find the given FS.
///
/// @endverbatim
/// @}

/// @brief call GetCurrentFileStorageSize, but loadConfig fails
TEST_F(PersistencyApi_UT, GetCurrentFileStorageSizeLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::GetCurrentFileStorageSize(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief GetCurrentFileStorageSize getFs fails
TEST_F(PersistencyApi_UT, GetCurrentFileStorageSizeGetFsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::GetCurrentFileStorageSize(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kStorageNotFound, result.Error());
}

/// @brief GetCurrentFileStorageSize storage directory not found
TEST_F(PersistencyApi_UT, GetCurrentFileStorageSizeStorageDirectoryNotFound)
{
    // Objects
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, getCurrentStorageSize())
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kFileNotFound)));

    auto result = ara::per::GetCurrentFileStorageSize(dummySpecifier);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 0U);
}

/// @brief GetCurrentFileStorageSize getFs success
TEST_F(PersistencyApi_UT, GetCurrentFileStorageSizeGetFsSuccess)
{
    // Objects
    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, getCurrentStorageSize())
        .WillOnce(Return(Result<uint64_t>::FromValue(4711U)));

    auto result = ara::per::GetCurrentFileStorageSize(dummySpecifier);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 4711U);
}

}  // namespace get_current_file_storage_size_ut

namespace open_key_value_storage_ut
{
/// @page OpenKeyValueStorageUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: OpenKeyValueStorage
///      :id: TS_UT_OPEN_KVS
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The OpenKeyValueStorage function is tested.
///
///  **Test Details**
///
///  Positive test case checks correct return is given.
///  Negative test cases check that the correct error result is returned when:
///
///  * Abort is called if per is not initialized.
///  * loadConfig fails.
///  * installStorage fails.
///  * Cannot find the given KVS.
///  * Calling elements open method fails.
///
/// @endverbatim
/// @}

/// @brief call openKeyValueStorage, but loadConfig fails
TEST_F(PersistencyApi_UT, openKeyValueStorageLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::OpenKeyValueStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief call openKeyValueStorage, but installStorage fails
TEST_F(PersistencyApi_UT, openKeyValueStorageInstallStorageFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue()));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::OpenKeyValueStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(PersistencyApi_UT, openKeyValueStorageGetKvsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::OpenKeyValueStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

TEST_F(PersistencyApi_UT, openKeyValueStorageOpenFails)
{
    // Objects

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, Open())
        .WillOnce(Return(Result<SharedHandle<KeyValueStorage>>::FromError(PerErrc::kResourceBusy)));

    auto result = ara::per::OpenKeyValueStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(PersistencyApi_UT, openKeyValueStorageSuccessful)
{
    // Objects

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, Open()).WillOnce(Return(Result<SharedHandle<KeyValueStorage>>::FromValue()));

    auto result = ara::per::OpenKeyValueStorage(dummySpecifier);

    EXPECT_TRUE(result) << "Error: " << result.Error();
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

}  // namespace open_key_value_storage_ut

namespace recover_key_value_storage_ut
{
/// @page RecoverKeyValueStorageUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: RecoverKeyValueStorage
///      :id: TS_UT_RECOVER_KVS
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The RecoverKeyValueStorage function is tested.
///
///  **Test Details**
///
///  Positive test case checks correct return is given.
///  Negative test cases check that the correct error result is returned when:
///
///  * Abort is called if per is not initialized.
///  * loadConfig fails.
///  * loadConfig.KeyValueStorage fails.
///  * installStorage fails.
///  * Cannot find the given KVS.
///  * Calling elements recover method fails.
///
/// @endverbatim
/// @}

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

/// @brief call RecoverKeyValueStorage, but config.keyValueStorage fails
TEST_F(PersistencyApi_UT, RecoverKeyValueStorageConfigKeyValueStorageFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(dummySpecifier)).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));

    auto result = ara::per::RecoverKeyValueStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

/// @brief call RecoverKeyValueStorage, but loadConfig fails
TEST_F(PersistencyApi_UT, RecoverKeyValueStorageLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(dummySpecifier)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::RecoverKeyValueStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief call RecoverKeyValueStorage, but installStorage fails
TEST_F(PersistencyApi_UT, RecoverKeyValueStorageInstallStorageFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(dummySpecifier)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::RecoverKeyValueStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief RecoverKeyValueStorage test for getKvs fail
/// return kStorageNotFound
TEST_F(PersistencyApi_UT, RecoverKeyValueStorageGetKvsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(dummySpecifier)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::RecoverKeyValueStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

/// @brief RecoverKeyValueStorage test for reset fail
/// return kExtInternal
TEST_F(PersistencyApi_UT, RecoverKeyValueStorageRecoverFails)
{
    // Objects

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(dummySpecifier)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, recover()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::RecoverKeyValueStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief RecoverKeyValueStorage success test
TEST_F(PersistencyApi_UT, RecoverKeyValueStorageSuccessful)
{
    // Objects

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(dummySpecifier)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(An<const InstanceSpecifier&>(), _))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, recover()).WillOnce(Return(Result<void>::FromValue()));

    auto result = ara::per::RecoverKeyValueStorage(dummySpecifier);

    EXPECT_TRUE(result) << "Error: " << result.Error();
}

}  //namespace recover_key_value_storage_ut

namespace reset_key_value_storage_ut
{
/// @page ResetKeyValueStorageUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ResetKeyValueStorage
///      :id: TS_UT_RESET_KVS
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The ResetKeyValueStorage function is tested.
///
///  **Test Details**
///
///  Positive test case checks correct return is given.
///  Negative test cases check that the correct error result is returned when:
///
///  * Abort is called if per is not initialized.
///  * loadConfig fails.
///  * loadConfig.KeyValueStorage fails.
///  * installStorage fails.
///  * Cannot find the given KVS.
///  * Calling elements reset method fails.
///
/// @endverbatim
/// @}

/// @brief ResetKeyValueStorage test for config.KeyValueStorage fail
///
/// **Test Result**: KStorageNotFound
TEST_F(PersistencyApi_UT, ResetKeyValueStorageConfigKeyValueStorageFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(dummySpecifier)).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));

    auto result = ara::per::ResetKeyValueStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

/// @brief ResetKeyValueStorage test for loadConfig fail
///
/// **Test Result**:  kExtInternal
TEST_F(PersistencyApi_UT, ResetKeyValueStorageLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(dummySpecifier)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::ResetKeyValueStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief ResetKeyValueStorage test for getKvs fail
///
/// **Test Result**:  kStorageNotFound
TEST_F(PersistencyApi_UT, ResetKeyValueStorageGetKvsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(dummySpecifier)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::ResetKeyValueStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

/// @brief ResetKeyValueStorage test for reset fail
///
/// **Test Result**:  kExtInternal
TEST_F(PersistencyApi_UT, ResetKeyValueStorageResetFails)
{
    // Objects

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(dummySpecifier)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, reset()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::ResetKeyValueStorage(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief ResetKeyValueStorage success test
TEST_F(PersistencyApi_UT, ResetKeyValueStorageSuccessful)
{
    // Objects

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(dummySpecifier)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, reset()).WillOnce(Return(Result<void>::FromValue()));

    auto result = ara::per::ResetKeyValueStorage(dummySpecifier);

    EXPECT_TRUE(result) << "Error: " << result.Error();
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
}  // namespace reset_key_value_storage_ut

namespace remove_key_value_storage_cache_ut
{
/// @page RemoveKeyValueStorageCache
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: RemoveKeyValueStorageCache
///      :id: TS_UT_REMOVE_KVS_CACHE
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The RemoveKeyValueStorageCache function is tested.
///
///  **Test Details**
///
///  Positive test case checks correct return is given.
///  Negative test cases check that the correct error result is returned when:
///
///  * Cannot find the given KVS.
///
/// @endverbatim
/// @}

/// @brief RemoveKeyValueStorageCache getKvs fail test
TEST_F(PersistencyApi_UT, RemoveKeyValueStorageCacheGetKvsFails)
{
    // Objects
    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);
    config::KeyValueStorage kvsConfig { utils::mocked };
    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    auto kvsImpl = std::make_shared<key_value_storage::KvsImpl>(kvsConfig, sizeObserver);

    // Expectations
    EXPECT_CALL(*mockPersistencyPtr, isInitialized()).WillOnce(::testing::Return(true));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(dummySpecifier)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<std::shared_ptr<void>>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::RemoveKeyValueStorageCache(kvsImpl);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

/// @brief RemoveKeyValueStorageCache success test
TEST_F(PersistencyApi_UT, RemoveKeyValueStorageCacheSuccessful)
{
    // Objects
    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);
    config::KeyValueStorage kvsConfig { utils::mocked };
    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    auto kvsImpl = std::make_shared<key_value_storage::KvsImpl>(kvsConfig, sizeObserver);

    // Expectations
    EXPECT_CALL(*mockPersistencyPtr, isInitialized()).WillOnce(::testing::Return(true));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(dummySpecifier)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<std::shared_ptr<void>>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, removeStorageCache());

    auto result = ara::per::RemoveKeyValueStorageCache(kvsImpl);

    EXPECT_TRUE(result) << "Error: " << result.Error();
}

}  // namespace remove_key_value_storage_cache_ut

namespace get_current_key_value_storage_size_ut
{
/// @page GetCurrentKeyValueStorageSizeUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: GetCurrentKeyValueStorageSize
///      :id: TS_UT_GET_KVS_SIZE
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The GetCurrentKeyValueStorageSize function is tested.
///
///  **Test Details**
///
///  Positive test case checks correct return is given.
///  Negative test cases check that the correct error result is returned when:
///
///  * Abort is called if per is not initialized.
///  * loadConfig fails.
///  * Given KVS cannot be found.
///  * KVS directory cannot be found.
///  * Cannot find the given KVS.
///  * Calling elements getCurrentStorageSize method fails.
///
/// @endverbatim
/// @}

/// @brief call GetCurrentKeyValueStorageSize, but isInitialized fails
TEST_F(PersistencyApi_UT, GetCurrentKeyValueStorageSizeAborts)
{
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::GetCurrentKeyValueStorageSize(dummySpecifier);
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief call GetCurrentKeyValueStorageSize, but loadConfig fails
TEST_F(PersistencyApi_UT, GetCurrentKeyValueStorageSizeLoadConfigFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromError(PerErrc::kExtInternal)));

    auto result = ara::per::GetCurrentKeyValueStorageSize(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief GetCurrentKeyValueStorageSize getKvs fails
TEST_F(PersistencyApi_UT, GetCurrentKeyValueStorageSizeGetKvsFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::GetCurrentKeyValueStorageSize(dummySpecifier);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kStorageNotFound, result.Error());
}

/// @brief GetCurrentKeyValueStorageSize storage directory not found
TEST_F(PersistencyApi_UT, GetCurrentKeyValueStorageSizeStorageDirectoryNotFound)
{
    // Objects

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, getCurrentStorageSize())
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kFileNotFound)));

    auto result = ara::per::GetCurrentKeyValueStorageSize(dummySpecifier);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 0U);
}

/// @brief GetCurrentKeyValueStorageSize success
TEST_F(PersistencyApi_UT, GetCurrentKeyValueStorageSizeGetKvsSuccess)
{
    // Objects

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, getCurrentStorageSize()).WillOnce(Return(Result<uint64_t>::FromValue(4711U)));
    auto result = ara::per::GetCurrentKeyValueStorageSize(dummySpecifier);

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

}  // namespace get_current_key_value_storage_size_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
