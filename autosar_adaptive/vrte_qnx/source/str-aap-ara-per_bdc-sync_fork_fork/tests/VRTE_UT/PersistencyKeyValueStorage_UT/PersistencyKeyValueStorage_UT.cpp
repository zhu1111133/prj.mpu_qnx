/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// mocks
#include "tests/mocks/ara/per/mock_ara_per_global.h"
#include "tests/mocks/ara/per/mock_persistency_callback.h"
#include "tests/mocks/config/mock_config_data_element.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/key_value_storage/mock_kvs_impl.h"
#include "tests/mocks/persistency/mock_iversion_persistency.h"
#include "tests/mocks/persistency/mock_persistency_storage_info.h"
#include "tests/mocks/persistency/mock_version_checker.h"
#include "tests/mocks/pipeline/mock_pipe.h"
#include "tests/mocks/pipeline/mock_pipe_factory.h"
#include "tests/mocks/resource_management/mock_size_observer.h"
#include "tests/mocks/update_and_install/mock_update_strategy_interface.h"
#include "tests/mocks/update_and_install/mock_update_strategy_storage.h"
#include "tests/mocks/utils/mock_deserializer.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"

#include "tests/mocks/mock_logging.h"

// unit under test
#define private public
#define protected public
#include "persistency/persistency_keyvalue_storage.h"
#undef private
#undef protected

using ara::core::Result;
using ara::core::Vector;
using ara::per::PerErrc;

using persistency::EUpdateStrategy;
using persistency::IPersistencyStorage;
using persistency::make_KvsStorage;
using persistency::PersistencyKvsStorage;

using ::testing::_;
using ::testing::ByMove;
using ::testing::InSequence;
using ::testing::Invoke;
using ::testing::InvokeWithoutArgs;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using namespace resource_management;
using namespace std;

//
// Mocks
// - persistencyKeyValueStorageMap -> no mocking available
//

class PersistencyKeyValueStorage_UT : public ::testing::Test
{
protected:
    ara::core::StringView dummyUri { "dummyUri" };
    utils::pmr::String dummyUserDataPath { "dummyUri/user_data" };
    InstanceSpecifier dummySpecifier { InstanceSpecifier("dummy/specifier") };

    static void
    SetUpTestSuite()
    {
        mockGlobalFunctionsPtr = new MockGlobalFunctions();
        mockKvsImplPtr = new MockKvsImpl();
        mockPipeFactoryPtr = new MockPipeFactory();
        mockIVersionPersistencyPtr = new MockIVersionPersistency();
        mockUpdateKvsPtr = new MockUpdateStrategy();
        mockUpdateStoragePtr = new MockUpdateStrategyStorage();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockPersistencyCallbackPtr = new MockPersistencyCallback();
        mockPersistencyStorageInfoPtr = new MockPersistencyStorageInfo();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockSizeObserverPtr = new MockSizeObserver();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
        mockConfigDataElementPtr = std::make_unique<MockConfigDataElement>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
        mockConfigRedundancyHandlingMOutOfNPtr = std::make_unique<MockConfigRedundancyHandlingMOutOfN>();
    }

    static void
    TearDownTestSuite()
    {
        mockConfigDataElementPtr.reset();
        mockConfigKeyValueStoragePtr.reset();
        mockConfigRedundancyHandlingPtr.reset();
        mockConfigRedundancyHandlingMOutOfNPtr.reset();
        delete mockGlobalFunctionsPtr;
        delete mockKvsImplPtr;
        delete mockPipeFactoryPtr;
        delete mockUpdateKvsPtr;
        delete mockIVersionPersistencyPtr;
        delete mockUpdateStoragePtr;
        delete mockPerElementHelperPtr;
        delete mockPersistencyCallbackPtr;
        delete mockPersistencyStorageInfoPtr;
        delete mockFileSystemHelperPtr;
        delete mockSizeObserverPtr;
    }

    void
    SetUp() override
    { }

    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigDataElementPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingMOutOfNPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockGlobalFunctionsPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockKvsImplPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPipeFactoryPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockUpdateKvsPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockIVersionPersistencyPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockUpdateStoragePtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPerElementHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyCallbackPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyStorageInfoPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockSizeObserverPtr));
    }

    static void
    ExpectValidPersistencyKvsStorageConstruction() noexcept
    {
        EXPECT_CALL(*mockPipeFactoryPtr, createKvsPipe(_, _)).WillOnce(Return(ByMove(std::make_unique<MockCIPipe>())));
        EXPECT_CALL(*mockKvsImplPtr, valid()).WillOnce(Return(Result<void>::FromValue()));
        EXPECT_CALL(*mockKvsImplPtr, connectPipe(_)).WillOnce(Return(Result<void>::FromValue()));
    }
};

