/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/ara/per/mock_keyvalue_storage.h"
#include "tests/mocks/config/mock_config_config.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/file_storage/mock_file_state_info.h"
#include "tests/mocks/file_storage/mock_file_storage_impl.h"
#include "tests/mocks/key_value_storage/mock_kvs_impl.h"
#include "tests/mocks/persistency/mock_persistency_storage_info.h"
#include "tests/mocks/resource_management/mock_size_observer.h"
#include "tests/mocks/utils/mock_crc.h"
#include "tests/mocks/utils/mock_crcfactory.h"
#include "tests/mocks/utils/mock_environment.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"
#include "tests/mocks/utils/mock_work_transaction.h"
#include "update_and_install/backup_file_info.h"
#include "update_and_install/updatestrategy_filestorage.h"
#include "update_and_install/updatestrategy_kvs.h"
#include "utils/ccrc_factory.h"

#include "tests/mocks/mock_fstream.h"
#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// Include the source here so that the ofstream redefinition is applied correctly
#include "update_and_install/backup_file_info.cpp"

using ::testing::_;
using ::testing::An;
using ::testing::DoAll;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgPointee;
using ::testing::StrEq;

using update_and_install::UpdateStrategyFileStorage;
using update_and_install::UpdateStrategyKvs;

using key_value_storage::KvsImpl;

using file_storage::FileStorageImpl;

MockCrcFactory* mockCrcFactoryPtr = nullptr;
MockCrc* mockCrcPtr = nullptr;

namespace utils
{

ara::core::Result<std::shared_ptr<CICrc>>
utils::CCrcFactory::create(std::size_t length, CrcAlgo algorithm)
{
    return mockCrcFactoryPtr->create(length, algorithm);
}
}  // namespace utils

class StubCrc : public utils::CICrc
{
public:
    StubCrc() = default;

    ara::core::Result<uint64_t>
    calc(const uint8_t* data, uint32_t length, uint64_t init, bool first) override
    {
        return mockCrcPtr->calc(data, length, init, first);
    }

    ara::core::Result<uint64_t>
    calc(const utils::pmr::String& data, uint64_t init, bool first) override
    {
        ara::core::Vector<uint8_t> buffer(data.length());
        static_cast<void>(memcpy(buffer.data(), data.c_str(), data.length()));

        return mockCrcPtr->calc(buffer.data(), static_cast<uint32_t>(data.length()), init, first);
    }
};

static bool s_backupHandleInitialised { false };

class SctUpdateAndInstall : public ::testing::Test
{
public:
    InstanceSpecifier m_dummySpecifier = InstanceSpecifier("dummy/specifier");
    config::FileStorage m_mockFsConfig { utils::mocked };
    config::KeyValueStorage m_mockKvsConfig { utils::mocked };

    utils::pmr::String m_userDataPath = "dummy/path/user_data";
    utils::pmr::String m_backupPath = "dummy/path/backup";
    utils::pmr::String m_uriPath = "dummy/path";
    utils::pmr::String m_storageVersion = "1.0.0.0";
    ara::core::StringView m_testSeparator = ",";
    utils::pmr::String m_specifierString { m_dummySpecifier.ToString() };

protected:
    void
    SetUp() override
    {
        mockConfigConfigPtr = std::make_unique<MockConfigConfig>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
        mockEnvironmentPtr = std::make_unique<MockEnvironment>();
        mockFileStoragePtr = new MockFileStorage();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockKeyValueStoragePtr = new MockKeyValueStorage();
        mockKvsImplPtr = new MockKvsImpl();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockPersistencyStorageInfoPtr = new MockPersistencyStorageInfo();
        mockSizeObserverPtr = new MockSizeObserver();
        mockWorkTransactionPtr = new MockWorkTransaction();
        mockFStreamPtr = new std::MockFStream();
        mockFileStateInfoPtr = new MockFileStateInfo();
        mockCrcFactoryPtr = new MockCrcFactory();
        mockCrcPtr = new MockCrc();

        if (!s_backupHandleInitialised)
        {
            // getBackupHandle() has not been called yet, and therefore the singleton is not initialised.
            // To isolate this from the tests, call it here.
            EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillRepeatedly(Return("/opt/centralstorage/"));
            EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillOnce(Return("persistency_demo"));
            EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
                .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
            EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(false));

            auto backupHandleRes = update_and_install::BackupInfo::getBackupHandle();
            ASSERT_TRUE(backupHandleRes.HasValue());

            s_backupHandleInitialised = true;
        }
    }

    void
    TearDown() override
    {
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockConfigConfigPtr.get()));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get()));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockEnvironmentPtr.get()));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockFileStoragePtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockKeyValueStoragePtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockKvsImplPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockPerElementHelperPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyStorageInfoPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockSizeObserverPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockWorkTransactionPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockFStreamPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockFileStateInfoPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockCrcFactoryPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockCrcPtr));

        mockConfigConfigPtr.reset();
        mockConfigFileStoragePtr.reset();
        mockConfigKeyValueStoragePtr.reset();
        mockEnvironmentPtr.reset();
        delete mockFileStoragePtr;
        delete mockFileSystemHelperPtr;
        delete mockKeyValueStoragePtr;
        delete mockKvsImplPtr;
        delete mockPerElementHelperPtr;
        delete mockPersistencyStorageInfoPtr;
        delete mockSizeObserverPtr;
        delete mockWorkTransactionPtr;
        delete mockFStreamPtr;
        delete mockFileStateInfoPtr;
        delete mockCrcFactoryPtr;
        delete mockCrcPtr;
    }

    static void
    SetUpTestSuite()
    {
        GLOBAL_MEM::get().initialize(utils::_detail::GLOBAL_MEM_CAP);
    }
};

