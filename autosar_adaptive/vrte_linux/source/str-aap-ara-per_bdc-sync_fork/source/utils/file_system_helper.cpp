/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

/// @brief     Helper function for file system access implementation

#include "file_system_helper.h"

#include "utils/chrono_measurement.h"
#include "utils/logging.h"

#include <alloca.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/types.h>
#include <unistd.h>

#include <iostream>

// remove "__attribute_deprecated__" from "readdir_r" if posix declares "readdir" defined as reentrant.
// until this, "readdir_r" is used
#undef __attribute_deprecated__
#define __attribute_deprecated__
#include <dirent.h>

// do not include anything after this line

namespace utils
{

using ara::core::Result;
using ara::per::PerErrc;

/*******************************************************
 *
 *      private methods
 *
 ******************************************************/

/**
 * @brief concat two pathes into given space. like "a/b" is the result concatination "a" and "b"
 * @param [in] buffer_size buffer size of the string, not including the terminating null character
 * @param [in] buffer existing path and space for the new element
 * @param [in] string_to_append string that will be appended to the path
 * @return true -> success,
 *         false -> buffer_size too big, some nullptr as arg or the concatted path does not fit in destination
 */

bool
FileSystemHelper::appendToPath(const size_t buffer_size, char* buffer, const char* string_to_append) noexcept
{
    CHRONO_MEASUREMENT;
    if (buffer_size >= static_cast<size_t>(PATH_MAX))
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "buffer size too big";
        return false;
    }
    if (buffer_size < 1U)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "buffer size too small";
        return false;
    }
    if (nullptr == buffer)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "buffer == nullptr";
        return false;
    }
    if (nullptr == string_to_append)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "stringToAppend == nullptr";
        return false;
    }
    // strncat copies one byte to much , so use strncopy to append string
    auto initial_length = strlen(buffer);
    static_cast<void>(::strncpy(buffer + initial_length, "/", buffer_size - initial_length));
    buffer[buffer_size - 1U] = '\0';
    // strncat copies one byte to much , so use strncopy to append string
    auto current_len = strlen(buffer);
    static_cast<void>(::strncpy(buffer + current_len, string_to_append, buffer_size - current_len));
    buffer[buffer_size - 1U] = '\0';
    auto result = ::strlen(buffer) == initial_length + strlen(string_to_append) + 1U;
    if (!result)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "length does not match";
        // restore old path
        buffer[initial_length] = '\0';
    }
    return result;
}

/**
 * @brief check if a directory entry name can be skipped while copying/removing (entries like "." and "..")
 * @param [in] path path to check
 * @return true -> must be skipped
 */

bool
FileSystemHelper::checkForSkipping(const char* path) noexcept
{
    CHRONO_MEASUREMENT;
    if (nullptr == path)
    {
        // should never called with nullptr. If yes, we will try to operate with this
        // in the higher levels and that will cause errors
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument";
        return false;
    }
    if (strcmp(path, ".") == 0)
    {
        return true;
    }
    if (strcmp(path, "..") == 0)
    {
        return true;
    }
    return false;
}

/**
 * @brief remove a file that exists before call
 * @param [in] path path to file that should be removed
 * @return true -> is removed successfully
 */

bool
FileSystemHelper::fileRemove(const char* path) noexcept
{
    CHRONO_MEASUREMENT;
    if (nullptr == path)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument";
        return false;
    }

    Log.LogVerbose() << "FileSystemHelper::" << __func__ << "removing file" << path;

    if (unlink(path) < 0)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "unlink"
                       << ":" << strerror(errno);
        return false;
    }
    return true;
}

/**
 * @brief open file descriptor
 * @param [in] path path to file open or possibly create
 * @param [in] flags flags to open or create the file
 * @return filedescriptor -> valid if zero and greater and -1 in case of failure
 */

int
FileSystemHelper::openFd(const char* path, int flags) noexcept
{
    CHRONO_MEASUREMENT;
    int open_fd;

    if (nullptr == path)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for path";
        return -1;
    }

    do {
        /* RULECHECKER_comment(2, 4, check_bitop_type, "External library does bit operations with signed constant.", true) */
        // setting the file mode to 660
        open_fd = ::open(path,
                         flags,
                         static_cast<int>(static_cast<uint32_t>(S_IRUSR) | static_cast<uint32_t>(S_IWUSR) |
                                          static_cast<uint32_t>(S_IRGRP) | static_cast<uint32_t>(S_IWGRP)));
        if (open_fd < 0)
        {
            if (EINTR != errno)
            {
                ara::core::String message { "unable to open" };
                message += ":";
                message += path;
                Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
                return -1;
            }
        }
    }
    while (open_fd < 0);

    return open_fd;
}