namespace pers_keyv_ut
{

/// @brief Unit Tests of the Persistency Key Value Storage class implementation
///
/// @page PersKeyVUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PersKeyV_UT
///      :id: TS_UT_PERSKEYV
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Persistency Key Value Storage Framework implementation together with its Functions are tested.
///
/// @endverbatim
/// @}
TEST_F(PersistencyKeyValueStorage_UT, constructorPipeFactoryFails)
{
    // Expectations
    EXPECT_CALL(*mockPipeFactoryPtr, createKvsPipe(_, _)).WillOnce(Return(ByMove(nullptr)));

    // Check
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    auto result = perKvs.valid();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, constructorMakeSizeObserverFails)
{
    // Expectations
    EXPECT_CALL(*mockPipeFactoryPtr, createKvsPipe(_, _)).WillOnce(Return(ByMove((std::make_unique<MockCIPipe>()))));

    // act
    makeSizeObserverWorks = false;
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    makeSizeObserverWorks = true;

    // Check
    auto result = perKvs.valid();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, constructorCreateKvsImplFails)
{
    // Expectations
    EXPECT_CALL(*mockPipeFactoryPtr, createKvsPipe(_, _)).WillOnce(Return(ByMove(std::make_unique<MockCIPipe>())));
    EXPECT_CALL(*mockKvsImplPtr, valid()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    auto result = perKvs.valid();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, constructorSucceeds)
{
    // Expectations
    ExpectValidPersistencyKvsStorageConstruction();

    // Check
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    ASSERT_TRUE(perKvs.valid());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, RecoverSuccess)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockKvsImplPtr, RecoverKeyValueStorage()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    ASSERT_TRUE(perKvs.recover());
}

TEST_F(PersistencyKeyValueStorage_UT, RecoverOutOfStorageSpaceFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockKvsImplPtr, RecoverKeyValueStorage()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kOutOfStorageSpace)));

    // Check
    auto result = perKvs.recover();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kOutOfStorageSpace, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, RecoverStorageResetToInitContentFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris())
        .WillRepeatedly(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyValueStorage()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.recover();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, RecoverStorageResetToInitContentSuccess)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris())
        .WillRepeatedly(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillRepeatedly(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));

    // .remove()
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyValueStorage()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockSizeObserverPtr, reset()).WillOnce(Return());
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    std::shared_ptr<PersistencyStorageInfo> pStorageInfo = make_shared<PersistencyStorageInfo>("randomteststr");
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(pStorageInfo)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, remove(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, syncListToStorage()).WillOnce(Return(Result<void>::FromValue()));
    // .update(CheckValidity::ENABLE)
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::remove_backup)));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateStoragePtr, removeBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    ASSERT_TRUE(perKvs.recover());
}

TEST_F(PersistencyKeyValueStorage_UT, RecoverNotImplementedLockFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    perKvs.m_storageLock = PersistencyKvsStorage::ELockType::lock_normal;

    // Check
    auto result = perKvs.recover();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kResourceBusy, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, ResetNotImplementedLockFailsWhenNotUnique)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    auto copySharedPtr = perKvs.m_kvsImpl;  // no longer unique
    perKvs.m_storageLock = PersistencyKvsStorage::ELockType::lock_open;

    // Check
    auto result = perKvs.reset();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kResourceBusy, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, ResetNotImplementedLockFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    perKvs.m_storageLock = PersistencyKvsStorage::ELockType::lock_normal;

    // Check
    auto result = perKvs.reset();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kResourceBusy, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, ResetRemoveFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // .remove()
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyValueStorage()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.reset();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, ResetupdateFail)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    // .remove()
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyValueStorage()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, reset()).WillOnce(Return());
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    std::shared_ptr<PersistencyStorageInfo> pStorageInfo = make_shared<PersistencyStorageInfo>("randomteststr");
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(pStorageInfo)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, remove(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, syncListToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // .update(CheckValidity::ENABLE)
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.reset();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, ResetSuccess)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    // .remove()
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyValueStorage()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, reset()).WillOnce(Return());
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    std::shared_ptr<PersistencyStorageInfo> pStorageInfo = make_shared<PersistencyStorageInfo>("randomteststr");
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(pStorageInfo)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, remove(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, syncListToStorage()).WillOnce(Return(Result<void>::FromValue()));
    // .update(CheckValidity::ENABLE)
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::remove_backup)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateStoragePtr, removeBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    ASSERT_TRUE(perKvs.reset());
}