// Scenario 1: Check that createBackup() creates a backup is in the correct directory for FS
TEST_F(SctUpdateAndInstall, S1_CreateBackupFs)
{
    std::shared_ptr<SizeObserver> mockSizeObserver { std::make_shared<SizeObserver>(m_mockFsConfig) };
    auto testObj = std::make_unique<UpdateStrategyFileStorage>(
        m_mockFsConfig,
        std::make_shared<FileStorageImpl>(
            m_mockFsConfig, std::make_shared<FileStateInfo>("", mockSizeObserver), mockSizeObserver));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(m_dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_)).WillOnce(Return(Result<utils::pmr::String>::FromValue(m_uriPath)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageVersion(_))
        .WillOnce(Return(Result<utils::pmr::String>::FromValue(m_storageVersion)));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(m_userDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(m_backupPath));

    // Mocks for reserveCreateBackupStorage()
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))  // mocked in reserveCreateBackupStorage()
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))  // mocked in backupInfo->sync()
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));      // mocked in backupInfo->sync()
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(1U)));

    // Verify that the backup is copied to the correct directory
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(true));

    // Mocks for backupInfo->sync()
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Clear()).WillOnce(Return());
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(2222U)));
    // Verify that the data is written correctly to a file via the mocked ofstream
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(m_specifierString)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_strv(m_testSeparator)).Times(3);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(m_storageVersion)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(m_uriPath)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_u64(2222u)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, Flush()).WillOnce(Return());
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Fail()).WillOnce(Return(false));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(Result<int64_t>::FromValue(8192U)));

    auto result = testObj->createBackup(m_mockFsConfig, *(mockSizeObserver.get()));
    ASSERT_TRUE(result);
}

// Scenario 2: Check that createBackup() creates a backup is in the correct directory for KVS
TEST_F(SctUpdateAndInstall, S2_CreateBackupKvs)
{
    std::shared_ptr<SizeObserver> mockSizeObserver { std::make_shared<SizeObserver>(m_mockKvsConfig) };
    auto testObj = std::make_unique<UpdateStrategyKvs>(
        m_mockKvsConfig, std::make_shared<KvsImpl>(m_mockKvsConfig, mockSizeObserver));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle())
        .WillOnce(Return(Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr)));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(m_dummySpecifier));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_)).WillOnce(Return(Result<bool>::FromValue(true)));

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_)).WillOnce(Return(Result<utils::pmr::String>::FromValue(m_uriPath)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageVersion(_))
        .WillOnce(Return(Result<utils::pmr::String>::FromValue(m_storageVersion)));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(utils::pmr::String(m_userDataPath)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(utils::pmr::String(m_backupPath)));

    // Mocks for reserveCreateBackupStorage()
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))  // mocked in reserveCreateBackupStorage()
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))  // mocked in backupInfo->sync()
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));      // mocked in backupInfo->sync()
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(1U)));

    // Verify that the backup is created
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(true));

    // Mocks for backupInfo->sync()
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Clear()).WillOnce(Return());
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(2222U)));
    // Verify that the data is written correctly to a file via the mocked ofstream
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(m_specifierString)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_strv(m_testSeparator)).Times(3);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(m_storageVersion)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(m_uriPath)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_u64(2222u)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, Flush()).WillOnce(Return());
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Fail()).WillOnce(Return(false));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(Result<int64_t>::FromValue(8192U)));

    auto result = testObj->createBackup(m_mockKvsConfig, *(mockSizeObserver.get()));
    ASSERT_TRUE(result);
}

// Scenario 3: Check that restoreBackup() restores a backup from the correct directory for FS
TEST_F(SctUpdateAndInstall, S3_RestoreBackupFs)
{
    // Add backup info to restore from
    auto backupHandleRes = update_and_install::BackupInfo::getBackupHandle();
    ASSERT_TRUE(backupHandleRes.HasValue());
    backupHandleRes.Value()->addBackupInfo(m_dummySpecifier, m_uriPath, m_storageVersion);

    std::shared_ptr<SizeObserver> mockSizeObserver { std::make_shared<SizeObserver>(m_mockFsConfig) };
    auto testObj = std::make_unique<UpdateStrategyFileStorage>(
        m_mockFsConfig,
        std::make_shared<FileStorageImpl>(
            m_mockFsConfig, std::make_shared<FileStateInfo>("", mockSizeObserver), mockSizeObserver));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(m_dummySpecifier));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(m_userDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(m_backupPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)))
        .WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(1U)));
    // Verify that the backup is restored to the user data path
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(Result<int64_t>::FromValue(8192U)));

    auto result = testObj->restoreBackup(m_mockFsConfig, *(mockSizeObserver.get()));
    ASSERT_TRUE(result);
}

