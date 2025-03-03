/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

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
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::StrEq;
using ::testing::WithArgs;

// mock_posix redefines POSIX APIs to allow us to mock them with mock_posix. We need to include the cpp source file of
// the class under test in order for the changes to apply in the tested class. the overwrites need to then be undefined
// with unmock_posix to only affect the class under test.
#define private public
#define protected public
#include "tests/mocks/mock_logging.h"

// clang-format off
#include "tests/mocks/mock_posix.h"
#include "utils/file_system_helper.cpp"
#include "tests/mocks/unmock_posix.h"
// clang-format on

using utils::FileSystemHelper;

class FileSystemHelper_UT : public testing::Test
{
public:
    static constexpr const mode_t SPECIAL_MODE = 0xffffffff;

    static void
    SetUpTestCase()
    {
        mock_posix = new MockPosix();
    }

    static void
    TearDownTestCase()
    {
        delete mock_posix;
        mock_posix = nullptr;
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

    template <char name>
    static int
    own_readdir_r(DIR*, struct dirent* entry, struct dirent** result)
    {
        memset(entry, 0, sizeof(struct dirent));
        if (name == 0)
        {
            *result = nullptr;
        }
        else if (name == 2)
        {
            *result = entry;
            entry->d_name[0] = 'a';
            entry->d_name[1] = 'a';
            entry->d_name[2] = 0;
        }
        else
        {
            *result = entry;
            entry->d_name[0] = name;
            entry->d_name[1] = 0;
        }
        return 0;
    }

    char m_path[PATH_MAX];
    char m_src_path[PATH_MAX];
    char m_dest_path[PATH_MAX];
    char m_create_path[PATH_MAX];
    struct dirent m_dir_entry;
};

///////////// appendToPath

///< dt>Description</dt><dd>appendToPath_destination_too_big Test</dd>
///< dt>Expected result</dt><dd>run appendToPath_destination_too_big successful</dd>
TEST_F(FileSystemHelper_UT, appendToPath_destination_too_big)
{
    char dest[PATH_MAX + 1];
    memset(dest, 'x', sizeof(dest));
    dest[PATH_MAX] = 0;
    EXPECT_FALSE(FileSystemHelper::appendToPath(sizeof(dest), nullptr, "name"));
    EXPECT_EQ(static_cast<size_t>(PATH_MAX), strlen(dest));
}

///< dt>Description</dt><dd>appendToPath_dest_nullptr Test</dd>
///< dt>Expected result</dt><dd>run appendToPath_dest_nullptr successful</dd>
TEST_F(FileSystemHelper_UT, appendToPath_dest_nullptr)
{
    char dest[256];
    memset(dest, 'x', sizeof(dest));
    dest[sizeof(dest) - 1] = 0;
    EXPECT_FALSE(FileSystemHelper::appendToPath(sizeof(dest), nullptr, "name"));
    EXPECT_EQ(static_cast<size_t>(255), strlen(dest));  // "dest" should be unchanged
}

///< dt>Description</dt><dd>appendToPath_first_nullptr Test</dd>
///< dt>Expected result</dt><dd>run appendToPath_first_nullptr successful</dd>
TEST_F(FileSystemHelper_UT, appendToPath_first_nullptr)
{
    char dest[256];
    memset(dest, 'x', sizeof(dest));
    dest[sizeof(dest) - 1] = 0;
    EXPECT_FALSE(FileSystemHelper::appendToPath(sizeof(dest), dest, nullptr));
    EXPECT_EQ(static_cast<size_t>(255), strlen(dest));  // "dest" should be unchanged
}

///< dt>Description</dt><dd>appendToPath_to_short Test</dd>
///< dt>Expected result</dt><dd>run appendToPath_to_short successful</dd>
TEST_F(FileSystemHelper_UT, appendToPath_to_short)
{
    char dest[1];
    dest[0] = 0;
    EXPECT_FALSE(FileSystemHelper::appendToPath(0, dest, "name"));
    EXPECT_EQ(static_cast<size_t>(0), strlen(dest));  // "dest" should be unchanged
}

///< dt>Description</dt><dd>appendToPath_does_not_fit_very_short Test</dd>
///< dt>Expected result</dt><dd>run appendToPath_does_not_fit_very_short successful</dd>
TEST_F(FileSystemHelper_UT, appendToPath_does_not_fit_very_short)
{
    char dest[1];
    dest[0] = 0;
    EXPECT_FALSE(FileSystemHelper::appendToPath(sizeof(dest), dest, "name"));
    EXPECT_EQ(static_cast<size_t>(0), strlen(dest));  // "dest" should be unchanged
}

///< dt>Description</dt><dd>appendToPath_does_not_fit Test</dd>
///< dt>Expected result</dt><dd>run appendToPath_does_not_fit successful</dd>
TEST_F(FileSystemHelper_UT, appendToPath_does_not_fit)
{
    char dest[12];
    memset(dest, 'x', sizeof(dest));
    dest[11] = 0;
    EXPECT_FALSE(FileSystemHelper::appendToPath(sizeof(dest), dest, "name"));
    EXPECT_EQ(0, strcmp(dest, "xxxxxxxxxxx"));  // "dest" should be unchanged
}

///< dt>Description</dt><dd>appendToPath_success Test</dd>
///< dt>Expected result</dt><dd>run appendToPath_success successful</dd>
TEST_F(FileSystemHelper_UT, appendToPath_success)
{
    char dest[13];
    strcpy(dest, "dest");
    dest[sizeof(dest) - 1] = 0;
    EXPECT_TRUE(FileSystemHelper::appendToPath(sizeof(dest), dest, "name"));
    EXPECT_EQ(0, strcmp(dest, "dest/name"));
}

///////////// checkForSkipping

///< dt>Description</dt><dd>checkForSkipping_nullptr Test</dd>
///< dt>Expected result</dt><dd>run checkForSkipping_nullptr successful</dd>
TEST_F(FileSystemHelper_UT, checkForSkipping_nullptr)
{
    EXPECT_FALSE(FileSystemHelper::checkForSkipping(nullptr));
}

///< dt>Description</dt><dd>checkForSkipping_no_skip Test</dd>
///< dt>Expected result</dt><dd>run checkForSkipping_no_skip successful</dd>
TEST_F(FileSystemHelper_UT, checkForSkipping_no_skip)
{
    EXPECT_FALSE(FileSystemHelper::checkForSkipping("path"));
}

///< dt>Description</dt><dd>checkForSkipping_dot_skip Test</dd>
///< dt>Expected result</dt><dd>run checkForSkipping_dot_skip successful</dd>
TEST_F(FileSystemHelper_UT, checkForSkipping_dot_skip)
{
    EXPECT_TRUE(FileSystemHelper::checkForSkipping("."));
}

///< dt>Description</dt><dd>checkForSkipping_double_dot_skip Test</dd>
///< dt>Expected result</dt><dd>run checkForSkipping_double_dot_skip successful</dd>
TEST_F(FileSystemHelper_UT, checkForSkipping_double_dot_skip)
{
    EXPECT_TRUE(FileSystemHelper::checkForSkipping(".."));
}

///////////// fileRemove

///< dt>Description</dt><dd>fileRemove_success Test</dd>
///< dt>Expected result</dt><dd>run fileRemove_success successful</dd>
TEST_F(FileSystemHelper_UT, fileRemove_success)
{
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileRemove("path"));
}

