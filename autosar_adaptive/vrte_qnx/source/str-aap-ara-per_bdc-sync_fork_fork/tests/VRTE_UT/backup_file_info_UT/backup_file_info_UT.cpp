/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/config/mock_config_config.h"
#include "tests/mocks/resource_management/mock_size_observer.h"
#include "tests/mocks/utils/mock_ccrc_factory.h"
#include "tests/mocks/utils/mock_crc.h"
#include "tests/mocks/utils/mock_environment.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"
#include "tests/mocks/utils/mock_work_transaction.h"

#include "tests/mocks/mock_fstream.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <fstream>
#include <sstream>
// include CCrcFactory after mock_fstream.h
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_work_transaction.h"
#include "utils/ccrc_factory.h"
#include "utils/pmr.h"

#include <ara/core/string.h>

#include "tests/mocks/mock_logging.h"

#include <limits>

#define private public
#define protected public
#include "update_and_install/backup_file_info.cpp"
#undef numeric_limits

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using utils::FileSystemHelper;

using update_and_install::BackupInfo;

using ara::per::PerErrc;

//---------------implement as non-mock rather than using ON_CALL-------------

namespace config
{
ara::core::String
centralStorageUri() noexcept
{
    return "/opt/vrte/str-aap-ara-per/var/";
}

}  // namespace config

// uri path of persistency Storages
utils::pmr::String mFS1Path = "tmp/shared/str-aap-ara-per/FS1";
utils::pmr::String mFS2Path = "tmp/shared/str-aap-ara-per/FS2";
utils::pmr::String mKVS1Path = "tmp/shared/str-aap-ara-per/KVS1";

// storage's instanceName(portName/processName)
auto uriFS1 = ara::core::InstanceSpecifier("File_R_Port1/persistency_demo");
auto uriFS2 = ara::core::InstanceSpecifier("File_R_Port2/persistency_demo");
auto uriKVS1 = ara::core::InstanceSpecifier("KVS_R_Port1/persistency_demo");

utils::pmr::String storageVersionNo = "1.0.1.0";

// Test class
class BackupInfoTest : public ::testing::Test
{
public:
    static void
    SetUpTestSuite()
    {
        GLOBAL_MEM::get().initialize(utils::_detail::GLOBAL_MEM_CAP);
        mockFileSystemHelperPtr = new MockFileSystemHelper();
    }

    static void
    TearDownTestSuite()
    {
        delete mockFileSystemHelperPtr;
        GLOBAL_MEM::get().deinitialize(); std::cout << ":(";
    }

    std::shared_ptr<MockCrc> mockCrc = std::make_shared<MockCrc>();

protected:
    void
    SetUp() override
    {
        mockWorkTransactionPtr = new MockWorkTransaction();
        mockCCrcFactoryPtr = new MockCCrcFactory();
        mockFStreamPtr = new std::MockFStream();
        update_and_install::BackupInfo::backupInfoHdl() = nullptr;
        mockEnvironmentPtr = std::make_unique<MockEnvironment>();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockConfigConfigPtr = std::make_unique<MockConfigConfig>();
    }

    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockWorkTransactionPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockCCrcFactoryPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFStreamPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockEnvironmentPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPerElementHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigConfigPtr.get()));

        mockConfigConfigPtr.reset();
        delete mockWorkTransactionPtr;
        delete mockCCrcFactoryPtr;
        delete mockFStreamPtr;
        mockEnvironmentPtr.reset();
        delete mockPerElementHelperPtr;
    };

    // Constructs a valid handle for the BackupInfo object
    // Return handle by reference, because gtest ASSERT_ functions are only allowed in void functions
    void
    GetValidHandle(std::shared_ptr<update_and_install::BackupInfo>& handle)
    {
        // get List Handle
        EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillRepeatedly(Return("test/uri"));
        EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).Times(1).WillOnce(Return("persistency_demo"));

        EXPECT_CALL(*mockCCrcFactoryPtr, create(_, _))
            .Times(1)
            .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mockCrc)));

        EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(false));

        auto backupHandleRes = update_and_install::BackupInfo::getBackupHandle();
        ASSERT_TRUE(backupHandleRes);

        handle = backupHandleRes.Value();
        return;
    };
};

