/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mock/mock_fstream.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <csignal>
#include <cstdlib>
#include <fstream>
#include <iostream>

#define private public

#include "LoggingMock.h"

#include "update_and_install/IVersionPersistency.h"
#include "update_and_install/VersionChecker.h"
#include "update_and_install/VersionFileHandler.h"
#include "update_and_install/VersionNumber.h"
#include "update_and_install/updatestrategy_filestorage.h"
#include "update_and_install/updatestrategy_kvs.h"

#include "tests/mocks/mock_ccrc_factory.h"
#include "tests/mocks/mock_chrono_measurement.h"
#include "tests/mocks/mock_crc.h"
#include "tests/mocks/mock_deserializer.h"
#include "tests/mocks/mock_executionclient_ext.h"
#include "tests/mocks/mock_file_storage_impl.h"
#include "tests/mocks/mock_file_system_helper.h"
#include "tests/mocks/mock_iDeploymentTimeCfg.h"
#include "tests/mocks/mock_initialContentCfg.h"
#include "tests/mocks/mock_keyvalue_storage.h"
#include "tests/mocks/mock_kvs_impl.h"
#include "tests/mocks/mock_persistencyCfg.h"
#include "tests/mocks/mock_persistencyCfgElement.h"
#include "tests/mocks/mock_persistency_container.h"
#include "tests/mocks/mock_persistency_elmnt_helper.h"
#include "tests/mocks/mock_persistency_storage_info.h"
#include "tests/mocks/mock_redundancyHandling.h"
#include "tests/mocks/mock_work_transaction.h"

#include "update_and_install/backup_file_info.cpp"

using namespace update_and_install;
using namespace utils;
using namespace persistency;

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

std::shared_ptr<bosch::vrte::exm::IExecutionClientExt>
utils::make_ExecutionClientExt()
{
    return std::make_shared<bosch::vrte::exm::ExecutionClientExt>();
}

ara::core::Map<ara::core::InstanceSpecifier, std::shared_ptr<IPersistencyFileStorage>>
    persistency::PersistencyContainer::persistencyFsMap;
ara::core::Map<ara::core::InstanceSpecifier, std::shared_ptr<IPersistencyKvsStorage>>
    persistency::PersistencyContainer::persistencyKvsMap;

namespace UpdaAndInstall_SCT
{

class UpdaAndInstall_SCT : public ::testing::Test
{
public:
    std::shared_ptr<MockCrc> mockCrc;

protected:
    ///
    /// @brief Test case init.
    ///
    /// This method is called before start of the tests. It allocates all needed
    /// mocks.
    ///
    static void
    SetUpTestCase()
    {
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockWorkTransactionPtr = new MockWorkTransaction();
        mockPersistencyCfgPtr = new MockPersistencyCfg();
        mockPersistencyCfgElementPtr = new MockPersistencyCfgElement();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockFileStoragePtr = new MockFileStorage();
        mockInitialContentCfgptr = new MockInitialContentCfg();
        mockRedundancyHandlingPtr = new MockRedundancyHandling();
        ///////
        mockKeyValueStoragePtr = new MockKeyValueStorage();
        mockKvsImplPtr = new MockKvsImpl();
        mockPersistencyStorageInfoPtr = new MockPersistencyStorageInfo();
        mockExecutionClientExt = new MockExecutionClientExt();
        mockPersistencyContainerPtr = new MockPersistencyContainer();
        mockDeploymentTimeCfgPtr = new MockDeploymentTimeCfg();
        mockFStreamPtr = new MockFStream();
        mockCCrcFactoryPtr = new MockCCrcFactory();
    }

    ///
    /// @brief Test case exit.
    ///
    /// This method is called after all tests. It deallocates all mocks.
    ///
    static void
    TearDownTestCase()
    {
        delete mockPerElementHelperPtr;
        delete mockWorkTransactionPtr;
        delete mockPersistencyCfgPtr;
        delete mockPersistencyCfgElementPtr;
        delete mockFileSystemHelperPtr;
        delete mockFileStoragePtr;
        delete mockInitialContentCfgptr;
        delete mockRedundancyHandlingPtr;
        ////
        delete mockKeyValueStoragePtr;
        delete mockKvsImplPtr;
        delete mockPersistencyStorageInfoPtr;
        delete mockExecutionClientExt;
        delete mockPersistencyContainerPtr;
        delete mockDeploymentTimeCfgPtr;
        delete mockFStreamPtr;
        delete mockCCrcFactoryPtr;
    }