///< dt>Description</dt><dd>fileRemove_failure Test</dd>
///< dt>Expected result</dt><dd>run fileRemove_failure successful</dd>
TEST_F(FileSystemHelper_UT, fileRemove_failure)
{
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::fileRemove("path"));
}

///< dt>Description</dt><dd>fileRemove_nullptr Test</dd>
///< dt>Expected result</dt><dd>run fileRemove_nullptr successful</dd>
TEST_F(FileSystemHelper_UT, fileRemove_nullptr)
{
    EXPECT_FALSE(FileSystemHelper::fileRemove(nullptr));
}

///////////// openFd
///< dt>Description</dt><dd>openFd_nullcheck_failure Test</dd>
///< dt>Expected result</dt><dd>run openFd_nullcheck_failure successful</dd>
TEST_F(FileSystemHelper_UT, openFd_nullcheck_failure)
{
    EXPECT_EQ(FileSystemHelper::openFd(nullptr, O_RDONLY), -1);
}

///< dt>Description</dt><dd>openFd_open_failure Test</dd>
///< dt>Expected result</dt><dd>run openFd_open_failure successful</dd>
TEST_F(FileSystemHelper_UT, openFd_open_failure)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1));
    EXPECT_EQ(FileSystemHelper::openFd("path", O_RDONLY), -1);
}

///< dt>Description</dt><dd>openFd_normal_success Test</dd>
///< dt>Expected result</dt><dd>run openFd_normal_success successful</dd>
TEST_F(FileSystemHelper_UT, openFd_normal_success)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_EQ(FileSystemHelper::openFd("path", O_RDONLY), 1);
}

///< dt>Description</dt><dd>openFd_success_after_signal Test</dd>
///< dt>Expected result</dt><dd>run openFd_success_after_signal successful</dd>
TEST_F(FileSystemHelper_UT, openFd_success_after_signal)
{
    errno = EINTR;  // simulate "signal"
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1)).WillOnce(Return(1));
    EXPECT_EQ(FileSystemHelper::openFd("path", O_RDONLY), 1);
}

///////////// closeFd

///< dt>Description</dt><dd>closeFd_normal_success Test</dd>
///< dt>Expected result</dt><dd>run closeFd_normal_success successful</dd>
TEST_F(FileSystemHelper_UT, closeFd_normal_success)
{
    EXPECT_CALL(*mock_posix, Close(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::closeFd(5));
}

///< dt>Description</dt><dd>closeFd_failure Test</dd>
///< dt>Expected result</dt><dd>run closeFd_failure successful</dd>
TEST_F(FileSystemHelper_UT, closeFd_failure)
{
    EXPECT_CALL(*mock_posix, Close(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::closeFd(5));
}

///< dt>Description</dt><dd>closeFd_success_after_signal Test</dd>
///< dt>Expected result</dt><dd>run closeFd_success_after_signal successful</dd>
TEST_F(FileSystemHelper_UT, closeFd_success_after_signal)
{
    errno = EINTR;  // simulate "signal"
    EXPECT_CALL(*mock_posix, Close(_)).WillOnce(Return(-1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::closeFd(5));
}

///////////// directoryRemoveElement

//<dt>Description</dt><dd>directoryRemoveElement_path_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run directoryRemoveElement_path_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemoveElement_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryRemoveElement(nullptr, "dname", &m_dir_entry));
}

//<dt>Description</dt><dd>directoryRemoveElement_d_name_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run directoryRemoveElement_d_name_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemoveElement_d_name_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryRemoveElement(m_path, nullptr, &m_dir_entry));
}

//<dt>Description</dt><dd>directoryRemoveElement_dir_entry_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run directoryRemoveElement_dir_entry_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemoveElement_dir_entry_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryRemoveElement(m_path, "dname", nullptr));
}