/**
 * @brief close file descriptor
 * @param [in] fd file descriptor
 * @return true -> success
 */

bool
FileSystemHelper::closeFd(int fd) noexcept
{
    CHRONO_MEASUREMENT;
    int close_state;
    do {
        close_state = ::close(fd);
        if (close_state < 0)
        {
            if (EINTR != errno)
            {
                Log.LogError() << "FileSystemHelper::" << __func__ << "close"
                               << ":" << strerror(errno);
                return false;
            }
        }
    }
    while (close_state < 0);
    return true;
}

/**
 * @brief remove one element of a directory
 * @param [in] path path to the directory
 * @param [in] d_name name for the element that is part of the directory
 * @param [in] dir_entry memory to hold a "struct dir_entry". It should only be allocated once at top level.
 * @return true -> is removed successfully
 */

bool
FileSystemHelper::directoryRemoveElement(char* path, const char* d_name, struct dirent* dir_entry) noexcept
{
    CHRONO_MEASUREMENT;
    if (nullptr == path)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for path";
        return false;
    }
    if (nullptr == d_name)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for d_name";
        return false;
    }
    if (nullptr == dir_entry)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for dir_entry";
        return false;
    }
    if (checkForSkipping(d_name))
    {
        return true;
    }

    auto old_termination_pos = strlen(path);
    if (!appendToPath(static_cast<size_t>(PATH_MAX - 1), path, d_name))
    {
        ara::core::String message { "appendToPath failed" };
        message += ":";
        message += path;
        Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
        return false;
    }

    FileType file_type = getFileType(path);
    bool result = true;
    switch (file_type)
    {
        case FileType::E_IS_DIRECTORY:
            if (!directoryRemove(path, dir_entry))
            {
                ara::core::String message { "subcall to directoryRemove failed" };
                message += ":";
                message += path;
                Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
                result = false;
            }
            break;
        case FileType::E_IS_FILE:
            if (!fileRemove(path))
            {
                ara::core::String message { "subcall to fileRemove failed" };
                message += ":";
                message += path;
                Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
                result = false;
            }
            break;
        default:
        {
            ara::core::String message { "wrong file type" };
            message += ":";
            message += path;
            Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
            result = false;
        }
            return false;
    }
    path[old_termination_pos] = '\0';  // restore old path
    return result;
}

/**
 * @brief remove a directory that exists before call
 * @param [in] path path to directory that should be removed
 * @param [in] dir_entry memory to hold a "struct dir_entry". It should only be allocated once at top level.
 * @return true -> is removed successfully
 */

bool
FileSystemHelper::directoryRemove(char* path, struct dirent* dir_entry) noexcept
{
    CHRONO_MEASUREMENT;
    if (nullptr == path)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument";
        return false;
    }
    if (nullptr == dir_entry)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for dir_entry";
        return false;
    }

    Log.LogVerbose() << "FileSystemHelper::" << __func__ << "removing directory" << path;

    DIR* dir = ::opendir(path);
    if (nullptr == dir)
    {
        return false;
    }
    struct dirent* dir_entry_result;
    do {
        dir_entry_result = nullptr;
        // use "readdir_r" because documentation is unclear if "readdir" is thread safe
        if (::readdir_r(dir, dir_entry, &dir_entry_result) == 0)
        {
            if (nullptr != dir_entry_result)
            {
                if (!directoryRemoveElement(path, dir_entry->d_name, dir_entry))
                {
                    static_cast<void>(::closedir(dir));  // nothing to switch here, depending on what ::closedir() returns
                    return false;
                }
            }
        }
    }
    while (nullptr != dir_entry_result);
    if (::closedir(dir) < 0)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "closedir"
                       << ":" << strerror(errno);
        return false;
    }
    if (::rmdir(path) < 0)
    {
        ara::core::String message { "rmdir" };
        message += ":";
        message += path;
        Log.LogError() << "FileSystemHelper::" << __func__ << message.data() << ":" << strerror(errno);
        return false;
    }
    return true;
}

/**
 * @brief write a part of a file to destination file descriptor, used by "fileCopyCore"
 * @param [in] dest_fd destination file descriptor
 * @param [in] memory memory that holds the content
 * @param [in] size_to_write size of the memory content
 * @return true -> all memory content is written
 */