namespace backup_file_info_ut
{

/// @brief Unit Tests for BackupInfo
///
/// @page BackupInfoUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BackupFileInfo_UT
///      :id: TS_UT_BACKUP_FILE_INFO
///      :status: accepted
///      :tags: test_equi_class, test_interface
///
///  **Test Goal:**
///
///  All test cases pass, with no errors.
///
/// @endverbatim
/// @}

/// @brief Test getBackupHandle return error when dir creation succeeded
TEST_F(BackupInfoTest, getBackupHandle_crcFactoryFail_test)
{
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).Times(1).WillOnce(Return("persistency_demo"));
    // mock calls required in getBackupHandle
    
    // mock calls required in sync
    EXPECT_CALL(*mockCCrcFactoryPtr, create(_, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromError(PerErrc::kExtInternal)));
    // get List Handle
    auto backupHandleRes = update_and_install::BackupInfo::getBackupHandle();

    ASSERT_FALSE(backupHandleRes);
    EXPECT_EQ(PerErrc::kExtInternal, backupHandleRes.Error());
}

/// @brief Test getBackupHandle return error when loadBackupInfoMap fails
TEST_F(BackupInfoTest, getBackupHandle_fetch_fail_test)
{
    // mock calls required in getBackupHandle
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).Times(1).WillOnce(Return("persistency_demo"));

    EXPECT_CALL(*mockCCrcFactoryPtr, create(_, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mockCrc)));

    // mock calls required in loadBackupInfoMap
    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    // wrong data to fail loadBackupInfoMap()
    // as correct data to be read should be 5 ',' separated strings
    std::string testDatastr("File_R_Port1/persistency_demo");
    EXPECT_CALL(*mockFStreamPtr, getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*mockFStreamPtr, Good()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));

    // get List Handle
    auto backupHandleRes = update_and_install::BackupInfo::getBackupHandle();

    ASSERT_FALSE(backupHandleRes);
    EXPECT_EQ(PerErrc::kExtInternal, backupHandleRes.Error());
}

