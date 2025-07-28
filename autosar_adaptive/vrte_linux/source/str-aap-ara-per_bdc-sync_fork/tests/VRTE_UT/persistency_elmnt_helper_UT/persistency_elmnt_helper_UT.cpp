/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "utils/file_system_helper.h"
#include "utils/persistency_elmnt_helper.h"

#include "ara/per/per_error_domain.h"

#include "tests/mocks/mock_backupFileInfo.h"
#include "tests/mocks/mock_executionclient.h"
#include "tests/mocks/mock_file_system_helper.h"
#include "tests/mocks/mock_logging.h"
#include "tests/mocks/mock_persistency_container.h"
#include "tests/mocks/mock_persistency_storage_info.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <utility>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::InSequence;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using ara::core::Result;
using ara::per::PerErrc;
using utils::FileSystemHelper;
using utils::make_ExecutionClientExt;
using utils::PerElementHelper;

using ara::core::String;

class PerElementHelper_UT : public testing::Test
{
public:
    static void
    SetUpTestCase()
    {
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockBackupInfoPtr = new MockBackupInfo();
        mockPersistencyContainerPtr = new MockPersistencyContainer();
        mockPersistencyStorageInfoPtr = new MockPersistencyStorageInfo();
        utils::make_ExecutionClientExt();
    }

    static void
    TearDownTestCase()
    {
        delete mockFileSystemHelperPtr;
        mockFileSystemHelperPtr = nullptr;

        delete mockBackupInfoPtr;
        mockBackupInfoPtr = nullptr;

        delete mockPersistencyContainerPtr;
        mockPersistencyContainerPtr = nullptr;

        delete mockPersistencyStorageInfoPtr;
        mockPersistencyStorageInfoPtr = nullptr;

        MockExecutionClientExtPtr.reset();
    }

    void
    SetUp() override
    {
        // exm mock
        make_ExecutionClientExt();
    }

    void
    TearDown() override
    {
        Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr);
        Mock::VerifyAndClearExpectations(mockBackupInfoPtr);
        Mock::VerifyAndClearExpectations(MockExecutionClientExtPtr.get());
        Mock::VerifyAndClearExpectations(mockPersistencyContainerPtr);
        Mock::VerifyAndClearExpectations(mockPersistencyStorageInfoPtr);
    }

    static const ara::core::String m_test_path;
};

const ara::core::String PerElementHelper_UT::m_test_path = "test/PerElmnt";
ara::core::StringView portShortName = "dummy";

///////////// setup

TEST_F(PerElementHelper_UT, setupRootDirFails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(false));
    EXPECT_FALSE(PerElementHelper::setup(m_test_path, 0, false));
}

/**
 * @brief call setup() and underlying file system helper returns 'false'
 * expected result: false
 */
TEST_F(PerElementHelper_UT, setupMasterFileCreateFails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(false));
    EXPECT_FALSE(PerElementHelper::setup(m_test_path, 0, false));
}

TEST_F(PerElementHelper_UT, setupMoNFileCreateFails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_FALSE(PerElementHelper::setup(m_test_path, 1, false));
}

TEST_F(PerElementHelper_UT, setupCrcFileCreateFails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_FALSE(PerElementHelper::setup(m_test_path, 0, true));
}

TEST_F(PerElementHelper_UT, setupSuccess)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _))
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(true));
    EXPECT_TRUE(PerElementHelper::setup(m_test_path, 1, true));
}

///////////// remove

TEST_F(PerElementHelper_UT, removeFails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(false));
    EXPECT_FALSE(PerElementHelper::remove(m_test_path));
}

TEST_F(PerElementHelper_UT, removeSuccess)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_TRUE(PerElementHelper::remove(m_test_path));
}

///////////// verify

TEST_F(PerElementHelper_UT, verifyMasterIsDirFails)
{
    unsigned int cfgM = 0;
    unsigned int cfgN = 0;
    bool cfgCrc = false;
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_FALSE(PerElementHelper::verify(m_test_path, cfgM, cfgN, cfgCrc));
}

TEST_F(PerElementHelper_UT, verifyCrcNotExistFails)
{
    unsigned int cfgM = 0;
    unsigned int cfgN = 0;
    bool cfgCrc = true;
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_FALSE(PerElementHelper::verify(m_test_path, cfgM, cfgN, cfgCrc));
}

TEST_F(PerElementHelper_UT, verifyNoMinimumRedundantCopiesFails)
{
    unsigned int cfgM = 3;
    unsigned int cfgN = 5;
    bool cfgCrc = true;

    InSequence seq;
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(4)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(3)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_FALSE(PerElementHelper::verify(m_test_path, cfgM, cfgN, cfgCrc));
}

TEST_F(PerElementHelper_UT, verifyMinimumRedundantCopiesSuccess)
{
    unsigned int cfgM = 3;
    unsigned int cfgN = 5;
    bool cfgCrc = true;

    InSequence seq;
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(3)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(4)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_TRUE(PerElementHelper::verify(m_test_path, cfgM, cfgN, cfgCrc));
}

TEST_F(PerElementHelper_UT, verifySuccess)
{
    unsigned int cfgM = 3;
    unsigned int cfgN = 5;
    bool cfgCrc = true;
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(7)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_TRUE(PerElementHelper::verify(m_test_path, cfgM, cfgN, cfgCrc));
}

/// @brief getStorageUserDataPath success ///
TEST_F(PerElementHelper_UT, getStorageUserDataPathTest)
{
    auto result = utils::PerElementHelper::getStorageUserDataPath("/storage/file");
    EXPECT_EQ(result, "/storage/file/user_data");
}

/// @brief getStorageWorkTransactionPath success ///
TEST_F(PerElementHelper_UT, getStorageWorkTransactionPathTest)
{
    auto result = utils::PerElementHelper::getStorageWorkTransactionPath("/storage/file");
    EXPECT_EQ(result, "/storage/file/work_transaction");
}

/// @brief getStorageBackupDirPath success ///
TEST_F(PerElementHelper_UT, getStorageBackupDirPathTest)
{
    auto result = utils::PerElementHelper::getStorageBackupDirPath("/storage/file");
    EXPECT_EQ(result, "/storage/file/backup");
}

//////////////////////////////////////////////

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
