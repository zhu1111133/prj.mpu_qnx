//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/utl/file_io.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_FILE_IO_H_
#define UCM_AAP_LIBRARY_LIB_UTL_FILE_IO_H_

#include <fcntl.h>

#include <cinttypes>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class FileIO
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_FileIO, Close);
    FRIEND_TEST(Test_FileIO, Open);
    FRIEND_TEST(Test_FileIO, Write);
    FRIEND_TEST(Test_FileIO, PWrite);
    FRIEND_TEST(Test_FileIO, Read);
    FRIEND_TEST(Test_FileIO, PRead);
    FRIEND_TEST(Test_FileIO, Seek);
    FRIEND_TEST(Test_FileIO, Truncate);
    FRIEND_TEST(Test_FileIO, Construction);
    FRIEND_TEST(Test_FileIO, Fsync);
    FRIEND_TEST(Test_FileIO, Fsize);
    FRIEND_TEST(Test__ucm_lib_utl__FileIO, CT_stat);
    FRIEND_TEST(Test__ucm_lib_utl__FileIO, CT_copy);
    FRIEND_TEST(Test__ucm_lib_utl__FileIO, Fstat_Stat);
#endif

    constexpr static std::size_t zero_repeat{32U};

public:
    static int fsync(int fd) noexcept;

    static int close(int fd) noexcept;

    static int unlink(const char* name) noexcept;

    static int open(const char* name, int flags) noexcept;

    static int open(const char* name, int flags, mode_t mode) noexcept;

    static ssize_t write(int fd, const void* buff, size_t count) noexcept;

    static ssize_t
    pwrite(int fd, const void* buff, size_t count, off_t offset) noexcept;

    static ssize_t read(int fd, void* buff, size_t nbyte) noexcept;

    static ssize_t
    pread(int fd, void* buff, size_t nbyte, off_t offset) noexcept;

    static off_t lseek(int fd, off_t offset, int whence) noexcept;

    static int stat(const char* file) noexcept;

    static int stat(const char* file, struct stat* st) noexcept;

    static int fstat(int file, struct stat* st) noexcept;

    static off_t size(const char* name) noexcept;

    static off_t fsize(int file) noexcept;

public:
    /// @brief Default constructor
    FileIO() noexcept = default;

    /// @brief Construct an object where the fd_ is not closed on destruction
    explicit FileIO(int filedes) noexcept;

    /// @brief Construct FileIO
    explicit FileIO(int filedes, bool closeflag) noexcept;

    /// @brief Construct FileIO object
    explicit FileIO(const fun::string& file);

    /// @brief Construct FileIO object and open the file
    /// @note flags are as per open()
    explicit FileIO(const fun::string& file, int flags);

    /// @brief Construct FileIO object end open the file
    /// @note flags and mode are as per open()
    explicit FileIO(const fun::string& file, int flags, mode_t mode);

    FileIO(FileIO&& other) noexcept;
    FileIO(FileIO const& other);

    FileIO& operator=(FileIO&& other);
    FileIO& operator=(FileIO const& other);

    virtual ~FileIO();

    const int& fd() const noexcept;

    const int& oserror() const noexcept;

    const fun::string& filename() const noexcept;

    virtual void fd_close() noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation:FALSE] #50057: c++17 attribute [[maybe_unused]] cannot be used as alternative
    __attribute__((warn_unused_result)) virtual int fd_fsync() noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation:FALSE] #50057: c++17 attribute [[maybe_unused]] cannot be used as alternative
    __attribute__((warn_unused_result)) virtual int fd_open(int flags) noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation:FALSE] #50057: c++17 attribute [[maybe_unused]] cannot be used as alternative
    __attribute__((warn_unused_result)) virtual int
    fd_open(int flags, mode_t mode) noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation:FALSE] #50057: c++17 attribute [[maybe_unused]] cannot be used as alternative
    __attribute__((warn_unused_result)) virtual off_t
    fd_seek(off_t offset, int whence) noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation:FALSE] #50057: c++17 attribute [[maybe_unused]] cannot be used as alternative
    __attribute__((warn_unused_result)) virtual off_t fd_size() noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation:FALSE] #50057: c++17 attribute [[maybe_unused]] cannot be used as alternative
    __attribute__((warn_unused_result)) virtual ssize_t
    fd_write(const void* buff, size_t count) noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation:FALSE] #50057: c++17 attribute [[maybe_unused]] cannot be used as alternative
    __attribute__((warn_unused_result)) virtual ssize_t
    fd_pwrite(const void* buff, size_t count, off_t offset) noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation:FALSE] #50057: c++17 attribute [[maybe_unused]] cannot be used as alternative
    __attribute__((warn_unused_result)) virtual ssize_t
    fd_read(void* buff, size_t nbyte) noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation:FALSE] #50057: c++17 attribute [[maybe_unused]] cannot be used as alternative
    __attribute__((warn_unused_result)) virtual ssize_t
    fd_pread(void* buff, size_t nbyte, off_t offset) noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation:FALSE] #50057: c++17 attribute [[maybe_unused]] cannot be used as alternative
    __attribute__((warn_unused_result)) virtual int
    fd_truncate(off_t length) noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation:FALSE] #50057: c++17 attribute [[maybe_unused]] cannot be used as alternative
    __attribute__((warn_unused_result)) virtual bool
    fd_lseek(off_t offset, int whence) noexcept;

protected:
    int fd_{-1};
    int oserror_{-1};
    bool do_close_{true};
    fun::string filename_{};
};

inline const int& FileIO::fd() const noexcept
{
    return fd_;
}

inline const int& FileIO::oserror() const noexcept
{
    return oserror_;
}

inline const fun::string& FileIO::filename() const noexcept
{
    return filename_;
}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_FILE_IO_H_
