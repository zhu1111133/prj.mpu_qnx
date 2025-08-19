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

/// @file         tests/VRTE_UT/ucm/lib/utl/fio_cache/ucm/lib/utl/fio_cache.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLARFORM__UCM_LIB_UTL__FIO_CACHE_H_
#define UCMS_PLARFORM__UCM_LIB_UTL__FIO_CACHE_H_

#include <array>
#include <type_traits>

#include "ucm/lib/fun/vector.h"

#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/utl/fio_cbuff.h"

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

class FIO_Cache : virtual protected ucm::mock::Sequence
{
public:

    explicit FIO_Cache() = default;

    explicit FIO_Cache(PosixFIO&, FIO_CBuff&&, void*) noexcept {}

    FIO_Cache(      FIO_Cache&&) = delete;
    FIO_Cache(const FIO_Cache& ) = delete;

    FIO_Cache& operator=(      FIO_Cache&&) = delete;
    FIO_Cache& operator=(const FIO_Cache& ) = delete;

    virtual ~FIO_Cache() = default;

    // clang-format off
    template<typename T,
        std::enable_if_t<
            std::is_integral<T>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value, bool> = true>
    fun::Result<off_t, err::Error>
    fd_lseek(T) noexcept
    {
        using Error = err::Error;
        using Result = fun::Result<off_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<off_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }
    // clang-format on

    // clang-format off
    template<typename T,
        std::enable_if_t<
            std::is_integral<T>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value, bool> = true>
    fun::Result<ssize_t, err::Error>
    fd_read(void*, T) noexcept
    {
        using Error  = err::Error;
        using Result = fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }
    // clang-format on

    // clang-format off
    template<typename T,
        std::enable_if_t<
            std::is_integral<T>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value, bool> = true>
    fun::Result<ssize_t, err::Error>
    fd_read_all(void*, T) noexcept
    {
        using Error  = err::Error;
        using Result = fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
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
    fd_pread(void*, T, V) noexcept
    {
        using Error  = err::Error;
        using Result = fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }
    // clang-format on

    // clang-format off
    template<typename T,
        std::enable_if_t<
            std::is_integral<T>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value, bool> = true>
    fun::Result<ssize_t, err::Error>
    fd_write(const void*, T) noexcept
    {
        using Error  = err::Error;
        using Result = fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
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
    fd_pwrite(const void*, T, V) noexcept
    {
        using Error  = err::Error;
        using Result = fun::Result<ssize_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<ssize_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }
    // clang-format on

    err::Error flush() noexcept { return pop<err::Error>(); }
};

#else   // UCMS_GMOCK_TESTING

class FIO_Cache
{
public:

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class FIO_Cache_Mock
    {
    public:
        MOCK_METHOD(err::Error, finish, (), (noexcept));
        MOCK_METHOD(fun::Result<ssize_t, err::Error>, fd_write_1,
                    (const void* buff, size_t nbytes), (noexcept));
        MOCK_METHOD(fun::Result<ssize_t, err::Error>, fd_pwrite_1,
                    (const void* buff, size_t nbytes, off_t offet), (noexcept));

        FIO_Cache_Mock()
        {
            using ::testing::_;
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, finish())
                .WillByDefault(Return(err::Error{0}));
            ON_CALL(*this, fd_read_1(char* buff, size_t nbytes))
                .WillByDefault(Return(fun::Result<ssize_t, err::Error>{0}));
            ON_CALL(*this, fd_pread_2(char* buff, size_t nbytes, off_t offset))
                .WillByDefault(Return(fun::Result<ssize_t, err::Error>{0}));
            ON_CALL(*this, fd_write_1(const char* buff, size_t nbytes))
                .WillByDefault(Return(fun::Result<ssize_t, err::Error>{0}));
            ON_CALL(*this, fd_pwrite_2(const char* buff, size_t nbytes, off_t offset))
                .WillByDefault(Return(fun::Result<ssize_t, err::Error>{0}));
        }
    };
#pragma GCC diagnostic pop

    using FIO_Cache_NiceMock = ::testing::NiceMock<FIO_Cache_Mock>;
    using FIO_Cache_MockPtr  = std::unique_ptr<FIO_Cache_NiceMock>;
    static FIO_Cache_MockPtr FIO_Cache_mock;

    static void make_mock()
    {
        if (not FIO_Cache_mock) {
            FIO_Cache_mock = std::make_unique<FIO_Cache_NiceMock>();
        }
    }

    static FIO_Cache_Mock& mock() { return *FIO_Cache_mock; }

public:
    explicit FIO_Cache() = default;

    explicit FIO_Cache(off_t, off_t) noexcept {}

    FIO_Cache(FIO_Cache&&) noexcept = default;
    FIO_Cache(const FIO_Cache&)     = delete;

    FIO_Cache& operator=(FIO_Cache&&)      = default;
    FIO_Cache& operator=(const FIO_Cache&) = delete;

    virtual ~FIO_Cache() {}

    // clang-format off
    template <>
    fun::Result<ssize_t, err::Error>
    template<typename T, typename V,
        std::enable_if_t<
            std::is_integral<T>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value, bool> = true>
    fun::Result<ssize_t, err::Error>
    fd_read(void* buff, T nbytes) noexcept
    {
        auto nbytes_{static_cast<size_t>(nbytes)};
        return mock().fd_read_1(buff, nbytes_);
    }
    // clang-format on

    // clang-format off
    template <>
    fun::Result<ssize_t, err::Error>
    template<typename T, typename V,
        std::enable_if_t<
            std::is_integral<T>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value, bool> = true>
    fun::Result<ssize_t, err::Error>
    fd_write(const void* buff, T nbytes) noexcept
    {
        auto nbytes_{static_cast<size_t>(nbytes)};
        return mock().fd_pwrite_1(buff, nbytes_);
    }
    // clang-format on

    // clang-format off
    template <>
    fun::Result<ssize_t, err::Error>
    template<typename T, typename V,
        std::enable_if_t<
            std::is_integral<T>::value &&
            std::is_integral<V>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value &&
           !std::is_same<typename std::remove_cv<V>::type, bool>::value, bool> = true>
    fun::Result<ssize_t, err::Error>
    fd_pread(void* buff, T nbytes, V offset) noexcept
    {
        auto nbytes_{static_cast<size_t>(nbytes)};
        auto offset_{static_cast<off_t>(offset)};
        return mock().fd_read_2(buff, nbytes_, offset_);
    }
    // clang-format on

    // clang-format off
    template <>
    fun::Result<ssize_t, err::Error>
    template<typename T, typename V,
        std::enable_if_t<
            std::is_integral<T>::value &&
            std::is_integral<V>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value &&
           !std::is_same<typename std::remove_cv<V>::type, bool>::value, bool> = true>
    fun::Result<ssize_t, err::Error>
    fd_pwrite(const void* buff, T nbytes, V offset) noexcept
    {
        auto nbytes_{static_cast<size_t>(nbytes)};
        auto offset_{static_cast<off_t>(offset)};
        return mock().fd_pwrite_2(buff, nbytes_, offset_);
    }
    // clang-format on

    err::Error flush() noexcept
    { return mock().flush(); }

};

#endif  // UCMS_GMOCK_TESTING

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLARFORM__UCM_LIB_UTL__FIO_CACHE_H_