///< dt>Description</dt><dd>directoryRemoveElement_direntry_result_is_skipped Test</dd>
///< dt>Expected result</dt><dd>run directoryRemoveElement_direntry_result_is_skipped successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemoveElement_direntry_result_is_skipped)
{
    EXPECT_TRUE(FileSystemHelper::directoryRemoveElement(m_path, ".", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryRemoveElement_appendToPath_failes Test</dd>
///< dt>Expected result</dt><dd>run directoryRemoveElement_appendToPath_failes successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemoveElement_appendToPath_failes)
{
    char path[PATH_MAX];
    memset(path, 'x', sizeof(path));
    path[PATH_MAX - 1] = 0;
    EXPECT_FALSE(FileSystemHelper::directoryRemoveElement(path, "filename", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryRemoveElement_getFileType_wrong_type Test</dd>
///< dt>Expected result</dt><dd>run directoryRemoveElement_getFileType_wrong_type successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemoveElement_getFileType_wrong_type)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>));
    EXPECT_FALSE(FileSystemHelper::directoryRemoveElement(m_path, "filename", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryRemoveElement_one_file_fails Test</dd>
///< dt>Expected result</dt><dd>run directoryRemoveElement_one_file_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemoveElement_one_file_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryRemoveElement(m_path, "filename", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryRemoveElement_one_file_success Test</dd>
///< dt>Expected result</dt><dd>run directoryRemoveElement_one_file_success successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemoveElement_one_file_success)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryRemoveElement(m_path, "filename", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryRemoveElement_one_directory_success Test</dd>
///< dt>Expected result</dt><dd>run directoryRemoveElement_one_directory_success successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemoveElement_one_directory_success)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Rmdir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryRemoveElement(m_path, "filename", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryRemoveElement_one_directory_fails Test</dd>
///< dt>Expected result</dt><dd>run directoryRemoveElement_one_directory_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemoveElement_one_directory_fails)
{
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_FALSE(FileSystemHelper::directoryRemoveElement(m_path, "filename", &m_dir_entry));
}

///////////// directoryRemove

///< dt>Description</dt><dd>directoryRemove_nullptr_path Test</dd>
///< dt>Expected result</dt><dd>run directoryRemove_nullptr_path successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemove_nullptr_path)
{
    EXPECT_FALSE(FileSystemHelper::directoryRemove(nullptr, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryRemove_nullptr_dir_entry Test</dd>
///< dt>Expected result</dt><dd>run directoryRemove_nullptr_dir_entry successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemove_nullptr_dir_entry)
{
    EXPECT_FALSE(FileSystemHelper::directoryRemove(m_path, nullptr));
}

///< dt>Description</dt><dd>directoryRemove_opendir_fails Test</dd>
///< dt>Expected result</dt><dd>run directoryRemove_opendir_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemove_opendir_fails)
{
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(nullptr));
    EXPECT_FALSE(FileSystemHelper::directoryRemove(m_path, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryRemove_empty_directory_success Test</dd>
///< dt>Expected result</dt><dd>run directoryRemove_empty_directory_success successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemove_empty_directory_success)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Rmdir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryRemove(m_path, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryRemove_empty_directory_rmdir_fails Test</dd>
///< dt>Expected result</dt><dd>run directoryRemove_empty_directory_rmdir_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemove_empty_directory_rmdir_fails)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Rmdir(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryRemove(m_path, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryRemove_empty_directory_close_fails Test</dd>
///< dt>Expected result</dt><dd>run directoryRemove_empty_directory_close_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemove_empty_directory_close_fails)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryRemove(m_path, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryRemove_direntry_result_is_nullptr Test</dd>
///< dt>Expected result</dt><dd>run directoryRemove_direntry_result_is_nullptr successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemove_direntry_result_is_nullptr)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Invoke(own_readdir_r<0>));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Rmdir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryRemove(m_path, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryRemove_directoryRemoveElement_failes Test</dd>
///< dt>Expected result</dt><dd>run directoryRemove_directoryRemoveElement_failes successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemove_getFileType_wrong_type)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Invoke(own_readdir_r<'a'>));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>));
    EXPECT_FALSE(FileSystemHelper::directoryRemove(m_path, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryRemove_one_file_success Test</dd>
///< dt>Expected result</dt><dd>run directoryRemove_one_file_success successful</dd>
TEST_F(FileSystemHelper_UT, directoryRemove_one_element_success)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Invoke(own_readdir_r<'a'>)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Rmdir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryRemove(m_path, &m_dir_entry));
}

///////////// filePartWrite

///< dt>Description</dt><dd>filePartWrite_fails</dd>
///< dt>Expected result</dt><dd>run filePartWrite_fails successful</dd>
TEST_F(FileSystemHelper_UT, filePartWrite_fails)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::filePartWrite(1, memory, sizeof(memory)));
}

///< dt>Description</dt><dd>filePartWrite_interupted_success</dd>
///< dt>Expected result</dt><dd>run filePartWrite_interupted_success successful</dd>
TEST_F(FileSystemHelper_UT, filePartWrite_interupted_success)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(1)).WillOnce(Return(sizeof(memory) - 1));
    EXPECT_TRUE(FileSystemHelper::filePartWrite(1, memory, sizeof(memory)));
}

///< dt>Description</dt><dd>filePartWrite_interupted_0bytes_success</dd>
///< dt>Expected result</dt><dd>run filePartWrite_interupted_0bytes_success successful</dd>
TEST_F(FileSystemHelper_UT, filePartWrite_interupted_0bytes_success)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(0)).WillOnce(Return(sizeof(memory)));
    EXPECT_TRUE(FileSystemHelper::filePartWrite(1, memory, sizeof(memory)));
}

///< dt>Description</dt><dd>filePartWrite_interupted_by_signal_success</dd>
///< dt>Expected result</dt><dd>run filePartWrite_interupted_by_signal_success successful</dd>
TEST_F(FileSystemHelper_UT, filePartWrite_interupted_by_signal_success)
{
    uint8_t memory[4096];
    errno = EINTR;
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(-1)).WillOnce(Return(sizeof(memory)));
    EXPECT_TRUE(FileSystemHelper::filePartWrite(1, memory, sizeof(memory)));
}

///< dt>Description</dt><dd>filePartWrite_return_corrupted_failure</dd>
///< dt>Expected result</dt><dd>run filePartWrite_return_corrupted_failure successful</dd>
TEST_F(FileSystemHelper_UT, filePartWrite_return_corrupted_failure)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(sizeof(memory) + 1));
    EXPECT_FALSE(FileSystemHelper::filePartWrite(1, memory, sizeof(memory)));
}

///////////// fileCopyCore

///< dt>Description</dt><dd>fileCopyCore_blt_size_too_big_fails</dd>
///< dt>Expected result</dt><dd>run fileCopyCore_blt_size_too_big_fails successful</dd>
TEST_F(FileSystemHelper_UT, fileCopyCore_blt_size_too_big_fails)
{
    uint8_t memory[FileSystemHelper::MAX_BUF_SIZE + 1];
    EXPECT_FALSE(FileSystemHelper::fileCopyCore(1, 2, 0, sizeof(memory)));
}

///< dt>Description</dt><dd>fileCopyCore_blt_size_too_small_fails</dd>
///< dt>Expected result</dt><dd>run fileCopyCore_blt_size_too_small_fails successful</dd>
TEST_F(FileSystemHelper_UT, fileCopyCore_blt_size_too_small_fails)
{
    uint8_t memory[FileSystemHelper::MIN_BUF_SIZE - 1];
    EXPECT_FALSE(FileSystemHelper::fileCopyCore(1, 2, 0, sizeof(memory)));
}

///< dt>Description</dt><dd>fileCopyCore_0bytes_success</dd>
///< dt>Expected result</dt><dd>run fileCopyCore_0bytes_success successful</dd>
TEST_F(FileSystemHelper_UT, fileCopyCore_0bytes_success)
{
    uint8_t memory[FileSystemHelper::MAX_BUF_SIZE];  // test also "MAX_BUF_SIZE"
    EXPECT_TRUE(FileSystemHelper::fileCopyCore(1, 2, 0, sizeof(memory)));
}

///< dt>Description</dt><dd>fileCopyCore_1block_success</dd>
///< dt>Expected result</dt><dd>run fileCopyCore_1block_success successful</dd>
TEST_F(FileSystemHelper_UT, fileCopyCore_1block_success)
{
    uint8_t memory[FileSystemHelper::MIN_BUF_SIZE];  // test also "MIN_BUF_SIZE"
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(sizeof(memory)));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(sizeof(memory)));
    EXPECT_TRUE(FileSystemHelper::fileCopyCore(1, 2, sizeof(memory), sizeof(memory)));
}

///< dt>Description</dt><dd>fileCopyCore_1block_with_signal_success</dd>
///< dt>Expected result</dt><dd>run fileCopyCore_1block_with_signal_success successful</dd>
TEST_F(FileSystemHelper_UT, fileCopyCore_1block_with_signal_success)
{
    uint8_t memory[4096];
    errno = EINTR;
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(-1)).WillOnce(Return(sizeof(memory)));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(sizeof(memory)));
    EXPECT_TRUE(FileSystemHelper::fileCopyCore(1, 2, sizeof(memory), sizeof(memory)));
}

