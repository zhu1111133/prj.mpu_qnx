// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         tests/VRTE_UT/ucm/lib/utl/posix_fio/ucm/lib/utl/posix_fio.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__POSIX_FIO_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__POSIX_FIO_H_

#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <cstring>

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/result.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

#ifndef UCMS_GMOCK_TESTING
class PosixFIO : virtual protected ucm::mock::Sequence
{
public:
    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(const char*, int) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<PosixFIO, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<PosixFIO>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(fun::string&&, int) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<PosixFIO, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<PosixFIO>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(const char*, int, mode_t) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<PosixFIO, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<PosixFIO>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(fun::string&&, int, mode_t) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<PosixFIO, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<PosixFIO>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    explicit PosixFIO() noexcept = default;

    explicit PosixFIO(int&&) noexcept {}

    explicit PosixFIO(fun::string&&) noexcept {}

    explicit PosixFIO(fun::string&&, int) noexcept {}

    explicit PosixFIO(fun::string&&, int, mode_t) noexcept {}

    explicit PosixFIO(int&&, fun::string&&, int, mode_t) noexcept {}

    PosixFIO(PosixFIO&& other) noexcept = default;
    PosixFIO(const PosixFIO&)           = delete;

    PosixFIO& operator=(PosixFIO&& other) = default;
    PosixFIO& operator=(const PosixFIO&)  = default;

    virtual ~PosixFIO() = default;

    void auto_close(bool) noexcept {}
    void auto_unlink(bool) noexcept {}

    int fd() const noexcept { return pop<int>(); }

    blksize_t blksize() const noexcept { return pop<blksize_t>(); }

    virtual lib::err::Error fd_fsync() noexcept
    {
        return pop<lib::err::Error>();
    }

    virtual lib::err::Error fd_open() noexcept
    {
        return pop<lib::err::Error>();
    }

    virtual lib::err::Error fd_open(int, mode_t mode = 0) noexcept
    {
        (void)mode;
        return pop<lib::err::Error>();
    }

    virtual lib::err::Error fd_close() noexcept
    {
        return pop<lib::err::Error>();
    }

    virtual lib::err::Error fd_fdatasync() noexcept
    {
        return pop<lib::err::Error>();
    }

    virtual lib::err::Error fd_truncate(off_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    virtual lib::err::Error fd_stat(struct stat* st) noexcept
    {
        struct stat* stpop = pop<struct stat*>();
        if (st != nullptr && stpop != nullptr) {
            std::memcpy(st, stpop, sizeof(*stpop));
        }
        return pop<lib::err::Error>();
    }

    virtual lib::fun::Result<off_t, lib::err::Error> fd_size() noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<off_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<off_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    virtual lib::fun::Result<off_t, lib::err::Error>
    fd_lseek(off_t, int) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<off_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<off_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_write(const void*, size_t) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_write_all(const void*, size_t) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_pwrite(const void*, size_t, off_t) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_pwrite_all(const void*, size_t, off_t) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_read(void*, size_t) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_readline(void* buffer, size_t) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            auto nbytes = pop<ssize_t>();
            if (nbytes > 0) {
                auto data = pop<fun::vector<uint8_t>>();

                size_t copy_bytes =
                    std::min(nbytes, static_cast<ssize_t>(data.size()));
                uint8_t* b8 = static_cast<uint8_t*>(buffer);
                std::memcpy(b8, data.data(), copy_bytes);
            }

            return Result(nbytes);
        }
        else {
            return Result(pop<Error>());
        }
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_readline(void*, size_t, off_t) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_read_all(void*, size_t) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_pread(void*, size_t, off_t) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_pread_all(void*, size_t, off_t) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    const fun::string& file() const noexcept
    {
        return pop<const fun::string&>();
    }

protected:
    int oflags() const noexcept { return pop<int>(); }

    void add_oflags(int) noexcept { return pop<void>(); }