TEST_F(PersistencyKeyValueStorage_UT, GetSizeNotImplemented)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Check
    auto result = perKvs.getSize();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, getCurrentStorageSize)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockKvsImplPtr, GetCurrentKeyValueStorageSize).WillOnce(Return(Result<uint64_t>::FromValue(4711U)));

    // Check
    auto result = perKvs.getCurrentStorageSize();
    ASSERT_TRUE(result);
    EXPECT_EQ(4711U, result.Value());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionInstallFirstGetOccupiedSizeFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionInstallSetupFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(64ULL)));
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(false));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kPhysicalStorageFailure, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionInstallSecondGetOccupiedSizeFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .Times(2)
        .WillOnce(Return(Result<uint64_t>::FromValue(64ULL)))
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionInstallReserveStorageFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .Times(2)
        .WillOnce(Return(Result<uint64_t>::FromValue(32ULL)))
        .WillOnce(Return(Result<uint64_t>::FromValue(64ULL)));
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(32ULL))
        .WillOnce(Return(Result<RsvIdT>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionInstallConfirmStorageFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .Times(2)
        .WillOnce(Return(Result<uint64_t>::FromValue(32ULL)))
        .WillOnce(Return(Result<uint64_t>::FromValue(64ULL)));
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<RsvIdT>::FromValue(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .WillOnce(Return(Result<RsvSizeT>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionInstallVerifyFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(32ULL)));
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<RsvIdT>::FromValue(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(Result<RsvSizeT>::FromValue(64ULL)));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(false));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kIntegrityCorrupted, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionInstallKvsImplInitFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(32ULL)));
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<RsvIdT>::FromValue(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(Result<RsvSizeT>::FromValue(64ULL)));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionInstallUpdatePersistentDataFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(32ULL)));
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<RsvIdT>::FromValue(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(Result<RsvSizeT>::FromValue(64ULL)));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateKvsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionInstallUpdatePersistencyStorageInfoFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(32ULL)));
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<RsvIdT>::FromValue(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(Result<RsvSizeT>::FromValue(64ULL)));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateKvsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionInstallSuccess)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(32ULL)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(16ULL));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(16ULL)).WillOnce(Return(0ULL));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateKvsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    EXPECT_FALSE(perKvs.isInstalled());
    ASSERT_TRUE(perKvs.update(CheckValidity::ENABLE));
    EXPECT_TRUE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersion_invalid)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::invalid)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersion_removeBackup_error)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::remove_backup)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateStoragePtr, removeBackup(_, _)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersion_removeBackup_success)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::remove_backup)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateStoragePtr, removeBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    EXPECT_FALSE(perKvs.isInstalled());
    ASSERT_TRUE(perKvs.update(CheckValidity::ENABLE));
    EXPECT_TRUE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateVerifyFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(false));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kIntegrityCorrupted, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateSingleshotFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kOutOfStorageSpace)));

    // act
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kOutOfStorageSpace, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionCreateBackupFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateStoragePtr, createBackup(_, _)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateGetStorageListHandleFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateStoragePtr, createBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(Result<std::shared_ptr<PersistencyStorageInfo>>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateGetgetExecVersionFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateStoragePtr, createBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(std::make_shared<PersistencyStorageInfo>("dummyPath")));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getExecVersion(_))
        .WillOnce(Return(ara::core::Result<utils::pmr::String>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionUpdateFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateStoragePtr, createBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(std::make_shared<PersistencyStorageInfo>("dummyPath")));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getExecVersion(_))
        .WillOnce(Return(ara::core::Result<utils::pmr::String>::FromValue("")));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionUpdateStorageInfoUpdateFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateStoragePtr, createBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(std::make_shared<PersistencyStorageInfo>("dummyPath")));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getExecVersion(_))
        .WillOnce(Return(ara::core::Result<utils::pmr::String>::FromValue("")));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionSwitchDefault)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    auto unlabelledValue = static_cast<EUpdateStrategy>(255);

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(unlabelledValue)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionUpdateSucceedsWithEnable)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateStoragePtr, createBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(std::make_shared<PersistencyStorageInfo>("dummyPath")));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getExecVersion(_))
        .WillOnce(Return(ara::core::Result<utils::pmr::String>::FromValue("")));

    // Check
    EXPECT_FALSE(perKvs.isInstalled());
    ASSERT_TRUE(perKvs.update(CheckValidity::ENABLE));
    EXPECT_TRUE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, UpdateCompareVersionUpdateSucceedsWithSkip)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockUpdateStoragePtr, createBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(std::make_shared<PersistencyStorageInfo>("dummyPath")));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getExecVersion(_))
        .WillOnce(Return(ara::core::Result<utils::pmr::String>::FromValue("")));

    // Check
    EXPECT_FALSE(perKvs.isInstalled());
    ASSERT_TRUE(perKvs.update(CheckValidity::SKIP));
    EXPECT_TRUE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, update_restore_RemoveAllKeys_fail_test)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, RemoveAllKeysLocal()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, update_restore_compareBackupVersion_fail_test)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, RemoveAllKeysLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, update_restore_restoreBackUp_fail_test)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, RemoveAllKeysLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_)).WillOnce(Return(EUpdateStrategy::restore));
    EXPECT_CALL(*mockUpdateStoragePtr, restoreBackup(_, _)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, update_restore_restoreBackUp_Kvs_init_fail_test)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_))
        .WillOnce(Return(Result<void>::FromValue()))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, RemoveAllKeysLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_)).WillOnce(Return(EUpdateStrategy::restore));
    EXPECT_CALL(*mockUpdateStoragePtr, restoreBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::REOPEN, _)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, update_restore_restoreBackUp_updatePersistencyStorageInfo_fail_test)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_))
        .WillOnce(Return(Result<void>::FromValue()))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, RemoveAllKeysLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_)).WillOnce(Return(EUpdateStrategy::restore));
    EXPECT_CALL(*mockUpdateStoragePtr, restoreBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::REOPEN, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, update_restore_restoreBackUp_successfull_test)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_))
        .WillOnce(Return(Result<void>::FromValue()))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, RemoveAllKeysLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_)).WillOnce(Return(EUpdateStrategy::restore));
    EXPECT_CALL(*mockUpdateStoragePtr, restoreBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::REOPEN, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    EXPECT_FALSE(perKvs.isInstalled());
    ASSERT_TRUE(perKvs.update(CheckValidity::ENABLE));
    EXPECT_TRUE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, update_restore_install_updatePersistentData_fail_test)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, RemoveAllKeysLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_)).WillOnce(Return(EUpdateStrategy::install));
    EXPECT_CALL(*mockUpdateKvsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, update_restore_install_updatePersistencyStorageInfo_fail_test)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, RemoveAllKeysLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_)).WillOnce(Return(EUpdateStrategy::install));
    EXPECT_CALL(*mockUpdateKvsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.update(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_FALSE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, update_restore_install_success_test)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    std::uint32_t expectM = 2;
    std::uint32_t expectN = 3;

    // Expectations
    SetMockExpectations(*mockConfigKeyValueStoragePtr,
                        ExpectationFieldsConfigKeyValueStorage {
                            .rhMOutOfN = Optional<config::RedundancyHandling>(config::RedundancyHandling(utils::mocked)),
                            .rhCrc = Optional<config::RedundancyHandling>(),
                            .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, mike()).WillOnce(Return(expectM));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(expectN));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(dummyUserDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, expectM, expectN, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, RemoveAllKeysLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_)).WillOnce(Return(EUpdateStrategy::install));
    EXPECT_CALL(*mockUpdateKvsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    EXPECT_FALSE(perKvs.isInstalled());
    ASSERT_TRUE(perKvs.update(CheckValidity::ENABLE));
    EXPECT_TRUE(perKvs.isInstalled());
}

