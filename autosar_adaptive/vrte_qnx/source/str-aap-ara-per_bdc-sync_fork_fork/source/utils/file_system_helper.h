/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

/// @file      file_system_helper.h
/// @brief     Helper function for file system access header

#ifndef UTILS_FILE_SYSTEM_HELPER_H
#define UTILS_FILE_SYSTEM_HELPER_H

#include <ara/per/per_error_domain.h>

#include <ara/core/result.h>

#include <dirent.h>
#include <sys/types.h>

#include <cstdint>

namespace utils
{

/**
 *  @brief helper class with static functions for file system copy and remove
 */

class FileSystemHelper
{
public:
    enum class FileType
    {
        E_NO_EXISTS,      // does not exists
        E_IS_FILE,        // is a regular file
        E_IS_DIRECTORY,   // is a directory
        E_IS_UNSUPPORTED  // not supported
    };
    enum class SizeKind
    {
        E_REAL_SIZE,      // Normal size from st_size
        E_ALLOCATED_SIZE  // Allocated size from st_blocks
    };

private:
    /**
     * @brief maximum space that will be used for copying one block when a file is copied
     */
    static constexpr const ssize_t MAX_BUF_SIZE { 4096 };

    /**
     * @brief minimal space that will be used for copying one block when a file is copied
     */
    static constexpr const ssize_t MIN_BUF_SIZE { 1024 };

    /**
     * @brief number of bytes in a block
     */
    static constexpr const uint32_t SIZE_OF_BLOCK { 512U };

    /**
     * @brief concat two pathes into given space. like "a/b" is the result concatenation "a" and "b"
     * @param[in] buffer_size buffer size of the string, not including the terminating null character
     * @param[in] buffer existing path and space for the new element
     * @param[in] string_to_append string that will be appended to the path
     * @return true -> success,
     *         false -> buffer_size too big, some nullptr as arg or the concatted path does not fit in destination
     */
    static bool
    appendToPath(const size_t buffer_size, char* buffer, const char* string_to_append) noexcept;

    /**
     * @brief check if a directory entry name can be skipped while copying/removing (entries like "." and "..")
     * @param[in] path path to check
     * @return true -> must be skipped
     */
    static bool
    checkForSkipping(const char* path) noexcept;

    /**
     * @brief remove a file that exists before call
     * @param[in] path path to file that should be removed
     * @return true -> is removed successfully
     */
    static bool
    fileRemove(const char* path) noexcept;

    /**
     * @brief open file descriptor
     * @param[in] path path to file open or possibly create
     * @param[in] flags flags to open or create the file
     * @return filedescriptor -> valid if zero and greater and -1 in case of failure
     */
    static int
    openFd(const char* path, int flags) noexcept;

    /**
     * @brief close file descriptor
     * @param[in] fd file descriptor
     * @return true -> success
     */
    static bool
    closeFd(int fd) noexcept;

    /**
     * @brief remove one element of a directory
     * @param[in] path path to the directory
     * @param[in] d_name name for the element that is part of the directory
     * @return true -> is removed successfully
     */
    static bool
    directoryRemoveElement(char* path, const char* d_name, uint32_t recursion_counter) noexcept;

    /**
     * @brief remove a directory that exists before call
     * @param[in] path path to directory that should be removed
     * @return true -> is removed successfully
     */
    static bool
    directoryRemove(char* path, uint32_t recursion_counter = 0U) noexcept;

    /**
     * @brief write a part of a file to destination file descriptor, used by "file_copy_core"
     * @param[in] dest_fd destination file descriptor
     * @param[in] memory memory that holds the content
     * @param[in] size_to_write size of the memory content
     * @return true -> all memory content is written
     */
    static bool
    filePartWrite(int dest_fd, const uint8_t* memory, const ssize_t size_to_write) noexcept;

    /**
     * @brief core helper function for copying a complete file used by "file_copy"
     *        files are still open after this call
     * @param[in] source_fd source file descriptor
     * @param[in] dest_fd destination file descriptor
     * @param[in] size_to_read size of the file
     * @param[in] blk_size block size in which parts the file is copied
     * @return true -> file data is copied successfully, but
     */
    static bool
    fileCopyCore(int source_fd, int dest_fd, ssize_t size_to_read, const ssize_t blk_size) noexcept;

    /**
     * @brief function for copying a complete file
     * @param[in] src_path source path
     * @param[in] dest_path destination path
     * @return true -> file is copied successfully
     */
    static bool
    fileCopy(const char* src_path, const char* dest_path) noexcept;

    /**
     * @brief helper function for copying one element of a directory
     * @param[in] src_path source path
     * @param[in] dest_path destination path
     * @param[in] d_name name of the element
     * @return true -> element is copied successfully
     */
    static bool
    directoryCopyElement(char* src_path, char* dest_path, const char* d_name, uint32_t recursion_counter) noexcept;

    /**
     * @brief function for copying a complete directory inclusive its content
     * @param[in] src_path source path
     * @param[in] dest_path destination path
     * @return true -> directory is copied successfully
     */
    static bool
    directoryCopy(char* src_path, char* dest_path, uint32_t recursion_counter = 0U) noexcept;

    /**
     * @brief create dir path, like "mkdir" from the shell
     * @param[in] dir_path path of directory to be created
     * @return true -> success
     */
    static bool
    directoryCreate(const char* dir_path) noexcept;

    /**
     * @brief create file path
     * @param[in] file_path path of file to be created
     * @return true -> success
     */
    static bool
    fileCreate(const char* file_path) noexcept;

