/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "utils/global_constants.h"

#include "ara/per/per_error_domain.h"

#include "ara/core/result.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

using ara::per::PerErrc;
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Assign;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::StrEq;
using ::testing::WithArgs;

// stub for std::time function test
static bool happen_time_error { false };

namespace std
{

time_t
mock_time(time_t* timer)
{
    if (happen_time_error)
    {
        return static_cast<time_t>(-1);
    }
    return std::time(timer);
}
}  // namespace std

// mock_posix redefines POSIX APIs to allow us to mock them with mock_posix. We need to include the cpp source file of
// the class under test in order for the changes to apply in the tested class. the overwrites need to then be undefined
// with unmock_posix to only affect the class under test.
#define private public
#define protected public
#include "tests/mocks/mock_logging.h"

// clang-format off
#include "tests/mocks/mock_posix.h"
#define time mock_time
#include "utils/file_system_helper.cpp"
#include "tests/mocks/unmock_posix.h"
// clang-format on

using utils::FileSystemHelper;

struct dirent* s_dir_entry;

class FileSystemHelper_UT : public testing::Test
{
public:
    static constexpr const mode_t SPECIAL_MODE = 0xffffffff;
    static constexpr const mode_t MODE_600 = static_cast<mode_t>(S_IRUSR | S_IWUSR);

    static void
    SetUpTestSuite()
    {
        mock_posix = new MockPosix();

        s_dir_entry = static_cast<dirent*>(malloc(sizeof(struct dirent)));
    }

    static void
    TearDownTestSuite()
    {
        delete mock_posix;
        mock_posix = nullptr;

        delete s_dir_entry;
        s_dir_entry = nullptr;
    }

    void
    SetUp() override
    {
        strcpy(m_path, "path");
        strcpy(m_src_path, "srcpath");
        strcpy(m_dest_path, "destpath");
        strcpy(m_create_path, "/a/12/BCD/9876");
        errno = EACCES;  // simulate "permission denied"
    }

    void
    TearDown() override
    {
        Mock::VerifyAndClearExpectations(mock_posix);
        memset(&m_dir_entry, 0, sizeof(struct dirent));
    }

    static char*
    own_realpath(const char* path, char* resolved_path)
    {
        if (path && resolved_path)
        {
            strcpy(resolved_path, path);
        }
        if (path)
        {
            return resolved_path;
        }
        else
        {
            return nullptr;
        }
    }

    template <mode_t MODE, ssize_t LENGTH = 0>
    static int
    own_stat(const char*, struct stat* buf)
    {
        memset(buf, 0, sizeof(struct stat));
        buf->st_size = LENGTH;
        buf->st_mode = MODE;
        buf->st_blocks = (LENGTH + 511U) / 512U;
        if (MODE == SPECIAL_MODE)
        {
            return -1;
        }
        else
        {
            return 0;
        }
    }

    template <unsigned long SIZE = 0>
    static int
    own_statvfs(const char*, struct statvfs* buf)
    {
        memset(buf, 0, sizeof(struct statvfs));
        buf->f_bsize = SIZE;
        return 0;
    }

    template <mode_t MODE, ssize_t LENGTH>
    static int
    own_fstat(int fd, struct stat* buf)
    {
        (void)fd;
        memset(buf, 0, sizeof(struct stat));
        buf->st_size = LENGTH;
        buf->st_blksize = LENGTH;
        buf->st_mode = MODE;
        buf->st_blocks = (LENGTH + 511U) / 512U;
        if (MODE == SPECIAL_MODE)
        {
            return -1;
        }
        else
        {
            return 0;
        }
    }

    static int
    own_utime(const char*, const struct utimbuf* buf)
    {
        return 0;
    }

    char m_path[PATH_MAX];
    char m_src_path[PATH_MAX];
    char m_dest_path[PATH_MAX];
    char m_create_path[PATH_MAX];
    struct dirent m_dir_entry;
};

namespace file_system_helper_ut
{

/// @brief Unit tests for file system helper
///
/// @page FileSystemHelperUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: File System Helper
///      :id: TS_UT_FILE_SYSTEM_HELPER
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  FileSystemHelper implementation together with its functions are tested.
///
/// @endverbatim
/// @}

///////////// appendToPath

/// @brief appendToPath_destination_too_big Test
///
/// **Test Result**: run appendToPath_destination_too_big successful
TEST_F(FileSystemHelper_UT, appendToPath_destination_too_big)
{
    char dest[PATH_MAX + 1];
    memset(dest, 'x', sizeof(dest));
    dest[PATH_MAX] = 0;
    EXPECT_FALSE(FileSystemHelper::appendToPath(sizeof(dest), nullptr, "name"));
    EXPECT_EQ(static_cast<size_t>(PATH_MAX), strlen(dest));
}

/// @brief appendToPath_dest_nullptr Test
///
/// **Test Result**: run appendToPath_dest_nullptr successful
TEST_F(FileSystemHelper_UT, appendToPath_dest_nullptr)
{
    char dest[256];
    memset(dest, 'x', sizeof(dest));
    dest[sizeof(dest) - 1] = 0;
    EXPECT_FALSE(FileSystemHelper::appendToPath(sizeof(dest), nullptr, "name"));
    EXPECT_EQ(static_cast<size_t>(255), strlen(dest));  // "dest" should be unchanged
}

/// @brief appendToPath_first_nullptr Test
///
/// **Test Result**: run appendToPath_first_nullptr successful
TEST_F(FileSystemHelper_UT, appendToPath_first_nullptr)
{
    char dest[256];
    memset(dest, 'x', sizeof(dest));
    dest[sizeof(dest) - 1] = 0;
    EXPECT_FALSE(FileSystemHelper::appendToPath(sizeof(dest), dest, nullptr));
    EXPECT_EQ(static_cast<size_t>(255), strlen(dest));  // "dest" should be unchanged
}

/// @brief appendToPath_to_short Test
///
/// **Test Result**: run appendToPath_to_short successful
TEST_F(FileSystemHelper_UT, appendToPath_to_short)
{
    char dest[1];
    dest[0] = 0;
    EXPECT_FALSE(FileSystemHelper::appendToPath(0, dest, "name"));
    EXPECT_EQ(static_cast<size_t>(0), strlen(dest));  // "dest" should be unchanged
}

/// @brief appendToPath_does_not_fit_very_short Test
///
/// **Test Result**: run appendToPath_does_not_fit_very_short successful
TEST_F(FileSystemHelper_UT, appendToPath_does_not_fit_very_short)
{
    char dest[1];
    dest[0] = 0;
    EXPECT_FALSE(FileSystemHelper::appendToPath(sizeof(dest), dest, "name"));
    EXPECT_EQ(static_cast<size_t>(0), strlen(dest));  // "dest" should be unchanged
}

/// @brief appendToPath_does_not_fit Test
///
/// **Test Result**: run appendToPath_does_not_fit successful
TEST_F(FileSystemHelper_UT, appendToPath_does_not_fit)
{
    char dest[12];
    memset(dest, 'x', sizeof(dest));
    dest[11] = 0;
    EXPECT_FALSE(FileSystemHelper::appendToPath(sizeof(dest), dest, "name"));
    EXPECT_EQ(0, strcmp(dest, "xxxxxxxxxxx"));  // "dest" should be unchanged
}

/// @brief appendToPath_success Test
///
/// **Test Result**: run appendToPath_success successful
TEST_F(FileSystemHelper_UT, appendToPath_success)
{
    char dest[13];
    strcpy(dest, "dest");
    dest[sizeof(dest) - 1] = 0;
    EXPECT_TRUE(FileSystemHelper::appendToPath(sizeof(dest), dest, "name"));
    EXPECT_EQ(0, strcmp(dest, "dest/name"));
}

///////////// checkForSkipping

/// @brief checkForSkipping_nullptr Test
///
/// **Test Result**: run checkForSkipping_nullptr successful
TEST_F(FileSystemHelper_UT, checkForSkipping_nullptr)
{
    EXPECT_FALSE(FileSystemHelper::checkForSkipping(nullptr));
}

/// @brief checkForSkipping_no_skip Test
///
/// **Test Result**: run checkForSkipping_no_skip successful
TEST_F(FileSystemHelper_UT, checkForSkipping_no_skip)
{
    EXPECT_FALSE(FileSystemHelper::checkForSkipping("path"));
}

/// @brief checkForSkipping_dot_skip Test
///
/// **Test Result**: run checkForSkipping_dot_skip successful
TEST_F(FileSystemHelper_UT, checkForSkipping_dot_skip)
{
    EXPECT_TRUE(FileSystemHelper::checkForSkipping("."));
}

/// @brief checkForSkipping_double_dot_skip Test
///
/// **Test Result**: run checkForSkipping_double_dot_skip successful
TEST_F(FileSystemHelper_UT, checkForSkipping_double_dot_skip)
{
    EXPECT_TRUE(FileSystemHelper::checkForSkipping(".."));
}

///////////// fileRemove

/// @brief fileRemove_success Test
///
/// **Test Result**: run fileRemove_success successful
TEST_F(FileSystemHelper_UT, fileRemove_success)
{
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileRemove("path"));
}

