/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// mocks
#include "tests/mocks/mock_config_file_element.h"
#include "tests/mocks/mock_config_file_storage.h"
#include "tests/mocks/mock_config_key_value_storage.h"
#include "tests/mocks/mock_executionclient.h"
#include "tests/mocks/mock_file_state_info.h"
#include "tests/mocks/mock_file_storage_impl.h"
#include "tests/mocks/mock_file_system_helper.h"
#include "tests/mocks/mock_iversion_persistency.h"
#include "tests/mocks/mock_logging.h"
#include "tests/mocks/mock_persistency_callback.h"
#include "tests/mocks/mock_persistency_elmnt_helper.h"
#include "tests/mocks/mock_persistency_storage_info.h"
#include "tests/mocks/mock_size_observer.h"
#include "tests/mocks/mock_update_strategy_interface.h"
#include "tests/mocks/mock_update_strategy_storage.h"
#include "tests/mocks/mock_version_checker.h"

// unit under test
#define private public
#define protected public
#include "persistency/persistency_file_storage.h"
#undef private
#undef protected

using ara::core::Result;
using ara::core::String;
using ara::core::Vector;
using ara::per::PerErrc;

using persistency::IPersistencyStorage;
using persistency::make_FileStorage;
using persistency::PersistencyFileStorage;
using update_and_install::EUpdateStrategy;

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

class PersistencyFileStorage_UT : public ::testing::Test
{
protected:
    StringView dummyUri { "dummyUri" };
    String dummyUserDataPath { "dummyUri/user_data" };
    InstanceSpecifier dummySpecifier { InstanceSpecifier("dummy/specifier") };

    static void
    SetUpTestCase()
    {
        mockFileStoragePtr = new MockFileStorage();
        mockFileStateInfoPtr = new MockFileStateInfo();
        mockIVersionPersistencyPtr = new MockIVersionPersistency();
        mockUpdateFsPtr = new MockUpdateStrategy();
        mockUpdateStoragePtr = new MockUpdateStrategyStorage();
        mockPersistencyCallbackPtr = new MockPersistencyCallback();
        mockPersistencyStorageInfoPtr = new MockPersistencyStorageInfo();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockSizeObserverPtr = new MockSizeObserver();
        mockConfigFileElementPtr = std::make_unique<MockConfigFileElement>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
    }

    static void
    TearDownTestCase()
    {
        delete mockFileStoragePtr;
        delete mockFileStateInfoPtr;
        delete mockIVersionPersistencyPtr;
        delete mockUpdateFsPtr;
        delete mockUpdateStoragePtr;
        delete mockPersistencyCallbackPtr;
        delete mockPersistencyStorageInfoPtr;
        delete mockFileSystemHelperPtr;
        delete mockPerElementHelperPtr;
        delete mockSizeObserverPtr;
        mockConfigFileElementPtr.reset();
        mockConfigFileStoragePtr.reset();
    }

    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileStoragePtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileStateInfoPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockIVersionPersistencyPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockUpdateFsPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockUpdateStoragePtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyCallbackPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyStorageInfoPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPerElementHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockSizeObserverPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileElementPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
    }

    static void
    ExpectValidPersistencyFileStorageConstruction() noexcept
    {
        StringView dummyUri { "dummyUri" };
        EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
        EXPECT_CALL(*mockFileStateInfoPtr, isValid()).WillOnce(Return(true));
        EXPECT_CALL(*mockFileStoragePtr, valid()).WillOnce(Return(Result<void>::FromValue()));
    }
};

TEST_F(PersistencyFileStorage_UT, constructorMakeSizeObserverFails)
{
    // act
    makeSizeObserverWorks = false;
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    makeSizeObserverWorks = true;

    // assert
    auto result = perFs.valid();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, constructorFileStateInfoFails)
{
    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockFileStateInfoPtr, isValid()).WillRepeatedly(Return(false));

    // Check
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    auto result = perFs.valid();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kNotInitialized, result.Error());
}

TEST_F(PersistencyFileStorage_UT, constructorFileStorageFails)
{
    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockFileStateInfoPtr, isValid()).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, valid()).WillRepeatedly(Return(Result<void>::FromError(PerErrc::kExtGeneric)));

    // Check
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    auto result = perFs.valid();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtGeneric, result.Error());
}

TEST_F(PersistencyFileStorage_UT, constructorSucceeds)
{
    // Expectations
    ExpectValidPersistencyFileStorageConstruction();

    // Check
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    ASSERT_TRUE(perFs.valid());
}

TEST_F(PersistencyFileStorage_UT, RecoverLockFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    perFs.m_storageLock = PersistencyFileStorage::ELockType::lock_normal;

    // Check
    auto result = perFs.recover();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kResourceBusy, result.Error());
}