bool
FileSystemHelper::filePartWrite(int dest_fd, const uint8_t* memory, const ssize_t size_to_write) noexcept
{
    CHRONO_MEASUREMENT;
    ssize_t size_written = 0;
    ssize_t size_to_write_left = size_to_write;
    while (size_written != size_to_write)
    {
        auto part_written = ::write(dest_fd, memory + size_written, static_cast<size_t>(size_to_write_left));
        if (part_written < 0)
        {
            if (EINTR != errno)
            {
                Log.LogError() << "FileSystemHelper::" << __func__ << "write"
                               << ":" << strerror(errno);
                return false;
            }
        }
        else
        {
            if (part_written > size_to_write_left)
            {
                Log.LogError() << "FileSystemHelper::" << __func__ << "returned size too big";
                return false;
            }
            size_written += part_written;
            size_to_write_left -= part_written;
        }
    }
    return true;
}

/**
 * @brief core helper function for copying a complete file used by "file_copy"
 *        files are still open after this call
 * @param [in] source_fd source file descriptor
 * @param [in] dest_fd destination file descriptor
 * @param [in] size_to_read size of the file
 * @param [in] blk_size block size in which parts the file is copied
 * @return true -> file is copied successfully
 */

bool
FileSystemHelper::fileCopyCore(int source_fd, int dest_fd, ssize_t size_to_read, const ssize_t blk_size) noexcept
{
    CHRONO_MEASUREMENT;
    if (blk_size > MAX_BUF_SIZE)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "blk_size too big";
        return false;
    }
    if (blk_size < MIN_BUF_SIZE)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "blk_size too small";
        return false;
    }
    ara::core::Array<uint8_t, MAX_BUF_SIZE> memory;
    ssize_t size_read;
    while (size_to_read != 0)
    {
        size_read = ::read(source_fd, memory.data(), static_cast<size_t>(blk_size));
        if (size_read < 0)
        {
            if (EINTR != errno)
            {
                Log.LogError() << "FileSystemHelper::" << __func__ << "read"
                               << ":" << strerror(errno);
                return false;
            }
        }
        else
        {
            if (size_read > size_to_read)
            {
                Log.LogError() << "FileSystemHelper::" << __func__ << "returned size too big";
                return false;
            }
            if (!filePartWrite(dest_fd, memory.data(), size_read))
            {
                return false;
            }
            size_to_read -= size_read;
        }
    }
    return true;
}

/**
 * @brief function for copying a complete file
 * @param [in] src_path source path
 * @param [in] dest_path destination path
 * @return true -> file is copied successfully
 */

bool
FileSystemHelper::fileCopy(const char* src_path, const char* dest_path) noexcept
{
    CHRONO_MEASUREMENT;
    int source_fd;
    if (nullptr == src_path)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for src_path";
        return false;
    }
    if (nullptr == dest_path)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for dest_path";
        return false;
    }

    source_fd = openFd(src_path, O_RDONLY);
    if (source_fd < 0)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "openFd"
                       << ":" << strerror(errno);
        return false;
    }

    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct ::stat stat_buf;
    if (::fstat(source_fd, &stat_buf) < 0)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "fstat"
                       << ":" << strerror(errno);
        static_cast<void>(closeFd(source_fd));  // nothing to switch here, depending on what closeFd() returns
        return false;
    }
    int dest_fd;
    do {
        dest_fd = ::creat(dest_path, stat_buf.st_mode);
        if (dest_fd < 0)
        {
            if (EINTR != errno)
            {
                Log.LogError() << "FileSystemHelper::" << __func__ << "creat"
                               << ":" << strerror(errno);
                static_cast<void>(closeFd(source_fd));  // nothing to switch here, depending on what closeFd() returns
                return false;
            }
        }
    }
    while (dest_fd < 0);

    auto blz_size = static_cast<ssize_t>(stat_buf.st_blksize);
    if (blz_size > MAX_BUF_SIZE)
    {
        blz_size = static_cast<ssize_t>(MAX_BUF_SIZE);
    }
    if (blz_size < MIN_BUF_SIZE)
    {
        blz_size = static_cast<ssize_t>(MIN_BUF_SIZE);
    }
    if (!FileSystemHelper::fileCopyCore(source_fd, dest_fd, stat_buf.st_size, blz_size))
    {
        ara::core::String message { "failure in fileCopyCore" };
        message += ":";
        message += dest_path;
        Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
        static_cast<void>(closeFd(dest_fd));    // nothing to switch here, depending on what closeFd() returns
        static_cast<void>(closeFd(source_fd));  // nothing to switch here, depending on what closeFd() returns
        return false;
    }
    if (!closeFd(dest_fd))
    {
        ara::core::String message { "closeFd failed" };
        message += ":";
        message += dest_path;
        Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
        static_cast<void>(closeFd(source_fd));  // nothing to switch here, depending on what closeFd() returns
        return false;
    }
    if (!closeFd(source_fd))
    {
        ara::core::String message { "closeFd failed" };
        message += ":";
        message += src_path;
        Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
        return false;
    }
    return true;
}

