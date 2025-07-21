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

/// @file         tests/VRTE_UT/ucm/lib/utl/posix_fd/ucm/lib/utl/posix_fd.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__POSIX_FD_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__POSIX_FD_H_

#include <fcntl.h>
#include <sys/stat.h>

#include <cstring>
#include <cinttypes>
#include "ucm/lib/fun/vector.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

inline int dup(int) noexcept
{
    return ucm::mock::Sequence::pop<int>();
}

inline int dup2(int, int) noexcept
{
    return ucm::mock::Sequence::pop<int>();
}

inline int fsync(int) noexcept
{
    return ucm::mock::Sequence::pop<int>();
}

inline int fdatasync(int) noexcept
{
    return ucm::mock::Sequence::pop<int>();
}

inline int close(int) noexcept
{
    return ucm::mock::Sequence::pop<int>();
}

inline int lockf(int, int, off_t)
{
    return ucm::mock::Sequence::pop<int>();
}

inline int unlink(const char*) noexcept
{
    return ucm::mock::Sequence::pop<int>();
}

inline int open(const char*, int) noexcept
{
    return ucm::mock::Sequence::pop<int>();
}

inline int open(const char*, int, mode_t) noexcept
{
    return ucm::mock::Sequence::pop<int>();
}

inline ssize_t write(int, const void*, size_t) noexcept
{
    return ucm::mock::Sequence::pop<ssize_t>();
}

inline ssize_t pwrite(int, const void*, size_t, off_t) noexcept
{
    return ucm::mock::Sequence::pop<ssize_t>();
}

inline ssize_t read(int, void* buffer, size_t) noexcept
{
    auto nbytes = ucm::mock::Sequence::pop<ssize_t>();
    if (nbytes > 0) {
        auto data = ucm::mock::Sequence::pop<fun::vector<uint8_t>>();

        size_t copy_bytes = std::min(nbytes, static_cast<ssize_t>(data.size()));
        uint8_t* b8       = static_cast<uint8_t*>(buffer);
        std::memcpy(b8, data.data(), copy_bytes);
    }
    return nbytes;
}

inline ssize_t pread(int fd, void* buffer, size_t bytes, off_t) noexcept
{
    return read(fd, buffer, bytes);
}

inline off_t lseek(int, off_t, int) noexcept
{
    return ucm::mock::Sequence::pop<off_t>();
}

inline int stat(const char*) noexcept
{
    return ucm::mock::Sequence::pop<int>();
}

inline int stat(const char*, struct stat* st) noexcept
{
    struct stat* stpop = ucm::mock::Sequence::pop<struct stat*>();
    std::memcpy(st, stpop, sizeof(*stpop));
    return ucm::mock::Sequence::pop<int>();
}

inline int fstat(int, struct stat* st) noexcept
{
    struct stat* stpop = ucm::mock::Sequence::pop<struct stat*>();
    std::memcpy(st, stpop, sizeof(*stpop));
    return ucm::mock::Sequence::pop<int>();
}

inline off_t file_size(const char*) noexcept
{
    return ucm::mock::Sequence::pop<off_t>();
}

inline off_t file_size(int) noexcept
{
    return ucm::mock::Sequence::pop<off_t>();
}

inline int truncate(const char*, off_t) noexcept
{
    return ucm::mock::Sequence::pop<int>();
}

inline int ftruncate(int, off_t) noexcept
{
    return ucm::mock::Sequence::pop<int>();
}

inline blksize_t get_blksize(int) noexcept
{
    return ucm::mock::Sequence::pop<blksize_t>();
}

inline blksize_t get_blksize(const char*) noexcept
{
    return ucm::mock::Sequence::pop<blksize_t>();
}

inline int posix_fadvise(int, off_t, off_t, int) noexcept
{
    return ucm::mock::Sequence::pop<int>();
}

inline int posix_fallocate(int, off_t, off_t) noexcept
{
    errno = ucm::mock::Sequence::pop<int>();
    return ucm::mock::Sequence::pop<int>();
}

inline int remove(const char*) noexcept
{
    errno = ucm::mock::Sequence::pop<int>();
    return ucm::mock::Sequence::pop<int>();
}

inline int chown(const char*, uid_t, gid_t) noexcept
{
    errno = ucm::mock::Sequence::pop<int>();
    return ucm::mock::Sequence::pop<int>();
}

inline int chmod(const char*, mode_t) noexcept
{
    errno = ucm::mock::Sequence::pop<int>();
    return ucm::mock::Sequence::pop<int>();
}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__POSIX_FD_H_