///< dt>Description</dt><dd>fileCopyCore_2blocks_success</dd>
///< dt>Expected result</dt><dd>run fileCopyCore_2blocks_success successful</dd>
TEST_F(FileSystemHelper_UT, fileCopyCore_2blocks_success)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(sizeof(memory) / 2)).WillOnce(Return(sizeof(memory) / 2));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(sizeof(memory) / 2)).WillOnce(Return(sizeof(memory) / 2));
    EXPECT_TRUE(FileSystemHelper::fileCopyCore(1, 2, sizeof(memory), sizeof(memory)));
}

///< dt>Description</dt><dd>fileCopyCore_2blocks_with_zero_block_success</dd>
///< dt>Expected result</dt><dd>run fileCopyCore_2blocks_with_zero_block_success successful</dd>
TEST_F(FileSystemHelper_UT, fileCopyCore_2blocks_with_zero_block_success)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(0)).WillOnce(Return(sizeof(memory)));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(0)).WillOnce(Return(sizeof(memory)));
    EXPECT_TRUE(FileSystemHelper::fileCopyCore(1, 2, sizeof(memory), sizeof(memory)));
}

///< dt>Description</dt><dd>fileCopyCore_read_return_corrupted_failure</dd>
///< dt>Expected result</dt><dd>run fileCopyCore_read_return_corrupted_failure successful</dd>
TEST_F(FileSystemHelper_UT, fileCopyCore_read_return_corrupted_failure)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(sizeof(memory) + 1));
    EXPECT_FALSE(FileSystemHelper::fileCopyCore(1, 2, sizeof(memory), sizeof(memory)));
}

///< dt>Description</dt><dd>fileCopyCore_1block_write_failure</dd>
///< dt>Expected result</dt><dd>run fileCopyCore_1block_write_failure successful</dd>
TEST_F(FileSystemHelper_UT, fileCopyCore_1block_write_failure)
{
    uint8_t memory[4096];
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(sizeof(memory)));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::fileCopyCore(1, 2, sizeof(memory), sizeof(memory)));
}

///////////// fileCopy

///< dt>Description</dt><dd>fileCopy_source_path_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run fileCopy_source_path_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, fileCopy_source_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::fileCopy(nullptr, m_dest_path));
}

///< dt>Description</dt><dd>fileCopy_destination_path_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run fileCopy_destination_path_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, fileCopy_destination_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, nullptr));
}

///< dt>Description</dt><dd>fileCopy_open_fails</dd>
///< dt>Expected result</dt><dd>run fileCopy_open_fails successful</dd>
TEST_F(FileSystemHelper_UT, fileCopy_open_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>fileCopy_fstat_fails</dd>
///< dt>Expected result</dt><dd>run fileCopy_fstat_fails successful</dd>
TEST_F(FileSystemHelper_UT, fileCopy_fstat_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<SPECIAL_MODE, 0>));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>fileCopy_creat_fails</dd>
///< dt>Expected result</dt><dd>run fileCopy_creat_fails successful</dd>
TEST_F(FileSystemHelper_UT, fileCopy_creat_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0x1234, 1000>));
    EXPECT_CALL(*mock_posix, Creat(_, 0x1234)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>fileCopy_fileCopyCore_fails</dd>
///< dt>Expected result</dt><dd>run fileCopy_fileCopyCore_fails successful</dd>
TEST_F(FileSystemHelper_UT, fileCopy_fileCopyCore_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0x1234, 1000>));
    EXPECT_CALL(*mock_posix, Creat(_, 0x1234)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>fileCopy_read_0bytes_success</dd>
///< dt>Expected result</dt><dd>run fileCopy_read_0bytes_success successful</dd>
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_success)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0x1234, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, 0x1234)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>fileCopy_read_0bytes_success</dd>
///< dt>Expected result</dt><dd>run fileCopy_read_0bytes_success successful</dd>
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_open_interrputed_success)
{
    errno = EINTR;
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0x1234, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, 0x1234)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>fileCopy_read_0bytes_creat_interrputed_success</dd>
///< dt>Expected result</dt><dd>run fileCopy_read_0bytes_creat_interrputed_success successful</dd>
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_creat_interrputed_success)
{
    errno = EINTR;
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0x1234, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, 0x1234)).WillOnce(Return(-1)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>fileCopy_read_0bytes_adjust_buffer_too_big_success</dd>
///< dt>Expected result</dt><dd>run fileCopy_read_0bytes_adjust_buffer_too_big_success successful</dd>
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_adjust_buffer_too_big_success)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0x1234, FileSystemHelper::MAX_BUF_SIZE + 1>));
    EXPECT_CALL(*mock_posix, Creat(_, 0x1234)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(1)).WillOnce(Return(FileSystemHelper::MAX_BUF_SIZE));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(1)).WillOnce(Return(FileSystemHelper::MAX_BUF_SIZE));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>fileCopy_read_0bytes_adjust_buffer_too_small_success</dd>
///< dt>Expected result</dt><dd>run fileCopy_read_0bytes_adjust_buffer_too_small_success successful</dd>
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_adjust_buffer_too_small_success)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0x1234, 1>));
    EXPECT_CALL(*mock_posix, Creat(_, 0x1234)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>fileCopy_read_0bytes_first_close_fails</dd>
///< dt>Expected result</dt><dd>run fileCopy_read_0bytes_first_close_fails successful</dd>
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_first_close_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0x1234, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, 0x1234)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>fileCopy_read_0bytes_second_close_fails</dd>
///< dt>Expected result</dt><dd>run fileCopy_read_0bytes_second_close_fails successful</dd>
TEST_F(FileSystemHelper_UT, fileCopy_read_0bytes_second_close_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0x1234, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, 0x1234)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::fileCopy(m_src_path, m_dest_path));
}

///////////// directoryCopyElement

//<dt>Description</dt><dd>directoryCopyElement_source_path_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopyElement_source_path_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopyElement_source_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(nullptr, m_dest_path, "dname", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopyElement_destination_path_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopyElement_destination_path_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopyElement_destination_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(m_src_path, nullptr, "dname", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopyElement_d_name_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopyElement_d_name_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopyElement_d_name_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, nullptr, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopyElement_dir_entry_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopyElement_dir_entry_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopyElement_dir_entry_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, "dname", nullptr));
}