TEST_F(PersistencyKeyValueStorage_UT, RemoveRemoveKeyValueStorageFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyValueStorage()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.remove();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, RemoveRemoveRecursiveFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyValueStorage()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, reset()).WillOnce(Return());
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(false));

    // Check
    auto result = perKvs.remove();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, RemoveGetStorageListHandleFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyValueStorage()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, reset()).WillOnce(Return());
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(Result<std::shared_ptr<PersistencyStorageInfo>>::FromError(PerErrc::kExtInternal)));
    // Check
    auto result = perKvs.remove();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, RemoveStorageListRemoveFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyValueStorage()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, reset()).WillOnce(Return());
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(std::make_shared<PersistencyStorageInfo>("dummyPath")));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, remove(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.remove();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, RemoveStorageListSyncFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyValueStorage()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, reset()).WillOnce(Return());
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(std::make_shared<PersistencyStorageInfo>("dummyPath")));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, remove(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, syncListToStorage())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perKvs.remove();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, RemoveSuccess)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyValueStorage()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, reset()).WillOnce(Return());
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(std::make_shared<PersistencyStorageInfo>("dummyPath")));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, remove(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, syncListToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    ASSERT_TRUE(perKvs.remove());
}

TEST_F(PersistencyKeyValueStorage_UT, RemoveStorageCache)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Check
    perKvs.removeStorageCache();
}