/// @brief Test getBackupHandle successful
TEST_F(BackupInfoTest, getBackupHandle_success_test)
{
    // mock calls required in getBackupHandle
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).Times(1).WillOnce(Return("persistency_demo"));

    EXPECT_CALL(*mockCCrcFactoryPtr, create(_, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mockCrc)));

    // mock calls required in loadBackupInfoMap
    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    std::string testDatastr("File_R_Port1/persistency_demo,1.0.0.0,tmp/shared/str-aap-ara-per/FS1,2222");
    EXPECT_CALL(*mockFStreamPtr, getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*mockFStreamPtr, Good()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));

    EXPECT_CALL(*mockCrc, calc(_, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // get List Handle
    auto backupHandleRes = update_and_install::BackupInfo::getBackupHandle();
    ASSERT_TRUE(backupHandleRes);
}

/// @brief Test getBackupHandle successful on 2nd call
TEST_F(BackupInfoTest, getBackupHandle_success_two_calls_test)
{
    // mock calls required in getBackupHandle
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).Times(1).WillOnce(Return("persistency_demo"));

    EXPECT_CALL(*mockCCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mockCrc)));

    // mock calls required in loadBackupInfoMap
    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    std::string testDatastr("File_R_Port1/persistency_demo,1.0.0.0,tmp/shared/str-aap-ara-per/FS1,2222");
    EXPECT_CALL(*mockFStreamPtr, getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*mockFStreamPtr, Good()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));

    EXPECT_CALL(*mockCrc, calc(_, _, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // get List Handle
    auto backupHandleRes = update_and_install::BackupInfo::getBackupHandle();
    ASSERT_TRUE(backupHandleRes);

    auto backupHandleRes2 = update_and_install::BackupInfo::getBackupHandle();
    ASSERT_TRUE(backupHandleRes2);
}

/// @brief Test addBackupInfo  successful
TEST_F(BackupInfoTest, addBackupInfo_success_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // set a storage info to map
    EXPECT_NO_THROW(backupHandle->addBackupInfo(uriFS1, mFS1Path, storageVersionNo));
}

/// @brief Test hasBackupInfo successful and fail check
TEST_F(BackupInfoTest, hasBackupInfo_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // set an storage element to map
    EXPECT_NO_THROW(backupHandle->addBackupInfo(uriFS1, mFS1Path, storageVersionNo));

    // check if stored element is present in Map
    ASSERT_TRUE(backupHandle->hasBackupInfo(uriFS1));

    // check any random elementnot present  in Map
    ara::core::InstanceSpecifier falseVal("FalseValue");
    ASSERT_FALSE(backupHandle->hasBackupInfo(falseVal));
}

/// @brief Test getStorageVersion returns error when called on nonexisiting uri
TEST_F(BackupInfoTest, getStorageVersion_fail_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // get storage Version of stored storage element
    auto getStorageVersion = backupHandle->getStorageVersion(ara::core::InstanceSpecifier("randomVal"));
    ASSERT_FALSE(getStorageVersion);
}

/// @brief Test getStorageVersion successful
TEST_F(BackupInfoTest, getStorageVersion_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // set an storage element to map
    EXPECT_NO_THROW(backupHandle->addBackupInfo(uriFS1, mFS1Path, storageVersionNo));

    // check if element is stored in map
    ASSERT_TRUE(backupHandle->hasBackupInfo(uriFS1));

    // get storage Version of stored storage element
    auto getStorageVersion = backupHandle->getStorageVersion(uriFS1);
    ASSERT_TRUE(getStorageVersion);
    ASSERT_EQ(getStorageVersion.Value(), storageVersionNo);
}

/// @brief Test getStoragePath returns error when called on nonexisiting uri
TEST_F(BackupInfoTest, getStoragePath_fail_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // get user data path of stored storage element
    auto res = backupHandle->getStoragePath(ara::core::InstanceSpecifier("randomVal"));
    ASSERT_FALSE(res);
}

/// @brief Test getStoragePath successful
TEST_F(BackupInfoTest, getStoragePath_success_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // set a storage element to map
    EXPECT_NO_THROW(backupHandle->addBackupInfo(uriFS1, mFS1Path, storageVersionNo));

    // check if element is stored in map
    ASSERT_TRUE(backupHandle->hasBackupInfo(uriFS1));

    // get user data path of stored storage element
    auto res = backupHandle->getStoragePath(uriFS1);
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), mFS1Path);
}

/// @brief Test removeBackupInfo on nonexisting value
TEST_F(BackupInfoTest, remove_test_nonexisting)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // removeBackupInfo non-existing value from map
    EXPECT_NO_THROW(backupHandle->removeBackupInfo(ara::core::InstanceSpecifier("testVal")));
}

/// @brief Test removeBackupInfo successful
TEST_F(BackupInfoTest, remove_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // set an storage element(uriFS1) to map
    EXPECT_NO_THROW(backupHandle->addBackupInfo(uriFS1, mFS1Path, storageVersionNo));

    // check if element(uriFS1) is present in map
    ASSERT_TRUE(backupHandle->hasBackupInfo(uriFS1));

    // removeBackupInfo element(uriFS1) from map
    EXPECT_NO_THROW(backupHandle->removeBackupInfo(uriFS1));

    // check if element(uriFS1) is present in map after removeBackupInfo
    ASSERT_FALSE(backupHandle->hasBackupInfo(uriFS1));
}

/// @brief Test sync returns error when file creation fails
TEST_F(BackupInfoTest, sync_fileCreation_fail_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_NO_EXISTS));

    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).Times(1).WillOnce(Return(false));

    // sync map to filestorage
    auto syncRes = backupHandle->sync();
    ASSERT_FALSE(syncRes);
}

/// @brief Test sync returns error when pos over flow
TEST_F(BackupInfoTest, sync_pos_over_flow_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));

    // sync map to filestorage
    backupHandle->m_backupInfoStoragePath = "invalidpath";
    auto syncRes = backupHandle->sync();
    ASSERT_FALSE(syncRes);
}

/// @brief Test sync returns error when transaction for powerfail safe fails
TEST_F(BackupInfoTest, sync_transaction_Start_fail_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_NO_EXISTS));

    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).Times(1).WillOnce(Return(true));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(false));

    // sync map to filestorage
    auto syncRes = backupHandle->sync();
    ASSERT_FALSE(syncRes);
}