/// @brief fileRemove_failure Test
///
/// **Test Result**: run fileRemove_failure successful
TEST_F(FileSystemHelper_UT, fileRemove_failure)
{
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::fileRemove("path"));
}

/// @brief fileRemove_nullptr Test
///
/// **Test Result**: run fileRemove_nullptr successful
TEST_F(FileSystemHelper_UT, fileRemove_nullptr)
{
    EXPECT_FALSE(FileSystemHelper::fileRemove(nullptr));
}

///////////// openFd
/// @brief openFd_nullcheck_failure Test
///
/// **Test Result**: run openFd_nullcheck_failure successful
TEST_F(FileSystemHelper_UT, openFd_nullcheck_failure)
{
    EXPECT_EQ(FileSystemHelper::openFd(nullptr, O_RDONLY), -1);
}

/// @brief openFd_open_failure Test
///
/// **Test Result**: run openFd_open_failure successful
TEST_F(FileSystemHelper_UT, openFd_open_failure)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1));
    EXPECT_EQ(FileSystemHelper::openFd("path", O_RDONLY), -1);
}

/// @brief openFd_normal_success Test
///
/// **Test Result**: run openFd_normal_success successful
TEST_F(FileSystemHelper_UT, openFd_normal_success)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_EQ(FileSystemHelper::openFd("path", O_RDONLY), 1);
}

/// @brief openFd_success_after_signal Test
///
/// **Test Result**: run openFd_success_after_signal successful
TEST_F(FileSystemHelper_UT, openFd_success_after_signal)
{
    errno = EINTR;  // simulate "signal"
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1)).WillOnce(Return(1));
    EXPECT_EQ(FileSystemHelper::openFd("path", O_RDONLY), 1);
}

///////////// closeFd

/// @brief closeFd_normal_success Test
///
/// **Test Result**: run closeFd_normal_success successful
TEST_F(FileSystemHelper_UT, closeFd_normal_success)
{
    EXPECT_CALL(*mock_posix, Close(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::closeFd(5));
}

/// @brief closeFd_failure Test
///
/// **Test Result**: run closeFd_failure successful
TEST_F(FileSystemHelper_UT, closeFd_failure)
{
    EXPECT_CALL(*mock_posix, Close(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::closeFd(5));
}

/// @brief closeFd_success_after_signal Test
///
/// **Test Result**: run closeFd_success_after_signal successful
TEST_F(FileSystemHelper_UT, closeFd_success_after_signal)
{
    errno = EINTR;  // simulate "signal"
    EXPECT_CALL(*mock_posix, Close(_)).WillOnce(Return(-1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::closeFd(5));
}

///////////// directoryRemoveElement

/// @brief directoryRemoveElement_path_nullptr_fails
///
/// **Test Result**: run directoryRemoveElement_path_nullptr_fails successful
TEST_F(FileSystemHelper_UT, directoryRemoveElement_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryRemoveElement(nullptr, "dname", 0));
}

/// @brief directoryRemoveElement_d_name_nullptr_fails
///
/// **Test Result**: run directoryRemoveElement_d_name_nullptr_fails successful
TEST_F(FileSystemHelper_UT, directoryRemoveElement_d_name_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryRemoveElement(m_path, nullptr, 0));
}

/// @brief directoryRemoveElement_direntry_result_is_skipped Test
///
/// **Test Result**: run directoryRemoveElement_direntry_result_is_skipped successful
TEST_F(FileSystemHelper_UT, directoryRemoveElement_direntry_result_is_skipped)
{
    EXPECT_TRUE(FileSystemHelper::directoryRemoveElement(m_path, ".", 0));
}

/// @brief directoryRemoveElement_appendToPath_failes Test
///
/// **Test Result**: run directoryRemoveElement_appendToPath_failes successful
TEST_F(FileSystemHelper_UT, directoryRemoveElement_appendToPath_failes)
{
    char path[PATH_MAX];
    memset(path, 'x', sizeof(path));
    path[PATH_MAX - 1] = 0;
    EXPECT_FALSE(FileSystemHelper::directoryRemoveElement(path, "filename", 0));
}

/// @brief directoryRemoveElement_getFileType_wrong_type Test
///
/// **Test Result**: run directoryRemoveElement_getFileType_wrong_type successful
TEST_F(FileSystemHelper_UT, directoryRemoveElement_getFileType_wrong_type)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>));
    EXPECT_FALSE(FileSystemHelper::directoryRemoveElement(m_path, "filename", 0));
}

/// @brief directoryRemoveElement_one_file_fails Test
///
/// **Test Result**: run directoryRemoveElement_one_file_fails successful
TEST_F(FileSystemHelper_UT, directoryRemoveElement_one_file_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryRemoveElement(m_path, "filename", 0));
}

/// @brief directoryRemoveElement_one_file_success Test
///
/// **Test Result**: run directoryRemoveElement_one_file_success successful
TEST_F(FileSystemHelper_UT, directoryRemoveElement_one_file_success)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryRemoveElement(m_path, "filename", 0));
}

/// @brief directoryRemoveElement_one_directory_success Test
///
/// **Test Result**: run directoryRemoveElement_one_directory_success successful
TEST_F(FileSystemHelper_UT, directoryRemoveElement_one_directory_success)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Rmdir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryRemoveElement(m_path, "filename", 0));
}

/// @brief directoryRemoveElement_one_directory_fails Test
///
/// **Test Result**: run directoryRemoveElement_one_directory_fails successful
TEST_F(FileSystemHelper_UT, directoryRemoveElement_one_directory_fails)
{
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_FALSE(FileSystemHelper::directoryRemoveElement(m_path, "filename", 0));
}

///////////// directoryRemove

/// @brief directoryRemove_nullptr_path Test
///
/// **Test Result**: run directoryRemove_nullptr_path successful
TEST_F(FileSystemHelper_UT, directoryRemove_nullptr_path)
{
    EXPECT_FALSE(FileSystemHelper::directoryRemove(nullptr));
}

/// @brief directoryRemove_opendir_fails Test
///
/// **Test Result**: run directoryRemove_opendir_fails successful
TEST_F(FileSystemHelper_UT, directoryRemove_opendir_fails)
{
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(nullptr));
    EXPECT_FALSE(FileSystemHelper::directoryRemove(m_path));
}

/// @brief directoryRemove_empty_directory_success Test
///
/// **Test Result**: run directoryRemove_empty_directory_success successful
TEST_F(FileSystemHelper_UT, directoryRemove_empty_directory_success)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Rmdir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryRemove(m_path));
}

/// @brief directoryRemove with the recursion limit reached
///
/// **Test Result**: returns false
TEST_F(FileSystemHelper_UT, directoryRemove_recursion_fail)
{
    EXPECT_FALSE(FileSystemHelper::directoryRemove(m_path, utils::GlobalConstants::DIR_RECURSION_LIMIT + 1));
}