///< dt>Description</dt><dd>directoryCopyElement_skipped_success</dd>
///< dt>Expected result</dt><dd>run directoryCopyElement_skipped_success successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopyElement_skipped_success)
{
    EXPECT_TRUE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, ".", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopyElement_first_appendToPath_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopyElement_first_appendToPath_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopyElement_first_appendToPath_fails)
{
    char path[PATH_MAX];
    memset(path, 'x', sizeof(path));
    path[PATH_MAX - 1] = 0;
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(path, m_dest_path, "dname", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopyElement_second_appendToPath_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopyElement_second_appendToPath_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopyElement_second_appendToPath_fails)
{
    char path[PATH_MAX];
    memset(path, 'x', sizeof(path));
    path[PATH_MAX - 1] = 0;
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(m_src_path, path, "dname", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopyElement_wrong_type</dd>
///< dt>Expected result</dt><dd>run directoryCopyElement_wrong_type successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopyElement_wrong_type)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<SPECIAL_MODE>));
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, "dname", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopyElement_directoryCopy_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopyElement_directoryCopy_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopyElement_directoryCopy_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, "dname", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopyElement_directoryCopy_success</dd>
///< dt>Expected result</dt><dd>run directoryCopyElement_directoryCopy_success successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopyElement_directoryCopy_success)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, "dname", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopyElement_fileCopy_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopyElement_fileCopy_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopyElement_fileCopy_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, "dname", &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopyElement_fileCopy_success</dd>
///< dt>Expected result</dt><dd>run directoryCopyElement_fileCopy_success successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopyElement_fileCopy_success)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0x1234, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, 0x1234)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryCopyElement(m_src_path, m_dest_path, "dname", &m_dir_entry));
}

///////////// directoryCopy

//<dt>Description</dt><dd>directoryCopy_source_path_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopy_source_path_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopy_source_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCopy(nullptr, m_dest_path, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopy_destination_path_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopy_destination_path_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopy_destination_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, nullptr, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopy_dir_entry_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopy_dir_entry_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopy_dir_entry_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path, nullptr));
}

///< dt>Description</dt><dd>directoryCopy_stat_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopy_stat_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopy_stat_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<SPECIAL_MODE>));
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopy_mkdirdir_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopy_mkdirdir_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopy_mkdirdir_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopy_opendir_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopy_opendir_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopy_opendir_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(nullptr));
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopy_closedir_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopy_closedir_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopy_closedir_fails)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Invoke(own_readdir_r<'.'>)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopy_directoryCopyElement_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopy_directoryCopyElement_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopy_directoryCopyElement_fails)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>)).WillOnce(Invoke(own_stat<SPECIAL_MODE>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Invoke(own_readdir_r<'a'>));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_FALSE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopy_success</dd>
///< dt>Expected result</dt><dd>run directoryCopy_success successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopy_success)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Invoke(own_readdir_r<'.'>)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path, &m_dir_entry));
}

///< dt>Description</dt><dd>directoryCopy_success_with_nullptr</dd>
///< dt>Expected result</dt><dd>run directoryCopy_success_with_nullptr successful</dd>
TEST_F(FileSystemHelper_UT, directoryCopy_success_with_nullptr)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Invoke(own_readdir_r<0>));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryCopy(m_src_path, m_dest_path, &m_dir_entry));
}

///////////// directoryCreate

//<dt>Description</dt><dd>directoryCreate_dir_path_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run directoryCopy_dir_path_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCreate_dir_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::directoryCreate(nullptr));
}

///< dt>Description</dt><dd>directoryCreate_mkdir_fails</dd>
///< dt>Expected result</dt><dd>run directoryCreate_mkdir_fails successful</dd>
TEST_F(FileSystemHelper_UT, directoryCreate_mkdirdir_fails)
{
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::directoryCreate(m_path));
}

///< dt>Description</dt><dd>directoryCreate_success</dd>
///< dt>Expected result</dt><dd>run directoryCreate_success successful</dd>
TEST_F(FileSystemHelper_UT, directoryCreate_success)
{
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::directoryCreate(m_path));
}

///////////// fileCreate

//<dt>Description</dt><dd>fileCreate_file_path_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run fileCreate_file_path_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, fileCreate_file_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::fileCreate(nullptr));
}

//<dt>Description</dt><dd>fileCreate_file_path_open_fails</dd>
///< dt>Expected result</dt><dd>run fileCreate_file_path_open_fails successful</dd>
TEST_F(FileSystemHelper_UT, fileCreate_file_path_open_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::fileCreate(m_path));
}

//<dt>Description</dt><dd>fileCreate_file_path_close_fails</dd>
///< dt>Expected result</dt><dd>run fileCreate_file_path_close_fails successful</dd>
TEST_F(FileSystemHelper_UT, fileCreate_file_path_close_fails)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::fileCreate(m_path));
}

//<dt>Description</dt><dd>fileCreate_success</dd>
///< dt>Expected result</dt><dd>run fileCreate_success successful</dd>
TEST_F(FileSystemHelper_UT, fileCreate_success)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::fileCreate(m_path));
}

///////////// checkSamePath

///< dt>Description</dt><dd>checkSamePath_same_pathes Test</dd>
///< dt>Expected result</dt><dd>run checkSamePath_same_pathes successful</dd>
TEST_F(FileSystemHelper_UT, checkSamePath_same_pathes)
{
    EXPECT_CALL(*mock_posix, Realpath(_, _)).WillRepeatedly(Invoke(own_realpath));
    EXPECT_TRUE(FileSystemHelper::checkSamePath("test1", "test1"));
}

///< dt>Description</dt><dd>checkSamePath_different_pathes Test</dd>
///< dt>Expected result</dt><dd>run checkSamePath_different_pathes successful</dd>
TEST_F(FileSystemHelper_UT, checkSamePath_different_pathes)
{
    EXPECT_CALL(*mock_posix, Realpath(_, _)).WillRepeatedly(Invoke(own_realpath));
    EXPECT_FALSE(FileSystemHelper::checkSamePath("test1", "test2"));
}

///< dt>Description</dt><dd>checkSamePath_first_nullptr Test</dd>
///< dt>Expected result</dt><dd>run checkSamePath_first_nullptr successful</dd>
TEST_F(FileSystemHelper_UT, checkSamePath_first_nullptr)
{
    EXPECT_CALL(*mock_posix, Realpath(_, _)).WillRepeatedly(Invoke(own_realpath));
    EXPECT_FALSE(FileSystemHelper::checkSamePath(nullptr, "test2"));
}

///< dt>Description</dt><dd>checkSamePath_second_nullptr Test</dd>
///< dt>Expected result</dt><dd>run checkSamePath_second_nullptr successful</dd>
TEST_F(FileSystemHelper_UT, checkSamePath_second_nullptr)
{
    EXPECT_CALL(*mock_posix, Realpath(_, _)).WillRepeatedly(Invoke(own_realpath));
    EXPECT_FALSE(FileSystemHelper::checkSamePath("test", nullptr));
}