/// @brief Test sync returns error when file is_open fails
TEST_F(BackupInfoTest, sync_IsOpen_fail_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(false));

    // sync map to filestorage
    auto syncRes = backupHandle->sync();
    ASSERT_FALSE(syncRes);
}

/// @brief Test sync returns error when crcCalc fails
TEST_F(BackupInfoTest, sync_crcCal_fail_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // set an storage element(uriFS1) to map
    EXPECT_NO_THROW(backupHandle->addBackupInfo(uriFS1, mFS1Path, storageVersionNo));

    // mock_calls for sync

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Clear()).WillOnce(Return());
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(true));

    EXPECT_CALL(*mockCrc, calc(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    // sync map to filestorage
    auto syncRes = backupHandle->sync();
    ASSERT_FALSE(syncRes);
}

/// @brief Test sync returns error when Commit fails
TEST_F(BackupInfoTest, sync_Commit_fail)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // set an storage element(uriFS1) to map
    EXPECT_NO_THROW(backupHandle->addBackupInfo(uriFS1, mFS1Path, storageVersionNo));

    // mock calls required in sync

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockFStreamPtr, Clear()).WillOnce(Return());

    EXPECT_CALL(*mockCrc, calc(_, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    utils::pmr::String mapkey(uriFS1.ToString());
    ara::core::StringView testSeparator(",");
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(mapkey)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_strv(testSeparator)).Times(3);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(storageVersionNo)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(mFS1Path)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_u64(2222u)).Times(1);

    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Flush()).WillOnce(Return());
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Fail()).WillOnce(Return(false));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(1).WillOnce(Return(false));

    // sync map to filestorage
    auto syncRes = backupHandle->sync();
    ASSERT_FALSE(syncRes);
}

/// @brief Test sync returns error when filestream fails while writing
TEST_F(BackupInfoTest, sync_filestream_fail_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // set an storage element(uriFS1) to map
    EXPECT_NO_THROW(backupHandle->addBackupInfo(uriFS1, mFS1Path, storageVersionNo));

    // mock calls required in sync

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockFStreamPtr, Clear()).WillOnce(Return());

    EXPECT_CALL(*mockCrc, calc(_, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    utils::pmr::String mapkey(uriFS1.ToString());
    ara::core::StringView testSeparator(",");
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(mapkey)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_strv(testSeparator)).Times(3);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(storageVersionNo)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(mFS1Path)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_u64(2222u)).Times(1);

    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Flush()).WillOnce(Return());
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Fail()).WillOnce(Return(true));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    // sync map to filestorage
    auto syncRes = backupHandle->sync();
    ASSERT_FALSE(syncRes);
}

/// @brief Test sync successful
TEST_F(BackupInfoTest, sync_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // set an storage element(uriFS1) to map
    EXPECT_NO_THROW(backupHandle->addBackupInfo(uriFS1, mFS1Path, storageVersionNo));

    // mock calls required in sync
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockFStreamPtr, Clear()).WillOnce(Return());

    EXPECT_CALL(*mockCrc, calc(_, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    utils::pmr::String mapkey(uriFS1.ToString());
    ara::core::StringView testSeparator(",");
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(mapkey)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_strv(testSeparator)).Times(3);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(storageVersionNo)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_pmr_str(mFS1Path)).Times(1);
    EXPECT_CALL(*mockFStreamPtr, mock_op_ltlt_u64(2222u)).Times(1);

    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Flush()).WillOnce(Return());
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Fail()).WillOnce(Return(false));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(1).WillOnce(Return(true));

    // sync map to filestorage
    auto syncRes = backupHandle->sync();
    ASSERT_TRUE(syncRes);
}

/// @brief Test loadBackupInfoMap returns error when file is not yet created
TEST_F(BackupInfoTest, fetch_IsOpen_fail_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(false));

    // load map from file storage
    auto loadListRes = backupHandle->loadBackupInfoMap();
    ASSERT_TRUE(loadListRes);
}