TEST_F(PersistencyKeyValueStorage_UT, GetKvsImpl)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Check
    perKvs.getKvsImpl();
}

TEST_F(PersistencyKeyValueStorage_UT, OpenLockFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    perKvs.m_storageLock = PersistencyKvsStorage::ELockType::lock_normal;

    // Check
    auto result = perKvs.Open();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kResourceBusy, result.Error());
    EXPECT_EQ(perKvs.m_storageLock, PersistencyKvsStorage::ELockType::lock_normal);
}

TEST_F(PersistencyKeyValueStorage_UT, OpenInitializationFails)
{
    // Expectations
    EXPECT_CALL(*mockPipeFactoryPtr, createKvsPipe(_, _)).WillOnce(Return(ByMove(std::make_unique<MockCIPipe>())));
    EXPECT_CALL(*mockKvsImplPtr, valid()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    ASSERT_FALSE(perKvs.valid());
    auto result = perKvs.Open();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, OpenIntegrityFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(false));

    // Check
    auto result = perKvs.Open();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kIntegrityCorrupted, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, OpenSingleShotInitializationFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kOutOfStorageSpace)));

    // assert
    auto result = perKvs.Open();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kOutOfStorageSpace, result.Error());
}

TEST_F(PersistencyKeyValueStorage_UT, OpenSuccessfully)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    std::uint32_t expectM = 2;
    std::uint32_t expectN = 3;

    // Expectations
    SetMockExpectations(*mockConfigKeyValueStoragePtr,
                        ExpectationFieldsConfigKeyValueStorage {
                            .rhMOutOfN = Optional<config::RedundancyHandling>(config::RedundancyHandling(utils::mocked)),
                            .rhCrc = Optional<config::RedundancyHandling>(),
                            .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, mike()).WillOnce(Return(expectM));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(expectN));

    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, expectM, expectN, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockGlobalFunctionsPtr, RemoveKeyValueStorageCache(_)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    ASSERT_TRUE(perKvs.Open());
}

TEST_F(PersistencyKeyValueStorage_UT, OpenSuccessfullyLockOpenUnique)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    perKvs.m_storageLock = PersistencyKvsStorage::ELockType::lock_open;

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    ASSERT_TRUE(perKvs.m_kvsImpl.unique());
    ASSERT_TRUE(perKvs.Open());
}

TEST_F(PersistencyKeyValueStorage_UT, OpenSuccessfullyLockOpenNotUnique)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    perKvs.m_storageLock = PersistencyKvsStorage::ELockType::lock_open;
    auto copySharedPtr = perKvs.m_kvsImpl;  // no longer unique

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));

    // Check
    ASSERT_FALSE(perKvs.m_kvsImpl.unique());
    ASSERT_TRUE(perKvs.Open());
}

TEST_F(PersistencyKeyValueStorage_UT, MakeKvsStorage)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();

    // Check
    ASSERT_NE(nullptr, make_KvsStorage(config::KeyValueStorage(utils::mocked)));
}

TEST_F(PersistencyKeyValueStorage_UT, MakeKvsStorageFails)
{
    // Setup
    EXPECT_CALL(*mockPipeFactoryPtr, createKvsPipe(_, _)).WillOnce(Return(ByMove(nullptr)));

    // Check
    ASSERT_EQ(nullptr, make_KvsStorage(config::KeyValueStorage(utils::mocked)));
}

TEST_F(PersistencyKeyValueStorage_UT, CheckIntegrityVerifyFails)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(false));

    // Check
    auto result = perKvs.checkIntegrity();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kIntegrityCorrupted);
}

TEST_F(PersistencyKeyValueStorage_UT, CheckIntegritySuccess)
{
    // Setup
    ExpectValidPersistencyKvsStorageConstruction();
    PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));

    // assert
    ASSERT_TRUE(perKvs.checkIntegrity());
}

}  //namespace pers_keyv_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