// Scenario 4: Check that restoreBackup() restores a backup from the correct directory for KVS
TEST_F(SctUpdateAndInstall, S4_RestoreBackupKvs)
{
    // Add backup info to restore from
    auto backupHandleRes = update_and_install::BackupInfo::getBackupHandle();
    ASSERT_TRUE(backupHandleRes.HasValue());
    backupHandleRes.Value()->addBackupInfo(m_dummySpecifier, m_uriPath, m_storageVersion);

    std::shared_ptr<SizeObserver> mockSizeObserver { std::make_shared<SizeObserver>(m_mockKvsConfig) };
    auto testObj = std::make_unique<UpdateStrategyKvs>(
        m_mockKvsConfig, std::make_shared<KvsImpl>(m_mockKvsConfig, mockSizeObserver));

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(m_dummySpecifier));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(m_userDataPath));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(m_backupPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)))
        .WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(1U)));
    // Verify that the backup is restored to the user data path
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(Result<int64_t>::FromValue(8192U)));

    auto result = testObj->restoreBackup(m_mockKvsConfig, *(mockSizeObserver.get()));
    ASSERT_TRUE(result);
}

// Scenario 5: Check that removeBackup() removes a backup from the correct directory for FS
TEST_F(SctUpdateAndInstall, S5_RemoveBackupFs)
{
    // Add backup info to remove
    auto backupHandleRes = update_and_install::BackupInfo::getBackupHandle();
    ASSERT_TRUE(backupHandleRes.HasValue());
    backupHandleRes.Value()->addBackupInfo(m_dummySpecifier, m_uriPath, m_storageVersion);

    std::shared_ptr<SizeObserver> mockSizeObserver { std::make_shared<SizeObserver>(m_mockFsConfig) };
    auto testObj = std::make_unique<UpdateStrategyFileStorage>(
        m_mockFsConfig,
        std::make_shared<FileStorageImpl>(
            m_mockFsConfig, std::make_shared<FileStateInfo>("", mockSizeObserver), mockSizeObserver));

    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(m_dummySpecifier));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(m_backupPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(1U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(Result<int64_t>::FromValue(8192U)));

    // Mocks for backupInfo->sync()
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Clear()).WillOnce(Return());
    EXPECT_CALL(*mockFStreamPtr, Flush()).WillOnce(Return());
    EXPECT_CALL(*mockFStreamPtr, Fail()).WillOnce(Return(false));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    auto result = testObj->removeBackup(m_mockFsConfig, *(mockSizeObserver.get()));
    ASSERT_TRUE(result);
}

// Scenario 6: Check that removeBackup() removes a backup from the correct directory for KVS
TEST_F(SctUpdateAndInstall, S6_RemoveBackupKvs)
{
    // Add backup info to remove
    auto backupHandleRes = update_and_install::BackupInfo::getBackupHandle();
    ASSERT_TRUE(backupHandleRes.HasValue());
    backupHandleRes.Value()->addBackupInfo(m_dummySpecifier, m_uriPath, m_storageVersion);

    std::shared_ptr<SizeObserver> mockSizeObserver { std::make_shared<SizeObserver>(m_mockKvsConfig) };
    auto testObj = std::make_unique<UpdateStrategyKvs>(
        m_mockKvsConfig, std::make_shared<KvsImpl>(m_mockKvsConfig, mockSizeObserver));

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(m_dummySpecifier));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageBackupDirPath(_)).WillOnce(Return(m_backupPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(1U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(Result<int64_t>::FromValue(8192U)));

    // Mocks for backupInfo->sync()
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Clear()).WillOnce(Return());
    EXPECT_CALL(*mockFStreamPtr, Flush()).WillOnce(Return());
    EXPECT_CALL(*mockFStreamPtr, Fail()).WillOnce(Return(false));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    auto result = testObj->removeBackup(m_mockKvsConfig, *(mockSizeObserver.get()));
    ASSERT_TRUE(result);
}

// Scenario 7: Check that a three-level class hierarchy is used
TEST_F(SctUpdateAndInstall, S7_ThreeLevelClassHierarchyUsed)
{
    // Verify that the base class update_and_install::UpdateStrategyInterface is abstract
    ASSERT_TRUE(std::is_abstract<update_and_install::UpdateStrategyInterface>());

    // Verify that the second level class inherits from the base class
    ASSERT_TRUE(
        (std::is_base_of<update_and_install::UpdateStrategyInterface, update_and_install::UpdateStrategyStorage>::value));

    // Verify that the third level classes inherit from the second level class
    ASSERT_TRUE((
        std::is_base_of<update_and_install::UpdateStrategyStorage, update_and_install::UpdateStrategyFileStorage>::value));
    ASSERT_TRUE(
        (std::is_base_of<update_and_install::UpdateStrategyStorage, update_and_install::UpdateStrategyKvs>::value));
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
