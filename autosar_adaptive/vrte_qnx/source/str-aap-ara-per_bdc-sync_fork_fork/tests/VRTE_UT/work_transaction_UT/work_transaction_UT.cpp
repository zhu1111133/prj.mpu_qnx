/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <utility>

#ifndef DOXYGEN_SHOULD_SKIP_THIS
MATCHER_P(StrPointerMatch, expected, "")
{
    return (0 == strcmp(arg, expected));
}
#endif

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::InSequence;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"
#include "utils/file_system_helper.h"

#include "tests/mocks/mock_logging.h"

#define protected public
#define private public
#include "utils/work_transaction.cpp"

using ara::core::String;
using utils::FileSystemHelper;
using utils::PerElementHelper;
using utils::WorkTransaction;

class WorkTransaction_UT : public testing::Test
{
public:
    static void
    SetUpTestSuite()
    {
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockPerElementHelperPtr = new MockPerElementHelper();
    }

    static void
    TearDownTestSuite()
    {
        delete mockFileSystemHelperPtr;
        mockFileSystemHelperPtr = nullptr;

        delete mockPerElementHelperPtr;
        mockPerElementHelperPtr = nullptr;
    }

    void
    SetUp() override
    { }

    void
    TearDown() override
    {
        Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr);
        Mock::VerifyAndClearExpectations(mockPerElementHelperPtr);
    }
};

///////////////////
// constructor

namespace work_tran_ut
{

/// @brief Unit Tests of the Work Transaction class implementation
///
/// @page WorkTranUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: WorkTran_UT
///      :id: TS_UT_WORKTRAN
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Work Transaction Framework implementation together with its Functions are
///  tested.
///
/// @endverbatim
/// @}

TEST_F(WorkTransaction_UT, constructor_all_valid)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));

    WorkTransaction test = WorkTransaction("/parentDir", "fileName");

    EXPECT_EQ(test.m_workingPath, "/parentDir/fileName");
    EXPECT_EQ(test.m_backupPath, "/parentDir/work_transaction/fileName_backup");
    EXPECT_EQ(test.m_tempPath, "/parentDir/work_transaction/fileName_temp");
}

TEST_F(WorkTransaction_UT, constructor_fileName_multiDir)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));

    WorkTransaction test = WorkTransaction("/parentDir", "dirName/fileName");

    EXPECT_EQ(test.m_workingPath, "/parentDir/dirName/fileName");
    EXPECT_EQ(test.m_backupPath, "/parentDir/work_transaction/dirName/fileName_backup");
    EXPECT_EQ(test.m_tempPath, "/parentDir/work_transaction/dirName/fileName_temp");
}

TEST_F(WorkTransaction_UT, constructor_empty_parentDir)
{
    WorkTransaction test = WorkTransaction("", "fileName");

    EXPECT_EQ(test.m_workingPath, "");
    EXPECT_EQ(test.m_backupPath, "");
    EXPECT_EQ(test.m_tempPath, "");
}

TEST_F(WorkTransaction_UT, constructor_empty_fileName)
{
    WorkTransaction test = WorkTransaction("/parentDir", "");

    EXPECT_EQ(test.m_workingPath, "");
    EXPECT_EQ(test.m_backupPath, "");
    EXPECT_EQ(test.m_tempPath, "");
}

///////////////////
// move constructor

TEST_F(WorkTransaction_UT, move_constructor)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));

    WorkTransaction test = WorkTransaction("/parentDir", "fileName");
    WorkTransaction test2(std::move(test));

    EXPECT_EQ(test2.m_workingPath, "/parentDir/fileName");
    EXPECT_EQ(test2.m_backupPath, "/parentDir/work_transaction/fileName_backup");
    EXPECT_EQ(test2.m_tempPath, "/parentDir/work_transaction/fileName_temp");
    EXPECT_EQ(test.m_workingPath, "");
    EXPECT_EQ(test.m_backupPath, "");
    EXPECT_EQ(test.m_tempPath, "");
}

///////////////////
// move operator =