///////////// getFileType

///< dt>Description</dt><dd>get_filetype_nullptr_not_exists Test</dd>
///< dt>Expected result</dt><dd>run get_filetype_nullptr_not_exists successful</dd>
TEST_F(FileSystemHelper_UT, get_filetype_nullptr_not_exists)
{
    EXPECT_EQ(FileSystemHelper::FileType::E_NO_EXISTS, FileSystemHelper::getFileType(nullptr));
}

///< dt>Description</dt><dd>get_filetype_file_not_exists Test</dd>
///< dt>Expected result</dt><dd>run get_filetype_file_not_exists successful</dd>
TEST_F(FileSystemHelper_UT, get_filetype_file_not_exists)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<SPECIAL_MODE>));
    EXPECT_EQ(FileSystemHelper::FileType::E_NO_EXISTS, FileSystemHelper::getFileType("filename"));
}

///< dt>Description</dt><dd>get_filetype_file Test</dd>
///< dt>Expected result</dt><dd>run get_filetype_file successful</dd>
TEST_F(FileSystemHelper_UT, get_filetype_file)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_EQ(FileSystemHelper::FileType::E_IS_FILE, FileSystemHelper::getFileType("filename"));
}

///< dt>Description</dt><dd>get_filetype_directory Test</dd>
///< dt>Expected result</dt><dd>run get_filetype_directory successful</dd>
TEST_F(FileSystemHelper_UT, get_filetype_directory)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_EQ(FileSystemHelper::FileType::E_IS_DIRECTORY, FileSystemHelper::getFileType("filename"));
}

///< dt>Description</dt><dd>get_filetype_directory Test</dd>
///< dt>Expected result</dt><dd>run get_filetype_unknown successful</dd>
TEST_F(FileSystemHelper_UT, get_filetype_unknown)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>));
    EXPECT_EQ(FileSystemHelper::FileType::E_IS_UNSUPPORTED, FileSystemHelper::getFileType("filename"));
}

///////////// synchronize

///< dt>Description</dt><dd>synchronize_success Test</dd>
///< dt>Expected result</dt><dd>run synchronize_success successful</dd>
TEST_F(FileSystemHelper_UT, synchronize_success)
{
    EXPECT_CALL(*mock_posix, Sync()).Times(1);
    EXPECT_TRUE(FileSystemHelper::synchronize());
}

///////////// move

///< dt>Description</dt><dd>move_success Test</dd>
///< dt>Expected result</dt><dd>run move_success successful</dd>
TEST_F(FileSystemHelper_UT, move_success)
{
    EXPECT_CALL(*mock_posix, Rename(_, _)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::move(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>move_failure Test</dd>
///< dt>Expected result</dt><dd>run move_failure successful</dd>
TEST_F(FileSystemHelper_UT, move_failure)
{
    EXPECT_CALL(*mock_posix, Rename(_, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::move(m_src_path, m_dest_path));
}

///////////// removeRecursive

///< dt>Description</dt><dd>removeRecursive_directory_success Test</dd>
///< dt>Expected result</dt><dd>run removeRecursive_directory_success successful</dd>
TEST_F(FileSystemHelper_UT, removeRecursive_directory_success)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Rmdir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::removeRecursive("path"));
}

///< dt>Description</dt><dd>removeRecursive_directory_failure Test</dd>
///< dt>Expected result</dt><dd>run removeRecursive_directory_failure successful</dd>
TEST_F(FileSystemHelper_UT, removeRecursive_directory_failure)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(nullptr);
    EXPECT_FALSE(FileSystemHelper::removeRecursive("path"));
}

///< dt>Description</dt><dd>removeRecursive_file_success Test</dd>
///< dt>Expected result</dt><dd>run removeRecursive_file_success successful</dd>
TEST_F(FileSystemHelper_UT, removeRecursive_file_success)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::removeRecursive("path"));
}

///< dt>Description</dt><dd>removeRecursive_file_failure Test</dd>
///< dt>Expected result</dt><dd>run removeRecursive_file_failure successful</dd>
TEST_F(FileSystemHelper_UT, removeRecursive_file_failure)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Unlink(_)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::removeRecursive("path"));
}

///< dt>Description</dt><dd>removeRecursive_file_not_exists_success Test</dd>
///< dt>Expected result</dt><dd>run removeRecursive_file_not_exists_success successful</dd>
TEST_F(FileSystemHelper_UT, removeRecursive_file_not_exists)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<SPECIAL_MODE>));
    EXPECT_TRUE(FileSystemHelper::removeRecursive("path"));
}

///< dt>Description</dt><dd>removeRecursive_file_wrong_type Test</dd>
///< dt>Expected result</dt><dd>run removeRecursive_file_wrong_type successful</dd>
TEST_F(FileSystemHelper_UT, removeRecursive_file_wrong_type)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>));
    EXPECT_FALSE(FileSystemHelper::removeRecursive("path"));
}

///////////// copyRecursive

///< dt>Description</dt><dd>copyRecursive_source_path_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run copyRecursive_source_path_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, copyRecursive_source_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::copyRecursive(nullptr, m_dest_path));
}

///< dt>Description</dt><dd>copyRecursive_destination_path_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run copyRecursive_destination_path_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, copyRecursive_destination_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::copyRecursive(m_src_path, nullptr));
}

///< dt>Description</dt><dd>copyRecursive_removeRecursive_fails</dd>
///< dt>Expected result</dt><dd>run copyRecursive_removeRecursive_fails successful</dd>
TEST_F(FileSystemHelper_UT, copyRecursive_removeRecursive_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<0>));
    EXPECT_FALSE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>copyRecursive_empty_success</dd>
///< dt>Expected result</dt><dd>run copyRecursive_empty_success successful</dd>
TEST_F(FileSystemHelper_UT, copyRecursive_empty_success)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Return(-1));
    EXPECT_TRUE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>copyRecursive_wrong_file_type_fails</dd>
///< dt>Expected result</dt><dd>run copyRecursive_wrong_file_type_fails successful</dd>
TEST_F(FileSystemHelper_UT, copyRecursive_wrong_file_type_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Invoke(own_stat<0>));
    EXPECT_FALSE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>copyRecursive_fileCopy_fails</dd>
