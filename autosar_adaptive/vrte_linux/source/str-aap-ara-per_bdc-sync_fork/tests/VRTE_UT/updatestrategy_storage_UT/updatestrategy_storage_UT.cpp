/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/core/result.h"

#include "tests/mocks/mock_config_file_storage.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>

#define private public  // Make everything public to get access to it
#define protected public
#include "update_and_install/updatestrategy_storage.h"
#undef protected
#undef private

#include "tests/mocks/mock_backupFileInfo.h"
#include "tests/mocks/mock_file_system_helper.h"
#include "tests/mocks/mock_logging.h"
#include "tests/mocks/mock_persistency_elmnt_helper.h"
#include "tests/mocks/mock_persistency_storage_info.h"
#include "tests/mocks/mock_size_observer.h"

#define protected public
#define private public
#include "update_and_install/updatestrategy_storage.cpp"
#undef private
#undef protected

using namespace update_and_install;
using namespace ara::core;

using ::testing::_;
using ::testing::InSequence;
using ::testing::InvokeWithoutArgs;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using ara::core::Result;
using ara::core::String;
using resource_management::SizeObserver;

class updatestrategy_storage_test : public ::testing::Test
{
public:
    InstanceSpecifier dummySpecifier = InstanceSpecifier("dummy/specifier");

    static void
    SetUpTestCase()
    {
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockPersistencyStorageInfoPtr = new MockPersistencyStorageInfo();
        mockBackupInfoPtr = new MockBackupInfo();
        mockSizeObserverPtr = new MockSizeObserver();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
    }

    static void
    TearDownTestCase()
    {
        mockConfigFileStoragePtr.reset();
        delete mockFileSystemHelperPtr;
        delete mockPersistencyStorageInfoPtr;
        delete mockBackupInfoPtr;
        delete mockSizeObserverPtr;
        delete mockPerElementHelperPtr;
    }

protected:
    void
    SetUp() override
    { }

    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockBackupInfoPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyStorageInfoPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockSizeObserverPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPerElementHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
    }

    std::shared_ptr<SizeObserver> mockSizeObserverShPtr {};
};

// -------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------- createBackup --------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------

