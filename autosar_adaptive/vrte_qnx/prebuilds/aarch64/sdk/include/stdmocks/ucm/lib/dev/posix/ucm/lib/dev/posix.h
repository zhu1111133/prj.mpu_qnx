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

/// @file         ucm/lip/dev/posix.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH.
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_DEV_POSIX_H_
#define UCM_AAP_LIBRARY_LIB_DEV_POSIX_H_

#include <memory>
#include <cstring>

#include "ucm/lib/dev/device.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

using Res = lib::fun::Result<ssize_t, lib::err::Error>;

class Posix
    : public utl::PosixFIO
    , virtual protected ucm::mock::Sequence
{

public:
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_vrte_dev_PosixIPC, IO_PWrite);
#endif
    using posix_dev_obj_res_t = lib::fun::Result<Posix, lib::err::Error>;
    using posix_dev_ptr_res_t =
        lib::fun::Result<std::unique_ptr<Posix>, lib::err::Error>;
    using ssize_res_t = fun::Result<ssize_t, lib::err::Error>;
    // UTs need to access the constructor (private in real class)
    explicit Posix()
        : specs_()
    {}

    static lib::fun::Result<Posix, lib::err::Error>
    create_obj(const Device::Specs&, usize_type, usize_type) noexcept
    {
        using Result = lib::fun::Result<Posix, lib::err::Error>;
        return pop<Result&&>();
    }

    static posix_dev_ptr_res_t
    create_ptr(const Device::Specs&, usize_type, usize_type) noexcept
    {
        using Result =
            lib::fun::Result<std::unique_ptr<Posix>, lib::err::Error>;
        return pop<Result&&>();
    }

    static posix_dev_ptr_res_t create_ptr(const Device::Specs&) noexcept
    {
        using Result =
            lib::fun::Result<std::unique_ptr<Posix>, lib::err::Error>;
        return pop<Result&&>();
    }

    // copy semantics
    Posix(const Posix&)            = delete;
    Posix& operator=(const Posix&) = delete;

    // move semantic
    Posix(Posix&&) noexcept   = default;
    Posix& operator=(Posix&&) = default;

    virtual ~Posix() = default;

    // =========================================================================
    // Non-virtual methods
    // =========================================================================
    const Device::Specs& specs() const noexcept { return specs_; }

    usize_type sofar() const noexcept { return sofar_; }

    usize_type maxsize() const noexcept { return maxsize_; }

    usize_type address() const noexcept { return address_; }

    usize_type ioexpect() const noexcept { return ioexpect_; }

    void sofar(usize_type bytes) noexcept { sofar_ = bytes; }

    void maxsize(usize_type bytes) noexcept { maxsize_ = bytes; }

    void address(usize_type bytes) noexcept { address_ = bytes; }

    void ioexpect(usize_type bytes) noexcept { ioexpect_ = bytes; }

    virtual bool erase_image() noexcept { return pop<bool>(); }

    // =========================================================================
    // Methods from lib::utl::PosixIO
    // =========================================================================
    __attribute__((warn_unused_result)) lib::err::Error
    fd_open() noexcept override
    {
        return pop<lib::err::Error>();
    }

    __attribute__((warn_unused_result)) lib::err::Error
    fd_truncate(off_t) noexcept override
    {
        return pop<lib::err::Error>();
    }

    __attribute__((warn_unused_result)) lib::err::Error
    fd_open(int, mode_t) noexcept override
    {
        return pop<lib::err::Error>();
    }

    // =========================================================================
    // Own virtual methods
    // =========================================================================
    __attribute__((warn_unused_result)) virtual bool
    io_erase(size_t, off_t) noexcept
    {
        return pop<bool>();
    }

    __attribute__((warn_unused_result)) virtual bool
    io_copy(off_t, off_t, size_t) noexcept
    {
        return pop<bool>();
    }

    __attribute__((
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pread(void*, size_t) noexcept
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return ssize_res_t::FromError(pop<lib::err::Error>());
        }
        return ssize_res_t::FromValue(pop<ssize_t>());
    }

    __attribute__((
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pread(void*, size_t, off_t) noexcept
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return ssize_res_t::FromError(pop<lib::err::Error>());
        }
        return ssize_res_t::FromValue(pop<ssize_t>());
    }

    __attribute__((
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pwrite(const void*, size_t) noexcept
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return ssize_res_t::FromError(pop<lib::err::Error>());
        }
        return ssize_res_t::FromValue(pop<ssize_t>());
    }

    __attribute__((
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pwrite(const void*, size_t, off_t) noexcept
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return ssize_res_t::FromError(pop<lib::err::Error>());
        }
        return ssize_res_t::FromValue(pop<ssize_t>());
    }

protected:
    usize_type sofar_{0UL};
    usize_type maxsize_{0UL};
    usize_type address_{0UL};
    usize_type ioexpect_{0UL};
    Device::Specs specs_{};

    __attribute__((
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pread_seek(void*, size_t) noexcept
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return ssize_res_t::FromError(pop<lib::err::Error>());
        }
        return ssize_res_t::FromValue(pop<ssize_t>());
    }

    __attribute__((
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pread_seek(void*, size_t, off_t) noexcept
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return ssize_res_t::FromError(pop<lib::err::Error>());
        }
        return ssize_res_t::FromValue(pop<ssize_t>());
    }

    __attribute__((
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pwrite_seek(const void*, size_t) noexcept
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return ssize_res_t::FromError(pop<lib::err::Error>());
        }
        return ssize_res_t::FromValue(pop<ssize_t>());
    }

    __attribute__((
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pwrite_seek(const void*, size_t, off_t) noexcept
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return ssize_res_t::FromError(pop<lib::err::Error>());
        }
        return ssize_res_t::FromValue(pop<ssize_t>());
    }

    explicit Posix(const Device::Specs& specs)
        : specs_(specs)
    {}

    explicit Posix(const Device::Specs& specs, usize_type, usize_type)
        : specs_(specs)
    {}

    static lib::fun::Result<std::tuple<usize_type, usize_type, usize_type>,
                            lib::err::Error>
    param_check(const Device::Specs&, usize_type, usize_type) noexcept
    {
        bool is_err(pop<bool>());
        if (is_err) {
            return lib::fun::Result<
                std::tuple<usize_type, usize_type, usize_type>,
                lib::err::Error>::FromError(pop<lib::err::Error>());
        }

        return lib::fun::Result<std::tuple<usize_type, usize_type, usize_type>,
                                lib::err::Error>::
            FromValue(pop<std::tuple<usize_type, usize_type, usize_type>>());
    }
};

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_DEV_POSIX_H_
