//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <fcntl.h>
#include <gtest/gtest.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
EXCLUDE_COVERAGE_END

#define private public
#include "core/system_calls.h"
#undef private

using namespace bosch::vrte::log;

/// @brief System Call wrapper methods Unit-Tests
///
/// @page SysCallsUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: SysCallsTest
///    :id: TS_UT_SysCallsTest
///    :status: accepted
///    :tests: SC_LOG_CORE
///    :satisfied_by: UT_CT_BT_TESTFILE_SYSCALLS
///    :tags: test_interface, no_test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - Verify the behavior and return values of the wrapper methods for various system calls.
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
///    3. The requirements-based tests are performed on SWE.6 i.e Binary test level, and hence excluded from this unit-test.
///
///@endverbatim

namespace system_call_ut {

TEST(SysCallsTest, OsSignal_CallOsSignal_Success) {
    EXPECT_NE(OsSignal(SIGPIPE, SIG_IGN), SIG_ERR);
}

TEST(SysCallsTest, OsUmask_UmaskValueIsConfigured_Success) {
    // arrange
    mode_t value = 0444;
    mode_t verifyed = 0;
    mode_t backup = 0;

    // act
    // set unmask value
    backup = OsUmask(value);
    // change back and get configured value
    verifyed = OsUmask(backup);

    // assert
    EXPECT_EQ(value, verifyed);
}

TEST(SysCallsTest, OsUnlink_RemoveFile_Success) {
    // arrange
    const char *path = "OsUnlink";
    int open_ret = open(path, O_CREAT | O_RDWR, S_IRWXU);

    // act
    int close_ret = close(open_ret);
    int unlink_ret = OsUnlink(path);

    // assert
    EXPECT_GT(open_ret, 0);
    EXPECT_EQ(close_ret, 0);
    EXPECT_EQ(unlink_ret, 0);
}

TEST(SysCallsTest, OsMkfifo_Createfifo_Success) {
    // arrange
    struct stat info;
    const char *path = "OsMkfifo";

    // act
    int mkfifo_ret = OsMkfifo(path, S_IRUSR);
    int stat_ret = stat(path, &info);
    int unlink_ret = unlink(path);

    // assert
    EXPECT_EQ(mkfifo_ret, 0);
    EXPECT_EQ(stat_ret, 0);
    ASSERT_TRUE(S_ISFIFO(info.st_mode));
    EXPECT_EQ(unlink_ret, 0);
}

TEST(SysCallsTest, OsMkdir_CreateDir_Success) {
    // arrange
    const char *path = "OsMkdir";
    struct stat info;

    // act
    int mkdir_ret = OsMkdir(path, S_IRUSR);
    int stat_ret = stat(path, &info);
    int rmdir_ret = rmdir(path);

    // assert
    EXPECT_EQ(mkdir_ret, 0);
    EXPECT_EQ(stat_ret, 0);
    ASSERT_TRUE(S_ISDIR(info.st_mode));
    EXPECT_EQ(rmdir_ret, 0);
}

TEST(SysCallsTest, OsStat_CheckFileAttribute_Success) {
    // arrange
    const char *path = "OsStat";
    struct stat info;
    int open_ret = open(path, O_CREAT | O_RDWR, S_IRWXU);

    // act
    int stat_ret = OsStat(path, &info);
    int close_ret = close(open_ret);
    int unlink_ret = unlink(path);

    // assert
    EXPECT_GT(open_ret, 0);
    EXPECT_EQ(stat_ret, 0);
    ASSERT_TRUE(S_ISREG(info.st_mode));
    EXPECT_EQ(close_ret, 0);
    EXPECT_EQ(unlink_ret, 0);
}

TEST(SysCallsTest, OsChown_ChangeOwnership_Success) {
    // arrange
    const char *path = "OsChown";
    uid_t uid = 100;
    gid_t gid = 200;
    struct stat info;
    int open_ret = open(path, O_CREAT | O_RDWR, S_IRWXU);

    // act
    int chown_ret = OsChown(path, uid, gid);
    int stat_ret = OsStat(path, &info);
    int close_ret = close(open_ret);
    int unlink_ret = unlink(path);

    // assert
    EXPECT_GT(open_ret, 0);
    EXPECT_EQ(chown_ret, 0);
    EXPECT_EQ(stat_ret, 0);
    EXPECT_EQ(info.st_uid, uid);
    EXPECT_EQ(info.st_gid, gid);
    EXPECT_EQ(close_ret, 0);
    EXPECT_EQ(unlink_ret, 0);
}

TEST(SysCallsTest, OsOpen_CreateFile_Success) {
    // arrange
    struct stat info;
    const char *path = "OsOpen";

    // act
    int mkfifo_ret = mkfifo(path, S_IRUSR);
    int open_ret = OsOpen(path, O_RDONLY | O_NONBLOCK);
    int stat_ret = stat(path, &info);
    int close_ret = close(open_ret);
    int unlink_ret = unlink(path);

    // assert
    EXPECT_EQ(mkfifo_ret, 0);
    EXPECT_GT(open_ret, 0);
    EXPECT_EQ(stat_ret, 0);
    ASSERT_TRUE(S_ISFIFO(info.st_mode));
    EXPECT_EQ(close_ret, 0);
    EXPECT_EQ(unlink_ret, 0);
}

TEST(SysCallsTest, OsClose_CloseFile_Success) {
    // arrange
    const char *path = "OsClose";

    // act
    int open_ret = open(path, O_CREAT | O_RDWR, S_IRWXU);
    int close_ret = OsClose(open_ret);
    int unlink_ret = unlink(path);

    // assert
    EXPECT_GT(open_ret, 0);
    EXPECT_EQ(close_ret, 0);
    EXPECT_EQ(unlink_ret, 0);
}

TEST(SysCallsTest, OsRead_ReadFile_Success) {
    // arrange
    const char *path = "OsRead";
    int input = 100;
    int output = 0;

    // act
    int open_ret = open(path, O_CREAT | O_RDWR, S_IRWXU);
    ssize_t write_ret = write(open_ret, &input, sizeof(input));
    off_t offset = lseek(open_ret, 0, SEEK_SET);
    ssize_t read_ret = OsRead(open_ret, &output, sizeof(output));
    int close_ret = close(open_ret);
    int unlink_ret = unlink(path);

    // assert
    EXPECT_GT(open_ret, 0);
    EXPECT_EQ(write_ret, sizeof(input));
    EXPECT_EQ(offset, 0);
    EXPECT_EQ(read_ret, sizeof(output));
    EXPECT_EQ(write_ret, read_ret);
    EXPECT_EQ(close_ret, 0);
    EXPECT_EQ(unlink_ret, 0);
}

TEST(SysCallsTest, OsWritev_WriteFile_Success) {
    // arrange
    const char *path = "OsWritev";
    int input = 200;
    int output = 0;
    struct iovec iov = {&input, sizeof(input)};

    // act
    int open_ret = open(path, O_CREAT | O_RDWR, S_IRWXU);
    ssize_t write_ret = OsWritev(open_ret, &iov, 1);
    off_t offset = lseek(open_ret, 0, SEEK_SET);
    ssize_t read_ret = read(open_ret, &output, sizeof(output));
    int close_ret = close(open_ret);
    int unlink_ret = unlink(path);

    // assert
    EXPECT_GT(open_ret, 0);
    EXPECT_EQ(write_ret, sizeof(input));
    EXPECT_EQ(offset, 0);
    EXPECT_EQ(read_ret, sizeof(output));
    EXPECT_EQ(write_ret, read_ret);
    EXPECT_EQ(close_ret, 0);
    EXPECT_EQ(unlink_ret, 0);
}

TEST(SysCallsTest, OsCompare_exchange_strong_True) {
    // arrange
    std::atomic_size_t index;
    size_t current_index;
    size_t new_index;
    index.store(0U, std::memory_order_relaxed);
    current_index = index.load(std::memory_order_relaxed);
    new_index = 1U;

    // act
    bool result = OsCompare_exchange_strong(index, current_index, new_index, std::memory_order_relaxed);

    // assert
    ASSERT_TRUE(result);
}

TEST(SysCallsTest, OsCompare_exchange_strong_False) {
    // arrange
    std::atomic_size_t index;
    size_t current_index;
    size_t new_index;
    index.store(0U, std::memory_order_relaxed);
    current_index = 1U;
    new_index = 1U;

    // act
    bool result = OsCompare_exchange_strong(index, current_index, new_index, std::memory_order_relaxed);

    // assert
    ASSERT_FALSE(result);
}

} // namespace system_call_ut