TEST_F(updatestrategy_storage_test, createBackup_getStorageListHandleFail)
{
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(Result<std::shared_ptr<PersistencyStorageInfo>>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_hasStorageInfoFail)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult =
        Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(false)));

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_getBackupHandleFail)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_getUriFail)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_))
        .WillOnce(Return(Result<String>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_getUriEmptyString)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_)).WillOnce(Return(Result<String>::FromValue("")));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(Result<String>::FromValue("1.0.0.0")));

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_getSwcVersionFail)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_))
        .WillOnce(Return(Result<String>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_getSwcVersionEmptyString)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(Result<String>::FromValue("")));

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_hasBackupInfoFalse)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(Result<String>::FromValue("1.0.0.0")));

    EXPECT_CALL(*mockBackupInfoPtr, addBackupInfo(_, _, _)).Times(1);

    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(false));

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_getOccupiedSizeFail)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(Result<String>::FromValue("1.0.0.0")));

    EXPECT_CALL(*mockBackupInfoPtr, addBackupInfo(_, _, _)).Times(1);

    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(true));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));

    // Mock reserveCreateBackupStorage - getOccupiedSize() fails
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    EXPECT_CALL(*mockBackupInfoPtr, removeBackupInfo(_)).Times(1);

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_getFileSystemBlockSizeFails)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(Result<String>::FromValue("1.0.0.0")));

    EXPECT_CALL(*mockBackupInfoPtr, addBackupInfo(_, _, _)).Times(1);

    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(true));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));

    // Mock reserveCreateBackupStorage - getFileSystemBlockSize() fails
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSystemBlockSize())
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    EXPECT_CALL(*mockBackupInfoPtr, removeBackupInfo(_)).Times(1);

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_reserveStorageFails)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(Result<String>::FromValue("1.0.0.0")));

    EXPECT_CALL(*mockBackupInfoPtr, addBackupInfo(_, _, _)).Times(1);

    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));

    // Mock reserveCreateBackupStorage - reserveStorage() fails
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(8192ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSystemBlockSize()).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(4096))
        .WillOnce(Return(Result<uint16_t>::FromError(PerErrc::kExtInternal)));

    EXPECT_CALL(*mockBackupInfoPtr, removeBackupInfo(_)).Times(1);

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_copyRecursiveFailed)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(Result<String>::FromValue("1.0.0.0")));

    EXPECT_CALL(*mockBackupInfoPtr, addBackupInfo(_, _, _)).Times(1);

    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(true));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));

    // Mock reserveCreateBackupStorage
    uint16_t reserveId = 12U;
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(8192ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSystemBlockSize()).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(4096)).WillOnce(Return(Result<uint16_t>::FromValue(reserveId)));

    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(false));

    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(reserveId)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockBackupInfoPtr, removeBackupInfo(_)).Times(1);

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_cancelStorageFailed)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(Result<String>::FromValue("1.0.0.0")));

    EXPECT_CALL(*mockBackupInfoPtr, addBackupInfo(_, _, _)).Times(1);

    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(true));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));

    // Mock reserveCreateBackupStorage
    uint16_t reserveId = 12U;
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(8192ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSystemBlockSize()).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(4096)).WillOnce(Return(Result<uint16_t>::FromValue(reserveId)));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));

    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(false));

    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(reserveId))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBackupInfoPtr, removeBackupInfo(_)).Times(1);

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_confirmStorageFailed)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(Result<String>::FromValue("1.0.0.0")));

    EXPECT_CALL(*mockBackupInfoPtr, addBackupInfo(_, _, _)).Times(1);

    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(true));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));

    // Mock reserveCreateBackupStorage
    uint16_t reserveId = 123U;
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(8192ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSystemBlockSize()).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(4096)).WillOnce(Return(Result<uint16_t>::FromValue(reserveId)));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));

    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(true));

    EXPECT_CALL(*mockBackupInfoPtr, sync()).WillOnce(Return(Result<void>::FromValue()));

    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(reserveId))
        .WillOnce(Return(Result<int64_t>::FromError(PerErrc::kExtInternal)));

    EXPECT_CALL(*mockBackupInfoPtr, removeBackupInfo(_)).Times(1);

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, createBackup_Success)
{
    Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));

    String uriPath = "test/path";
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_)).WillOnce(Return(Result<String>::FromValue(uriPath)));

    String swcVersion = "1.0.0.0";
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(Result<String>::FromValue(swcVersion)));

    EXPECT_CALL(*mockBackupInfoPtr, addBackupInfo(_, uriPath, swcVersion)).Times(1);

    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(true));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));

    // Mock reserveCreateBackupStorage
    uint16_t reserveId = 1234U;
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(8192ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSystemBlockSize()).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(8192)).WillOnce(Return(Result<uint16_t>::FromValue(reserveId)));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));

    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(true));

    EXPECT_CALL(*mockBackupInfoPtr, sync()).WillOnce(Return(Result<void>::FromValue()));

    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(reserveId)).WillOnce(Return(Result<int64_t>::FromValue(8192U)));

    UpdateStrategyStorage obj;
    auto result = obj.createBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_TRUE(result);
}

// -------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------- restoreBackup --------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------

TEST_F(updatestrategy_storage_test, restoreBackup_getBackupHandle_fail)
{

    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.restoreBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, restoreBackup_hasBackupInfo_false)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(false));

    UpdateStrategyStorage obj;
    auto result = obj.restoreBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, restoreBackup_getStoragePath_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance))
        .WillOnce(Return(Result<String>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.restoreBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, restoreBackup_getOccupiedSingleSizeObjectForUserData_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));

    // Mock reserveRestoreBackupStorage - getOccupiedSizeSingleObject(backupDirPath) fails
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.restoreBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, restoreBackup_getOccupiedSingleSizeObjectForBackup_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));

    // Mock reserveRestoreBackupStorage - getOccupiedSizeSingleObject(userDataDirPath) fails
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)))
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.restoreBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, restoreBackup_reserveStorage_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));

    // Mock reserveRestoreBackupStorage - reserveStorage fails
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(Result<uint64_t>::FromValue(2000U)))
        .WillOnce(Return(Result<uint64_t>::FromValue(4000U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(-2000))
        .WillOnce(Return(Result<uint16_t>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.restoreBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, restoreBackup_copyRecursive_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));

    // Mock reserveRestoreBackupStorage
    uint16_t reserveId = 123U;
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(Result<uint64_t>::FromValue(4000U)))
        .WillOnce(Return(Result<uint64_t>::FromValue(2000U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(2000)).WillOnce(Return(Result<uint16_t>::FromValue(reserveId)));

    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(false));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(reserveId)).WillOnce(Return(Result<void>::FromValue()));

    UpdateStrategyStorage obj;
    auto result = obj.restoreBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, restoreBackup_copyRecursiveAndCancelStorage_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));

    // Mock reserveRestoreBackupStorage
    uint16_t reserveId = 123U;
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(Result<uint64_t>::FromValue(4000U)))
        .WillOnce(Return(Result<uint64_t>::FromValue(2000U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(2000)).WillOnce(Return(Result<uint16_t>::FromValue(reserveId)));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));

    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(false));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(reserveId))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.restoreBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, restoreBackup_confirmStorage_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));

    // Mock reserveRestoreBackupStorage
    uint16_t reserveId = 123U;
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(Result<uint64_t>::FromValue(4000U)))
        .WillOnce(Return(Result<uint64_t>::FromValue(2000U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(2000)).WillOnce(Return(Result<uint16_t>::FromValue(reserveId)));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));

    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(reserveId))
        .WillOnce(Return(Result<int64_t>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.restoreBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
}

TEST_F(updatestrategy_storage_test, restoreBackup_success)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(String("test/path/user_data")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));

    // Mock reserveRestoreBackupStorage
    uint16_t reserveId = 123U;
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(Result<uint64_t>::FromValue(300U)))
        .WillOnce(Return(Result<uint64_t>::FromValue(200U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(100)).WillOnce(Return(Result<uint16_t>::FromValue(reserveId)));

    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(reserveId)).WillOnce(Return(Result<int64_t>::FromValue(100)));

    UpdateStrategyStorage obj;
    auto result = obj.restoreBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_TRUE(result);
}