/**
 * @brief helper function for copying one element of a directory
 * @param [in] src_path source path
 * @param [in] dest_path destination path
 * @param [in] d_name name of the element
 * @param [in] dir_entry memory to hold a "struct dir_entry". It should only be allocated once at top level.
 * @return true -> element is copied successfully
 */

bool
FileSystemHelper::directoryCopyElement(char* src_path, char* dest_path, const char* d_name, struct dirent* dir_entry) noexcept
{
    CHRONO_MEASUREMENT;
    if (nullptr == src_path)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for src_path";
        return false;
    }
    if (nullptr == dest_path)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for dest_path";
        return false;
    }
    if (nullptr == d_name)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for d_name";
        return false;
    }
    if (nullptr == dir_entry)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for dir_entry";
        return false;
    }
    if (checkForSkipping(d_name))
    {
        return true;
    }

    auto old_src_termination_pos = strlen(src_path);
    if (!appendToPath(static_cast<size_t>(PATH_MAX - 1), src_path, d_name))
    {
        ara::core::String message { "appendToPath failed" };
        message += ":";
        message += src_path;
        Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
        return false;
    }

    auto old_dest_termination_pos = strlen(dest_path);
    if (!appendToPath(static_cast<size_t>(PATH_MAX - 1), dest_path, d_name))
    {
        ara::core::String message { "appendToPath failed" };
        message += ":";
        message += dest_path;
        Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
        return false;
    }

    bool result = true;
    FileType file_type = getFileType(src_path);
    switch (file_type)
    {
        case FileType::E_IS_DIRECTORY:
            if (!directoryCopy(src_path, dest_path, dir_entry))
            {
                ara::core::String message { "subcall to directoryCopy failed" };
                message += ":";
                message += src_path;
                Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
                result = false;
            }
            break;
        case FileType::E_IS_FILE:
            if (!fileCopy(src_path, dest_path))
            {
                ara::core::String message { "subcall to fileCopy failed" };
                message += ":";
                message += src_path;
                Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
                ;
                result = false;
            }
            break;
        default:
        {
            ara::core::String message { "wrong file type" };
            message += ":";
            message += src_path;
            Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
            result = false;
        }
    }
    src_path[old_src_termination_pos] = '\0';    // restore old path
    dest_path[old_dest_termination_pos] = '\0';  // restore old path
    return result;
}

/**
 * @brief function for copying a complete directory inclusive its content
 * @param [in] src_path source path
 * @param [in] dest_path destination path
 * @param [in] dir_entry memory to hold a "struct dir_entry". It should only be allocated once at top level.
 * @return true -> directory is copied successfully
 */

bool
FileSystemHelper::directoryCopy(char* src_path, char* dest_path, struct dirent* dir_entry) noexcept
{
    CHRONO_MEASUREMENT;
    if (nullptr == src_path)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for src_path";
        return false;
    }
    if (nullptr == dest_path)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for dest_path";
        return false;
    }
    if (nullptr == dir_entry)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for dir_entry";
        return false;
    }
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct ::stat stat_buf;
    if (::stat(src_path, &stat_buf) < 0)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "stat"
                       << ":" << strerror(errno);
        return false;
    }
    if (::mkdir(dest_path, stat_buf.st_mode) < 0)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "mkdir"
                       << ":" << strerror(errno);
        return false;
    }
    DIR* dir = ::opendir(src_path);
    if (dir)
    {
        struct dirent* dir_entry_result;
        do {
            dir_entry_result = nullptr;
            // use "readdir_r" because documentation is unclear if "readdir" is thread safe
            if (::readdir_r(dir, dir_entry, &dir_entry_result) == 0)
            {
                if (nullptr != dir_entry_result)
                {
                    if (!directoryCopyElement(src_path, dest_path, dir_entry->d_name, dir_entry))
                    {
                        static_cast<void>(closedir(dir));  // nothing to switch here, depending on what ::closedir() returns
                        return false;
                    }
                }
            }
        }
        while (nullptr != dir_entry_result);
        if (::closedir(dir) < 0)
        {
            Log.LogError() << "FileSystemHelper::" << __func__ << "closedir"
                           << ":" << strerror(errno);
            return false;
        }
    }
    else
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "opendir"
                       << ":" << strerror(errno);
        return false;
    }
    return true;
}

