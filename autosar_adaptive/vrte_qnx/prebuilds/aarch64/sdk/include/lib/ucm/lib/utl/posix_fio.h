//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/utl/posix_fio.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__POSIX_FIO_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__POSIX_FIO_H_

#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/result.h"

/// @addtogroup bosch_vrte_ucm_lib_utl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

/// @class PosixFIO posix_fio.h ucm/lib/utl/posix_fio.h
/// @ingroup bosch_vrte_ucm_lib_dbs
/// @brief Create a RAII file.
///
class PosixFIO
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, dtor);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, ctor);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, open1);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, open2);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, open3);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, open4);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_fsync);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_open);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_close);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_fdatasync);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_truncate);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_stat);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_size);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_lseek);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_write);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_write);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_write_all);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_pwrite);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_pwrite_all);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_read);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_readline_read_error);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_readline_eof);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_readline_ok);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_readline_lseek_error);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_readline_long);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_readline_offset_read_error);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_readline_offset_eof);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_readline_offset_ok);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_readline_offset_long);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_read_all);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_pread);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, fd_pread_all);
    FRIEND_TEST(Test__ucm_lib_utl__PosixFIO, assignment_operator);
#endif

public:
    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(const char* file, int oflags) noexcept;

    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(fun::string&& file, int oflags) noexcept;

    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(const fun::string& file, int oflags) noexcept;

    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(const char* file, int oflags, mode_t mode) noexcept;

    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(fun::string&& file, int oflags, mode_t mode) noexcept;

    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(const fun::string& file, int oflags, mode_t mode) noexcept;

    explicit PosixFIO() noexcept = default;

    explicit PosixFIO(int&& fd) noexcept;

    explicit PosixFIO(fun::string&& file) noexcept;

    explicit PosixFIO(fun::string&& file, int oflags) noexcept;

    explicit PosixFIO(fun::string&& file, int oflags, mode_t mode) noexcept;

    explicit PosixFIO(int&& fd, fun::string&& file, int oflags,
                      mode_t mode) noexcept;

    PosixFIO(PosixFIO&& other) noexcept;
    PosixFIO(const PosixFIO&) = delete;

    PosixFIO& operator=(PosixFIO&& other) noexcept;
    PosixFIO& operator=(const PosixFIO&) = delete;

    virtual ~PosixFIO();

    void auto_close(bool flag) noexcept;
    void auto_unlink(bool flag) noexcept;

    int fd() const noexcept;

    blksize_t blksize() const noexcept;

    virtual lib::err::Error fd_fsync() noexcept;

    virtual lib::err::Error fd_open() noexcept;

    virtual lib::err::Error fd_open(int oflags, mode_t mode = 0U) noexcept;

    virtual lib::err::Error fd_close() noexcept;

    virtual lib::err::Error fd_fdatasync() noexcept;

    virtual lib::err::Error fd_truncate(off_t length) noexcept;

    virtual lib::err::Error fd_stat(struct stat* st) noexcept;

    virtual lib::fun::Result<off_t, lib::err::Error> fd_size() noexcept;

    virtual lib::fun::Result<off_t, lib::err::Error>
    fd_lseek(off_t offset, int whence) noexcept;

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_write(const void* buff, size_t count) noexcept;

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_write_all(const void* buff, size_t count) noexcept;

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_pwrite(const void* buff, size_t count, off_t offset) noexcept;

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_pwrite_all(const void* buff, size_t count, off_t offset) noexcept;

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_read(void* buff, size_t nbyte) noexcept;

    /// @brief Reads a line from the fd. A line ends with a '\n' or with the 
    /// end of the file. If the buffer is too small, an error is returned.
    /// The line is copied to the buffer without the '\n' but with a '\0'.
    /// @param buff Buffer to store the line
    /// @param nbyte Size of the buffer
    /// @return If a valid line was read, the size of the line. Else an error.
    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_readline(void* buff, size_t nbyte) noexcept;

    /// @brief Reads a line from the fd with an offset.
    /// A line ends with a '\n' or with the 
    /// end of the file. If the buffer is too small, an error is returned.
    /// The line is copied to the buffer without the '\n' but with a '\0'.
    /// The file's offset is not changes after this call
    /// @param buff Buffer to store the line
    /// @param nbyte Size of the buffer
    /// @param offset Offset from where a line should be read
    /// @return If a valid line was read, the size of the line. Else an error.
    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_readline(void* buff, size_t nbyte, off_t offset) noexcept;

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_read_all(void* buff, size_t nbyte) noexcept;

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_pread(void* buff, size_t nbyte, off_t offset) noexcept;

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_pread_all(void* buff, size_t nbyte, off_t offset) noexcept;

    const fun::string& file() const noexcept;

protected:
    int oflags() const noexcept;
    void add_oflags(int add_flags) noexcept;
    mode_t mode() const noexcept;
    bool auto_close() const noexcept;
    bool auto_unlink() const noexcept;

    static blksize_t get_blksize(int fd) noexcept;

private:
    int fd_{-1};
    int oflags_{O_CLOEXEC};
    mode_t mode_{0U};
    bool auto_close_{true};
    bool auto_unlink_{false};
    fun::string file_{};
    blksize_t st_blksize_{static_cast<blksize_t>(0)};
};

inline int PosixFIO::fd() const noexcept
{
    return fd_;
}

inline int PosixFIO::oflags() const noexcept
{
    return oflags_;
}

inline void PosixFIO::add_oflags(int add_flags) noexcept 
{
    oflags_ |= add_flags;
}

inline mode_t PosixFIO::mode() const noexcept
{
    return mode_;
}

inline bool PosixFIO::auto_close() const noexcept
{
    return auto_close_;
}

inline bool PosixFIO::auto_unlink() const noexcept
{
    return auto_unlink_;
}

inline const fun::string& PosixFIO::file() const noexcept
{
    return file_;
}

inline void PosixFIO::auto_close(bool flag) noexcept
{
    auto_close_ = flag;
}

inline void PosixFIO::auto_unlink(bool flag) noexcept
{
    auto_unlink_ = flag;
}

inline blksize_t PosixFIO::blksize() const noexcept
{
    return st_blksize_;
}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__POSIX_FIO_H_