TEST_F(PersistencyFileStorage_UT, RecoverGetAllFileNamesFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames())
        .WillOnce(Return(Result<Vector<String>>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perFs.recover();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_EQ(perFs.m_storageLock, PersistencyFileStorage::ELockType::unlocked);
}

TEST_F(PersistencyFileStorage_UT, RecoverRecoverFileFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockFileStoragePtr, RecoverFile(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perFs.recover();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_EQ(perFs.m_storageLock, PersistencyFileStorage::ELockType::unlocked);
}

TEST_F(PersistencyFileStorage_UT, RecoverRecoverFileSuccess)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockFileStoragePtr, RecoverFile(_)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    ASSERT_TRUE(perFs.recover());
    EXPECT_EQ(perFs.m_storageLock, PersistencyFileStorage::ELockType::unlocked);
}

TEST_F(PersistencyFileStorage_UT, ResetLockFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    perFs.m_storageLock = PersistencyFileStorage::ELockType::lock_normal;

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String>()));

    // Check
    auto result = perFs.reset();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kResourceBusy, result.Error());
}

TEST_F(PersistencyFileStorage_UT, ResetGetAllFileNamesFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames())
        .WillOnce(Return(Result<Vector<String>>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perFs.reset();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_EQ(perFs.m_storageLock, PersistencyFileStorage::ELockType::unlocked);
}

TEST_F(PersistencyFileStorage_UT, ResetDeleteFileFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockFileStoragePtr, DeleteFile(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perFs.reset();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_EQ(perFs.m_storageLock, PersistencyFileStorage::ELockType::unlocked);
}

TEST_F(PersistencyFileStorage_UT, ResetResetFileFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockFileStoragePtr, ResetFile(_))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kInitValueNotAvailable)));

    // Check
    auto result = perFs.reset();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kInitValueNotAvailable, result.Error());
    EXPECT_EQ(perFs.m_storageLock, IPersistencyStorage::ELockType::unlocked);
}

TEST_F(PersistencyFileStorage_UT, ResetSuccessful)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockFileStoragePtr, DeleteFile(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStoragePtr, ResetFile(_)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    ASSERT_TRUE(perFs.reset());
    EXPECT_EQ(perFs.m_storageLock, PersistencyFileStorage::ELockType::unlocked);
}

TEST_F(PersistencyFileStorage_UT, GetSizeNotImplemented)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Check
    auto result = perFs.getSize();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtNotImplemented, result.Error());
}

TEST_F(PersistencyFileStorage_UT, getCurrentStorageSize)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetCurrentFileStorageSize).WillOnce(Return(Result<uint64_t>::FromValue(4711U)));

    // Check
    auto result = perFs.getCurrentStorageSize();
    ASSERT_TRUE(result);
    EXPECT_EQ(4711U, result.Value());
}

TEST_F(PersistencyFileStorage_UT, UpdateCompareVersionFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, UpdateGetAllFileNamesFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames())
        .WillOnce(Return(Result<Vector<String>>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, UpdateCompareVersionInstall)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockUpdateFsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, matchFileStateInfoAndStorage(_))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = perFs.update();
    ASSERT_TRUE(result);
}

TEST_F(PersistencyFileStorage_UT, UpdateCompareVersionInstallUpdatePersistencyStorageInfoFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockUpdateFsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFileStateInfoPtr, matchFileStateInfoAndStorage(_))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, UpdateCompareVersionInstallUpdatePersistentDataFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockUpdateFsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFileStateInfoPtr, matchFileStateInfoAndStorage(_))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, UpdateCompareVersionInvalid)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::invalid)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, UpdateCompareVersion_remove_fail)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::remove_backup)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockUpdateStoragePtr, removeBackup(_, _)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, UpdateCompareVersion_remove_success)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::remove_backup)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockUpdateStoragePtr, removeBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    ASSERT_TRUE(perFs.update());
}

TEST_F(PersistencyFileStorage_UT, UpdateCompareVersionUpdateBackupFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockUpdateStoragePtr, createBackup(_, _)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, UpdateCompareVersionUpdateFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockUpdateStoragePtr, createBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateFsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    EXPECT_CALL(*mockFileStateInfoPtr, matchFileStateInfoAndStorage(_, _))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, UpdateCompareVersionSwitchDefault)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    auto unlabelledValue = static_cast<EUpdateStrategy>(255);

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(unlabelledValue)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, UpdateCompareVersionUpdateSucceeds)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = dummySpecifier,
                                                             .deploymentUris = Span<const StringView>(&dummyUri, 1) });
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockUpdateStoragePtr, createBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateFsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, matchFileStateInfoAndStorage(_, _))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallApplicationDataUpdateCallback(dummySpecifier)).WillOnce(Return());

    // Check
    ASSERT_TRUE(perFs.update());
}

TEST_F(PersistencyFileStorage_UT, UpdateCompareVersionUpdateupdatePersistencyStorageInfoFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockUpdateStoragePtr, createBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockUpdateFsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFileStateInfoPtr, matchFileStateInfoAndStorage(_, _))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, update_restore_compareBackupVersion_fail_test)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, update_restore_restoreBackUp_fail_test)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockUpdateStoragePtr, restoreBackup(_, _)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFileStateInfoPtr, matchFileStateInfoAndStorage(_))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, update_restore_restoreBackUp_updatePersistencyStorageInfo_fail_test)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockUpdateStoragePtr, restoreBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFileStateInfoPtr, matchFileStateInfoAndStorage(_))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, update_restore_restoreBackUp_success_test)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockUpdateStoragePtr, restoreBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, matchFileStateInfoAndStorage(_))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    ASSERT_TRUE(perFs.update());
}