/**
 * @brief create dir path, like "mkdir" from the shell
 * @param [in] dir_path path of directory to be created
 * @return true -> success
 */
bool
FileSystemHelper::directoryCreate(const char* dir_path) noexcept
{
    CHRONO_MEASUREMENT;
    if (dir_path == NULL)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for dir_path";
        return false;
    }

    Log.LogVerbose() << "FileSystemHelper::" << __func__ << "creating directory" << dir_path;

    /* RULECHECKER_comment(1, 3, check_bitop_type, "External library does bit operations with signed constant.", true) */
    if (::mkdir(dir_path,
                static_cast<mode_t>(static_cast<uint32_t>(S_IRWXU) | static_cast<uint32_t>(S_IRWXG) |
                                    static_cast<uint32_t>(S_IROTH) | static_cast<uint32_t>(S_IXOTH))) < 0)
    {
        ara::core::String message { "mkdir" };
        message += ":";
        message += dir_path;
        Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
        return false;
    }

    return true;
}

/**
 * @brief create file path
 * @param [in] file_path path of file to be created
 * @return true -> success
 */
bool
FileSystemHelper::fileCreate(const char* file_path) noexcept
{
    CHRONO_MEASUREMENT;
    if (file_path == NULL)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for file_path";
        return false;
    }

    Log.LogVerbose() << "FileSystemHelper::" << __func__ << "creating file" << file_path;

    // use open to create the file
    int fd = openFd(file_path, static_cast<int>(static_cast<uint32_t>(O_CREAT) | static_cast<uint32_t>(O_RDWR)));
    if (fd == -1)
    {
        ara::core::String message { "open failed" };
        message += ":";
        message += file_path;
        Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
        return false;
    }
    else
    {
        // close the file descriptor
        if (closeFd(fd) == false)
        {
            ara::core::String message { "close failed after open" };
            message += ":";
            message += file_path;
            Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
            return false;
        }
    }

    return true;
}

/*******************************************************
 *
 *      public methods
 *
 ******************************************************/

/**
 * @brief check for same path in file system
 * @param [in] path1 first path
 * @param [in] path2 second path
 * @return true -> both pathes pointing to the same file system object
 */

bool
FileSystemHelper::checkSamePath(const char* path1, const char* path2) noexcept
{
    CHRONO_MEASUREMENT;
    ara::core::Array<char, PATH_MAX + 1> realpath1;
    ara::core::Array<char, PATH_MAX + 1> realpath2;
    if (nullptr == ::realpath(path1, realpath1.data()))
    {
        return false;
    }
    if (nullptr == ::realpath(path2, realpath2.data()))
    {
        return false;
    }
    return ::strcmp(realpath1.data(), realpath2.data()) == 0;
}

/**
 * @brief get file type of given path
 * @param [in] path path to filesystem object
 * @return E_NO_EXISTS       : does not exists
 *         E_IS_FILE         : is a regular file
 *         E_IS_DIRECTORY    : is a directory
 *         E_IS_UNSUPPORTED  : not supported
 */

FileSystemHelper::FileType
FileSystemHelper::getFileType(const char* path) noexcept
{
    CHRONO_MEASUREMENT;
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct ::stat buf;
    if (nullptr == path)
    {
        return FileSystemHelper::FileType::E_NO_EXISTS;
    }
    if (::stat(path, &buf) < 0)
    {
        return FileSystemHelper::FileType::E_NO_EXISTS;
    }
    else if ((buf.st_mode & static_cast<uint32_t>(S_IFREG)) == static_cast<uint32_t>(S_IFREG))
    {
        return FileSystemHelper::FileType::E_IS_FILE;
    }
    else if ((buf.st_mode & static_cast<uint32_t>(S_IFDIR)) == static_cast<uint32_t>(S_IFDIR))
    {
        return FileSystemHelper::FileType::E_IS_DIRECTORY;
    }
    else
    {
        return FileSystemHelper::FileType::E_IS_UNSUPPORTED;
    }
}