// -------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------- removeBackUp --------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------

TEST_F(updatestrategy_storage_test, removeBackUp_getBackupHandle_fail)
{
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.removeBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, removeBackUp_hasBackupInfo_false)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(false));

    UpdateStrategyStorage obj;
    auto result = obj.removeBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_storage_test, removeBackUp_getStoragePath_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance))
        .WillOnce(Return(Result<String>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.removeBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, removeBackUp_getOccupiedSize_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.removeBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, removeBackUp_reserveStorage_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(-4096))
        .WillOnce(Return(Result<uint16_t>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.removeBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, removeBackUp_removeRecursive_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    uint16_t reserveId = 123U;
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(-4096)).WillOnce(Return(Result<uint16_t>::FromValue(reserveId)));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(reserveId)).WillOnce(Return(Result<void>::FromValue()));

    UpdateStrategyStorage obj;
    auto result = obj.removeBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, removeBackUp_removeRecursiveAndCancelStorage_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    uint16_t reserveId = 123U;
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(-4096)).WillOnce(Return(Result<uint16_t>::FromValue(reserveId)));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(reserveId))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.removeBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, removeBackUp_confirmStorage_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    uint16_t reserveId = 123U;
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(-4096)).WillOnce(Return(Result<uint16_t>::FromValue(reserveId)));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(reserveId))
        .WillOnce(Return(Result<int64_t>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.removeBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, removeBackUp_sync_fail)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    uint16_t reserveId = 123U;
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(-4096)).WillOnce(Return(Result<uint16_t>::FromValue(reserveId)));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(reserveId)).WillOnce(Return(Result<int64_t>::FromValue(-4096)));
    EXPECT_CALL(*mockBackupInfoPtr, removeBackupInfo(instance)).WillOnce(Return());
    EXPECT_CALL(*mockBackupInfoPtr, sync()).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    UpdateStrategyStorage obj;
    auto result = obj.removeBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_storage_test, removeBackUp_success)
{
    auto instance = InstanceSpecifier("DB_R_Port");
    uint16_t reserveId = 123U;
    std::shared_ptr<BackupInfo> pBackupInfo = std::make_shared<BackupInfo>();
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromValue(pBackupInfo)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(instance));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(instance)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getStoragePath(instance)).WillOnce(Return(Result<String>::FromValue("test/path")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(String("test/path/backup")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kFileNotFound)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(0)).WillOnce(Return(Result<uint16_t>::FromValue(reserveId)));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(reserveId)).WillOnce(Return(Result<int64_t>::FromValue(0)));
    EXPECT_CALL(*mockBackupInfoPtr, removeBackupInfo(instance)).Times(1);
    EXPECT_CALL(*mockBackupInfoPtr, sync()).WillOnce(Return(Result<void>::FromValue()));

    UpdateStrategyStorage obj;
    auto result = obj.removeBackup(config::FileStorage(utils::mocked), mockSizeObserverShPtr);
    EXPECT_TRUE(result);
}

// -------------------------------------------------------------------------------------------------------------------
// ----------------------------------------------- updatePersistentData ----------------------------------------------
// -------------------------------------------------------------------------------------------------------------------

TEST_F(updatestrategy_storage_test, updatePersistentData)
{

    UpdateStrategyStorage obj;
    auto result = obj.updatePersistentData();

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