    ///
    /// @brief Test function setup.
    ///
    /// This method is called before each test function.
    ///
    virtual void
    SetUp() override
    {
        mockCrc = std::make_shared<MockCrc>();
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
        Mock::VerifyAndClearExpectations(mockPerElementHelperPtr);
        Mock::VerifyAndClearExpectations(mockWorkTransactionPtr);
        Mock::VerifyAndClearExpectations(mockPersistencyCfgPtr);
        Mock::VerifyAndClearExpectations(mockPersistencyCfgElementPtr);
        Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr);
        Mock::VerifyAndClearExpectations(mockFileStoragePtr);
        Mock::VerifyAndClearExpectations(mockInitialContentCfgptr);
        Mock::VerifyAndClearExpectations(mockRedundancyHandlingPtr);
        //////
        Mock::VerifyAndClearExpectations(mockKeyValueStoragePtr);
        Mock::VerifyAndClearExpectations(mockKvsImplPtr);
        Mock::VerifyAndClearExpectations(mockPersistencyStorageInfoPtr);
        Mock::VerifyAndClearExpectations(mockExecutionClientExt);
        Mock::VerifyAndClearExpectations(mockPersistencyContainerPtr);
        Mock::VerifyAndClearExpectations(mockDeploymentTimeCfgPtr);
        Mock::VerifyAndClearExpectations(mockFStreamPtr);
        Mock::VerifyAndClearExpectations(mockCCrcFactoryPtr);
    }
};

TEST_F(UpdaAndInstall_SCT, comparePersistencyVersion)
{
    ara::core::String kvsPortName1("persistency_demo/DB_R_Port");
    Result<InstanceSpecifier> result = ara::core::InstanceSpecifier::Create(kvsPortName1);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName1;

    auto instance = result.Value();

    EXPECT_CALL(*mockExecutionClientExt, GetExecutableVersion()).Times(1).WillOnce(Return("1.0.0.0"));

    EXPECT_CALL(*mockPersistencyCfgPtr, getConfigHandle()).WillOnce(Return(std::make_shared<config::PersistencyCfg>()));
    EXPECT_CALL(*mockPersistencyCfgPtr, getCfgElement(kvsPortName1))
        .WillOnce(Return(std::make_shared<config::PersistencyCfgElement>(CfgType::e_KVS, nullptr, nullptr)));
    ara::core::String swclVersion("1.0.0.0");
    EXPECT_CALL(*mockPersistencyCfgElementPtr, getSwClusterVersion()).Times(1).WillOnce(ReturnRef(swclVersion));

    //
    PersistencyStorageInfo* storageInfo = new PersistencyStorageInfo("");
    std::shared_ptr<PersistencyStorageInfo> storageInfoPtr(storageInfo);
    ara::core::Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult =
        ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(storageInfoPtr);
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_))
        .WillOnce(Return(ara::core::Result<String>::FromValue("1.0.0.0")));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getExecVersion(_))
        .WillOnce(Return(ara::core::Result<String>::FromValue("1.0.0.0")));

    auto res = update_and_install::comparePersistencyVersion(instance);
    ASSERT_TRUE(res);
    EXPECT_EQ(update_and_install::EUpdateStrategy::remove_backup, res.Value());
}

// BUG: fails on the new test framework (azure)
// will be handled with #25668
TEST_F(UpdaAndInstall_SCT, DISABLED_createBackup)
{
    ara::core::String kvsPortName1("persistency_demo/DB_R_Port");
    ara::core::String testSeparator(",");
    ara::core::String swcVersion("1.0.0.0");
    ara::core::String uriPath("test/kvsPath");
    ara::core::String backupdir("/opt/vrte/str-aap-ara-per/var/backup/persistency_demo");
    ara::core::String backupInfoFile("/opt/vrte/str-aap-ara-per/var/persistency_demo/backups.csv");
    ara::core::String backupPath("/opt/vrte/str-aap-ara-per/var/backup/persistency_demo/kvsPath");

    Result<InstanceSpecifier> result = ara::core::InstanceSpecifier::Create(kvsPortName1);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName1;

    auto instance = result.Value();

    // persistencyStorageInfo mock calls
    PersistencyStorageInfo* storageInfo = new PersistencyStorageInfo("");
    std::shared_ptr<PersistencyStorageInfo> storageInfoPtr(storageInfo);
    ara::core::Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult =
        ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(storageInfoPtr);
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    // getBackupHandle mock calls
    EXPECT_CALL(*mockExecutionClientExt, GetProcessIdentifier()).Times(1).WillOnce(Return("persistency_demo"));

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockCCrcFactoryPtr, create(32, CrcAlgo::CRC_ETHERNET))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mockCrc)));

    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(false)).WillOnce(Return(true));

    // persistencyStorageInfo calls
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(instance))
        .WillOnce(Return(ara::core::Result<String>::FromValue(swcVersion)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(instance))
        .WillOnce(Return(ara::core::Result<String>::FromValue(uriPath)));

    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(true));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Clear()).WillOnce(Return());

    EXPECT_CALL(*mockCrc, calc(_, _, 0, true)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_str(kvsPortName1)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_str(testSeparator)).Times(4);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_str(swcVersion)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_str(uriPath)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_str(backupPath)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt(2222u)).Times(1);

    EXPECT_CALL(*mockFStreamPtr, Flush()).WillOnce(Return());
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Fail()).WillOnce(Return(false));
    EXPECT_CALL(*mockFStreamPtr, Close()).WillOnce(Return());

    // makeUpdateStrategy mock calls

    EXPECT_CALL(*mockPersistencyCfgPtr, getConfigHandle()).WillOnce(Return(std::make_shared<config::PersistencyCfg>()));
    EXPECT_CALL(*mockPersistencyCfgPtr, getCfgElement(kvsPortName1))
        .WillOnce(Return(std::make_shared<config::PersistencyCfgElement>(CfgType::e_KVS, nullptr, nullptr)));

    std::shared_ptr<ara::per::KeyValueStorage> kvs = std::make_shared<key_value_storage::KvsImpl>(uriPath, "dummy");
    auto m_updateStrgKvs = makeUpdateStrategy(*result, kvs);

    auto res = m_updateStrgKvs->createBackup(instance);
    ASSERT_TRUE(res);
}