/**
 * @brief sync file system
 * @return true -> success
 */

bool
FileSystemHelper::synchronize() noexcept
{
    CHRONO_MEASUREMENT;
    ::sync();
    return true;
}

/**
 * @brief move first to second path, like "mv" from the shell
 * @param [in] src path that will replace "dest"
 * @param [in] dest path that will be replaced
 * @return true -> success
 */

bool
FileSystemHelper::move(const char* src, const char* dest) noexcept
{
    CHRONO_MEASUREMENT;
    if (::rename(src, dest) < 0)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "rename"
                       << ":" << strerror(errno);
        return false;
    }
    return true;
}

/**
 * @brief remove one path recursively, like "rm -rf" from the shell
 * @param [in] path path that will be removed
 * @return true -> success (also for non-existend pathes)
 */

bool
FileSystemHelper::removeRecursive(const char* path) noexcept
{
    CHRONO_MEASUREMENT;

    // unfortunately, "struct dirent" has no space for the name itself
    // so this is the workaound to get the space for the directory
    struct EntryStr
    {
        dirent dir_entry {};
        uint8_t namebuf[NAME_MAX + 1] {};
    };

    EntryStr entryStr {};
    struct dirent* dir_entry = &entryStr.dir_entry;

    switch (getFileType(path))
    {
        case FileType::E_IS_FILE:
            return fileRemove(path);
        case FileType::E_IS_DIRECTORY:
            // The uniform system limit (if any) for the length of an entire file name
            // (that is, the argument given to system calls such as open),
            // including the terminating null character.
            ara::core::Array<char, PATH_MAX> path_max;
            static_cast<void>(::strncpy(path_max.data(), path, static_cast<size_t>(PATH_MAX)));
            path_max[static_cast<size_t>(PATH_MAX) - 1U] = '\0';
            return directoryRemove(path_max.data(), dir_entry);

        case FileType::E_NO_EXISTS:
            return true;
        default:
        {
            ara::core::String message { "wrong type" };
            message += ":";
            message += path;
            Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
        }
            return false;
    }
}

/**
 * @brief copy one path recursively to another, like "cp -r" from the shell
 *        "dest_path" will be removed before copying
 * @param [in] src_path path that will be copied
 * @param [in] dest_path path for the destination
 * @return true -> success
 */

bool
FileSystemHelper::copyRecursive(const char* src_path, const char* dest_path) noexcept
{
    CHRONO_MEASUREMENT;
    if (nullptr == src_path)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for src_path";
        return false;
    }
    if (nullptr == dest_path)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for dest_path";
        return false;
    }
    if (!removeRecursive(dest_path))
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "removeRecursive failes";
        return false;
    }

    // unfortunately, "struct dirent" has no space for the name itself
    // so this is the workaound to get the space for the directory
    struct EntryStr
    {
        dirent dir_entry {};
        uint8_t namebuf[NAME_MAX + 1] {};
    };

    EntryStr entryStr {};
    struct dirent* dir_entry = &entryStr.dir_entry;

    switch (getFileType(src_path))
    {
        case FileType::E_NO_EXISTS:
            Log.LogWarn() << "FileSystemHelper::" << __func__ << "source file does not exist - skipping copy";
            return true;
        case FileType::E_IS_FILE:
            if (!fileCopy(src_path, dest_path))
            {
                Log.LogError() << "FileSystemHelper::" << __func__ << "file_copy failes";
                return false;
            }
            return true;
        case FileType::E_IS_DIRECTORY:
            // The uniform system limit (if any) for the length of an entire file name
            // (that is, the argument given to system calls such as open),
            // including the terminating null character.
            ara::core::Array<char, PATH_MAX> src_path_max;
            static_cast<void>(::strncpy(src_path_max.data(), src_path, static_cast<size_t>(PATH_MAX)));
            src_path_max[static_cast<size_t>(PATH_MAX) - 1U] = '\0';

            ara::core::Array<char, PATH_MAX> dest_path_max;
            static_cast<void>(::strncpy(dest_path_max.data(), dest_path, static_cast<size_t>(PATH_MAX)));
            dest_path_max[static_cast<size_t>(PATH_MAX) - 1U] = '\0';

            if (!directoryCopy(src_path_max.data(), dest_path_max.data(), dir_entry))
            {
                Log.LogError() << "FileSystemHelper::" << __func__ << "directory_copy failes";
                return false;
            }
            return true;
        default:
        {
            ara::core::String message { "wrong file type" };
            message += ":";
            message += src_path;
            Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
        }
            return false;
    }
}