    mode_t mode() const noexcept { return pop<mode_t>(); }

    bool auto_close() const noexcept { return pop<bool>(); }

    bool auto_unlink() const noexcept { return pop<bool>(); }

    static blksize_t get_blksize(int) noexcept { return pop<blksize_t>(); }
};
#else

class PosixFIO
{
public:

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class PosixFIO_Mock
    {
    public:
        MOCK_METHOD(lib::err::Error, fd_fsync, (), (noexcept));
        MOCK_METHOD(lib::err::Error, fd_open, (), (noexcept));
        MOCK_METHOD(lib::err::Error, fd_open, (int oflags, mode_t mode),
                    (noexcept));
        MOCK_METHOD(lib::err::Error, fd_close, (), (noexcept));
        MOCK_METHOD(lib::err::Error, fd_fdatasync, (), (noexcept));
        MOCK_METHOD(lib::err::Error, fd_truncate, (off_t length), (noexcept));
        MOCK_METHOD(lib::err::Error, fd_stat, (struct stat * st), (noexcept));
        MOCK_METHOD((lib::fun::Result<off_t, lib::err::Error>), fd_size, (),
                    (noexcept));
        MOCK_METHOD((lib::fun::Result<off_t, lib::err::Error>), fd_lseek,
                    (off_t offset, int whence), (noexcept));
        MOCK_METHOD((lib::fun::Result<ssize_t, lib::err::Error>), fd_write,
                    (const void* buff, size_t count), (noexcept));
        MOCK_METHOD((lib::fun::Result<ssize_t, lib::err::Error>), fd_write_all,
                    (const void* buff, size_t count), (noexcept));
        MOCK_METHOD((lib::fun::Result<ssize_t, lib::err::Error>), fd_pwrite,
                    (const void* buff, size_t count, off_t offset), (noexcept));
        MOCK_METHOD((lib::fun::Result<ssize_t, lib::err::Error>), fd_pwrite_all,
                    (const void* buff, size_t count, off_t offset), (noexcept));
        MOCK_METHOD((lib::fun::Result<ssize_t, lib::err::Error>), fd_read,
                    (void* buff, size_t nbyte), (noexcept));
        MOCK_METHOD((lib::fun::Result<ssize_t, lib::err::Error>), fd_readline,
                    (void* buff, size_t nbyte), (noexcept));
        MOCK_METHOD((lib::fun::Result<ssize_t, lib::err::Error>), fd_readline,
                    (void* buff, size_t nbyte, off_t offset), (noexcept));
        MOCK_METHOD((lib::fun::Result<ssize_t, lib::err::Error>), fd_read_all,
                    (void* buff, size_t nbyte), (noexcept));
        MOCK_METHOD((lib::fun::Result<ssize_t, lib::err::Error>), fd_pread,
                    (void* buff, size_t nbyte, off_t offset), (noexcept));
        MOCK_METHOD((lib::fun::Result<ssize_t, lib::err::Error>), fd_pread_all,
                    (void* buff, size_t nbyte, off_t offset), (noexcept));
        MOCK_METHOD(const fun::string&, file,
                    (void* buff, size_t nbyte, off_t offset),
                    (const, noexcept));
        MOCK_METHOD(int, fd, (), (const, noexcept));
        MOCK_METHOD(blksize_t, blksize, (), (const, noexcept));
        MOCK_METHOD(fun::string&, file, (), (const, noexcept));
        MOCK_METHOD(bool, auto_close, (), (const, noexcept));
        MOCK_METHOD(bool, auto_unlink, (), (const, noexcept));
        MOCK_METHOD(void, add_oflags, (int add_flags), (noexcept));

        fun::string dummy_string_{};

        PosixFIO_Mock()
        {
            using ::testing::_;
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, fd_fsync())
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, fd_open())
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, fd_open())
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, fd_close())
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, fd_fdatasync())
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, fd_truncate(_))
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, fd_stat(_))
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, fd_size())
                .WillByDefault(
                    Return(lib::fun::Result<off_t, lib::err::Error>{0}));
            ON_CALL(*this, fd_lseek(_, _))
                .WillByDefault(
                    Return(lib::fun::Result<off_t, lib::err::Error>{0}));
            ON_CALL(*this, fd_write(_, _))
                .WillByDefault(
                    Return(lib::fun::Result<ssize_t, lib::err::Error>{0}));
            ON_CALL(*this, fd_write_all(_, _))
                .WillByDefault(
                    Return(lib::fun::Result<ssize_t, lib::err::Error>{0}));
            ON_CALL(*this, fd_pwrite(_, _, _))
                .WillByDefault(
                    Return(lib::fun::Result<ssize_t, lib::err::Error>{0}));
            ON_CALL(*this, fd_pwrite_all(_, _, _))
                .WillByDefault(
                    Return(lib::fun::Result<ssize_t, lib::err::Error>{0}));
            ON_CALL(*this, fd_read(_, _))
                .WillByDefault(
                    Return(lib::fun::Result<ssize_t, lib::err::Error>{0}));
            ON_CALL(*this, fd_readline(_, _))
                .WillByDefault(
                    Return(lib::fun::Result<ssize_t, lib::err::Error>{0}));
            ON_CALL(*this, fd_readline(_, _))
                .WillByDefault(
                    Return(lib::fun::Result<ssize_t, lib::err::Error>{0}));
            ON_CALL(*this, fd_read_all(_, _))
                .WillByDefault(
                    Return(lib::fun::Result<ssize_t, lib::err::Error>{0}));
            ON_CALL(*this, fd_pread(_, _, _))
                .WillByDefault(
                    Return(lib::fun::Result<ssize_t, lib::err::Error>{0}));
            ON_CALL(*this, fd_pread_all(_, _, _))
                .WillByDefault(
                    Return(lib::fun::Result<ssize_t, lib::err::Error>{0}));
            ON_CALL(*this, file(_, _, _))
                .WillByDefault(ReturnRef(dummy_string_));
            ON_CALL(*this, fd()).WillByDefault(Return(-1));
            ON_CALL(*this, blksize()).WillByDefault(Return(0));
            ON_CALL(*this, file()).WillByDefault(ReturnRef(dummy_string_));
            ON_CALL(*this, auto_close()).WillByDefault(Return(false));

            ON_CALL(*this, auto_unlink()).WillByDefault(Return(false));
            // ON_CALL(*this, add_oflags(_))
            // .WillByDefault([](int add_flags) {});
            ON_CALL(*this, add_oflags(_)).WillByDefault([](int add_flags) {
                (void)add_flags;  // Suppress unused parameter warning
            });
        }
    };
