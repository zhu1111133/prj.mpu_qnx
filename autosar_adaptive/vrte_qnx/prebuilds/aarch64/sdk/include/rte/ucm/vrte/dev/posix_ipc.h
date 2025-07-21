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

/// @file         ucm/vrte/dev/posix_ipc.h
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

class PosixIPC : public ucm::lib::dev::Posix
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_vrte_dev_PosixIPC, CTor);
    FRIEND_TEST(Test_ucm_vrte_dev_PosixIPC, Create);
    FRIEND_TEST(Test_ucm_vrte_dev_PosixIPC, FD_Open);
    FRIEND_TEST(Test_ucm_vrte_dev_PosixIPC, IO_Copy);
    FRIEND_TEST(Test_ucm_vrte_dev_PosixIPC, IO_Copy2);
    FRIEND_TEST(Test_ucm_vrte_dev_PosixIPC, IO_Erase);
    FRIEND_TEST(Test_ucm_vrte_dev_PosixIPC, IO_PRead);
    FRIEND_TEST(Test_ucm_vrte_dev_PosixIPC, IO_PWrite);
    FRIEND_TEST(Test_ucm_vrte_dev_PosixIPC, EraseImage);
    FRIEND_TEST(Test_ucm_vrte_dev_PosixIPC, IO_PReadSeek);
    FRIEND_TEST(Test_ucm_vrte_dev_PosixIPC, IO_PWriteSeek);
    FRIEND_TEST(Test_ucm_vrte_dev_PosixIPC, fd_close);
    friend class PosixIPCDerived1;
#endif

public:
    // RULECHECKER_comment(1, 4, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    static posix_dev_ptr_res_t
    create_ptr(const lib::dev::Device::Specs& dev_specs, usize_type datasize,
               usize_type offset, ucm::ipc_processing::DataFormat data_format,
               ucm::ipc_processing::TransferType transfer_type) noexcept;

    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    static lib::fun::Result<lib::dev::Posix, lib::err::Error>
    create_obj(const lib::dev::Device::Specs&, usize_type, usize_type) noexcept
    {
        return lib::fun::Result<lib::dev::Posix, lib::err::Error>::FromError(
            lib::err::Error{lib::err::UCMCode::kFailure});
    }

    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    static posix_dev_ptr_res_t
    create_ptr(const lib::dev::Device::Specs&, usize_type, usize_type) noexcept
    {
        return posix_dev_ptr_res_t::FromError(
            lib::err::Error{lib::err::UCMCode::kFailure});
    }

    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    static posix_dev_ptr_res_t
    create_ptr(const lib::dev::Device::Specs&) noexcept
    {
        return posix_dev_ptr_res_t::FromError(
            lib::err::Error{lib::err::UCMCode::kFailure});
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
    bool erase_image() noexcept override;

    // =========================================================================
    // Methods from lib::utl::PosixFIO
    // =========================================================================
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) lib::err::Error
    fd_open() noexcept override;

    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) lib::err::Error
    fd_truncate(off_t length) noexcept override;

    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) lib::err::Error
    fd_open(int oflags, mode_t mode = 0U) noexcept override;

    lib::err::Error fd_close() noexcept override;

    // =========================================================================
    // Methods from lib::dev::Device
    // =========================================================================
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual bool
    io_erase(size_t count, off_t offset) noexcept override;

    /// @brief Copy data from one location to another.
    ///
    /// @param src Source offset
    /// @param dst Destination offset
    /// @param count The number of bytes to copy
    ///
    /// @return true on success, false otherwise
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual bool
    io_copy(off_t src, off_t dst, size_t count) noexcept override;

    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual ssize_res_t
    io_pread(void* buff, size_t nbyte) noexcept override;

    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual ssize_res_t
    io_pread(void* buff, size_t nbyte, off_t offset) noexcept override;

    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual ssize_res_t
    io_pwrite(const void* buff, size_t count) noexcept override;

    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual ssize_res_t
    io_pwrite(const void* buff, size_t count, off_t offset) noexcept override;

protected:
    ucm::ipc_processing::DataFormat data_format_{};
    ucm::ipc_processing::TransferType transfer_type_{};

    explicit PosixIPC(const lib::dev::Device::Specs& specs, usize_type begaddr,
                      usize_type endaddr,
                      ucm::ipc_processing::DataFormat data_format,
                      ucm::ipc_processing::TransferType transfer_type);

private:
    std::unique_ptr<ucm::ipc_processing::IpcProcessingClient<MESSAGE_DATA_SZ>>
        client_{};
};

}  // namespace dev
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_VRTE_DEV_POSIX_IPC_H_