bool
FileSystemHelper::createRecursive(const char* create_path, const FileType create_type, const bool check_existing) noexcept
{
    CHRONO_MEASUREMENT;
    bool result = true;
    std::size_t search_pos = 1U;
    const char* match_addr;
    ara::core::Array<char, PATH_MAX + 2> work_create_path;

    // sanity checking
    // check if input is not NULL
    if (create_path == nullptr)
    {
        Log.LogError() << "FileSystemHelper::" << __func__ << "nullptr argument for create_path";
        return false;
    }

    // check if type is correct
    if ((create_type != FileType::E_IS_FILE) && (create_type != FileType::E_IS_DIRECTORY))
    {
        ara::core::String message { "wrong file type arg" };
        message += ":";
        ara::core::String typetext { std::to_string(static_cast<int>(create_type)) };
        message += typetext;
        Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
        return false;
    }

    auto create_path_len = ::strlen(create_path);
    // the path should not end with a path seperator
    while ((create_path_len > 0U) && (create_path[create_path_len - 1U] == '/'))
    {
        // ignore the terminating path seperator if exist
        --create_path_len;
    }
    // check if path length is within valid range
    if ((create_path_len < 1U) || (create_path_len >= static_cast<size_t>(PATH_MAX)))
    {
        return false;
    }

    if (getFileType(create_path) != FileType::E_NO_EXISTS)
    {
        // such a file or directory already exists
        if (check_existing)
        {
            ara::core::String message { "wropath already exist" };
            message += ":";
            message += create_path;
            Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
            return false;
        }
        return true;
    }

    // walk through the path, directory by directory and create where no directory exist
    do {
        static_cast<void>(::strncpy(work_create_path.data(), create_path, work_create_path.size()));
        work_create_path[create_path_len] = '\0';

        // search for the path seperator
        match_addr = ::strchr(&work_create_path[search_pos], static_cast<int>('/'));

        if (match_addr != nullptr)
        {
            search_pos = static_cast<size_t>(match_addr - work_create_path.data());
            work_create_path[search_pos] = '\0';
            ++search_pos;

            switch (getFileType(work_create_path.data()))
            {
                case FileType::E_NO_EXISTS:
                    // create the directory
                    result = directoryCreate(work_create_path.data());
                    break;
                case FileType::E_IS_FILE:
                {
                    // path is a file
                    ara::core::String message { "is a file" };
                    message += ":";
                    message += work_create_path.data();
                    Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
                    result = false;
                }
                break;
                case FileType::E_IS_DIRECTORY:
                    // check the next dir
                    break;
                default:
                {
                    ara::core::String message { "wrong file type" };
                    message += ":";
                    message += work_create_path.data();
                    Log.LogError() << "FileSystemHelper::" << __func__ << message.data();
                    result = false;
                }
                break;
            }
        }
    }
    while ((match_addr != nullptr) && (search_pos < create_path_len) && (result));

    if (result)
    {
        // we now have the last path name, create a file or directory as per arg
        static_cast<void>(::strncpy(work_create_path.data(), create_path, work_create_path.size()));
        work_create_path[create_path_len] = '\0';
        if (create_type == FileType::E_IS_DIRECTORY)
        {
            result = directoryCreate(work_create_path.data());
        }
        else
        {
            // type can only be E_IS_FILE, because any other case is tested out earlier (look for comment "check if type
            // is correct" above)
            result = fileCreate(work_create_path.data());
        }
    }
    return result;
}

ara::core::Result<uint64_t>
FileSystemHelper::getFileSize(const char* path)
{
    CHRONO_MEASUREMENT;
    if (FileSystemHelper::getFileType(path) == FileSystemHelper::FileType::E_IS_FILE)
    {
        // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
        struct stat sb;
        if (-1 == stat(path, &sb))
        {
            return Result<uint64_t>::FromError(PerErrc::kPhysicalStorageFailure);
        }
        return Result<uint64_t>::FromValue(static_cast<uint64_t>(sb.st_size));
    }
    return Result<uint64_t>::FromError(PerErrc::kFileNotFound);
}

ara::core::Result<uint64_t>
FileSystemHelper::getOccupiedSizeSingleObject(const char* path)
{
    CHRONO_MEASUREMENT;
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct ::stat statBuf;
    if (::stat(path, &statBuf) < 0)
    {
        return ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound);
    }
    return Result<uint64_t>::FromValue(static_cast<uint64_t>(statBuf.st_size));
}