    /**
     * @brief get occupied size of directory specified with path
     * @param[in] path path to file which to get the size from
     * @param[in] sizeKind normal size or allocated size
     * @return occupied size or error code
     *         PerErrc::kFileNotFound : file does not exists
     *         PerErrc::kPhysicalStorageFailure : internal problem
     *
     * @note  also the partial used blocks and directory blocks are counted in
     *        error conditions caused by concurrency situations
     *        are not traced because they are a normal use case
     */
    static ara::core::Result<uint64_t>
    getOccupiedSizeObject(const char* path, SizeKind sizeKind, uint32_t recusion_counter = 0U);

public:
    /**
     * @brief check for same path in file system
     * @param[in] path1 first path
     * @param[in] path2 second path
     * @return true -> both pathes pointing to the same file system object
     */
    static bool
    checkSamePath(const char* path1, const char* path2) noexcept;

    /**
     * @brief get file type of given path
     * @param[in] path path to filesystem object
     * @return E_NO_EXISTS       : does not exists
     *         E_IS_FILE         : is a regular file
     *         E_IS_DIRECTORY    : is a directory
     *         E_IS_UNSUPPORTED  : not supported
     */
    static FileType
    getFileType(const char* path) noexcept;

    /**
     * @brief sync file system
     * @return true -> success
     */
    static bool
    synchronize() noexcept;

    /**
     * @brief move first to second path, like "mv" from the shell
     * @param[in] src path that will replace "dest"
     * @param[in] dest path that will be replaced
     * @return true -> success
     */
    static bool
    move(const char* src, const char* dest) noexcept;

    /**
     * @brief remove one path recursively, like "rm -rf" from the shell
     * @param[in] path path that will be removed
     * @return true -> success (also for non-existend pathes)
     */
    static bool
    removeRecursive(const char* path) noexcept;

    /**
     * @brief copy one path recursively to another, like "cp -r" from the shell
     *        "dest_path" will be removed before copying
     * @param[in] src_path path that will be copied
     * @param[in] dest_path path for the destination
     * @return true -> success
     */
    static bool
    copyRecursive(const char* src_path, const char* dest_path) noexcept;

    /**
     * @brief create path which could be a directory or file, create the parent directory if not present
     * @param[in] path path of directory/file to be created
     * @param[in] create_type specifies whether directory/file to be created
     * @param[in] check_existing return false if fs entry already exists
     * @return true -> success
     */
    static bool
    createRecursive(const char* create_path, const FileType create_type, const bool check_existing = true) noexcept;

    /**
     * @brief get file size of file specified with path
     * @param[in] path path to file which to get the size from
     * @return file size on success or error code
     */
    static ara::core::Result<uint64_t>
    getFileSize(const char* path);

    /**
     * @brief get occupied size of file or directory specified with path
     * @param[in] path path to file which to get the size from
     * @param[in] sizeKind normal size or allocated size
     * @return occupied size or error code
     *         PerErrc::kFileNotFound : file does not exists
     *         PerErrc::kPhysicalStorageFailure : internal problem
     * @note  also the partial used blocks and directory blocks are counted in
     *        error conditions caused by concurrency situations
     *        are not traced because they are a normal use case
     */
    static ara::core::Result<uint64_t>
    getOccupiedSize(const char* path, SizeKind sizeKind);

    /**
     * @brief get occupied size of single object specified with path
     * @param[in] path path to file which to get the size from
     * @return occupied size or PerErrc::kFileNotFound if the file does not exist
     *
     * @note  also the partial used blocks and directory blocks are counted in
     *        error conditions caused by concurrency situations
     *        are not traced because they are a normal use case
     */
    static ara::core::Result<uint64_t>
    getOccupiedSizeSingleObject(const char* path);

    /**
     * @brief get the total size of a file group, based on the size of the file and its configuration
     * @param[in] fileSize size of the file
     * @param[in] nCopies number of redundant copies configured for the file
     * @param[in] isCrcEnabled true if CRC is enabled for the file
     * @return total size of the file group contents, in bytes or error
     */
    static ara::core::Result<uint64_t>
    getTotalFileGroupSize(const uint64_t fileSize, const uint32_t nCopies, const bool isCrcEnabled);

    /**
     * @brief wrapper call for readdir()
     *
     * Before calling readdir(), errno is set to 0 so the caller can double check if the readdir() call has changed
     * the errno value in case of an error.
     *
     * Causes a compile-time assertion if not on a system that has confirmed thread-safety for readdir().
     *
     * NOTE: Is only thread-safe if the DIR* returned by an opendir() call is not shared between threads.
     *
     * @param dirp a pointer to the directory stream to be read
     * @return a pointer to a dirent struct where the directory entry is stored
     */
    static struct dirent*
    readdirWrapper(DIR* dirp) noexcept;

    /*
     * @brief force atime to be updated if marked for update
     *
     * @detail Necessary because:
     *   - filesystems might be mounted as relatime
     *   - this means that if a file is read, atime might be marked for updated but not immediately updated
     *   - this could cause a call to stat to not display the latest access time
     *   - in this case, atime is updated under the following conditions:
     *     - mtime >= atime
     *     - ctime >= atime
     *     - atime + 1day < now()
     *   - this function provides a workaround to this behaviour
     */
    static ara::core::Result<void>
    forceAtimeUpdate(const char* path) noexcept;
};

}  // namespace utils

#endif  // UTILS_FILE_SYSTEM_HELPER_H
