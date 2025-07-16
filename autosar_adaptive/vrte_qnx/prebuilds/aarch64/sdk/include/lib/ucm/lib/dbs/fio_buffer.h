//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/dbs/fio_buffer.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_dbs

#ifndef UCMS_PLATFORM__UCM_LIB_DBS__FIO_BUFFER_H_
#define UCMS_PLATFORM__UCM_LIB_DBS__FIO_BUFFER_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/dbs/types.h"
#include "ucm/lib/dbs/io_cache.h"
#include "ucm/lib/utl/posix_fd.h"
#include "ucm/lib/utl/posix_fio.h"

/// @addtogroup bosch_vrte_ucm_lib_dbs
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dbs {

/// @class FIOBuffer fio_buffer.h ucm/lib/dbs/fio_buffer.h
/// @ingroup bosch_vrte_ucm_lib_dbs
/// @brief Buffered file I/O
///
class FIOBuffer final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, copy1);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, copy2);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, copy3);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, clone1);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, clone2);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, clone3);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, clone4);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, voids);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, fsize1);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, fsize2);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, fread1);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, fread2);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, fwrite1);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, fwrite2);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, fallocate1);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, fallocate2);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, mapblock1);
    FRIEND_TEST(Test__ucm_lib_utl__FIOBuffer, mapblock2);
#endif

    using iobtype = char;
    using PosixIO = utl::PosixFIO;
    using IOBlock = fun::vector<iobtype>;
    using ptrtype = iobtype*;

    static err::Error copy(FIOBuffer& dst, FIOBuffer& src) noexcept;

public:
    static err::Error clone(FIOBuffer& dst, FIOBuffer& src) noexcept;

    /// @brief Create an IOBuffer object.
    /// Create an IOBuffer object, allocating psize * count bytes as cache
    /// buffer. The caller must ensure that feasible parameters are passed.
    /// Any error/feasibility checking is done via the fopen method.
    /// @param[in] file Path to the file for buffering.
    /// @param[in] psize Size of the cache page.
    /// @param[in] count Number of cached pages.
    explicit FIOBuffer(fun::string&& file, std::size_t psize,
                       std::size_t count) noexcept;

    FIOBuffer(FIOBuffer&&)      = delete;
    FIOBuffer(const FIOBuffer&) = delete;

    FIOBuffer& operator=(FIOBuffer&&)      = delete;
    FIOBuffer& operator=(const FIOBuffer&) = delete;

    ~FIOBuffer() = default;

    /// @brief Automatically delete the underlying file when dtor is invoked.
    /// @param[in] flag When flag == true the file is deleted via the dtor.
    void auto_unlink(bool flag) noexcept;

    /// @brief Call the ::fsync syscall via the posixio_ object.
    /// @return Error variable indicating success or the type of failure.
    err::Error fsync() noexcept;

    err::Error fopen(int oflags, mode_t mode = 0U) noexcept;

    err::Error fclose() noexcept;

    err::Error fread(vcmember_type offset, vcmember_type length) noexcept;

    err::Error fwrite(vcmember_type offset, vcmember_type length) noexcept;

    err::Error fallocate(vcmember_type offset, vcmember_type length) noexcept;

    /// @brief Call the ::fsync syscall via the posixio_ object.
    /// @return Error variable indicating success or the type of failure.
    err::Error fdatasync() noexcept;

    /// @brief Get the file size fie posixio_ and set it in iocache_.
    /// @return Error variable indicating success or the type of failure.
    template <typename T,
              std::enable_if_t<std::is_integral<T>::value, bool> = true>
    fun::Result<T, err::Error> fsize() noexcept
    {
        using Result = fun::Result<T, err::Error>;
        // coverity[autosar_cpp14_m0_3_2_violation:FALSE] #62175: No need to check for errno, return value indicates error status
        auto r_size{posixio_.fd_size()};
        if (not r_size) {
            return Result{std::move(r_size).Error()};
        }
        T value{r_size.Value()};
        iocache_.set_filesize(value);
        return Result{static_cast<T>(value)};
    }

    template <typename T,
              std::enable_if_t<std::is_pointer<T>::value, bool> = true>
    T mapquick(std::size_t offset) noexcept
    {
        // coverity[autosar_cpp14_m5_0_15_violation] #62176 There is no alternative to pointer arithmetic.
        return static_cast<T>(static_cast<void*>(filebuf_ + offset));
    }

    fun::Result<void*, err::Error>
    mapblock(std::size_t offset, std::size_t size) noexcept;

    void fadvise(off_t offset, off_t len, int advice) noexcept;

private:
    PosixIO posixio_;
    IOBlock ioblock_{};
    IOCache iocache_;
    ptrtype filebuf_{nullptr};
};

inline err::Error FIOBuffer::fsync() noexcept
{
    return posixio_.fd_fsync();
}

inline err::Error FIOBuffer::fopen(int oflags, mode_t mode) noexcept
{
    return posixio_.fd_open(oflags, mode);
}

inline err::Error FIOBuffer::fclose() noexcept
{
    return posixio_.fd_close();
}

inline err::Error FIOBuffer::fdatasync() noexcept
{
    return posixio_.fd_fdatasync();
}

inline void FIOBuffer::auto_unlink(bool flag) noexcept
{
    posixio_.auto_unlink(flag);
}

inline void FIOBuffer::fadvise(off_t offset, off_t len, int advice) noexcept
{
    static_cast<void>(utl::posix_fadvise(posixio_.fd(), offset, len, advice));
}

}  // namespace dbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_DBS__FIO_BUFFER_H_