/// @brief directoryRemove_readdir_fails Test
///
/// **Test Result**: run directoryRemove_readdir_fails successful
TEST_F(FileSystemHelper_UT, directoryRemove_readdir_fails)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(DoAll(Assign(&errno, 5), Return(nullptr)));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_FALSE(FileSystemHelper::directoryRemove(m_path));

    errno = 0;  // Set errno back to 0 for the next test
}

/// @brief directoryRemove_empty_directory_rmdir_fails Test
///
/// **Test Result**: run directoryRemove_empty_directory_rmdir_fails successful
TEST_F(FileSystemHelper_UT, directoryRemove_empty_directory_rmdir_fails)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Rmdir(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryRemove(m_path));
}

/// @brief directoryRemove_empty_directory_close_fails Test
///
/// **Test Result**: run directoryRemove_empty_directory_close_fails successful
TEST_F(FileSystemHelper_UT, directoryRemove_empty_directory_close_fails)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryRemove(m_path));
}

/// @brief directoryRemove_direntry_result_is_error Test
///
/// **Test Result**: run directoryRemove_direntry_result_is_error successful
TEST_F(FileSystemHelper_UT, directoryRemove_direntry_result_is_error)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Rmdir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryRemove(m_path));
}

/// @brief directoryRemove_directoryRemoveElement_failes Test
///
/// **Test Result**: run directoryRemove_directoryRemoveElement_failes successful
TEST_F(FileSystemHelper_UT, directoryRemove_getFileType_wrong_type)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(DoAll(Assign(&m_dir_entry.d_name[0], 'a'), Return(&m_dir_entry)));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>));
    EXPECT_FALSE(FileSystemHelper::directoryRemove(m_path));
}

/// @brief directoryRemove_one_file_success Test
///
/// **Test Result**: run directoryRemove_one_file_success successful
TEST_F(FileSystemHelper_UT, directoryRemove_one_element_success)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_))
        .WillOnce(DoAll(Assign(&m_dir_entry.d_name[0], 'a'), Return(&m_dir_entry)))
        .WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Rmdir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryRemove(m_path));
}

///////////// filePartWrite

/// @brief filePartWrite_fails
///
/// **Test Result**: run filePartWrite_fails successful
TEST_F(FileSystemHelper_UT, filePartWrite_fails)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::filePartWrite(1, memory, sizeof(memory)));
}

/// @brief filePartWrite_interupted_success
///
/// **Test Result**: run filePartWrite_interupted_success successful
TEST_F(FileSystemHelper_UT, filePartWrite_interupted_success)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(1)).WillOnce(Return(sizeof(memory) - 1));
    EXPECT_TRUE(FileSystemHelper::filePartWrite(1, memory, sizeof(memory)));
}

/// @brief filePartWrite_interupted_0bytes_success
///
/// **Test Result**: run filePartWrite_interupted_0bytes_success successful
TEST_F(FileSystemHelper_UT, filePartWrite_interupted_0bytes_success)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(0)).WillOnce(Return(sizeof(memory)));
    EXPECT_TRUE(FileSystemHelper::filePartWrite(1, memory, sizeof(memory)));
}

/// @brief filePartWrite_interupted_by_signal_success
///
/// **Test Result**: run filePartWrite_interupted_by_signal_success successful
TEST_F(FileSystemHelper_UT, filePartWrite_interupted_by_signal_success)
{
    uint8_t memory[4096];
    errno = EINTR;
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(-1)).WillOnce(Return(sizeof(memory)));
    EXPECT_TRUE(FileSystemHelper::filePartWrite(1, memory, sizeof(memory)));
}

/// @brief filePartWrite_return_corrupted_failure
///
/// **Test Result**: run filePartWrite_return_corrupted_failure successful
TEST_F(FileSystemHelper_UT, filePartWrite_return_corrupted_failure)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(sizeof(memory) + 1));
    EXPECT_FALSE(FileSystemHelper::filePartWrite(1, memory, sizeof(memory)));
}

///////////// fileCopyCore

/// @brief fileCopyCore_blt_size_too_big_fails
///
/// **Test Result**: run fileCopyCore_blt_size_too_big_fails successful
TEST_F(FileSystemHelper_UT, fileCopyCore_blt_size_too_big_fails)
{
    uint8_t memory[FileSystemHelper::MAX_BUF_SIZE + 1];
    EXPECT_FALSE(FileSystemHelper::fileCopyCore(1, 2, 0, sizeof(memory)));
}

/// @brief fileCopyCore_blt_size_too_small_fails
///
/// **Test Result**: run fileCopyCore_blt_size_too_small_fails successful
TEST_F(FileSystemHelper_UT, fileCopyCore_blt_size_too_small_fails)
{
    uint8_t memory[FileSystemHelper::MIN_BUF_SIZE - 1];
    EXPECT_FALSE(FileSystemHelper::fileCopyCore(1, 2, 0, sizeof(memory)));
}

/// @brief fileCopyCore_0bytes_success
///
/// **Test Result**: run fileCopyCore_0bytes_success successful
TEST_F(FileSystemHelper_UT, fileCopyCore_0bytes_success)
{
    uint8_t memory[FileSystemHelper::MAX_BUF_SIZE];  // test also "MAX_BUF_SIZE"
    EXPECT_TRUE(FileSystemHelper::fileCopyCore(1, 2, 0, sizeof(memory)));
}

/// @brief fileCopyCore_1block_success
///
/// **Test Result**: run fileCopyCore_1block_success successful
TEST_F(FileSystemHelper_UT, fileCopyCore_1block_success)
{
    uint8_t memory[FileSystemHelper::MIN_BUF_SIZE];  // test also "MIN_BUF_SIZE"
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(sizeof(memory)));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(sizeof(memory)));
    EXPECT_TRUE(FileSystemHelper::fileCopyCore(1, 2, sizeof(memory), sizeof(memory)));
}

/// @brief fileCopyCore_1block_with_signal_success
///
/// **Test Result**: run fileCopyCore_1block_with_signal_success successful
TEST_F(FileSystemHelper_UT, fileCopyCore_1block_with_signal_success)
{
    uint8_t memory[4096];
    errno = EINTR;
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(-1)).WillOnce(Return(sizeof(memory)));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(sizeof(memory)));
    EXPECT_TRUE(FileSystemHelper::fileCopyCore(1, 2, sizeof(memory), sizeof(memory)));
}

/// @brief fileCopyCore_2blocks_success
///
/// **Test Result**: run fileCopyCore_2blocks_success successful
TEST_F(FileSystemHelper_UT, fileCopyCore_2blocks_success)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(sizeof(memory) / 2)).WillOnce(Return(sizeof(memory) / 2));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(sizeof(memory) / 2)).WillOnce(Return(sizeof(memory) / 2));
    EXPECT_TRUE(FileSystemHelper::fileCopyCore(1, 2, sizeof(memory), sizeof(memory)));
}

/// @brief fileCopyCore_2blocks_with_zero_block_success
///
/// **Test Result**: run fileCopyCore_2blocks_with_zero_block_success successful
TEST_F(FileSystemHelper_UT, fileCopyCore_2blocks_with_zero_block_success)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(0)).WillOnce(Return(sizeof(memory)));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(0)).WillOnce(Return(sizeof(memory)));
    EXPECT_TRUE(FileSystemHelper::fileCopyCore(1, 2, sizeof(memory), sizeof(memory)));
}

/// @brief fileCopyCore_read_return_corrupted_failure
///
/// **Test Result**: run fileCopyCore_read_return_corrupted_failure successful
TEST_F(FileSystemHelper_UT, fileCopyCore_read_return_corrupted_failure)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(sizeof(memory) + 1));
    EXPECT_FALSE(FileSystemHelper::fileCopyCore(1, 2, sizeof(memory), sizeof(memory)));
}

/// @brief fileCopyCore_1block_write_failure
///
/// **Test Result**: run fileCopyCore_1block_write_failure successful
TEST_F(FileSystemHelper_UT, fileCopyCore_1block_write_failure)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(sizeof(memory)));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::fileCopyCore(1, 2, sizeof(memory), sizeof(memory)));
}

///////////// fileCopy