TEST_F(WorkTransaction_UT, move_operator)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(utils::pmr::String("/parentDir")))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(utils::pmr::String("/foo")))
        .WillOnce(Return(utils::pmr::String("/foo/work_transaction")));

    WorkTransaction test = WorkTransaction("/parentDir", "fileName");
    test.m_isTransactionActive = true;
    WorkTransaction test2("/foo", "bar");

    EXPECT_EQ(test.m_workingPath, "/parentDir/fileName");
    EXPECT_EQ(test.m_backupPath, "/parentDir/work_transaction/fileName_backup");
    EXPECT_EQ(test.m_tempPath, "/parentDir/work_transaction/fileName_temp");
    EXPECT_EQ(test2.m_workingPath, "/foo/bar");
    EXPECT_EQ(test2.m_backupPath, "/foo/work_transaction/bar_backup");
    EXPECT_EQ(test2.m_tempPath, "/foo/work_transaction/bar_temp");

    test2 = std::move(test);

    EXPECT_EQ(test2.m_workingPath, "/parentDir/fileName");
    EXPECT_EQ(test2.m_backupPath, "/parentDir/work_transaction/fileName_backup");
    EXPECT_EQ(test2.m_tempPath, "/parentDir/work_transaction/fileName_temp");
    EXPECT_TRUE(test2.m_isTransactionActive);
    EXPECT_EQ(test.m_workingPath, "");
    EXPECT_EQ(test.m_backupPath, "");
    EXPECT_EQ(test.m_tempPath, "");
    EXPECT_FALSE(test.m_isTransactionActive);

    // Set transaction to inactive to avoid rollback in destructor
    test2.m_isTransactionActive = false;
}

///////////////////
// checkAllPaths

TEST_F(WorkTransaction_UT, checkAllPaths_all_valid)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");
    EXPECT_TRUE(wt.checkAllPaths());
}

TEST_F(WorkTransaction_UT, checkAllPaths_working_invalid)
{
    WorkTransaction wt = WorkTransaction("", "");
    EXPECT_FALSE(wt.checkAllPaths());
}

TEST_F(WorkTransaction_UT, checkAllPaths_backup_invalid)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");
    wt.m_backupPath.clear();
    EXPECT_FALSE(wt.checkAllPaths());
}

TEST_F(WorkTransaction_UT, checkAllPaths_tmp_invalid)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");
    wt.m_tempPath.clear();
    EXPECT_FALSE(wt.checkAllPaths());
}

///////////////////
// createTransactionBaseDirectory

TEST_F(WorkTransaction_UT, createTransactionBaseDirectory_success)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction")))
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr,
                createRecursive(
                    StrPointerMatch("/parentDir/work_transaction"), FileSystemHelper::FileType::E_IS_DIRECTORY, true))
        .WillOnce(Return(true));

    EXPECT_TRUE(wt.createTransactionBaseDirectory());
}

TEST_F(WorkTransaction_UT, createTransactionBaseDirectory_dir_exists_success)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction")))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));

    EXPECT_TRUE(wt.createTransactionBaseDirectory());
}

TEST_F(WorkTransaction_UT, createTransactionBaseDirectory_dir_create_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction")))
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr,
                createRecursive(
                    StrPointerMatch("/parentDir/work_transaction"), FileSystemHelper::FileType::E_IS_DIRECTORY, true))
        .WillOnce(Return(false));

    EXPECT_FALSE(wt.createTransactionBaseDirectory());
}

TEST_F(WorkTransaction_UT, createTransactionBaseDirectory_backupPath_is_empty)
{
    WorkTransaction wt = WorkTransaction("", "");
    wt.m_backupPath.clear();
    EXPECT_FALSE(wt.createTransactionBaseDirectory());
}

TEST_F(WorkTransaction_UT, createTransactionBaseDirectory_backupPath_is_invalid)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_)).WillOnce(Return(utils::pmr::String("invalid")));
    WorkTransaction wt = WorkTransaction("notarealpath", "file");
    wt.m_backupPath = "notarealpath";
    EXPECT_FALSE(wt.createTransactionBaseDirectory());
}

///////////////////
// setupAndRecover

TEST_F(WorkTransaction_UT, setupAndRecover_checkAllPaths_fails)
{
    WorkTransaction wt = WorkTransaction("", "");
    EXPECT_FALSE(wt.setupAndRecover(false));
}

TEST_F(WorkTransaction_UT, setupAndRecover_working_and_backup_not_exists_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    }

    EXPECT_FALSE(wt.setupAndRecover(false));
}

TEST_F(WorkTransaction_UT, setupAndRecover_check_working_path_exists_succeeds_but_unusable)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_UNSUPPORTED));
    }

    EXPECT_FALSE(wt.setupAndRecover(false));
}

