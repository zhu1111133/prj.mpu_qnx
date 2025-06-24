// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/utl/posix_fd.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__POSIX_FD_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__POSIX_FD_H_

#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <cinttypes>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/cpputils.h"

/// @addtogroup bosch_vrte_ucm_lib_utl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

/// @brief Wrapper around ::dup
/// @param[in] fd Open file descriptor.
/// @return Return the value as per ::dup and set errno on error.
int dup(int oldfd) noexcept;

/// @brief Wrapper around ::dup2
/// @param[in] oldfd Open file descriptor.
/// @param[in] newfd Open file descriptor.
/// @return Return the value as per ::dup2 and set errno on error.
int dup2(int oldfd, int newfd) noexcept;

/// @brief Wrapper around ::fsync.
/// @param[in] fd Open file descriptor.
/// @return Return the value as per ::fsync and set errno on error.
int fsync(int fd) noexcept;

/// @brief Wrapper around ::fsync.
/// @param[in] fd Open file descriptor.
/// @return Return the value as per ::fsync and set errno on error.
int fdatasync(int fd) noexcept;

/// @brief Wrapper around ::close, with handling EINTR.
/// @param[in] fd File descriptor.
/// @return Return the value as per ::close and set errno on error.
int close(int fd) noexcept;

/// @brief Wrapper around ::lockf, with handling EINTR.
/// @param[in] fd File descriptor.
/// @param[in] cmd Command: F_LOCK, F_TLOCK, F_ULOCK, F_TEST
/// @param[in] len Length to lock +/- current fd position.
/// @return Return the value as per ::lockf and set errno on error.
int lockf(int fd, int cmd, off_t len);

/// @brief Wrapper around ::unlink.
/// Sanity check for null file name is done.
/// @param[in] name Path to a file.
/// @return EINVAL if path == nullptr.
/// @return Return the value as per ::unlink and set errno on error.
int unlink(const char* path) noexcept;

/// @brief Wrapper around ::open.
/// O_CLOEXEC is added to the flags. Method calls std::abort if O_CREAT is set.
/// @param[in] path Path to a file.
/// @param[in] flags Flags for the open function
/// @return EINVAL if path == nullptr.
/// @return Return the value as per ::open and set errno on error.
int open(const char* path, int flags) noexcept;

/// @brief Wrapper around ::open, handling EINTR.
/// O_CLOEXEC is added to the flags.
/// @param[in] path Path to a file.
/// @param[in] flags Flags for the open function
/// @param[in] mode Mode in which file is created as per ::open.
/// @return EINVAL if path == nullptr.
/// @return Return the value as per ::open and set errno on error.
int open(const char* path, int flags, mode_t mode) noexcept;

/// @brief Wrapper around ::write, handling EINTR.
/// @param[in] fd Open file descriptor
/// @param[in] buff Source location for data.
/// @param[in] nbyte Size of the data to be written.
/// @return EOVERFLOW if nbyte > SSIZE_MAX
/// @return EINVAL if buff == nullptr
/// @return Return the value as per ::write and set errno on error.
ssize_t write(int fd, const void* buff, size_t nbyte) noexcept;

/// @brief Wrapper around ::pwrite, handling EINTR.
/// @param[in] fd Open file descriptor
/// @param[in] buff Source location for data.
/// @param[in] nbyte Size of the data to be written.
/// @param[in] offset Location at which write is performed.
/// @return EOVERFLOW if nbyte > SSIZE_MAX
/// @return EINVAL if buff == nullptr
/// @return Return the value as per ::write and set errno on error.
ssize_t pwrite(int fd, const void* buff, size_t nbyte, off_t offset) noexcept;

/// @brief Wrapper around ::read, handling EINTR.
/// @param[in] fd Open file descriptor
/// @param[in] buff Destination location for data.
/// @param[in] nbyte Size of the data to be read.
/// @return EOVERFLOW if nbyte > SSIZE_MAX
/// @return EINVAL if buff == nullptr
/// @return Return the value as per ::read and set errno on error.
ssize_t read(int fd, void* buff, size_t nbyte) noexcept;

/// @brief Wrapper around ::pread, handling EINTR.
/// @param[in] fd Open file descriptor
/// @param[in] buff Destination location for data.
/// @param[in] nbyte Size of the data to be written.
/// @param[in] offset Location at which read is performed.
/// @return EOVERFLOW if nbyte > SSIZE_MAX
/// @return EINVAL if buff == nullptr
/// @return Return the value as per ::read and set errno on error.
ssize_t pread(int fd, void* buff, size_t nbyte, off_t offset) noexcept;

/// @brief Wrapper around ::lseek.
/// @param[in] fd Open file descriptor
/// @param[in] offset Offset to which the fd is repositioned.
/// @param[in] whence Where to start the repositioning from (::lseek)
/// @return Retrurn the value as per ::lseek and set errno on error.
off_t lseek(int fd, off_t offset, int whence) noexcept;

/// @brief Wrapper around ::stat.
/// The function merely checks if the file is accessible/exists.
/// @param[in] path Path to a file.
/// @return EINVAL if file == nullptr.
/// @return Return the value as per ::stat and set the errno.
int stat(const char* path) noexcept;

/// @brief Wrapper around ::stat.
/// @param[in] path Path to a file.
/// @param[out] st Pointer to struct stat
/// @return EINVAL if file == nullptr or st == nullptr
/// @return Return the value as per ::stat and set the errno.
int stat(const char* path, struct stat* st) noexcept;

/// @brief Wrapper around ::fstat.
/// @param[in] fd Open file descriptor
/// @param[out] st Pointer to struct stat
/// @return EINVAL if st == nullptr
/// @return Return the value as per ::fstat and set the errno.
int fstat(int fd, struct stat* st) noexcept;

/// @brief Wrapper around ::stat to obtain file size
/// @param[in] file Path to a file.
/// @return The file size on success.
/// @return EINVAL if path == nullptr
/// @return -1 and set errno to indicate the error.
off_t file_size(const char* path) noexcept;

/// @brief Wrapper around ::fstat to obtain file size
/// @param[in] fd Open file descriptor
/// @return The file size on success.
/// @return -1 and set errno to indicate the error.
off_t file_size(int fd) noexcept;

/// @brief Wrapper around ::truncate, with handling EINTR.
/// @param[in] path Path to the file to be truncated.
/// @param[in] length The desired length of the file.
/// @return EINVAL if path == nullptr.
/// @return The value as per ::truncate and set errno on error.
int truncate(const char* path, off_t length) noexcept;

/// @brief Wrapper around ::ftruncate, with handling EINTR.
/// @param[in] fd Open file descriptor
/// @param[in] length The desired length of the file.
/// @return The value as per ::ftruncate and set errno on error.
int ftruncate(int fd, off_t length) noexcept;

/// @brief Block size for filesystem I/O.
blksize_t get_blksize(int fd) noexcept;

/// @brief Block size for filesystem I/O.
blksize_t get_blksize(const char* path) noexcept;

/// @brief Predeclare an access pattern for file data.
// RULECHECKER_comment(1, 1, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
inline int posix_fadvise(int fd, off_t offset, off_t len, int advice) noexcept
{
    return ::posix_fadvise(fd, offset, len, advice);
}

/// @brief Allocate file space.
int posix_fallocate(int fd, off_t offset, off_t len) noexcept;

/// @brief Wrapper around ::remove
int remove(const char* path) noexcept;

/// @brief Wrapper around ::chown
int chown(const char *pathname, uid_t owner, gid_t group) noexcept;

/// @brief Wrapper around ::chown
int chmod(const char *pathname, mode_t mode);

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__POSIX_FD_H_
