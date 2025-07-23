/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

/// @brief     Helper function for file system access implementation

#include "file_system_helper.h"

#include "utils/checked_arithmetic.h"
#include "utils/chrono_measurement.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/pmr.h"

#include <ara/core/array.h>

#include <alloca.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/types.h>
#include <unistd.h>
#include <utime.h>

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <iostream>
#include <limits>

namespace utils
{

using ara::core::Result;
using ara::per::PerErrc;
using utils::GlobalConstants;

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
FileSystemHelper::appendToPath(const size_t buffer_size, char buffer[], const char* string_to_append) noexcept
{
    CHRONO_MEASUREMENT;
    if (buffer_size >= static_cast<size_t>(PATH_MAX))
    {
        ARA_PER_LOG_ERROR() << "buffer size too big";
        return false;
    }
    if (buffer_size < 1U)
    {
        ARA_PER_LOG_ERROR() << "buffer size too small";
        return false;
    }
    if (nullptr == buffer)
    {
        ARA_PER_LOG_ERROR() << "buffer == nullptr";
        return false;
    }
    if (nullptr == string_to_append)
    {
        ARA_PER_LOG_ERROR() << "stringToAppend == nullptr";
        return false;
    }
    // strncat copies one byte to much , so use strncopy to append string
    auto initial_length { strlen(buffer) };
    static_cast<void>(::strncpy(&buffer[initial_length], "/", buffer_size - initial_length));
    buffer[buffer_size - 1U] = '\0';
    // strncat copies one byte to much , so use strncopy to append string
    auto current_len { strlen(buffer) };
    static_cast<void>(::strncpy(&buffer[current_len], string_to_append, buffer_size - current_len));
    buffer[buffer_size - 1U] = '\0';
    bool result { ::strlen(buffer) == initial_length + strlen(string_to_append) + 1U };
    if (!result)
    {
        ARA_PER_LOG_ERROR() << "length does not match";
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
        ARA_PER_LOG_ERROR() << "nullptr argument";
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
        ARA_PER_LOG_ERROR() << "nullptr argument";
        return false;
    }

    ARA_PER_LOG_VERBOSE() << "removing file" << path;

    if (unlink(path) < 0)
    {
        ARA_PER_LOG_ERROR() << "unlink"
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
        ARA_PER_LOG_ERROR() << "nullptr argument for path";
        return -1;
    }

    do {
        /* RULECHECKER_comment(2, 4, check_bitop_type, "External library does bit operations with signed constant.", true) */
        // setting the file mode to 600
        open_fd = ::open(path, flags, static_cast<int>(S_IRUSR | S_IWUSR));
        if (open_fd < 0)
        {
            if (EINTR != errno)
            {
                ARA_PER_LOG_ERROR() << "unable to open: " << path;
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
                ARA_PER_LOG_ERROR() << "close"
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
 * @return true -> is removed successfully
 */

bool
FileSystemHelper::directoryRemoveElement(char path[], const char* d_name, uint32_t recursion_counter) noexcept
{
    CHRONO_MEASUREMENT;
    if (nullptr == path)
    {
        ARA_PER_LOG_ERROR() << "nullptr argument for path";
        return false;
    }
    if (nullptr == d_name)
    {
        ARA_PER_LOG_ERROR() << "nullptr argument for d_name";
        return false;
    }
    if (checkForSkipping(d_name))
    {
        return true;
    }

    auto old_termination_pos { strlen(path) };
    if (!appendToPath(static_cast<size_t>(PATH_MAX - 1), path, d_name))
    {
        ARA_PER_LOG_ERROR() << "appendToPath failed: " << path;
        return false;
    }

    FileType file_type { getFileType(path) };
    bool result { true };
    switch (file_type)
    {
        case FileType::E_IS_DIRECTORY:
            if (!directoryRemove(path, recursion_counter))
            {
                ARA_PER_LOG_ERROR() << "subcall to directoryRemove failed: " << path;
                result = false;
            }
            break;
        case FileType::E_IS_FILE:
            if (!fileRemove(path))
            {
                ARA_PER_LOG_ERROR() << "subcall to fileRemove failed: " << path;
                result = false;
            }
            break;
        default:
        {
            ARA_PER_LOG_ERROR() << "wrong file type: " << path;
            return false;
        }
    }
    path[old_termination_pos] = '\0';  // restore old path
    return result;
}

/**
 * @brief remove a directory that exists before call
 * @param [in] path path to directory that should be removed
 * @return true -> is removed successfully
 */

// coverity[autosar_cpp14_a7_5_2_violation] Recusion is bounded by the `recursion_counter` parameter.
bool FileSystemHelper::directoryRemove(char* path, uint32_t recursion_counter) noexcept
{
    CHRONO_MEASUREMENT;
    if (recursion_counter >= GlobalConstants::DIR_RECURSION_LIMIT){
        ARA_PER_LOG_ERROR() << "Recursion limit hit (" << GlobalConstants::DIR_RECURSION_LIMIT << "), "
                            << "currently on dir: " << path;
        return false;
    }
    ++recursion_counter;

    if (nullptr == path)
    {
        ARA_PER_LOG_ERROR() << "nullptr argument";
        return false;
    }

    ARA_PER_LOG_VERBOSE() << "removing directory" << path;

    DIR* dir { ::opendir(path) };
    if (nullptr == dir)
    {
        return false;
    }

    while (true)
    {
        struct dirent* dir_entry { readdirWrapper(dir) };
        if (dir_entry == nullptr)
        {
            if (errno != 0)
            {
                static_cast<void>(closedir(dir));
                // coverity[autosar_cpp14_a0_1_1_violation] for OS-provided processing.
                ARA_PER_LOG_ERROR() << "readdir failed with errno " << errno;
                return false;
            }
            else
            {
                // end of directory
                break;
            }
        }

        if (!directoryRemoveElement(path, dir_entry->d_name, recursion_counter))
        {
            static_cast<void>(::closedir(dir));  // nothing to switch here, depending on what ::closedir() returns
            return false;
        }
    };

    if (::closedir(dir) < 0)
    {
        ARA_PER_LOG_ERROR() << "closedir"
                            << ":" << strerror(errno);
        return false;
    }
    if (::rmdir(path) < 0)
    {
        ARA_PER_LOG_ERROR() << "rmdir: " << path << ": " << strerror(errno);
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
FileSystemHelper::filePartWrite(int dest_fd, const uint8_t memory[], const ssize_t size_to_write) noexcept
{
    CHRONO_MEASUREMENT;
    ssize_t size_written { 0 };
    ssize_t size_to_write_left { size_to_write };
    while (size_written != size_to_write)
    {
        auto part_written { ::write(dest_fd, &memory[size_written], static_cast<size_t>(size_to_write_left)) };
        if (part_written < 0)
        {
            if (EINTR != errno)
            {
                ARA_PER_LOG_ERROR() << "write"
                                    << ":" << strerror(errno);
                return false;
            }
        }
        else
        {
            if (part_written > size_to_write_left)
            {
                ARA_PER_LOG_ERROR() << "returned size too big";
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

/* RULECHECKER_comment(1, 2, check_max_parameters, "Required by current design.", false) */
bool
FileSystemHelper::fileCopyCore(int source_fd, int dest_fd, ssize_t size_to_read, const ssize_t blk_size) noexcept
{
    CHRONO_MEASUREMENT;
    if (blk_size > MAX_BUF_SIZE)
    {
        ARA_PER_LOG_ERROR() << "blk_size too big";
        return false;
    }
    if (blk_size < MIN_BUF_SIZE)
    {
        ARA_PER_LOG_ERROR() << "blk_size too small";
        return false;
    }
    while (size_to_read != 0)
    {
        ara::core::Array<uint8_t, MAX_BUF_SIZE> memory;
        ssize_t size_read;
        size_read = ::read(source_fd, memory.data(), static_cast<size_t>(blk_size));
        if (size_read < 0)
        {
            if (EINTR != errno)
            {
                ARA_PER_LOG_ERROR() << "read"
                                    << ":" << strerror(errno);
                return false;
            }
        }
        else
        {
            if (size_read > size_to_read)
            {
                ARA_PER_LOG_ERROR() << "returned size too big";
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
        ARA_PER_LOG_ERROR() << "nullptr argument for src_path";
        return false;
    }
    if (nullptr == dest_path)
    {
        ARA_PER_LOG_ERROR() << "nullptr argument for dest_path";
        return false;
    }

    source_fd = openFd(src_path, O_RDONLY);
    if (source_fd < 0)
    {
        ARA_PER_LOG_ERROR() << "openFd"
                            << ":" << strerror(errno);
        return false;
    }

    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct ::stat stat_buf;
    if (::fstat(source_fd, &stat_buf) < 0)
    {
        ARA_PER_LOG_ERROR() << "fstat"
                            << ":" << strerror(errno);
        static_cast<void>(closeFd(source_fd));  // nothing to switch here, depending on what closeFd() returns
        return false;
    }

    // Set permissions to 600 by first clearing the existing rules, then setting the desired ones
    stat_buf.st_mode &= ~static_cast<mode_t>(S_IRWXG | S_IRWXO | S_IRWXU);
    stat_buf.st_mode |= static_cast<mode_t>(S_IRUSR | S_IWUSR);

    int dest_fd;
    do {
        dest_fd = ::creat(dest_path, stat_buf.st_mode);
        if (dest_fd < 0)
        {
            if (EINTR != errno)
            {
                ARA_PER_LOG_ERROR() << "creat"
                                    << ":" << strerror(errno);
                static_cast<void>(closeFd(source_fd));  // nothing to switch here, depending on what closeFd() returns
                return false;
            }
        }
    }
    while (dest_fd < 0);

    ssize_t blz_size { static_cast<ssize_t>(stat_buf.st_blksize) };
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
        ARA_PER_LOG_ERROR() << "failure in fileCopyCore: " << dest_path;
        static_cast<void>(closeFd(dest_fd));    // nothing to switch here, depending on what closeFd() returns
        static_cast<void>(closeFd(source_fd));  // nothing to switch here, depending on what closeFd() returns
        return false;
    }
    if (!closeFd(dest_fd))
    {
        ARA_PER_LOG_ERROR() << "closeFd failed: " << dest_path;
        static_cast<void>(closeFd(source_fd));  // nothing to switch here, depending on what closeFd() returns
        return false;
    }
    if (!closeFd(source_fd))
    {
        ARA_PER_LOG_ERROR() << "closeFd failed: " << src_path;
        return false;
    }
    return true;
}

/**
 * @brief helper function for copying one element of a directory
 * @param [in] src_path source path
 * @param [in] dest_path destination path
 * @param [in] d_name name of the element
 * @param [in] recursion_counter counter used to track the number of recursions
 * @return true -> element is copied successfully
 */

// RULECHECKER_comment(1, 2, check_max_parameters, "All parameters are needed, refactoring this function to reduce the number of parameters would also not improve code quality", false)
bool
FileSystemHelper::directoryCopyElement(char src_path[], char dest_path[], const char* d_name, uint32_t recursion_counter) noexcept
{
    CHRONO_MEASUREMENT;
    if (nullptr == src_path)
    {
        ARA_PER_LOG_ERROR() << "nullptr argument for src_path";
        return false;
    }
    if (nullptr == dest_path)
    {
        ARA_PER_LOG_ERROR() << "nullptr argument for dest_path";
        return false;
    }
    if (nullptr == d_name)
    {
        ARA_PER_LOG_ERROR() << "nullptr argument for d_name";
        return false;
    }

    if (checkForSkipping(d_name))
    {
        return true;
    }

    auto old_src_termination_pos { strlen(src_path) };
    if (!appendToPath(static_cast<size_t>(PATH_MAX - 1), src_path, d_name))
    {
        ARA_PER_LOG_ERROR() << "appendToPath failed: " << src_path;
        return false;
    }

    auto old_dest_termination_pos { strlen(dest_path) };
    if (!appendToPath(static_cast<size_t>(PATH_MAX - 1), dest_path, d_name))
    {
        ARA_PER_LOG_ERROR() << "appendToPath failed: " << dest_path;
        return false;
    }

    bool result { true };
    FileType file_type { getFileType(src_path) };
    switch (file_type)
    {
        case FileType::E_IS_DIRECTORY:
            if (!directoryCopy(src_path, dest_path, recursion_counter))
            {
                ARA_PER_LOG_ERROR() << "subcall to directoryCopy failed: " << src_path;
                result = false;
            }
            break;
        case FileType::E_IS_FILE:
            if (!fileCopy(src_path, dest_path))
            {
                ARA_PER_LOG_ERROR() << "subcall to fileCopy failed: " << src_path;
                ;
                result = false;
            }
            break;
        default:
        {
            ARA_PER_LOG_ERROR() << "wrong file type: " << src_path;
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
 * @return true -> directory is copied successfully
 */

// coverity[autosar_cpp14_a7_5_2_violation] Recusion is bounded by the `recursion_counter` parameter.
bool FileSystemHelper::directoryCopy(char* src_path, char* dest_path, uint32_t recursion_counter) noexcept
{
    CHRONO_MEASUREMENT;

    if (recursion_counter >= GlobalConstants::DIR_RECURSION_LIMIT){
        ARA_PER_LOG_ERROR() << "Recursion limit hit (" << GlobalConstants::DIR_RECURSION_LIMIT << "), "
                            << "currently on dir: " << src_path;
        return false;
    }
    ++recursion_counter;

    if (nullptr == src_path)
    {
        ARA_PER_LOG_ERROR() << "nullptr argument for src_path";
        return false;
    }
    if (nullptr == dest_path)
    {
        ARA_PER_LOG_ERROR() << "nullptr argument for dest_path";
        return false;
    }
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct ::stat stat_buf;

    if (::stat(src_path, &stat_buf) < 0)
    {
        ARA_PER_LOG_ERROR() << "stat"
                            << ":" << strerror(errno);
        return false;
    }

    // Set permissions to 700
    stat_buf.st_mode |= static_cast<mode_t>(S_IRWXU);

    auto mkdirRetval { ::mkdir(dest_path, stat_buf.st_mode) };

    if ((mkdirRetval < 0) && (errno != EEXIST))
    {
        ARA_PER_LOG_ERROR() << "mkdir"
                            << ":" << strerror(errno);
        return false;
    }
    DIR* dir { ::opendir(src_path) };
    if (!dir)
    {
        ARA_PER_LOG_ERROR() << "opendir: " << strerror(errno);
        return false;
    }

    while (true)
    {
        struct dirent* dir_entry { readdirWrapper(dir) };
        if (dir_entry == nullptr)
        {
            if (errno != 0)
            {
                static_cast<void>(closedir(dir));
                // coverity[autosar_cpp14_a0_1_1_violation] for OS-provided processing.
                ARA_PER_LOG_ERROR() << "readdir failed with errno " << errno;
                return false;
            }
            else
            {
                // end of directory
                break;
            }
        }

        if (!directoryCopyElement(src_path, dest_path, dir_entry->d_name, recursion_counter))
        {
            static_cast<void>(closedir(dir));  // nothing to switch here, depending on what ::closedir() returns
            return false;
        }
    }

    if (::closedir(dir) < 0)
    {
        ARA_PER_LOG_ERROR() << "closedir: " << strerror(errno);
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
        ARA_PER_LOG_ERROR() << "nullptr argument for dir_path";
        return false;
    }

    ARA_PER_LOG_VERBOSE() << "creating directory" << dir_path;

    /* RULECHECKER_comment(1, 3, check_bitop_type, "External library does bit operations with signed constant.", true) */
    auto mkdirRetval { ::mkdir(dir_path, static_cast<mode_t>(S_IRWXU)) };

    if ((mkdirRetval < 0) && (errno != EEXIST))
    {
        ARA_PER_LOG_ERROR() << "mkdir: " << dir_path;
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
        ARA_PER_LOG_ERROR() << "nullptr argument for file_path";
        return false;
    }

    ARA_PER_LOG_VERBOSE() << "creating file" << file_path;

    // use open to create the file
    int fd { openFd(file_path, static_cast<int>(static_cast<uint32_t>(O_CREAT) | static_cast<uint32_t>(O_RDWR))) };
    if (fd == -1)
    {
        ARA_PER_LOG_ERROR() << "open failed: " << file_path;
        return false;
    }
    else
    {
        // close the file descriptor
        if (closeFd(fd) == false)
        {
            ARA_PER_LOG_ERROR() << "close failed after open: " << file_path;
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
        ARA_PER_LOG_ERROR() << "rename"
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

    switch (getFileType(path))
    {
        case FileType::E_IS_FILE:
            return fileRemove(path);
        case FileType::E_IS_DIRECTORY:
        {
            // The uniform system limit (if any) for the length of an entire file name
            // (that is, the argument given to system calls such as open),
            // including the terminating null character.
            ara::core::Array<char, PATH_MAX> path_max;
            static_cast<void>(::strncpy(path_max.data(), path, static_cast<size_t>(PATH_MAX)));
            path_max[static_cast<size_t>(PATH_MAX) - 1U] = '\0';
            // coverity[cert_str32_c_violation:FALSE] #59513: The character sequence is null-terminated safely.
            return directoryRemove(path_max.data());
        }
        case FileType::E_NO_EXISTS:
            return true;
        default:
        {
            ARA_PER_LOG_ERROR() << "wrong type: " << path;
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
        ARA_PER_LOG_ERROR() << "nullptr argument for src_path";
        return false;
    }
    if (nullptr == dest_path)
    {
        ARA_PER_LOG_ERROR() << "nullptr argument for dest_path";
        return false;
    }
    if (!removeRecursive(dest_path))
    {
        ARA_PER_LOG_ERROR() << "removeRecursive failes";
        return false;
    }

    switch (getFileType(src_path))
    {
        case FileType::E_NO_EXISTS:
        {
            ARA_PER_LOG_WARN() << "source file does not exist - skipping copy";
            return true;
        }
        case FileType::E_IS_FILE:
        {
            if (!fileCopy(src_path, dest_path))
            {
                ARA_PER_LOG_ERROR() << "file_copy failes";
                return false;
            }
            ARA_PER_LOG_VERBOSE() << "copied file" << src_path << "to" << dest_path;
            return true;
        }
        case FileType::E_IS_DIRECTORY:
        {
            // The uniform system limit (if any) for the length of an entire file name
            // (that is, the argument given to system calls such as open),
            // including the terminating null character.
            ara::core::Array<char, PATH_MAX> src_path_max;
            static_cast<void>(::strncpy(src_path_max.data(), src_path, static_cast<size_t>(PATH_MAX)));
            src_path_max[static_cast<size_t>(PATH_MAX) - 1U] = '\0';

            ara::core::Array<char, PATH_MAX> dest_path_max;
            static_cast<void>(::strncpy(dest_path_max.data(), dest_path, static_cast<size_t>(PATH_MAX)));
            dest_path_max[static_cast<size_t>(PATH_MAX) - 1U] = '\0';

            // coverity[cert_str32_c_violation:FALSE] #59513: These character sequence are null-terminated safely.
            if (!directoryCopy(src_path_max.data(), dest_path_max.data()))
            {
                ARA_PER_LOG_ERROR() << "directory_copy failes";
                return false;
            }
            ARA_PER_LOG_VERBOSE() << "copied directory" << src_path << "to" << dest_path;
            return true;
        }
        default:
        {
            ARA_PER_LOG_ERROR() << "wrong file type: " << src_path;
        }
            return false;
    }
}

bool
FileSystemHelper::createRecursive(const char create_path[], const FileType create_type, const bool check_existing) noexcept
{
    CHRONO_MEASUREMENT;
    bool result { true };
    std::size_t search_pos { 1U };
    const char* match_addr;
    ara::core::Array<char, PATH_MAX + 2> work_create_path;

    // sanity checking
    // check if input is not NULL
    if (create_path == nullptr)
    {
        ARA_PER_LOG_ERROR() << "nullptr argument for create_path";
        return false;
    }

    // check if type is correct
    if ((create_type != FileType::E_IS_FILE) && (create_type != FileType::E_IS_DIRECTORY))
    {
        ARA_PER_LOG_ERROR() << "wrong file type arg: " << static_cast<int>(create_type);
        return false;
    }

    auto create_path_len { ::strlen(create_path) };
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
            ARA_PER_LOG_ERROR() << "wropath already exist: " << create_path;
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
            // coverity[autosar_cpp14_m5_0_15_violation] Pointer arithmetic is done safely within scope
            search_pos = static_cast<size_t>(match_addr - work_create_path.data());
            work_create_path[search_pos] = '\0';
            ++search_pos;

            switch (getFileType(work_create_path.data()))
            {
                case FileType::E_NO_EXISTS:
                    // create the directory
                    // coverity[cert_str32_c_violation:FALSE] #59513: The character sequence is null-terminated safely.
                    result = directoryCreate(work_create_path.data());
                    break;
                case FileType::E_IS_FILE:
                {
                    // path is a file
                    // coverity[cert_str32_c_violation:FALSE] #59513: The character sequence is null-terminated safely.
                    ARA_PER_LOG_ERROR() << "is a file: " << work_create_path.data();
                    result = false;
                }
                break;
                case FileType::E_IS_DIRECTORY:
                    // check the next dir
                    break;
                default:
                {
                    // coverity[cert_str32_c_violation:FALSE] #59513: The character sequence is null-terminated safely.
                    ARA_PER_LOG_ERROR() << "wrong file type: " << work_create_path.data();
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
            // coverity[cert_str32_c_violation:FALSE] #59513: The character sequence is null-terminated safely.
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

ara::core::Result<uint64_t> FileSystemHelper::getOccupiedSizeSingleObject(const char* path)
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

// RULECHECKER_comment(2, 2, check_max_number_of_recursive_paths, "There is a functional recursion present, this has to be addressed and changed.", true)
// RULECHECKER_comment(1, 2, check_max_control_nesting_depth, "Nested conditionals formatted clearly, make understanding intention easier for reviewers.", true);
// coverity[autosar_cpp14_a7_5_2_violation] Recusion is bounded by the `recursion_counter` parameter.
ara::core::Result<uint64_t> FileSystemHelper::getOccupiedSizeObject(const char* path, SizeKind sizeKind, uint32_t recursion_counter)
{
    CHRONO_MEASUREMENT;

    if (recursion_counter >= GlobalConstants::DIR_RECURSION_LIMIT)
    {
        ARA_PER_LOG_ERROR() << "Recursion limit hit (" << GlobalConstants::DIR_RECURSION_LIMIT << "), "
                            << "currently on dir: " << path;
        return ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }
    ++recursion_counter;

    // Get the size of the directory itself
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct ::stat statBuf;
    if (::stat(path, &statBuf) < 0)
    {
        return ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound);
    }

    auto result { ara::core::Result<uint64_t>::FromValue() };

    uint64_t calculatedSize { (sizeKind == SizeKind::E_REAL_SIZE)
                                  ? static_cast<uint64_t>(statBuf.st_size)
                                  : static_cast<uint64_t>(statBuf.st_blocks) * SIZE_OF_BLOCK };

    const bool isDirectory { (statBuf.st_mode & static_cast<uint32_t>(S_IFDIR)) == static_cast<uint32_t>(S_IFDIR) };
    if (isDirectory)
    {
        ara::core::Array<char, PATH_MAX> pathArray;
        static_cast<void>(::strncpy(pathArray.data(), path, static_cast<size_t>(PATH_MAX)));
        pathArray[static_cast<size_t>(PATH_MAX) - 1U] = '\0';
        // coverity[cert_str32_c_violation:FALSE] #59513: The character sequence is null-terminated safely.
        auto pos { ::strlen(pathArray.data()) };
        if (pos >= static_cast<size_t>(PATH_MAX - 2))
        {
            return Result<uint64_t>::FromError(PerErrc::kPhysicalStorageFailure);
        }
        pathArray[pos++] = '/';
        pathArray[pos] = '\0';
        // pos now < PATH_MAX-2, maxLen is >= 1
        // so the strncpy in the directory loop can at least copy one char
        // to get a different path name compared to the directory path name itself
        // go into recursion
        DIR* dir { ::opendir(path) };
        // opendir can fail if another thread has moved the directory away. in this case, we want return no additional
        // directory sizes
        if (dir)
        {
            while (true)
            {
                struct dirent* dir_entry { readdirWrapper(dir) };
                if (dir_entry == nullptr)
                {
                    if (errno != 0)
                    {
                        static_cast<void>(closedir(dir));
                        // coverity[autosar_cpp14_a0_1_1_violation] for OS-provided processing.
                        ARA_PER_LOG_ERROR() << "readdir failed with errno " << errno;
                        return Result<uint64_t>::FromError(PerErrc::kPhysicalStorageFailure);
                    }
                    else
                    {
                        // end of directory
                        break;
                    }
                }

                if (!checkForSkipping(dir_entry->d_name))
                {
                    size_t maxLen { static_cast<size_t>(PATH_MAX) - 1U - pos };
                    static_cast<void>(::strncpy(&pathArray[pos], dir_entry->d_name, maxLen));
                    pathArray[static_cast<size_t>(PATH_MAX) - 1U] = '\0';  // for safety
                    result = getOccupiedSizeObject(pathArray.data(), sizeKind, recursion_counter);
                    if (result)
                    {
                        ara::core::Result<uint64_t> addResult { utils::CheckedArithmetic<uint64_t>::add(
                            calculatedSize, result.Value()) };
                        if (addResult.HasValue())
                        {
                            calculatedSize = addResult.Value();
                        }
                    }
                }
            }
        }

        if (::closedir(dir) < 0)
        {
            ARA_PER_LOG_ERROR() << "closedir:" << strerror(errno);
        }
    }

    return Result<uint64_t>::FromValue(calculatedSize);
}

ara::core::Result<uint64_t>
FileSystemHelper::getOccupiedSize(const char* path, SizeKind sizeKind)
{
    CHRONO_MEASUREMENT;

    return getOccupiedSizeObject(path, sizeKind);
}

ara::core::Result<uint64_t>
FileSystemHelper::getTotalFileGroupSize(const uint64_t fileSize, const uint32_t nCopies, const bool isCrcEnabled)
{
    CHRONO_MEASUREMENT;

    // Calculate size of redundant files if configured
    ara::core::Result<uint64_t> redundantFilesSizeResult { utils::CheckedArithmetic<uint64_t>::multiply(
        fileSize, static_cast<uint64_t>(nCopies)) };
    if (!redundantFilesSizeResult.HasValue())
    {
        ARA_PER_LOG_ERROR() << "multiply fileSize & nCopies over flow";
        return ara::core::Result<uint64_t>::FromError(redundantFilesSizeResult.Error());
    }

    uint64_t crcFileSize { 0U };
    if (isCrcEnabled)
    {
        // Calculate number of CRC blocks from file size for the CRC file
        ara::core::Result<uint64_t> addResult { utils::CheckedArithmetic<uint64_t>::add(
            fileSize, (GlobalConstants::DRIVER_BLOCK_SIZE - 1U)) };
        if (!addResult.HasValue())
        {
            ARA_PER_LOG_ERROR() << "add fileSize & driverBlockSize over flow";
            return ara::core::Result<uint64_t>::FromError(addResult.Error());
        }
        uint64_t blockNum { addResult.Value() / GlobalConstants::DRIVER_BLOCK_SIZE };
        uint64_t crcSize { sizeof(uint64_t) };
        crcFileSize = crcSize * blockNum;  // Multiply the block count by the size of the crc
        ARA_PER_LOG_VERBOSE() << "crcFileSize(blockNum[" << blockNum << "] * crcSize[" << crcSize
                              << "]) =" << crcFileSize;
    }

    ara::core::Result<uint64_t> addResult { utils::CheckedArithmetic<uint64_t>::add(
        fileSize, redundantFilesSizeResult.Value()) };
    if (!addResult.HasValue())
    {
        ARA_PER_LOG_ERROR() << "add fileSize & redundantFilesSize over flow";
        return ara::core::Result<uint64_t>::FromError(addResult.Error());
    }

    addResult = utils::CheckedArithmetic<uint64_t>::add(addResult.Value(), crcFileSize);
    if (!addResult.HasValue())
    {
        ARA_PER_LOG_ERROR() << "add fileSize & crcFileSize over flow";
        return ara::core::Result<uint64_t>::FromError(addResult.Error());
    }

    ARA_PER_LOG_VERBOSE() << "fileSize:" << fileSize << "+ redundantFilesSize:" << redundantFilesSizeResult.Value()
                          << "+ crcFileSize:" << crcFileSize << "=" << addResult.Value();
    return addResult.Value();
}

ara::core::Result<void>
FileSystemHelper::forceAtimeUpdate(const char* path) noexcept
{
    using ara::core::Result;

    // get current mtime
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct stat st;
    if (stat(path, &st) != 0)
    {
        return Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
    }
    std::time_t mtime { st.st_mtime };

    // set mtime to now
    struct utimbuf tm;
    tm.actime = st.st_atime;
    time_t nowtime { std::time(nullptr) };
    if (nowtime == static_cast<time_t>(-1))
    {
        return Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
    }
    tm.modtime = nowtime;
    if (utime(path, &tm) != 0)
    {
        return Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
    }

    // force atime to update by calling stat (and because mtime >= atime)
    if (stat(path, &st) != 0)
    {
        return Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
    }
    std::time_t atime { st.st_atime };

    // set mtime back to old value
    tm.actime = atime;
    tm.modtime = mtime;
    if (utime(path, &tm) == 0)
    {
        return Result<void>::FromValue();
    }
    else
    {
        return Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
    }
}

struct dirent*
FileSystemHelper::readdirWrapper(DIR* dirp) noexcept
{
    // Set errno to 0 before calling readdir() to determine type of error if nullptr is returned
    errno = 0;
#if defined(__QNXNTO__) || defined(__GLIBC__)
    // glibc documentation states that readdir() is safe to use as long as the directory stream is not shared between threads. QNX customer support has confirmed that the same applies for QNX.
    return ::readdir(dirp);
#else
    static_assert(false, "Check if readdir() used is thread safe unless sharing directory stream between threads");
#endif
}

}  // namespace utils