///< dt>Expected result</dt><dd>run copyRecursive_fileCopy_fails successful</dd>
TEST_F(FileSystemHelper_UT, copyRecursive_fileCopy_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>copyRecursive_fileCopy_success</dd>
///< dt>Expected result</dt><dd>run copyRecursive_fileCopy_success successful</dd>
TEST_F(FileSystemHelper_UT, copyRecursive_fileCopy_success)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));
    EXPECT_CALL(*mock_posix, Fstat(_, _)).WillOnce(Invoke(own_fstat<0x1234, 0>));
    EXPECT_CALL(*mock_posix, Creat(_, 0x1234)).WillOnce(Return(2));
    EXPECT_CALL(*mock_posix, Close(2)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Close(1)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>copyRecursive_directoryCopy_fails</dd>
///< dt>Expected result</dt><dd>run copyRecursive_directoryCopy_fails successful</dd>
TEST_F(FileSystemHelper_UT, copyRecursive_directoryCopy_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _))
        .WillOnce(Return(-1))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<0>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

///< dt>Description</dt><dd>copyRecursive_directory_cocopyRecursive_directoryCopy_successpy_fails</dd>
///< dt>Expected result</dt><dd>run copyRecursive_directoryCopy_success successful</dd>
TEST_F(FileSystemHelper_UT, copyRecursive_directoryCopy_success)
{
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    EXPECT_CALL(*mock_posix, Stat(_, _))
        .WillOnce(Return(-1))
        .WillOnce(Invoke(own_stat<S_IFDIR>))
        .WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mock_posix, Opendir(_)).WillOnce(Return(reinterpret_cast<DIR*>(&dir)));
    EXPECT_CALL(*mock_posix, Readdir_r(_, _, _)).WillOnce(Invoke(own_readdir_r<'.'>)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Closedir(_)).WillOnce(Return(0));
    EXPECT_TRUE(FileSystemHelper::copyRecursive(m_src_path, m_dest_path));
}

///////////// createRecursive

//<dt>Description</dt><dd>createRecursive_path_nullptr_fails</dd>
///< dt>Expected result</dt><dd>run createRecursive_path_nullptr_fails successful</dd>
TEST_F(FileSystemHelper_UT, createRecursive_path_nullptr_fails)
{
    EXPECT_FALSE(FileSystemHelper::createRecursive(nullptr, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

//<dt>Description</dt><dd>createRecursive_type_invalid_fails</dd>
///< dt>Expected result</dt><dd>run createRecursive_type_invalid_fails successful</dd>
TEST_F(FileSystemHelper_UT, createRecursive_type_invalid_fails)
{
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_UNSUPPORTED));
}

//<dt>Description</dt><dd>createRecursive_path_too_big_fails</dd>
///< dt>Expected result</dt><dd>run createRecursive_path_too_big_fails successful</dd>
TEST_F(FileSystemHelper_UT, createRecursive_path_too_big_fails)
{
    char test_path[PATH_MAX + 1];
    memset(test_path, 'x', sizeof(test_path));
    test_path[PATH_MAX] = 0;
    EXPECT_FALSE(FileSystemHelper::createRecursive(test_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

//<dt>Description</dt><dd>createRecursive_slash_only_fails</dd>
///< dt>Expected result</dt><dd>run createRecursive_slash_only_fails successful</dd>
TEST_F(FileSystemHelper_UT, createRecursive_slash_only_fails)
{
    char test_path[PATH_MAX + 1];
    memset(test_path, '\0', sizeof(test_path));
    memset(test_path, '/', 10);
    EXPECT_FALSE(FileSystemHelper::createRecursive(test_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

//<dt>Description</dt><dd>createRecursive_path_exist_fails</dd>
///< dt>Expected result</dt><dd>run createRecursive_path_exist_fails successful</dd>
TEST_F(FileSystemHelper_UT, createRecursive_path_exist_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

///  @brief createRecursive_path_exist_fails_but_no_required
///
TEST_F(FileSystemHelper_UT, createRecursive_path_exist_fails_not_required)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Invoke(own_stat<S_IFDIR>));
    EXPECT_TRUE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY, false));
}

//<dt>Description</dt><dd>createRecursive_parent_dir_is_file_fails</dd>
///< dt>Expected result</dt><dd>run createRecursive_parent_dir_is_file_fails successful</dd>
TEST_F(FileSystemHelper_UT, createRecursive_parent_dir_is_file_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Invoke(own_stat<S_IFREG>));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

//<dt>Description</dt><dd>createRecursive_parent_dir_is_unsupported_fails</dd>
///< dt>Expected result</dt><dd>run createRecursive_parent_dir_is_unsupported_fails successful</dd>
TEST_F(FileSystemHelper_UT, createRecursive_parent_dir_is_unsupported_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Invoke(own_stat<0>));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

//<dt>Description</dt><dd>createRecursive_parent_dir_create_fails</dd>
///< dt>Expected result</dt><dd>run createRecursive_parent_dir_create_fails successful</dd>
TEST_F(FileSystemHelper_UT, createRecursive_parent_dir_create_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

//<dt>Description</dt><dd>createRecursive_parent_dir_create_pass_final_dir_fails</dd>
///< dt>Expected result</dt><dd>run createRecursive_parent_dir_create_pass_final_dir_fails successful</dd>
TEST_F(FileSystemHelper_UT, createRecursive_parent_dir_create_pass_final_dir_fails)
{
    EXPECT_CALL(*mock_posix, Stat(_, _)).WillOnce(Return(-1)).WillOnce(Return(-1)).WillOnce(Return(-1)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Mkdir(_, _)).WillOnce(Return(0)).WillOnce(Return(0)).WillOnce(Return(0)).WillOnce(Return(-1));
    EXPECT_FALSE(FileSystemHelper::createRecursive(m_create_path, FileSystemHelper::FileType::E_IS_DIRECTORY));
}

//<dt>Description</dt><dd>createRecursive_final_dir_create_fails</dd>
///< dt>Expected result</dt><dd>run createRecursive_final_dir_create_fails successful</dd>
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

//<dt>Description</dt><dd>createRecursive_final_file_create_open_fails</dd>
///< dt>Expected result</dt><dd>run createRecursive_final_file_create_open_fails successful</dd>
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

//<dt>Description</dt><dd>createRecursive_final_file_create_close_fails</dd>
///< dt>Expected result</dt><dd>run createRecursive_final_file_create_close_fails successful</dd>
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

//<dt>Description</dt><dd>createRecursive_dir_create_success</dd>
///< dt>Expected result</dt><dd>run createRecursive_dir_create_success successful</dd>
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

//<dt>Description</dt><dd>createRecursive_file_create_success</dd>
///< dt>Expected result</dt><dd>run createRecursive_file_create_success successful</dd>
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
    auto result = FileSystemHelper::getOccupiedSizeObject(
        "path", &m_dir_entry, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kFileNotFound);
}

///  @brief call getOccupiedSizeObject with a file
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectFile)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFREG, 513>));
    auto result = FileSystemHelper::getOccupiedSizeObject(
        "path", &m_dir_entry, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 1024U);  // two 512 bytes blocks
}