TEST_F(WorkTransaction_UT, setupAndRecover_check_backup_path_exists_succeeds_but_unusable)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_UNSUPPORTED));

    EXPECT_FALSE(wt.setupAndRecover(false));
}

TEST_F(WorkTransaction_UT, setupAndRecover_backup_file_success_removeTemp_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
        EXPECT_CALL(
            *mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(false));
    }

    EXPECT_FALSE(wt.setupAndRecover(false));
}

TEST_F(WorkTransaction_UT, setupAndRecover_working_file_success_removeTemp_success_noBackup)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(
            *mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    }

    EXPECT_TRUE(wt.setupAndRecover(false));
}

TEST_F(WorkTransaction_UT, setupAndRecover_Backup_deleteWorking_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.setupAndRecover(false));
}

TEST_F(WorkTransaction_UT, setupAndRecover_Backup_deleteWorking_success_move_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/fileName"))).WillOnce(Return(true));
        EXPECT_CALL(
            *mockFileSystemHelperPtr,
            move(StrPointerMatch("/parentDir/work_transaction/fileName_backup"), StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.setupAndRecover(true));
}

TEST_F(WorkTransaction_UT, setupAndRecover_Backup_move_success)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(
            *mockFileSystemHelperPtr,
            move(StrPointerMatch("/parentDir/work_transaction/fileName_backup"), StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(true));
    }

    // call function
    EXPECT_TRUE(wt.setupAndRecover(true));
}

TEST_F(WorkTransaction_UT, setupAndRecover_Backup_copy_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    copyRecursive(StrPointerMatch("/parentDir/work_transaction/fileName_backup"),
                                  StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.setupAndRecover(false));
}

TEST_F(WorkTransaction_UT, setupAndRecover_Backup_copy_success)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    copyRecursive(StrPointerMatch("/parentDir/work_transaction/fileName_backup"),
                                  StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(true));
    }

    // call function
    EXPECT_TRUE(wt.setupAndRecover(false));
}

///////////////////
// Rollback

TEST_F(WorkTransaction_UT, rollback_without_Start_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");
    EXPECT_FALSE(wt.Rollback());
}

TEST_F(WorkTransaction_UT, rollback_synchronize_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");
    wt.m_isTransactionActive = true;

    {
        InSequence requireOrderedCallSequence;
        // This is the call we want to check
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(false));

        // The following call is from the destructor which also does a rollback if a transaction is active
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(false));
    }

    EXPECT_FALSE(wt.Rollback());
    EXPECT_TRUE(wt.m_isTransactionActive);
}

TEST_F(WorkTransaction_UT, rollback_removeRecursive_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");
    wt.m_isTransactionActive = true;

    {
        InSequence requireOrderedCallSequence;
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(false));
    }

    EXPECT_FALSE(wt.Rollback());
    EXPECT_TRUE(wt.m_isTransactionActive);
    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, rollback_move_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");
    wt.m_isTransactionActive = true;

    {
        InSequence requireOrderedCallSequence;
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/fileName"))).WillOnce(Return(true));
        EXPECT_CALL(
            *mockFileSystemHelperPtr,
            move(StrPointerMatch("/parentDir/work_transaction/fileName_backup"), StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(false));
    }

    EXPECT_FALSE(wt.Rollback());
    EXPECT_TRUE(wt.m_isTransactionActive);
    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, rollback_successful)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");
    wt.m_isTransactionActive = true;

    {
        InSequence requireOrderedCallSequence;
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/fileName"))).WillOnce(Return(true));
        EXPECT_CALL(
            *mockFileSystemHelperPtr,
            move(StrPointerMatch("/parentDir/work_transaction/fileName_backup"), StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(true));
    }

    EXPECT_TRUE(wt.Rollback());
}

///////////////////
// Start

TEST_F(WorkTransaction_UT, start_m_isTransactionActive_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = true;
    }

    // call function
    EXPECT_FALSE(wt.Start());

    EXPECT_TRUE(wt.m_isTransactionActive);

    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, start_setupAndRecover_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = false;

        // setupAndRecover
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    }

    // call function
    EXPECT_FALSE(wt.Start());
}

TEST_F(WorkTransaction_UT, start_noBackup_createRecursive_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = false;

        // setupAndRecover
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

        // Check if BACKUP exists -> no (= else branch)
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

        // Create work_transaction directory if using it and it does not exist
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    createRecursive(
                        StrPointerMatch("/parentDir/work_transaction"), FileSystemHelper::FileType::E_IS_DIRECTORY, true))
            .WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.Start());
}