#pragma GCC diagnostic pop

    using PosixFIO_NiceMock = ::testing::NiceMock<PosixFIO_Mock>;
    using PosixFIO_MockPtr  = std::unique_ptr<PosixFIO_NiceMock>;
    static PosixFIO_MockPtr PosixFIO_mock;

    static void make_mock()
    {
        if (not PosixFIO_mock) {
            PosixFIO_mock = std::make_unique<PosixFIO_NiceMock>();
        }
    }

    static PosixFIO_Mock& mock() { return *PosixFIO_mock; }

public:
    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(const char*, int) noexcept
    {
        return lib::fun::Result<PosixFIO, lib::err::Error>{PosixFIO{}};
    }

    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(fun::string&&, int) noexcept
    {
        return lib::fun::Result<PosixFIO, lib::err::Error>{PosixFIO{}};
    }

    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(const fun::string&, int) noexcept
    {
        return lib::fun::Result<PosixFIO, lib::err::Error>{PosixFIO{}};
    }

    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(const char*, int, mode_t) noexcept
    {
        return lib::fun::Result<PosixFIO, lib::err::Error>{PosixFIO{}};
    }

    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(fun::string&&, int, mode_t) noexcept
    {
        return lib::fun::Result<PosixFIO, lib::err::Error>{PosixFIO{}};
    }

    static lib::fun::Result<PosixFIO, lib::err::Error>
    open(const fun::string&, int, mode_t) noexcept
    {
        return lib::fun::Result<PosixFIO, lib::err::Error>{PosixFIO{}};
    }

    explicit PosixFIO() = default;

    explicit PosixFIO(int&&) noexcept {}

    explicit PosixFIO(fun::string&&) noexcept {}

    explicit PosixFIO(fun::string&&, int) noexcept {}

    explicit PosixFIO(fun::string&&, int, mode_t) noexcept {}

    explicit PosixFIO(int&&, fun::string&&, int, mode_t) noexcept {}

    PosixFIO(PosixFIO&&) noexcept = default;
    PosixFIO(const PosixFIO&)     = delete;

    PosixFIO& operator=(PosixFIO&&)      = default;
    PosixFIO& operator=(const PosixFIO&) = default;

    virtual ~PosixFIO() {}

    void auto_close(bool) noexcept {}
    void auto_unlink(bool) noexcept {}

    int fd() const noexcept { return mock().fd(); }

    blksize_t blksize() const noexcept { return mock().blksize(); }

    virtual lib::err::Error fd_fsync() noexcept { return mock().fd_fsync(); }

    virtual lib::err::Error fd_open() noexcept { return mock().fd_open(); }

    virtual lib::err::Error fd_open(int oflags, mode_t mode = 0U) noexcept
    {
        return mock().fd_open(oflags, mode);
    }

    virtual lib::err::Error fd_close() noexcept { return mock().fd_close(); }

    virtual lib::err::Error fd_fdatasync() noexcept
    {
        return mock().fd_fdatasync();
    }

    virtual lib::err::Error fd_truncate(off_t length) noexcept
    {
        return mock().fd_truncate(length);
    }

    virtual lib::err::Error fd_stat(struct stat* st) noexcept
    {
        return mock().fd_stat(st);
    }

    virtual lib::fun::Result<off_t, lib::err::Error> fd_size() noexcept
    {
        return mock().fd_size();
    }

    virtual lib::fun::Result<off_t, lib::err::Error>
    fd_lseek(off_t offset, int whence) noexcept
    {
        return mock().fd_lseek(offset, whence);
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_write(const void* buff, size_t count) noexcept
    {
        return mock().fd_write(buff, count);
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_write_all(const void* buff, size_t count) noexcept
    {
        return mock().fd_write_all(buff, count);
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_pwrite(const void* buff, size_t count, off_t offset) noexcept
    {
        return mock().fd_pwrite(buff, count, offset);
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_pwrite_all(const void* buff, size_t count, off_t offset) noexcept
    {
        return mock().fd_pwrite_all(buff, count, offset);
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_read(void* buff, size_t nbyte) noexcept
    {
        return mock().fd_read(buff, nbyte);
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_readline(void* buff, size_t nbyte) noexcept
    {
        return mock().fd_readline(buff, nbyte);
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_readline(void* buff, size_t nbyte, off_t offset) noexcept
    {
        return mock().fd_readline(buff, nbyte, offset);
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_read_all(void* buff, size_t nbyte) noexcept
    {
        return mock().fd_read_all(buff, nbyte);
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_pread(void* buff, size_t nbyte, off_t offset) noexcept
    {
        return mock().fd_pread(buff, nbyte, offset);
    }

    virtual lib::fun::Result<ssize_t, lib::err::Error>
    fd_pread_all(void* buff, size_t nbyte, off_t offset) noexcept
    {
        return mock().fd_pread_all(buff, nbyte, offset);
    }

    void add_oflags(int add_flags) noexcept { mock().add_oflags(add_flags); }

    const fun::string& file() const noexcept { return mock().file(); }
};

#endif

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__POSIX_FIO_H_