/// @brief Test loadBackupInfoMap returns error when data read is not proper
TEST_F(BackupInfoTest, fetch_ImproperData_fail_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    std::string testDatastr("File_R_Port1/persistency_demo");
    EXPECT_CALL(*mockFStreamPtr, getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Good()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));

    // load map from file storage
    auto loadListRes = backupHandle->loadBackupInfoMap();
    ASSERT_FALSE(loadListRes);
}

/// @brief Test loadBackupInfoMap returns error when crcCalc fails
TEST_F(BackupInfoTest, fetch_crcCalc_fail_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    std::string testDatastr("File_R_Port1/persistency_demo,1.0.0.0,test/demo/FS1,2222");
    EXPECT_CALL(*mockFStreamPtr, getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Good()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));

    EXPECT_CALL(*mockCrc, calc(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    // load map from file storage
    auto loadListRes = backupHandle->loadBackupInfoMap();
    ASSERT_FALSE(loadListRes);
}

/// @brief Test loadBackupInfoMap returns error when crcMissMatch occured
TEST_F(BackupInfoTest, fetch_crcMissMatch_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    std::string testDatastr("File_R_Port1/persistency_demo,1.0.0.0,test/demo/FS1,2222");
    EXPECT_CALL(*mockFStreamPtr, getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Good()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));

    EXPECT_CALL(*mockCrc, calc(_, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(64u)));

    // load map from file storage
    auto loadListRes = backupHandle->loadBackupInfoMap();
    ASSERT_FALSE(loadListRes);
}

/// @brief Test loadBackupInfoMap successful
TEST_F(BackupInfoTest, fetch_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // mock calls required in loadBackupInfoMap
    std::string testDatastr("File_R_Port1/persistency_demo,1.0.0.0,test/demo/FS1,2222");
    EXPECT_CALL(*mockFStreamPtr, getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Good()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));

    EXPECT_CALL(*mockCrc, calc(_, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // load map from file storage
    auto loadListRes = backupHandle->loadBackupInfoMap();
    ASSERT_TRUE(loadListRes);

    // check if element(uriFS1) is present in map
    auto hasBackupInfo = backupHandle->hasBackupInfo(uriFS1);
    ASSERT_TRUE(hasBackupInfo);

    auto getStorageVersionRes = backupHandle->getStorageVersion(uriFS1);
    ASSERT_TRUE(getStorageVersionRes);
    ASSERT_EQ(getStorageVersionRes.Value(), "1.0.0.0");
}

/// @brief Test getAllKeys successful
TEST_F(BackupInfoTest, getAllListKeys_test)
{
    std::shared_ptr<BackupInfo> backupHandle;
    GetValidHandle(backupHandle);

    // set storage element (uriFS1) to map
    EXPECT_NO_THROW(backupHandle->addBackupInfo(uriFS1, mFS1Path, storageVersionNo));
    // set storage element (uriFS2) to map
    EXPECT_NO_THROW(backupHandle->addBackupInfo(uriFS2, mFS2Path, storageVersionNo));
    // set storage element (uriKVS1) to map
    EXPECT_NO_THROW(backupHandle->addBackupInfo(uriKVS1, mKVS1Path, storageVersionNo));

    // get all the map keys stored
    // check  returned vector is not empty
    auto getAllElements = backupHandle->getAllKeys();
    ASSERT_FALSE(getAllElements.Value().empty());

    // removeBackupInfo all stored elements from maps
    EXPECT_NO_THROW(backupHandle->clear());

    // get all the map keys stored
    // check  returned vector is empty
    getAllElements = backupHandle->getAllKeys();
    ASSERT_TRUE(getAllElements.Value().empty());
}

/// @brief Test calculate crc with nullptr
TEST_F(BackupInfoTest, calculateCrc32WithNullptr)
{

    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).Times(1).WillOnce(Return("persistency_demo"));
    EXPECT_CALL(*mockCCrcFactoryPtr, create(_, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(nullptr)));

    EXPECT_CALL(*mockFStreamPtr, Is_open()).Times(1).WillOnce(Return(false));

    update_and_install::BackupInfo backupInfo;
    utils::pmr::String data;
    auto res = backupInfo.calculateCrc32(data);
    ASSERT_FALSE(res);
}

}  // namespace backup_file_info_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