/// @brief fileCopy_source_path_nullptr_fails
///
/// **Test Result**: run fileCopy_source_path_nullptr_fails successful
TEST_F(FileSystemHelper_UT, fileCopy_source_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::fileCopy(nullptr, m_dest_path));
}

/// @brief fileCopy_destination_path_nullptr_fails
///
/// **Test Result**: run fileCopy_destination_path_nullptr_fails successful
TEST_F(FileSystemHelper_UT, fileCopy_destination_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, nullptr));
}

/// @brief fileCopy_open_fails
///
/// **Test Result**: run fileCopy_open_fails successful
TEST_F(FileSystemHelper_UT, fileCopy_open_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

/// @brief fileCopy_fstat_fails
///
/// **Test Result**: run fileCopy_fstat_fails successful
TEST_F(FileSystemHelper_UT, fileCopy_fstat_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<SPECIAL_MODE, 0>));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

/// @brief fileCopy_creat_fails
///
/// **Test Result**: run fileCopy_creat_fails successful
TEST_F(FileSystemHelper_UT, fileCopy_creat_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0, 1000>));
    EXPECT_CALL(*mock_posix, Creat(_, MODE_600)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

/// @brief fileCopy_fileCopyCore_fails
///
/// **Test Result**: run fileCopy_fileCopyCore_fails successful
TEST_F(FileSystemHelper_UT, fileCopy_fileCopyCore_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0, 1000>));
    EXPECT_CALL(*mock_posix, Creat(_, MODE_600)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

/// @brief fileCopy_read_0bytes_success
///
/// **Test Result**: run fileCopy_read_0bytes_success successful
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_success)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, MODE_600)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

/// @brief fileCopy_read_0bytes_success
///
/// **Test Result**: run fileCopy_read_0bytes_success successful
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_open_interrputed_success)
{
    errno = EINTR;
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, MODE_600)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

/// @brief fileCopy_read_0bytes_creat_interrputed_success
///
/// **Test Result**: run fileCopy_read_0bytes_creat_interrputed_success successful
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_creat_interrputed_success)
{
    errno = EINTR;
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, MODE_600)).WillOnce(Return(-1)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

/// @brief fileCopy_read_0bytes_adjust_buffer_too_big_success
///
/// **Test Result**: run fileCopy_read_0bytes_adjust_buffer_too_big_success successful
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_adjust_buffer_too_big_success)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0, FileSystemHelper::MAX_BUF_SIZE + 1>));
    EXPECT_CALL(*mock_posix, Creat(_, MODE_600)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(1)).WillOnce(Return(FileSystemHelper::MAX_BUF_SIZE));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(1)).WillOnce(Return(FileSystemHelper::MAX_BUF_SIZE));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

/// @brief fileCopy_read_0bytes_adjust_buffer_too_small_success
///
/// **Test Result**: run fileCopy_read_0bytes_adjust_buffer_too_small_success successful
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_adjust_buffer_too_small_success)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0, 1>));
    EXPECT_CALL(*mock_posix, Creat(_, MODE_600)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

/// @brief fileCopy_read_0bytes_first_close_fails
///
/// **Test Result**: run fileCopy_read_0bytes_first_close_fails successful
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_first_close_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, MODE_600)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

/// @brief fileCopy_read_0bytes_second_close_fails
///
/// **Test Result**: run fileCopy_read_0bytes_second_close_fails successful
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_second_close_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, MODE_600)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

///////////// directoryCopyElement

/// @brief directoryCopyElement_source_path_nullptr_fails
///
/// **Test Result**: run directoryCopyElement_source_path_nullptr_fails successful
TEST_F(FileSystemHelper_UT, directoryCopyElement_source_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(nullptr, m_dest_path, "dname", 0));
}

/// @brief directoryCopyElement_destination_path_nullptr_fails
///
/// **Test Result**: run directoryCopyElement_destination_path_nullptr_fails successful
TEST_F(FileSystemHelper_UT, directoryCopyElement_destination_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(m_src_path, nullptr, "dname", 0));
}

/// @brief directoryCopyElement_d_name_nullptr_fails
///
/// **Test Result**: run directoryCopyElement_d_name_nullptr_fails successful
TEST_F(FileSystemHelper_UT, directoryCopyElement_d_name_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, nullptr, 0));
}

/// @brief directoryCopyElement_skipped_success
///
/// **Test Result**: run directoryCopyElement_skipped_success successful
TEST_F(FileSystemHelper_UT, directoryCopyElement_skipped_success)
{
    EXPECT_TRUE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, ".", 0));
}

/// @brief directoryCopyElement_first_appendToPath_fails
///
/// **Test Result**: run directoryCopyElement_first_appendToPath_fails successful
TEST_F(FileSystemHelper_UT, directoryCopyElement_first_appendToPath_fails)
{
    char path[PATH_MAX];
    memset(path, 'x', sizeof(path));
    path[PATH_MAX - 1] = 0;
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(path, m_dest_path, "dname", 0));
}

/// @brief directoryCopyElement_second_appendToPath_fails
///
/// **Test Result**: run directoryCopyElement_second_appendToPath_fails successful
TEST_F(FileSystemHelper_UT, directoryCopyElement_second_appendToPath_fails)
{
    char path[PATH_MAX];
    memset(path, 'x', sizeof(path));
    path[PATH_MAX - 1] = 0;
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(m_src_path, path, "dname", 0));
}

/// @brief directoryCopyElement_wrong_type
///
/// **Test Result**: run directoryCopyElement_wrong_type successful
TEST_F(FileSystemHelper_UT, directoryCopyElement_wrong_type)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<SPECIAL_MODE>));
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, "dname", 0));
}

/// @brief directoryCopyElement_directoryCopy_fails
///
/// **Test Result**: run directoryCopyElement_directoryCopy_fails successful
TEST_F(FileSystemHelper_UT, directoryCopyElement_directoryCopy_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, "dname", 0));
}

/// @brief directoryCopyElement_directoryCopy_success
///
/// **Test Result**: run directoryCopyElement_directoryCopy_success successful
TEST_F(FileSystemHelper_UT, directoryCopyElement_directoryCopy_success)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, "dname", 0));
}

/// @brief directoryCopyElement_fileCopy_fails
///
/// **Test Result**: run directoryCopyElement_fileCopy_fails successful
TEST_F(FileSystemHelper_UT, directoryCopyElement_fileCopy_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, "dname", 0));
}

/// @brief directoryCopyElement_fileCopy_success
///
/// **Test Result**: run directoryCopyElement_fileCopy_success successful
TEST_F(FileSystemHelper_UT, directoryCopyElement_fileCopy_success)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, MODE_600)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, "dname", 0));
}

///////////// directoryCopy

/// @brief directoryCopy_source_path_nullptr_fails
///
/// **Test Result**: run directoryCopy_source_path_nullptr_fails successful
TEST_F(FileSystemHelper_UT, directoryCopy_source_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCopy(nullptr, m_dest_path));
}

/// @brief directoryCopy_destination_path_nullptr_fails
///
/// **Test Result**: run directoryCopy_destination_path_nullptr_fails successful
TEST_F(FileSystemHelper_UT, directoryCopy_destination_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, nullptr));
}

/// @brief directoryCopy_stat_fails
///
/// **Test Result**: run directoryCopy_stat_fails successful
TEST_F(FileSystemHelper_UT, directoryCopy_stat_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<SPECIAL_MODE>));
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path));
}

/// @brief directoryCopy_mkdirdir_fails
///
/// **Test Result**: run directoryCopy_mkdirdir_fails successful
TEST_F(FileSystemHelper_UT, directoryCopy_mkdirdir_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path));
}

/// @brief directoryCopy_opendir_fails
///
/// **Test Result**: run directoryCopy_opendir_fails successful
TEST_F(FileSystemHelper_UT, directoryCopy_opendir_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(nullptr));
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path));
}

/// @brief directoryCopy_readdir_fails
///
/// **Test Result**: run directoryCopy_readdir_fails successful
TEST_F(FileSystemHelper_UT, directoryCopy_readdir_fails)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(DoAll(Assign(&errno, 5), Return(nullptr)));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path));
}