TEST_F(WorkTransaction_UT, start_noBackup_copyWorkingToTemp_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = false;

        // setupAndRecover
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

        // Check if BACKUP exists -> no (= else branch)
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

        // Create work_transaction directory if using it and it does not exist
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    createRecursive(
                        StrPointerMatch("/parentDir/work_transaction"), FileSystemHelper::FileType::E_IS_DIRECTORY, true))
            .WillOnce(Return(true));

        // Copy WORKING -> TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    copyRecursive(StrPointerMatch("/parentDir/fileName"),
                                  StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.Start());
}

TEST_F(WorkTransaction_UT, start_noBackup_moveTEMP_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = false;

        // setupAndRecover
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

        // Check if BACKUP exists -> no (= else branch)
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

        // Create work_transaction directory if using it and it does not exist
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    createRecursive(
                        StrPointerMatch("/parentDir/work_transaction"), FileSystemHelper::FileType::E_IS_DIRECTORY, true))
            .WillOnce(Return(true));

        // Copy WORKING -> TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    copyRecursive(StrPointerMatch("/parentDir/fileName"),
                                  StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // move TEMP -> BACKUP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    move(StrPointerMatch("/parentDir/work_transaction/fileName_temp"),
                         StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.Start());
}

TEST_F(WorkTransaction_UT, start_noBackup_successful)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = false;

        // setupAndRecover
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

        // Check if BACKUP exists -> no (= else branch)
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

        // Create work_transaction directory if using it and it does not exist
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    createRecursive(
                        StrPointerMatch("/parentDir/work_transaction"), FileSystemHelper::FileType::E_IS_DIRECTORY, true))
            .WillOnce(Return(true));

        // Copy WORKING -> TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    copyRecursive(StrPointerMatch("/parentDir/fileName"),
                                  StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // move TEMP -> BACKUP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    move(StrPointerMatch("/parentDir/work_transaction/fileName_temp"),
                         StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(true));

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));
    }

    // call function
    EXPECT_TRUE(wt.Start());

    EXPECT_TRUE(wt.m_isTransactionActive);

    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, start_synchronize_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = false;

        // setupAndRecover
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

        // Check if BACKUP exists -> yes
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.Start());
}

TEST_F(WorkTransaction_UT, start_Backup_successful)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = false;

        // setupAndRecover
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

        // Check if BACKUP exists -> yes
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));
    }

    // call function
    EXPECT_TRUE(wt.Start());

    EXPECT_TRUE(wt.m_isTransactionActive);

    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

///////////////////
// RecoverFailed

TEST_F(WorkTransaction_UT, recoverFailed_m_isTransactionActive_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;
        // m_isTransactionActive
        wt.m_isTransactionActive = true;
    }

    // call function
    EXPECT_FALSE(wt.RecoverFailed());

    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, recoverFailed_setupAndRecover_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = false;

        // setupAndRecover
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    }

    // call function
    EXPECT_FALSE(wt.RecoverFailed());
}

TEST_F(WorkTransaction_UT, recoverFailed_synchronize_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = false;

        // setupAndRecover
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.RecoverFailed());
}

TEST_F(WorkTransaction_UT, recoverFailed_success)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = false;

        // setupAndRecover
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/fileName")))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));
    }

    // call function
    EXPECT_TRUE(wt.RecoverFailed());
}

///////////////////
// Commit

TEST_F(WorkTransaction_UT, commit_m_isTransactionActive_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = false;
    }

    // call function
    EXPECT_FALSE(wt.Commit());

    EXPECT_FALSE(wt.m_isTransactionActive);
}