ara::core::Result<uint64_t>
FileSystemHelper::getOccupiedSizeObject(const char* path, struct dirent* dirEntry, SizeKind sizeKind)
{
    CHRONO_MEASUREMENT;

    // Get the size of the directory itself
    struct ::stat statBuf;
    if (::stat(path, &statBuf) < 0)
    {
        return ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound);
    }

    auto result = ara::core::Result<uint64_t>::FromValue();

    uint64_t calculatedSize = (sizeKind == SizeKind::E_REAL_SIZE)
                                  ? static_cast<uint64_t>(statBuf.st_size)
                                  : static_cast<uint64_t>(statBuf.st_blocks) * SIZE_OF_BLOCK;

    const bool isDirectory = (statBuf.st_mode & static_cast<uint32_t>(S_IFDIR)) == S_IFDIR;
    if (isDirectory)
    {
        struct dirent* dirEntryResult;
        ara::core::Array<char, PATH_MAX> pathArray;
        static_cast<void>(::strncpy(pathArray.data(), path, static_cast<size_t>(PATH_MAX)));
        pathArray[static_cast<size_t>(PATH_MAX) - 1U] = '\0';
        auto pos = ::strlen(pathArray.data());
        if (pos >= static_cast<size_t>(PATH_MAX - 2))
        {
            return Result<uint64_t>::FromError(PerErrc::kPhysicalStorageFailure);
        }
        pathArray[pos++] = '/';
        pathArray[pos] = '\0';
        // pos now < PATH_MAX-2, maxLen is >= 1
        // so the strncpy in the directory loop can at least copy one char
        // to get a different path name compared to the directory path name itself
        auto maxLen = static_cast<size_t>(PATH_MAX) - 1U - pos;
        // go into recursion
        DIR* dir = ::opendir(path);
        // opendir can fail if another thread has moved the directory away. in this case, we want return no additional
        // directory sizes
        if (dir)
        {
            do {
                dirEntryResult = nullptr;
                // use "readdir_r" because documentation is unclear if "readdir" is thread safe
                if (::readdir_r(dir, dirEntry, &dirEntryResult) == 0)
                {
                    if (nullptr != dirEntryResult)
                    {
                        if (!checkForSkipping(dirEntry->d_name))
                        {
                            static_cast<void>(::strncpy(pathArray.data() + pos, dirEntry->d_name, maxLen));
                            pathArray[static_cast<size_t>(PATH_MAX) - 1U] = '\0';  // for safety
                            result = getOccupiedSizeObject(pathArray.data(), dirEntry, sizeKind);
                            if (result)
                            {
                                calculatedSize += result.Value();
                            }
                        }
                    }
                }
            }
            while (nullptr != dirEntryResult);
            if (::closedir(dir) < 0)
            {
                Log.LogError() << "FileSystemHelper::" << __func__ << "closedir"
                               << ":" << strerror(errno);
            }
        }
    }
    return Result<uint64_t>::FromValue(calculatedSize);
}

ara::core::Result<uint64_t>
FileSystemHelper::getOccupiedSize(const char* path, SizeKind sizeKind)
{
    CHRONO_MEASUREMENT;

    // create the memory only here in the top caller, memory can be used by subcalls
    // unfortunately, "struct dirent" has no space for the name itself
    // so this is the workaound to get the space for the directory
    struct EntryStr
    {
        dirent dir_entry {};
        uint8_t namebuf[NAME_MAX + 1] {};
    };

    EntryStr entryStr {};
    struct dirent* dir_entry = &entryStr.dir_entry;
    return getOccupiedSizeObject(path, dir_entry, sizeKind);
}

ara::core::Result<uint64_t>
FileSystemHelper::getFileSystemBlockSize()
{
    CHRONO_MEASUREMENT;

    static uint64_t blockSize = 0;
    if (blockSize == 0)
    {
        // Get the filesystem block size from statvfs using the root directory
        struct ::statvfs st;
        if (statvfs("/", &st) < 0)
        {
            Log.LogError() << "FileSystemHelper::" << __func__ << "failed with" << strerror(errno);
            return ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal);
        }

        blockSize = static_cast<uint64_t>(st.f_bsize);
    }

    return ara::core::Result<uint64_t>::FromValue(blockSize);
}

}  // namespace utils