/// @brief directoryCopy_closedir_fails
///
/// **Test Result**: run directoryCopy_closedir_fails successful
TEST_F(FileSystemHelper_UT, directoryCopy_closedir_fails)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_))
        .WillOnce(DoAll(Assign(&m_dir_entry.d_name[0], '.'), Return(&m_dir_entry)))
        .WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path));
}

/// @brief directoryCopy_directoryCopyElement_fails
///
/// **Test Result**: run directoryCopy_directoryCopyElement_fails successful
TEST_F(FileSystemHelper_UT, directoryCopy_directoryCopyElement_fails)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>)).WillOnce(Invoke(own_stat<SPECIAL_MODE>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(DoAll(Assign(&m_dir_entry.d_name[0], 'a'), Return(&m_dir_entry)));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path));
}

/// @brief directoryCopy_success_noerror
///
/// **Test Result**: run directoryCopy_success_noerror successful
TEST_F(FileSystemHelper_UT, directoryCopy_success_noerror)
{
    char dir;  // DIR cannot be instantiated, so take this character is replacement memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_))
        .WillOnce(DoAll(Assign(&m_dir_entry.d_name[0], '.'), Return(&m_dir_entry)))
        .WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path));
}

/// @brief directoryCopy_success_eexist
///
/// **Test Result**: run directoryCopy_success_eexist successful
TEST_F(FileSystemHelper_UT, directoryCopy_success_eexist)
{
    char dir;  // DIR cannot be instantiated, so take this character is replacement memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(DoAll(Assign(&errno, EEXIST), Return(-1)));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_))
        .WillOnce(DoAll(Assign(&m_dir_entry.d_name[0], '.'), Return(&m_dir_entry)))
        .WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path));
}

/// @brief directoryCopy Fails with the recursion limit reached
///
/// **Test Result**: returns false
TEST_F(FileSystemHelper_UT, directoryCopy_recursion_fail)
{
    EXPECT_FALSE(
        FileSystemHelper::directoryCopy(m_src_path, m_dest_path, utils::GlobalConstants::DIR_RECURSION_LIMIT + 1));
}

/// @brief directoryCopy_success_with_nullptr
///
/// **Test Result**: run directoryCopy_success_with_nullptr successful
TEST_F(FileSystemHelper_UT, directoryCopy_success_with_nullptr)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path));
}

///////////// directoryCreate

/// @brief directoryCreate_dir_path_nullptr_fails
///
/// **Test Result**: run directoryCopy_dir_path_nullptr_fails successful
TEST_F(FileSystemHelper_UT, directoryCreate_dir_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCreate(nullptr));
}

/// @brief directoryCreate_mkdir_fails
///
/// **Test Result**: run directoryCreate_mkdir_fails successful
TEST_F(FileSystemHelper_UT, directoryCreate_mkdirdir_fails)
{
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryCreate(m_path));
}

/// @brief directoryCreate_success_eexist
///
/// **Test Result**: run directoryCreate_success_eexist successful
TEST_F(FileSystemHelper_UT, directoryCreate_success_eexist)
{
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(DoAll(Assign(&errno, EEXIST), Return(-1)));
    EXPECT_TRUE(FileSystemHelper::directoryCreate(m_path));
}

/// @brief directoryCreate_success_noerror
///
/// **Test Result**: run directoryCreate_success_noerror successful
TEST_F(FileSystemHelper_UT, directoryCreate_success_noerror)
{
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryCreate(m_path));
}

///////////// fileCreate

/// @brief fileCreate_file_path_nullptr_fails
///
/// **Test Result**: run fileCreate_file_path_nullptr_fails successful
TEST_F(FileSystemHelper_UT, fileCreate_file_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::fileCreate(nullptr));
}

/// @brief fileCreate_file_path_open_fails
///
/// **Test Result**: run fileCreate_file_path_open_fails successful
TEST_F(FileSystemHelper_UT, fileCreate_file_path_open_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::fileCreate(m_path));
}

/// @brief fileCreate_file_path_close_fails
///
/// **Test Result**: run fileCreate_file_path_close_fails successful
TEST_F(FileSystemHelper_UT, fileCreate_file_path_close_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::fileCreate(m_path));
}

/// @brief fileCreate_success
///
/// **Test Result**: run fileCreate_success successful
TEST_F(FileSystemHelper_UT, fileCreate_success)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileCreate(m_path));
}

///////////// checkSamePath

/// @brief checkSamePath_same_pathes Test
///
/// **Test Result**: run checkSamePath_same_pathes successful
TEST_F(FileSystemHelper_UT, checkSamePath_same_pathes)
{
    EXPECT_CALL(*mock_posix, Realpath(_, _)).WillRepeatedly(Invoke(own_realpath));
    EXPECT_TRUE(FileSystemHelper::checkSamePath("test1", "test1"));
}

/// @brief checkSamePath_different_pathes Test
///
/// **Test Result**: run checkSamePath_different_pathes successful
TEST_F(FileSystemHelper_UT, checkSamePath_different_pathes)
{
    EXPECT_CALL(*mock_posix, Realpath(_, _)).WillRepeatedly(Invoke(own_realpath));
    EXPECT_FALSE(FileSystemHelper::checkSamePath("test1", "test2"));
}

/// @brief checkSamePath_first_nullptr Test
///
/// **Test Result**: run checkSamePath_first_nullptr successful
TEST_F(FileSystemHelper_UT, checkSamePath_first_nullptr)
{
    EXPECT_CALL(*mock_posix, Realpath(_, _)).WillRepeatedly(Invoke(own_realpath));
    EXPECT_FALSE(FileSystemHelper::checkSamePath(nullptr, "test2"));
}

/// @brief checkSamePath_second_nullptr Test
///
/// **Test Result**: run checkSamePath_second_nullptr successful
TEST_F(FileSystemHelper_UT, checkSamePath_second_nullptr)
{
    EXPECT_CALL(*mock_posix, Realpath(_, _)).WillRepeatedly(Invoke(own_realpath));
    EXPECT_FALSE(FileSystemHelper::checkSamePath("test", nullptr));
}

///////////// getFileType

/// @brief get_filetype_nullptr_not_exists Test
///
/// **Test Result**: run get_filetype_nullptr_not_exists successful
TEST_F(FileSystemHelper_UT, get_filetype_nullptr_not_exists)
{
    EXPECT_EQ(FileSystemHelper::FileType::E_NO_EXISTS, FileSystemHelper::getFileType(nullptr));
}

/// @brief get_filetype_file_not_exists Test
///
/// **Test Result**: run get_filetype_file_not_exists successful
TEST_F(FileSystemHelper_UT, get_filetype_file_not_exists)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<SPECIAL_MODE>));
    EXPECT_EQ(FileSystemHelper::FileType::E_NO_EXISTS, FileSystemHelper::getFileType("filename"));
}

/// @brief get_filetype_file Test
///
/// **Test Result**: run get_filetype_file successful
TEST_F(FileSystemHelper_UT, get_filetype_file)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_EQ(FileSystemHelper::FileType::E_IS_FILE, FileSystemHelper::getFileType("filename"));
}

/// @brief get_filetype_directory Test
///
/// **Test Result**: run get_filetype_directory successful
TEST_F(FileSystemHelper_UT, get_filetype_directory)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_EQ(FileSystemHelper::FileType::E_IS_DIRECTORY, FileSystemHelper::getFileType("filename"));
}

/// @brief get_filetype_directory Test
///
/// **Test Result**: run get_filetype_unknown successful
TEST_F(FileSystemHelper_UT, get_filetype_unknown)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>));
    EXPECT_EQ(FileSystemHelper::FileType::E_IS_UNSUPPORTED, FileSystemHelper::getFileType("filename"));
}

///////////// synchronize

/// @brief synchronize_success Test
///
/// **Test Result**: run synchronize_success successful
TEST_F(FileSystemHelper_UT, synchronize_success)
{
    EXPECT_CALL(*mock_posix, Sync()).Times(1);
    EXPECT_TRUE(FileSystemHelper::synchronize());
}

///////////// move