TEST_F(WorkTransaction_UT, commit_synchronize_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = true;

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.Commit());

    EXPECT_TRUE(wt.m_isTransactionActive);
    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, commit_moveBtT_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = true;

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));

        // move BACKUP to TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    move(StrPointerMatch("/parentDir/work_transaction/fileName_backup"),
                         StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.Commit());

    EXPECT_TRUE(wt.m_isTransactionActive);
    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, commit_removeTemp_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = true;

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));

        // move BACKUP to TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    move(StrPointerMatch("/parentDir/work_transaction/fileName_backup"),
                         StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // remove TEMP
        EXPECT_CALL(
            *mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.Commit());

    EXPECT_TRUE(wt.m_isTransactionActive);
    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, commit_synchronize2_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = true;

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));

        // move BACKUP to TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    move(StrPointerMatch("/parentDir/work_transaction/fileName_backup"),
                         StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // remove TEMP
        EXPECT_CALL(
            *mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.Commit());

    EXPECT_TRUE(wt.m_isTransactionActive);
    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, commit_successful)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = true;

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));

        // move BACKUP to TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    move(StrPointerMatch("/parentDir/work_transaction/fileName_backup"),
                         StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // remove TEMP
        EXPECT_CALL(
            *mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));
    }

    // call function
    EXPECT_TRUE(wt.Commit());

    EXPECT_FALSE(wt.m_isTransactionActive);
}

///////////////////
// Flush

TEST_F(WorkTransaction_UT, flush_m_isTransactionActive_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = false;
    }

    // call function
    EXPECT_FALSE(wt.Flush());

    EXPECT_FALSE(wt.m_isTransactionActive);
}

TEST_F(WorkTransaction_UT, flush_synchronize_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = true;

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.Flush());

    EXPECT_TRUE(wt.m_isTransactionActive);
    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, flush_moveBtT_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = true;

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));

        // move BACKUP to TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    move(StrPointerMatch("/parentDir/work_transaction/fileName_backup"),
                         StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.Flush());

    EXPECT_TRUE(wt.m_isTransactionActive);
    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, flush_removeTemp_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = true;

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));

        // move BACKUP to TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    move(StrPointerMatch("/parentDir/work_transaction/fileName_backup"),
                         StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // remove TEMP
        EXPECT_CALL(
            *mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.Flush());

    EXPECT_TRUE(wt.m_isTransactionActive);
    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, flush_copyWtT_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = true;

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));

        // move BACKUP to TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    move(StrPointerMatch("/parentDir/work_transaction/fileName_backup"),
                         StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // remove TEMP
        EXPECT_CALL(
            *mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // Copy WORKING -> TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    copyRecursive(StrPointerMatch("/parentDir/fileName"),
                                  StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.Flush());

    EXPECT_TRUE(wt.m_isTransactionActive);
    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, flush_moveTtB_fails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = true;

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));

        // move BACKUP to TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    move(StrPointerMatch("/parentDir/work_transaction/fileName_backup"),
                         StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // remove TEMP
        EXPECT_CALL(
            *mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // Copy WORKING -> TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    copyRecursive(StrPointerMatch("/parentDir/fileName"),
                                  StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // move TEMP to BACKUP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    move(StrPointerMatch("/parentDir/work_transaction/fileName_temp"),
                         StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(false));
    }

    // call function
    EXPECT_FALSE(wt.Flush());

    EXPECT_TRUE(wt.m_isTransactionActive);
    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

TEST_F(WorkTransaction_UT, flush_successful)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
        .WillOnce(Return(utils::pmr::String("/parentDir/work_transaction")));
    WorkTransaction wt = WorkTransaction("/parentDir", "fileName");

    {
        InSequence requireOrderedCallSequence;

        // m_isTransactionActive
        wt.m_isTransactionActive = true;

        // synchronize
        EXPECT_CALL(*mockFileSystemHelperPtr, synchronize()).WillOnce(Return(true));

        // move BACKUP to TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    move(StrPointerMatch("/parentDir/work_transaction/fileName_backup"),
                         StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // remove TEMP
        EXPECT_CALL(
            *mockFileSystemHelperPtr, removeRecursive(StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // Copy WORKING -> TEMP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    copyRecursive(StrPointerMatch("/parentDir/fileName"),
                                  StrPointerMatch("/parentDir/work_transaction/fileName_temp")))
            .WillOnce(Return(true));

        // move TEMP to BACKUP
        EXPECT_CALL(*mockFileSystemHelperPtr,
                    move(StrPointerMatch("/parentDir/work_transaction/fileName_temp"),
                         StrPointerMatch("/parentDir/work_transaction/fileName_backup")))
            .WillOnce(Return(true));
    }

    // call function
    EXPECT_TRUE(wt.Flush());

    EXPECT_TRUE(wt.m_isTransactionActive);
    // Set transaction to inactive to avoid rollback in destructor
    wt.m_isTransactionActive = false;
}

}  //namespace work_tran_ut

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
