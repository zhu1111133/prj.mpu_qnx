// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/utl/fio_cache.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLARFORM__UCM_LIB_UTL__FIO_CACHE_H_
#define UCMS_PLARFORM__UCM_LIB_UTL__FIO_CACHE_H_

#include <array>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/vector.h"

#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/utl/fio_cbuff.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

// clang-format off

/// @class FIO_Cache fio_cache.h ucm/lib/utl/fio_cache.h
/// @ingroup bosch_vrte_ucm_lib_utl
/// @brief API of generic I/O cache of PosixFIO
/// The class provides a generic API for I/O caching
class FIO_Cache
{
#if defined(UCMS_GTEST_SOURCES)
    friend class TestCT__ucm_lib_utl__FIO_Cache;
    FRIEND_TEST(TestCT__ucm_lib_utl__FIO_Cache, read);
    FRIEND_TEST(TestCT__ucm_lib_utl__FIOCache, nread);
    FRIEND_TEST(TestCT__ucm_lib_utl__FIOCache, lseek);
    FRIEND_TEST(TestCT__ucm_lib_utl__FIOCache, pread);
    FRIEND_TEST(TestCT__ucm_lib_utl__FIOCache, nread_pread);

    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, ctor);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, save_buffer);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, load_buffer);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, read_cached);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, write_cached);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, read_direct);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, write_direct);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, dispatch_rd);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, cmd_loop_rd);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, dispatch_wr);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, cmd_loop_wr);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, fd_lseek);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, fd_read);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, fd_pread);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, fd_read_all);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, fd_write);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, fd_pwrite);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_Cache, flush);
#endif

public:
    /// @brief Construct a FIO_Cache object
    explicit FIO_Cache(PosixFIO& posix,
                       FIO_CBuff&& state, void* iobuf) noexcept;

    FIO_Cache(      FIO_Cache&&) = delete;
    FIO_Cache(const FIO_Cache& ) = delete;

    FIO_Cache& operator=(      FIO_Cache&&) = delete;
    FIO_Cache& operator=(const FIO_Cache& ) = delete;

    virtual ~FIO_Cache();

    // clang-format off
    template<typename T,
        std::enable_if_t<
            std::is_integral<T>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value, bool> = true>
    fun::Result<off_t, err::Error>
    fd_lseek(T offset) noexcept
    {
        off_t position{0};
        if (not fun::safe_cast(position, offset)) {
            return fun::Result<off_t, err::Error>{err::Error{EINVAL}};
        }

        return fio_lseek(position);
    }
    // clang-format on

    // clang-format off
    template<typename T,
        std::enable_if_t<
            std::is_integral<T>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value, bool> = true>
    fun::Result<ssize_t, err::Error>
    fd_read(void* buff, T nbytes) noexcept
    {
        using Error  = err::Error;
        using Result = fun::Result<ssize_t, Error>;

        if (buff == nullptr) {
            return Result{Error{EINVAL}};
        }

        if (nbytes < static_cast<T>(0)) {
            return Result{Error{EINVAL}};
        }

        if (nbytes == static_cast<T>(0)) {
            return Result{static_cast<ssize_t>(0)};
        }

        off_t bytes{0};
        if (not fun::safe_cast(bytes, nbytes)) {
            return Result{Error{EINVAL}};
        }

        return cmd_nread(buff, bytes);
    }
    // clang-format on

    // clang-format off
    template<typename T,
        std::enable_if_t<
            std::is_integral<T>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value, bool> = true>
    fun::Result<ssize_t, err::Error>
    fd_read_all(void* buff, T nbytes) noexcept
    {
        auto res{fd_read(buff, nbytes)};
        if (not res) {
            return res;
        }
        auto rbytes{res.Value()};
        if (rbytes != static_cast<decltype(rbytes)>(nbytes)) {
            return fun::Result<ssize_t, err::Error>{err::Error{EIO}};
        }
        return res;
    }
    // clang-format on
    // clang-format off
    template<typename T, typename V,
        std::enable_if_t<
            std::is_integral<T>::value &&
            std::is_integral<V>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value &&
           !std::is_same<typename std::remove_cv<V>::type, bool>::value, bool> = true>
    fun::Result<ssize_t, err::Error>
    fd_pread(void* buff, T nbytes, V offset) noexcept
    {
        using Error  = err::Error;
        using Result = fun::Result<ssize_t, Error>;

        if (buff == nullptr) {
            return Result{Error{EINVAL}};
        }

        if (nbytes < static_cast<T>(0)) {
            return Result{Error{EINVAL}};
        }

        if (nbytes == static_cast<T>(0)) {
            return Result{static_cast<ssize_t>(0)};
        }

        off_t begpos{0};
        static_cast<void>(fun::safe_cast(begpos, offset));
        if (begpos < 0) {
            return Result{Error{EINVAL}};
        }

        off_t endpos{0};
        if (fun::add_overflow(nbytes, offset, &endpos)) {
            return Result{Error{EOVERFLOW}};
        }

        return cmd_pread(buff, begpos, endpos);
    }
    // clang-format on

    // clang-format off
    template<typename T,
        std::enable_if_t<
            std::is_integral<T>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value, bool> = true>
    fun::Result<ssize_t, err::Error>
    fd_write(const void* buff, T nbytes) noexcept
    {
        using Error  = err::Error;
        using Result = fun::Result<ssize_t, Error>;

        if (buff == nullptr) {
            return Result{Error{EINVAL}};
        }

        if (nbytes < static_cast<T>(0)) {
            return Result{Error{EINVAL}};
        }

        if (nbytes == static_cast<T>(0)) {
            return Result{static_cast<ssize_t>(0)};
        }

        off_t bytes{0};
        if (not fun::safe_cast(bytes, nbytes)) {
            return Result{Error{EINVAL}};
        }

        return cmd_nwrite(buff, bytes);
    }
    // clang-format on

    template <
        typename T, typename V,
        std::enable_if_t<
            std::is_integral<T>::value && std::is_integral<V>::value &&
                !std::is_same<typename std::remove_cv<T>::type, bool>::value &&
                !std::is_same<typename std::remove_cv<V>::type, bool>::value,
            bool> = true>
    fun::Result<ssize_t, err::Error>
    fd_pwrite(const void* buff, T nbytes, V offset) noexcept
    {
        using Error  = err::Error;
        using Result = fun::Result<ssize_t, Error>;

        if (buff == nullptr) {
            return Result{Error{EINVAL}};
        }

        if (nbytes < static_cast<T>(0)) {
            return Result{Error{EINVAL}};
        }

        if (nbytes == static_cast<T>(0)) {
            return Result{static_cast<ssize_t>(0)};
        }

        off_t begpos{0};
        static_cast<void>(fun::safe_cast(begpos, offset));
        if (begpos < 0) {
            return Result{Error{EINVAL}};
        }

        off_t endpos{0};
        if (fun::add_overflow(nbytes, offset, &endpos)) {
            return Result{Error{EOVERFLOW}};
        }

        return cmd_pwrite(buff, begpos, endpos);
    }

    err::Error flush() noexcept;