/// @brief move_success Test
///
/// **Test Result**: run move_success successful
TEST_F(FileSystemHelper_UT, move_success)
{
    EXPECT_CALL(*mock_posix, Rename(_, _)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::move(m_src_path, m_dest_path));
}

/// @brief move_failure Test
///
/// **Test Result**: run move_failure successful
TEST_F(FileSystemHelper_UT, move_failure)
{
    EXPECT_CALL(*mock_posix, Rename(_, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::move(m_src_path, m_dest_path));
}

///////////// removeRecursive

/// @brief removeRecursive_directory_success Test
///
/// **Test Result**: run removeRecursive_directory_success successful
TEST_F(FileSystemHelper_UT, removeRecursive_directory_success)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Rmdir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::removeRecursive("path"));
}

/// @brief removeRecursive_directory_failure Test
///
/// **Test Result**: run removeRecursive_directory_failure successful
TEST_F(FileSystemHelper_UT, removeRecursive_directory_failure)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(nullptr);
    EXPECT_FALSE(FileSystemHelper::removeRecursive("path"));
}

/// @brief removeRecursive_file_success Test
///
/// **Test Result**: run removeRecursive_file_success successful
TEST_F(FileSystemHelper_UT, removeRecursive_file_success)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::removeRecursive("path"));
}

/// @brief removeRecursive_file_failure Test
///
/// **Test Result**: run removeRecursive_file_failure successful
TEST_F(FileSystemHelper_UT, removeRecursive_file_failure)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::removeRecursive("path"));
}

/// @brief removeRecursive_file_not_exists_success Test
///
/// **Test Result**: run removeRecursive_file_not_exists_success successful
TEST_F(FileSystemHelper_UT, removeRecursive_file_not_exists)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<SPECIAL_MODE>));
    EXPECT_TRUE(FileSystemHelper::removeRecursive("path"));
}

/// @brief removeRecursive_file_wrong_type Test
///
/// **Test Result**: run removeRecursive_file_wrong_type successful
TEST_F(FileSystemHelper_UT, removeRecursive_file_wrong_type)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>));
    EXPECT_FALSE(FileSystemHelper::removeRecursive("path"));
}

///////////// copyRecursive

/// @brief copyRecursive_source_path_nullptr_fails
///
/// **Test Result**: run copyRecursive_source_path_nullptr_fails successful
TEST_F(FileSystemHelper_UT, copyRecursive_source_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::copyRecursive(nullptr, m_dest_path));
}

/// @brief copyRecursive_destination_path_nullptr_fails
///
/// **Test Result**: run copyRecursive_destination_path_nullptr_fails successful
TEST_F(FileSystemHelper_UT, copyRecursive_destination_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::copyRecursive(m_src_path, nullptr));
}

/// @brief copyRecursive_removeRecursive_fails
///
/// **Test Result**: run copyRecursive_removeRecursive_fails successful
TEST_F(FileSystemHelper_UT, copyRecursive_removeRecursive_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>));
    EXPECT_FALSE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

/// @brief copyRecursive_empty_success
///
/// **Test Result**: run copyRecursive_empty_success successful
TEST_F(FileSystemHelper_UT, copyRecursive_empty_success)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Return(-1));
    EXPECT_TRUE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

/// @brief copyRecursive_wrong_file_type_fails
///
/// **Test Result**: run copyRecursive_wrong_file_type_fails successful
TEST_F(FileSystemHelper_UT, copyRecursive_wrong_file_type_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Invoke(own_stat<0>));
    EXPECT_FALSE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

/// @brief copyRecursive_fileCopy_fails
///
/// **Test Result**: run copyRecursive_fileCopy_fails successful
TEST_F(FileSystemHelper_UT, copyRecursive_fileCopy_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

/// @brief copyRecursive_fileCopy_success
///
/// **Test Result**: run copyRecursive_fileCopy_success successful
TEST_F(FileSystemHelper_UT, copyRecursive_fileCopy_success)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, MODE_600)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

/// @brief copyRecursive_directoryCopy_fails
///
/// **Test Result**: run copyRecursive_directoryCopy_fails successful
TEST_F(FileSystemHelper_UT, copyRecursive_directoryCopy_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _))
        .WillOnce(Return(-1))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<0>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

/// @brief copyRecursive_directory_cocopyRecursive_directoryCopy_successpy_fails
///
/// **Test Result**: run copyRecursive_directoryCopy_success successful
TEST_F(FileSystemHelper_UT, copyRecursive_directoryCopy_success)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _))
        .WillOnce(Return(-1))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

///////////// createRecursive

/// @brief createRecursive_path_nullptr_fails
///
/// **Test Result**: run createRecursive_path_nullptr_fails successful
TEST_F(FileSystemHelper_UT, createRecursive_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::createRecursive(nullptr, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

/// @brief createRecursive_type_invalid_fails
///
/// **Test Result**: run createRecursive_type_invalid_fails successful
TEST_F(FileSystemHelper_UT, createRecursive_type_invalid_fails)
{
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_UNSUPPORTED));
}

/// @brief createRecursive_path_too_big_fails
///
/// **Test Result**: run createRecursive_path_too_big_fails successful
TEST_F(FileSystemHelper_UT, createRecursive_path_too_big_fails)
{
    char test_path[PATH_MAX + 1];
    memset(test_path, 'x', sizeof(test_path));
    test_path[PATH_MAX] = 0;
    EXPECT_FALSE(FileSystemHelper::createRecursive(test_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

/// @brief createRecursive_slash_only_fails
///
/// **Test Result**: run createRecursive_slash_only_fails successful
TEST_F(FileSystemHelper_UT, createRecursive_slash_only_fails)
{
    char test_path[PATH_MAX + 1];
    memset(test_path, '\0', sizeof(test_path));
    memset(test_path, '/', 10);
    EXPECT_FALSE(FileSystemHelper::createRecursive(test_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

/// @brief createRecursive_path_exist_fails
///
/// **Test Result**: run createRecursive_path_exist_fails successful
TEST_F(FileSystemHelper_UT, createRecursive_path_exist_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

///  @brief createRecursive_path_exist_fails_but_no_required
TEST_F(FileSystemHelper_UT, createRecursive_path_exist_fails_not_required)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_TRUE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY, false));
}

/// @brief createRecursive_parent_dir_is_file_fails
///
/// **Test Result**: run createRecursive_parent_dir_is_file_fails successful
TEST_F(FileSystemHelper_UT, createRecursive_parent_dir_is_file_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

/// @brief createRecursive_parent_dir_is_unsupported_fails
///
/// **Test Result**: run createRecursive_parent_dir_is_unsupported_fails
/// successful
TEST_F(FileSystemHelper_UT, createRecursive_parent_dir_is_unsupported_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Invoke(own_stat<0>));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

/// @brief createRecursive_parent_dir_create_fails
///
/// **Test Result**: run createRecursive_parent_dir_create_fails successful
TEST_F(FileSystemHelper_UT, createRecursive_parent_dir_create_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

/// @brief createRecursive_parent_dir_create_pass_final_dir_fails
///
/// **Test Result**: run createRecursive_parent_dir_create_pass_final_dir_fails successful
TEST_F(FileSystemHelper_UT, createRecursive_parent_dir_create_pass_final_dir_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Return(-1)).WillOnce(Return(-1)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0)).WillOnce(Return(0)).WillOnce(Return(0)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

/// @brief createRecursive_final_dir_create_fails
///
/// **Test Result**: run createRecursive_final_dir_create_fails successful
TEST_F(FileSystemHelper_UT, createRecursive_final_dir_create_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _))
        .WillOnce(Return(-1))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

/// @brief createRecursive_final_file_create_open_fails
///
/// **Test Result**: run createRecursive_final_file_create_open_fails successful
TEST_F(FileSystemHelper_UT, createRecursive_final_file_create_open_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _))
        .WillOnce(Return(-1))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_FILE));
}

/// @brief createRecursive_final_file_create_close_fails
///
/// **Test Result**: run createRecursive_final_file_create_close_fails successful
TEST_F(FileSystemHelper_UT, createRecursive_final_file_create_close_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _))
        .WillOnce(Return(-1))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_FILE));
}

