//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/ucm/vrte/dev/posix_ipc.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_VRTE_DEV_POSIX_IPC_H_
#define UCM_AAP_LIBRARY_VRTE_DEV_POSIX_IPC_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/dev/device.h"
#include "ucm/lib/utl/posix_fd.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/dev/posix.h"
#include "ucm/lib/fun/string_view.h"
#include "ucm/vrte/dev/consts.h"

#include "ucm/ipc_processing/ipc_processing_client.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace dev {

class PosixIPC
    : public ucm::lib::dev::Posix
    , virtual protected ucm::mock::Sequence
{
public:
    static posix_dev_ptr_res_t
    create_ptr(const lib::dev::Device::Specs&, usize_type, usize_type,
               ucm::ipc_processing::DataFormat,
               ucm::ipc_processing::TransferType) noexcept
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return posix_dev_ptr_res_t::FromError(pop<lib::err::Error>());
        }
        return posix_dev_ptr_res_t::FromValue(
            pop<std::unique_ptr<lib::dev::Posix>>());
    }

    // copy semantics
    PosixIPC(const PosixIPC&)            = delete;
    PosixIPC& operator=(const PosixIPC&) = delete;

    // move semantic
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    PosixIPC(PosixIPC&&) noexcept = default;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    PosixIPC& operator=(PosixIPC&&) = default;

    virtual ~PosixIPC() = default;

    // =========================================================================
    // Non-virtual methods
    // =========================================================================
    const lib::dev::Device::Specs& specs() const noexcept
    {
        return pop<lib::dev::Device::Specs&>();
    }

    bool erase_image() noexcept { return pop<bool>(); }

    // =========================================================================
    // Methods from lib::utl::PosixFIO
    // =========================================================================
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) lib::err::Error
    fd_open() noexcept override
    {
        return pop<lib::err::Error>();
    }

    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) lib::err::Error
    fd_truncate(off_t) noexcept override
    {
        return pop<lib::err::Error>();
    }

    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) lib::err::Error
    fd_open(int, mode_t) noexcept override
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error fd_close() noexcept override
    {
        return pop<lib::err::Error>();
    }

    // =========================================================================
    // Own virtual methods
    // =========================================================================
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual bool
    io_erase(size_t, off_t) noexcept override
    {
        return pop<bool>();
    }

    /// @brief Copy data from one location to another.
    ///
    /// @param src Source offset
    /// @param dst Destination offset
    /// @param count The number of bytes to copy
    ///
    /// @return true on success, false otherwise
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual bool
    io_copy(off_t, off_t, size_t) noexcept override
    {
        return pop<bool>();
    }

    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual ssize_res_t
    io_pread(void*, size_t) noexcept override
    {
        return pop<ssize_res_t>();
    }

    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual ssize_res_t
    io_pread(void*, size_t, off_t) noexcept override
    {
        return pop<ssize_res_t>();
    }

    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual ssize_res_t
    io_pwrite(const void*, size_t) noexcept override
    {
        return pop<ssize_res_t>();
    }

    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual ssize_res_t
    io_pwrite(const void*, size_t, off_t) noexcept override
    {
        return pop<ssize_res_t>();
    }

protected:
    explicit PosixIPC(const lib::dev::Device::Specs& specs, usize_type begaddr,
                      usize_type endaddr, ucm::ipc_processing::DataFormat,
                      ucm::ipc_processing::TransferType)
        : lib::dev::Posix(specs, begaddr, endaddr)
    {}
};

}  // namespace dev
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_VRTE_DEV_POSIX_IPC_H_