private:
    /// @brief Read nbytes from buffer_ into buff.
    fun::Result<ssize_t, err::Error>
    load_buffer(FIO_CBuff::Command& cmd) noexcept;

    /// @brief Read nbytes from buffer_ into buff.
    fun::Result<ssize_t, err::Error>
    save_buffer(FIO_CBuff::Command& cmd) noexcept;

    /// @brief Read nbytes from fio_ into buff.
    fun::Result<ssize_t, err::Error>
    read_cached(void* buff, FIO_CBuff::Command& cmd) noexcept;

    /// @brief Read nbytes from fio_ into buff.
    fun::Result<ssize_t, err::Error>
    write_cached(const void* buff, FIO_CBuff::Command& cmd) noexcept;

    fun::Result<ssize_t, err::Error>
    read_direct(void* buff, FIO_CBuff::Command& cmd) noexcept;

    fun::Result<ssize_t, err::Error>
    write_direct(const void* buff, FIO_CBuff::Command& cmd) noexcept;

    fun::Result<off_t, err::Error>
    cmd_loop(void* buff, FIO_CBuff::Command& cmd) noexcept;

    fun::Result<off_t, err::Error>
    cmd_loop(const void* buff, FIO_CBuff::Command& cmd) noexcept;

    fun::Result<off_t, err::Error> fio_lseek(off_t offset) noexcept;

    fun::Result<ssize_t, err::Error>
    cmd_nread(void* buff, off_t nbytes) noexcept;

    fun::Result<ssize_t, err::Error>
    cmd_pread(void* buff, off_t beg, off_t end) noexcept;

    fun::Result<ssize_t, err::Error>
    cmd_nwrite(const void* buff, off_t nbytes) noexcept;

    fun::Result<ssize_t, err::Error>
    cmd_pwrite(const void* buff, off_t beg, off_t end) noexcept;

    fun::Result<ssize_t, err::Error>
    dispatch(void* buff, FIO_CBuff::Command& cmd) noexcept;

    fun::Result<ssize_t, err::Error>
    dispatch(const void* buff, FIO_CBuff::Command& cmd) noexcept;

private:
    void* iobuf_;
    PosixFIO& posix_;
    FIO_CBuff state_;
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLARFORM__UCM_LIB_UTL__FIO_CACHE_H_
