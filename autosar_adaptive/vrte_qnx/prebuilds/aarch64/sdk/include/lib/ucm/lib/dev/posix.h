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

/// @file         ucm/lib/dev/posix.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_DEV_POSIX_H_
#define UCM_AAP_LIBRARY_LIB_DEV_POSIX_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/dev/device.h"
#include "ucm/lib/utl/posix_fd.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/log/ref_logger.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

class Posix : public utl::PosixFIO
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_dev_Posix, CTor);
    FRIEND_TEST(Test_ucm_lib_dev_Posix, Create);
    FRIEND_TEST(Test_ucm_lib_dev_Posix, FD_Open);
    FRIEND_TEST(Test_ucm_lib_dev_Posix, IO_Copy);
    FRIEND_TEST(Test_ucm_lib_dev_Posix, IO_Copy2);
    FRIEND_TEST(Test_ucm_lib_dev_Posix, IO_Erase);
    FRIEND_TEST(Test_ucm_lib_dev_Posix, IO_PRead);
    FRIEND_TEST(Test_ucm_lib_dev_Posix, IO_PWrite);
    FRIEND_TEST(Test_ucm_lib_dev_Posix, EraseImage);
    FRIEND_TEST(Test_ucm_lib_dev_Posix, IO_PReadSeek);
    FRIEND_TEST(Test_ucm_lib_dev_Posix, IO_PWriteSeek);
    friend class PosixDerived1;
#endif

public:
    using posix_dev_obj_res_t = lib::fun::Result<Posix, lib::err::Error>;
    using posix_dev_ptr_res_t =
        lib::fun::Result<std::unique_ptr<Posix>, lib::err::Error>;
    using ssize_res_t = fun::Result<ssize_t, lib::err::Error>;

    /// @breif Create a Posix class with the given parameters.
    ///
    /// @param[in] specs Device specifications.
    /// @param[in] datasize Maximum expected data size.
    /// @param[in] offset Offset at specs.address_
    ///
    /// @return Result Object
    static posix_dev_obj_res_t
    create_obj(const Device::Specs& specs, usize_type datasize,
               usize_type offset) noexcept;

    static posix_dev_ptr_res_t
    create_ptr(const Device::Specs& specs, usize_type datasize,
               usize_type offset) noexcept;

    static posix_dev_ptr_res_t
    create_ptr(const lib::dev::Device::Specs& dev_specs) noexcept;

    // copy semantics
    Posix(const Posix&)            = delete;
    Posix& operator=(const Posix&) = delete;

    // move semantic
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Posix(Posix&&) noexcept = default;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    Posix& operator=(Posix&&) = default;

    virtual ~Posix() = default;

    // =========================================================================
    // Non-virtual methods
    // =========================================================================
    const Device::Specs& specs() const noexcept;

    usize_type sofar() const noexcept;

    usize_type maxsize() const noexcept;

    usize_type address() const noexcept;

    usize_type ioexpect() const noexcept;

    void sofar(usize_type bytes) noexcept;

    void maxsize(usize_type bytes) noexcept;

    void address(usize_type bytes) noexcept;

    void ioexpect(usize_type bytes) noexcept;

    virtual bool erase_image() noexcept;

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

    // =========================================================================
    // Own virtual methods
    // =========================================================================
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual bool
    io_erase(size_t count, off_t offset) noexcept;

    /// @brief Copy data from one location to another.
    ///
    /// @param src Source offset
    /// @param dst Destination offset
    /// @param count The number of bytes to copy
    ///
    /// @return true on success, false otherwise
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    __attribute__((warn_unused_result)) virtual bool
    io_copy(off_t src, off_t dst, size_t count) noexcept;

    __attribute__((
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pread(void* buff, size_t nbyte) noexcept;

    __attribute__((
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pread(void* buff, size_t nbyte, off_t offset) noexcept;

    __attribute__((
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pwrite(const void* buff, size_t count) noexcept;

    __attribute__((
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pwrite(const void* buff, size_t count, off_t offset) noexcept;

protected:
    usize_type sofar_{0UL};
    usize_type maxsize_{0UL};
    usize_type address_{0UL};
    usize_type ioexpect_{0UL};
    Device::Specs specs_;

    __attribute__((
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pread_seek(void* buff, size_t nbyte) noexcept;

    __attribute__((
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pread_seek(void* buff, size_t nbyte, off_t offset) noexcept;

    __attribute__((
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pwrite_seek(const void* buff, size_t count) noexcept;

    __attribute__((
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
        warn_unused_result)) virtual fun::Result<ssize_t, lib::err::Error>
    io_pwrite_seek(const void* buff, size_t count, off_t offset) noexcept;

    explicit Posix(const Device::Specs& specs);

    explicit Posix(const Device::Specs& specs, usize_type begaddr,
                   usize_type endaddr);

    static lib::fun::Result<std::tuple<usize_type, usize_type, usize_type>,
                            lib::err::Error>
    param_check(const Device::Specs& specs, usize_type datasize,
                usize_type offset) noexcept;
};

inline const Device::Specs& Posix::specs() const noexcept
{
    return specs_;
}

inline usize_type Posix::sofar() const noexcept
{
    return sofar_;
}

inline usize_type Posix::maxsize() const noexcept
{
    return maxsize_;
}

inline usize_type Posix::address() const noexcept
{
    return address_;
}

inline usize_type Posix::ioexpect() const noexcept
{
    return ioexpect_;
}

inline void Posix::sofar(usize_type bytes) noexcept
{
    sofar_ = bytes;
}

inline void Posix::maxsize(usize_type bytes) noexcept
{
    maxsize_ = bytes;
}

inline void Posix::address(usize_type bytes) noexcept
{
    address_ = bytes;
}

inline void Posix::ioexpect(usize_type bytes) noexcept
{
    ioexpect_ = bytes;
}

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_DEV_POSIX_H_