/// @brief createRecursive_dir_create_success
///
/// **Test Result**: run createRecursive_dir_create_success successful
TEST_F(FileSystemHelper_UT, createRecursive_dir_create_success)
{
    EXPECT_CALL(*mock_posix, Stat(_, _))
        .WillOnce(Return(-1))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

/// @brief createRecursive_file_create_success
///
/// **Test Result**: run createRecursive_file_create_success successful
TEST_F(FileSystemHelper_UT, createRecursive_file_create_success)
{
    EXPECT_CALL(*mock_posix, Stat(_, _))
        .WillOnce(Return(-1))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_FILE));
}

TEST_F(FileSystemHelper_UT, getFileSize_kFileNotFound)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1));
    EXPECT_EQ(FileSystemHelper::getFileSize(m_path).Error(), PerErrc::kFileNotFound);
}

TEST_F(FileSystemHelper_UT, getFileSize_kPhysicalStorageFailure)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>)).WillOnce(Return(-1));
    EXPECT_EQ(FileSystemHelper::getFileSize(m_path).Error(), PerErrc::kPhysicalStorageFailure);
}

TEST_F(FileSystemHelper_UT, getFileSize_success)
{
    // fictional file size
    constexpr auto size = 556782111U;

    EXPECT_CALL(*mock_posix, Stat(_, _))
        .WillOnce(Invoke(own_stat<S_IFREG>))
        .WillOnce(Invoke(own_stat<S_IFREG, size>))
        .WillOnce(Invoke(own_stat<S_IFREG, size>));
    EXPECT_EQ(FileSystemHelper::FileType::E_IS_FILE, FileSystemHelper::getFileType("path"));
    EXPECT_EQ(FileSystemHelper::getFileSize(m_path).Value(), size);
}

//////////////////////////////////////////////

///  @brief call getOccupiedSizeSingleObject with an error
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeSingleObjectError)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1));

    auto result = FileSystemHelper::getOccupiedSizeSingleObject("path");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kFileNotFound);
}

///  @brief call getOccupiedSizeSingleObject and succeed
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeSingleObject)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG, 513>));

    auto result = FileSystemHelper::getOccupiedSizeSingleObject("path");
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 513U);
}

//////////////////////////////////////////////

///  @brief call getOccupiedSizeObject with an error
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectError)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Return(-1));
    auto result = FileSystemHelper::getOccupiedSizeObject("path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kFileNotFound);
}

/// @brief getOccupiedSizeObject with a file, and a recursion counter that is larger than the `GlobalConstants::DIR_RECURSION_LIMIT`
TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectErrorRecursion)
{
    auto result = FileSystemHelper::getOccupiedSizeObject(
        "path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE, utils::GlobalConstants::DIR_RECURSION_LIMIT + 1);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

///  @brief call getOccupiedSizeObject with a file
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectFile)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFREG, 513>));
    auto result = FileSystemHelper::getOccupiedSizeObject("path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 1024U);  // two 512 bytes blocks
}

///  @brief call getOccupiedSizeObject with a file, with SizeKind::E_REAL_SIZE
///
TEST_F(FileSystemHelper_UT, getOccupiedSizeRealSize)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFREG, 1024>));
    auto result = FileSystemHelper::getOccupiedSizeObject("path", FileSystemHelper::SizeKind::E_REAL_SIZE);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 1024U);
}

///  @brief call getOccupiedSizeObject with a directory, opendir succeeds but directory string is too large
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectPathTooLarge)
{
    char pathArray[PATH_MAX];
    memset(pathArray, 'a', PATH_MAX);
    pathArray[PATH_MAX - 2] = 0;
    EXPECT_CALL(*mock_posix, Stat(StrEq(pathArray), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    auto result = FileSystemHelper::getOccupiedSizeObject(pathArray, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_FALSE(result);
}

///  @brief call getOccupiedSizeObject with a directory, opendir succeeds an directory path has max size, opendir fails
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectPathSizeMax)
{
    char pathArray[PATH_MAX];
    memset(pathArray, 'a', PATH_MAX);
    pathArray[PATH_MAX - 3] = 0;
    EXPECT_CALL(*mock_posix, Stat(StrEq(pathArray), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    EXPECT_CALL(*mock_posix, Opendir(StrEq(pathArray))).WillOnce(Return(nullptr));
    auto result = FileSystemHelper::getOccupiedSizeObject(pathArray, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 512U);  // one 512 bytes block
}

///  @brief call getOccupiedSizeObject with a directory, opendir fails
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectOpendirFails)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    EXPECT_CALL(*mock_posix, Opendir(StrEq("path"))).WillOnce(Return(nullptr));
    auto result = FileSystemHelper::getOccupiedSizeObject("path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 512U);  // one 512 bytes block
}

///  @brief call getOccupiedSizeObject with a directory, opendir succes but readdir fails
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectReaddirFails)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    auto dirPtr = reinterpret_cast<DIR*>(&dir);
    EXPECT_CALL(*mock_posix, Opendir(StrEq("path"))).WillOnce(Return(dirPtr));
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(DoAll(Assign(&errno, 5), Return(nullptr)));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(0));
    auto result = FileSystemHelper::getOccupiedSizeObject("path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kPhysicalStorageFailure);
}

///  @brief call getOccupiedSizeObject with a directory, opendir success but readdir fails
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectReaddirFailsCloseDirFails)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    auto dirPtr = reinterpret_cast<DIR*>(&dir);
    EXPECT_CALL(*mock_posix, Opendir(StrEq("path"))).WillOnce(Return(dirPtr));
    EXPECT_CALL(*mock_posix, Readdir(dirPtr)).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(-1));
    auto result = FileSystemHelper::getOccupiedSizeObject("path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_EQ(result.Value(), 512U);  // one 512 bytes block
}

///  @brief call getOccupiedSizeObject with a directory, readdir returns nullptr
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectReaddirNullptr)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    auto dirPtr = reinterpret_cast<DIR*>(&dir);
    EXPECT_CALL(*mock_posix, Opendir(StrEq("path"))).WillOnce(Return(dirPtr));
    EXPECT_CALL(*mock_posix, Readdir(dirPtr)).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(0));
    auto result = FileSystemHelper::getOccupiedSizeObject("path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_EQ(result.Value(), 512U);  // one 512 bytes block
}

///  @brief call getOccupiedSizeObject with a directory, readdir returns one element
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectReaddirOneReturn)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    auto dirPtr = reinterpret_cast<DIR*>(&dir);
    EXPECT_CALL(*mock_posix, Opendir(StrEq("path"))).WillOnce(Return(dirPtr));
    EXPECT_CALL(*mock_posix, Readdir(_))
        .WillOnce(DoAll(Assign(&m_dir_entry.d_name[0], 'a'), Return(&m_dir_entry)))
        .WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Stat(StrEq("path/a"), _)).WillOnce(Invoke(own_stat<S_IFREG, 16>));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(0));
    auto result = FileSystemHelper::getOccupiedSizeObject("path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_EQ(result.Value(), 1024U);  // one 512 bytes block from directory, one from file
}

///  @brief call getOccupiedSizeObject with a directory, readdir returns one element but that must be skipped

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectReaddirOneReturnToSkip)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    auto dirPtr = reinterpret_cast<DIR*>(&dir);
    EXPECT_CALL(*mock_posix, Opendir(StrEq("path"))).WillOnce(Return(dirPtr));
    EXPECT_CALL(*mock_posix, Readdir(_))
        .WillOnce(DoAll(Assign(&m_dir_entry.d_name[0], '.'), Return(&m_dir_entry)))
        .WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(0));
    auto result = FileSystemHelper::getOccupiedSizeObject("path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_EQ(result.Value(), 512U);  // one 512 bytes block from directory
}