TEST_F(UpdaAndInstall_SCT, DISABLED_restoreBackup)
{
    ara::core::String kvsPortName1("persistency_demo/DB_R_Port");
    ara::core::String swcVersion("1.0.0.0");
    ara::core::String uriPath("test/kvsPath");

    Result<InstanceSpecifier> result = ara::core::InstanceSpecifier::Create(kvsPortName1);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName1;

    auto instance = result.Value();

    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).Times(1).WillOnce(Return(true));

    auto backupHdl = BackupInfo::getBackupHandle();

    ASSERT_TRUE(backupHdl);

    backupHdl.Value()->addBackupInfo(instance, uriPath, swcVersion);

    // makeUpdateStrategy mock calls

    EXPECT_CALL(*mockPersistencyCfgPtr, getConfigHandle()).WillOnce(Return(std::make_shared<config::PersistencyCfg>()));
    EXPECT_CALL(*mockPersistencyCfgPtr, getCfgElement(kvsPortName1))
        .WillOnce(Return(std::make_shared<config::PersistencyCfgElement>(CfgType::e_KVS, nullptr, nullptr)));

    std::shared_ptr<ara::per::KeyValueStorage> kvs = std::make_shared<key_value_storage::KvsImpl>(uriPath, "dummy");
    auto m_updateStrgKvs = makeUpdateStrategy(*result, kvs);

    auto res = m_updateStrgKvs->restoreBackup(instance);

    ASSERT_TRUE(res);
}

TEST_F(UpdaAndInstall_SCT, compareBackupVersion)
{
    ara::core::String kvsPortName1("persistency_demo/DB_R_Port");
    ara::core::String swcVersion("1.0.0.0");
    ara::core::String uriPath("test/kvsPath");

    Result<InstanceSpecifier> result = ara::core::InstanceSpecifier::Create(kvsPortName1);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName1;

    auto instance = result.Value();

    // getCurrentVersions mock calls

    EXPECT_CALL(*mockPersistencyCfgPtr, getConfigHandle()).WillOnce(Return(std::make_shared<config::PersistencyCfg>()));
    EXPECT_CALL(*mockPersistencyCfgPtr, getCfgElement(kvsPortName1))
        .WillOnce(Return(std::make_shared<config::PersistencyCfgElement>(CfgType::e_KVS, nullptr, nullptr)));

    EXPECT_CALL(*mockPersistencyCfgElementPtr, getSwClusterVersion()).Times(1).WillOnce(ReturnRef(swcVersion));

    auto backupHdl = BackupInfo::getBackupHandle();

    ASSERT_TRUE(backupHdl);

    backupHdl.Value()->addBackupInfo(instance, uriPath, swcVersion);

    auto res = update_and_install::compareBackupVersion(instance);
    ASSERT_TRUE(res);
}

TEST_F(UpdaAndInstall_SCT, getCurrentVersions)
{
    ara::core::String kvsPortName1("persistency_demo/DB_R_Port");
    ara::core::String execVersion("1.0.0.0");
    ara::core::String swcVersion("1.0.0.0");

    Result<InstanceSpecifier> result = ara::core::InstanceSpecifier::Create(kvsPortName1);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName1;

    auto instance = result.Value();

    // getCurrentVersions mock calls
    EXPECT_CALL(*mockExecutionClientExt, GetExecutableVersion()).Times(1).WillOnce(Return(execVersion.c_str()));

    EXPECT_CALL(*mockPersistencyCfgPtr, getConfigHandle()).WillOnce(Return(std::make_shared<config::PersistencyCfg>()));
    EXPECT_CALL(*mockPersistencyCfgPtr, getCfgElement(kvsPortName1))
        .WillOnce(Return(std::make_shared<config::PersistencyCfgElement>(CfgType::e_KVS, nullptr, nullptr)));

    EXPECT_CALL(*mockPersistencyCfgElementPtr, getSwClusterVersion()).Times(1).WillOnce(ReturnRef(swcVersion));

    ASSERT_EQ(update_and_install::getCurrentSWCVersions(instance), swcVersion);
    ASSERT_EQ(update_and_install::getCurrentExecVersions(), execVersion);
}
}  // namespace UpdaAndInstall_SCT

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
    return RUN_ALL_TESTS();
}