///  @brief call getOccupiedSizeObject with a directory, opendir succeeds but directory string is too large
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectPathTooLarge)
{
    char pathArray[PATH_MAX];
    memset(pathArray, 'a', PATH_MAX);
    pathArray[PATH_MAX - 2] = 0;
    EXPECT_CALL(*mock_posix, Stat(StrEq(pathArray), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    auto result = FileSystemHelper::getOccupiedSizeObject(
        pathArray, &m_dir_entry, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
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
    auto result = FileSystemHelper::getOccupiedSizeObject(
        pathArray, &m_dir_entry, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 512U);  // one 512 bytes block
}

///  @brief call getOccupiedSizeObject with a directory, opendir fails
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectOpendirFails)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    EXPECT_CALL(*mock_posix, Opendir(StrEq("path"))).WillOnce(Return(nullptr));
    auto result = FileSystemHelper::getOccupiedSizeObject(
        "path", &m_dir_entry, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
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
    EXPECT_CALL(*mock_posix, Readdir_r(dirPtr, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(0));
    auto result = FileSystemHelper::getOccupiedSizeObject(
        "path", &m_dir_entry, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_EQ(result.Value(), 512U);  // one 512 bytes block
}

///  @brief call getOccupiedSizeObject with a directory, opendir success but readdir fails
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectReaddirFailsCloseDirFails)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    auto dirPtr = reinterpret_cast<DIR*>(&dir);
    EXPECT_CALL(*mock_posix, Opendir(StrEq("path"))).WillOnce(Return(dirPtr));
    EXPECT_CALL(*mock_posix, Readdir_r(dirPtr, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(-1));
    auto result = FileSystemHelper::getOccupiedSizeObject(
        "path", &m_dir_entry, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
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
    EXPECT_CALL(*mock_posix, Readdir_r(dirPtr, _, _)).WillOnce(Invoke(own_readdir_r<0>));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(0));
    auto result = FileSystemHelper::getOccupiedSizeObject(
        "path", &m_dir_entry, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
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
    EXPECT_CALL(*mock_posix, Readdir_r(dirPtr, _, _)).WillOnce(Invoke(own_readdir_r<'a'>)).WillOnce(Invoke(own_readdir_r<0>));
    EXPECT_CALL(*mock_posix, Stat(StrEq("path/a"), _)).WillOnce(Invoke(own_stat<S_IFREG, 16>));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(0));
    auto result = FileSystemHelper::getOccupiedSizeObject(
        "path", &m_dir_entry, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_EQ(result.Value(), 1024U);  // one 512 bytes block from directory, one from file
}

///  @brief call getOccupiedSizeObject with a directory, readdir returns one element but that must be skipped
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectReaddirOneReturnToSkip)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    auto dirPtr = reinterpret_cast<DIR*>(&dir);
    EXPECT_CALL(*mock_posix, Opendir(StrEq("path"))).WillOnce(Return(dirPtr));
    EXPECT_CALL(*mock_posix, Readdir_r(dirPtr, _, _)).WillOnce(Invoke(own_readdir_r<'.'>)).WillOnce(Invoke(own_readdir_r<0>));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(0));
    auto result = FileSystemHelper::getOccupiedSizeObject(
        "path", &m_dir_entry, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_EQ(result.Value(), 512U);  // one 512 bytes block from directory
}

///  @brief call getOccupiedSizeObject with a directory, readdir returns one element
///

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
    EXPECT_CALL(*mock_posix, Readdir_r(dirPtr, _, _)).WillOnce(Invoke(own_readdir_r<2>)).WillOnce(Invoke(own_readdir_r<0>));
    // "pathArraySubObject!" is truncated, only on 'a' after slash
    EXPECT_CALL(*mock_posix, Stat(StrEq(pathArraySubObject), _)).WillOnce(Invoke(own_stat<S_IFREG, 16>));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(0));
    auto result = FileSystemHelper::getOccupiedSizeObject(
        pathArray, &m_dir_entry, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_EQ(result.Value(), 1024U);  // one 512 bytes block from directory, one from file
}

///  @brief call getOccupiedSizeObject with a directory, readdir returns one element, but call to this fails
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeObjectReaddirOneReturnButSubItemFails)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFDIR, 16>));
    char dir;  // DIR cannot be instanciated, so take this charactar is replacment memory
    auto dirPtr = reinterpret_cast<DIR*>(&dir);
    EXPECT_CALL(*mock_posix, Opendir(StrEq("path"))).WillOnce(Return(dirPtr));
    EXPECT_CALL(*mock_posix, Readdir_r(dirPtr, _, _)).WillOnce(Invoke(own_readdir_r<'a'>)).WillOnce(Invoke(own_readdir_r<0>));
    EXPECT_CALL(*mock_posix, Stat(StrEq("path/a"), _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Closedir(dirPtr)).WillOnce(Return(0));
    auto result = FileSystemHelper::getOccupiedSizeObject(
        "path", &m_dir_entry, FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_EQ(result.Value(), 512U);  // one 512 bytes block from directory
}

//////////////////////////////////////////////

///  @brief call getOccupiedSize with an error
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeError)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Return(-1));
    auto result = FileSystemHelper::getOccupiedSize("path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kFileNotFound);
}

///  @brief call getOccupiedSize with a file
///  all other sub cases are tested by "getOccupiedSizeObject" test cases
///

TEST_F(FileSystemHelper_UT, getOccupiedSizeFile)
{
    EXPECT_CALL(*mock_posix, Stat(StrEq("path"), _)).WillOnce(Invoke(own_stat<S_IFREG, 513>));
    auto result = FileSystemHelper::getOccupiedSize("path", FileSystemHelper::SizeKind::E_ALLOCATED_SIZE);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 1024U);  // two 512 bytes blocks
}

//////////////////////////////////////////////

///  @brief getFileSystemBlockSize
///

///  @brief call getFileSystemBlockSize with an error from statvfs
///
TEST_F(FileSystemHelper_UT, getFileSystemBlockSizeError)
{
    EXPECT_CALL(*mock_posix, Statvfs(StrEq("/"), _)).WillOnce(Return(-1));
    auto result = FileSystemHelper::getFileSystemBlockSize();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

///  @brief call getFileSystemBlockSize successfully
///
TEST_F(FileSystemHelper_UT, getFileSystemBlockSizeSuccess)
{
    EXPECT_CALL(*mock_posix, Statvfs(StrEq("/"), _)).WillOnce(Invoke(own_statvfs<4096>));

    auto result = FileSystemHelper::getFileSystemBlockSize();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 4096);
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