TEST_F(PersistencyFileStorage_UT, update_restore_install_updatePersistentData_fail_test)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockUpdateFsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFileStateInfoPtr, matchFileStateInfoAndStorage(_))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, update_restore_install_updatePersistencyStorageInfo_fail_test)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockUpdateFsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFileStateInfoPtr, matchFileStateInfoAndStorage(_))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = perFs.update();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, update_restore_install_success_test)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockUpdateFsPtr, makeUpdateStrategy_FS()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockIVersionPersistencyPtr, comparePersistencyVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String(dummyUserDataPath)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockIVersionPersistencyPtr, compareBackupVersion(_))
        .WillOnce(Return(Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install)));
    EXPECT_CALL(*mockUpdateFsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, updatePersistencyStorageInfo(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, matchFileStateInfoAndStorage(_))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    ASSERT_TRUE(perFs.update());
}

TEST_F(PersistencyFileStorage_UT, RemoveGetAllFileNamesFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames())
        .WillOnce(Return(Result<Vector<String>>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perFs.remove();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, RemoveDeleteFileFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockFileStoragePtr, DeleteFile(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perFs.remove();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, RemoveRemoveRecursiveFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockSizeObserverPtr, reset()).WillOnce(Return());
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(false));

    // Check
    auto result = perFs.remove();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, RemoveStorageListHandleFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockSizeObserverPtr, reset()).WillOnce(Return());
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(Result<std::shared_ptr<PersistencyStorageInfo>>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perFs.remove();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, RemoveStorageListRemoveFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockSizeObserverPtr, reset()).WillOnce(Return());
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(std::make_shared<PersistencyStorageInfo>("dummyPath")));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, remove(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perFs.remove();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, RemoveStorageListSyncFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockSizeObserverPtr, reset()).WillOnce(Return());
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(std::make_shared<PersistencyStorageInfo>("dummyPath")));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, remove(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, syncListToStorage())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = perFs.remove();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(PersistencyFileStorage_UT, RemoveSuccess)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Expectations
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNames()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockSizeObserverPtr, reset()).WillOnce(Return());
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(std::make_shared<PersistencyStorageInfo>("dummyPath")));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, remove(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, syncListToStorage()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, reset()).WillOnce(Return());

    // Check
    ASSERT_TRUE(perFs.remove());
}

TEST_F(PersistencyFileStorage_UT, OpenLockFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    perFs.m_storageLock = PersistencyFileStorage::ELockType::lock_normal;

    // Check
    auto result = perFs.Open();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kResourceBusy, result.Error());
    EXPECT_EQ(perFs.m_storageLock, IPersistencyStorage::ELockType::lock_normal);
}

TEST_F(PersistencyFileStorage_UT, OpenValidFails)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    perFs.m_storageLock = PersistencyFileStorage::ELockType::lock_open;
    perFs.m_error = ara::core::Result<void>::FromError(PerErrc::kExtInternal);

    // Check
    auto result = perFs.Open();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_EQ(perFs.m_storageLock, PersistencyFileStorage::ELockType::unlocked);
}

TEST_F(PersistencyFileStorage_UT, OpenSuccessfully)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };

    // Check
    ASSERT_TRUE(perFs.Open());
}

TEST_F(PersistencyFileStorage_UT, OpenSuccessfullyLockOpenUnique)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    perFs.m_storageLock = PersistencyFileStorage::ELockType::lock_open;

    // Check
    ASSERT_TRUE(perFs.Open());
    EXPECT_EQ(perFs.m_storageLock, PersistencyFileStorage::ELockType::lock_open);
}

TEST_F(PersistencyFileStorage_UT, OpenSuccessfullyLockOpen)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();
    PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    perFs.m_storageLock = PersistencyFileStorage::ELockType::lock_open;
    auto copySharedPtr = perFs.m_fileStorage;  // no longer unique

    // Check
    ASSERT_TRUE(perFs.Open());
    EXPECT_EQ(perFs.m_storageLock, PersistencyFileStorage::ELockType::lock_open);
}

TEST_F(PersistencyFileStorage_UT, MakeFileStorage)
{
    // Setup
    ExpectValidPersistencyFileStorageConstruction();

    // Check
    ASSERT_NE(nullptr, make_FileStorage(config::FileStorage(utils::mocked)));
}

TEST_F(PersistencyFileStorage_UT, MakeFileStorageFails)
{
    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockFileStateInfoPtr, isValid()).WillOnce(Return(false));

    // Check
    ASSERT_EQ(nullptr, make_FileStorage(config::FileStorage(utils::mocked)));
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