///  @brief call getOccupiedSizeObject with a directory, readdir returns one
///  element
TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectReaddirOneReturnWithMaxPath)
{
    char pathArray[PATH_MAX];
    memset(pathArray, 'a', PATH_MAX);
    pathArray[PATH_MAX - 3] = 0;
    char pathArraySubObject[PATH_MAX];
    memcpy(pathArraySubObject, pathArray, PATH_MAX);
    strcat(pathArraySubObject, "/a");

    EXPECT_CALL(*mock_posix, Stat(StrEq(pathArray), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    auto dirPtr = reinterpret_cast<DIR*>(&dir);
    EXPECT_CALL(*mock_posix, Opendir(StrEq(pathArray))).WillOnce(Return(dirPtr));
    // create a directory entry with two 'a'
    EXPECT_CALL(*mock_posix, Readdir(_))
        .WillOnce(DoAll(Assign(&m_dir_entry.d_name[0], 'a'), Assign(&m_dir_entry.d_name[1], 'a'), Return(&m_dir_entry)))
        .WillOnce(Return(nullptr));
    // "pathArraySubObject!" is truncated, only on 'a' after slash
    EXPECT_CALL(*mock_posix, Stat(StrEq(pathArraySubObject), _)).WillOnce(Invoke(own_stat<S_IFREG, 16>));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(0));
    auto result = FileSystemHelper::getOccupiedSizeObject(pathArray, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_EQ(result.Value(), 1024U);  // one 512 bytes block from directory, one from file
}

///  @brief call getOccupiedSizeObject with a directory, readdir returns one
///  element, but call to this fails
TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectReaddirOneReturnButSubItemFails)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    auto dirPtr = reinterpret_cast<DIR*>(&dir);
    EXPECT_CALL(*mock_posix, Opendir(StrEq("path"))).WillOnce(Return(dirPtr));
    EXPECT_CALL(*mock_posix, Readdir(dirPtr))
        .WillOnce(DoAll(Assign(&m_dir_entry.d_name[0], 'a'), Return(&m_dir_entry)))
        .WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Stat(StrEq("path/a"), _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(0));
    auto result = FileSystemHelper::getOccupiedSizeObject("path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_EQ(result.Value(), 512U);  // one 512 bytes block from directory
}

//////////////////////////////////////////////

///  @brief call getOccupiedSize with an error
TEST_F(FileSystemHelper_UT, getOccupiedSizeError)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Return(-1));
    auto result = FileSystemHelper::getOccupiedSize("path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kFileNotFound);
}

///  @brief call getOccupiedSize with a file
///  all other sub cases are tested by "getOccupiedSizeObject" test cases
TEST_F(FileSystemHelper_UT, getOccupiedSizeFile)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFREG, 513>));
    auto result = FileSystemHelper::getOccupiedSize("path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 1024U);  // two 512 bytes blocks
}

///////////// getTotalFileGroupSize

TEST_F(FileSystemHelper_UT, getTotalFileGroupSizeSuccess)
{
    auto result = FileSystemHelper::getTotalFileGroupSize(100ULL, 0U, false);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 100ULL);
}

TEST_F(FileSystemHelper_UT, getTotalFileGroupSizeSuccessWithCrc)
{
    auto result = FileSystemHelper::getTotalFileGroupSize(100ULL, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 108ULL);
}

TEST_F(FileSystemHelper_UT, getTotalFileGroupSizeSuccessWithCrcAndRedundantCopies)
{
    auto result = FileSystemHelper::getTotalFileGroupSize(100ULL, 3U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 408ULL);
}

TEST_F(FileSystemHelper_UT, getTotalFileGroupSizeSuccessWithLargeFileCrcAndRedundantCopies)
{
    auto result = FileSystemHelper::getTotalFileGroupSize(8000ULL, 3U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 32016ULL);
}

TEST_F(FileSystemHelper_UT, getTotalFileGroupSizeFailedMulitplynCopiesOverflow)
{
    auto result = FileSystemHelper::getTotalFileGroupSize(std::numeric_limits<uint64_t>::max(), 2U, true);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

TEST_F(FileSystemHelper_UT, getTotalFileGroupSizeFailedAddDriverBlockSizeOverflow)
{
    auto result = FileSystemHelper::getTotalFileGroupSize(std::numeric_limits<uint64_t>::max(), 1U, true);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

TEST_F(FileSystemHelper_UT, getTotalFileGroupSizeFailedAddRedundantFilesSizeOverflow)
{
    auto result = FileSystemHelper::getTotalFileGroupSize((std::numeric_limits<uint64_t>::max() / 2) + 1U, 1U, false);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

TEST_F(FileSystemHelper_UT, getTotalFileGroupSizeFailedAddCrcFileSizeOverflow)
{
    auto result = FileSystemHelper::getTotalFileGroupSize((std::numeric_limits<uint64_t>::max() / 2) - 1U, 1U, true);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

///////////// readdirWrapper

TEST_F(FileSystemHelper_UT, readdirWrapper_failsWithErrnoNotChanged)
{
    char dir;  // DIR cannot be instantiated, so take this character as replacement memory
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(Return(nullptr));
    auto result = FileSystemHelper::readdirWrapper(reinterpret_cast<DIR*>(&dir));
    EXPECT_EQ(result, nullptr);
}

TEST_F(FileSystemHelper_UT, readdirWrapper_success)
{
    char dir;  // DIR cannot be instantiated, so take this character as replacement memory
    EXPECT_CALL(*mock_posix, Readdir(_)).WillOnce(DoAll(Assign(&errno, 5), Return(&m_dir_entry)));
    auto result = FileSystemHelper::readdirWrapper(reinterpret_cast<DIR*>(&dir));
    EXPECT_EQ(result, &m_dir_entry);
}

///////////// forceAtimeUpdate

///  @brief call forceAtimeUpdate, force atime success

TEST_F(FileSystemHelper_UT, forceAtimeUpdateSuccess)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>)).WillOnce(Invoke(own_stat<0>));
    EXPECT_CALL(*mock_posix, Utime(_, _)).WillOnce(Invoke(own_utime)).WillOnce(Invoke(own_utime));

    ara::core::String filePath = "test";
    auto result = FileSystemHelper::forceAtimeUpdate(filePath.data());
    EXPECT_TRUE(result);
}

///  @brief call forceAtimeUpdate, first stat fails

TEST_F(FileSystemHelper_UT, forceAtimeFirstStatFail)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<SPECIAL_MODE>));

    ara::core::String filePath = "test";
    auto result = FileSystemHelper::forceAtimeUpdate(filePath.data());
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kPhysicalStorageFailure);
}

///  @brief call forceAtimeUpdate, set mtime to now fails

TEST_F(FileSystemHelper_UT, forceAtimeNowTimeCalcFails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>));

    happen_time_error = true;
    ara::core::String filePath = "test";
    auto result = FileSystemHelper::forceAtimeUpdate(filePath.data());
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kPhysicalStorageFailure);
    happen_time_error = false;
}

///  @brief call forceAtimeUpdate, first utime fails
///

TEST_F(FileSystemHelper_UT, forceAtimeFirstUtimeFail)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>));
    EXPECT_CALL(*mock_posix, Utime(_, _)).WillOnce(Return(-1));

    ara::core::String filePath = "test";
    auto result = FileSystemHelper::forceAtimeUpdate(filePath.data());
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kPhysicalStorageFailure);
}

///  @brief call forceAtimeUpdate, second stat fails
///

TEST_F(FileSystemHelper_UT, forceAtimeSecondStatFail)
{

    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>)).WillOnce(Invoke(own_stat<SPECIAL_MODE>));
    EXPECT_CALL(*mock_posix, Utime(_, _)).WillOnce(Invoke(own_utime));

    ara::core::String filePath = "test";
    auto result = FileSystemHelper::forceAtimeUpdate(filePath.data());
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kPhysicalStorageFailure);
}

///  @brief call forceAtimeUpdate, second utime fails
///

TEST_F(FileSystemHelper_UT, forceAtimeSecondUtimeFail)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>)).WillOnce(Invoke(own_stat<0>));
    EXPECT_CALL(*mock_posix, Utime(_, _)).WillOnce(Invoke(own_utime)).WillOnce(Return(-1));

    ara::core::String filePath = "test";
    auto result = FileSystemHelper::forceAtimeUpdate(filePath.data());
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kPhysicalStorageFailure);
}

}  // namespace file_system_helper_ut

//////////////////////////////////////////////

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
