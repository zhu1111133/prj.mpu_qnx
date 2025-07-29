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

/// @file         ucm/lib/utl/fio_cbuff.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLARFORM__UCM_LIB_UTL__FIO_CBUFF_H_
#define UCMS_PLARFORM__UCM_LIB_UTL__FIO_CBUFF_H_

#include <sys/types.h>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/utl/posix_fio.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

// clang-format off

/// @class FIO_CBuff fio_cbuff.h ucm/lib/utl/fio_cbuff.h
/// @ingroup bosch_vrte_ucm_lib_utl
/// @brief File I/O cache buffer.
/// The class provides functionality to support the state of a file I/O
/// cache buffer.
class FIO_CBuff final
{
#if defined(UCMS_GTEST_SOURCES)
    friend class TestCT__ucm_lib_utl__FIO_Cache;
    friend class TestUT__ucm_lib_utl__FIO_CBuff;

    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, create);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, fiopos);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, update1);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, update2);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, update3);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, update4);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, update5);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, update6);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, update7);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, makecmd1);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, makecmd2);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, makecmd3);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, query_read1);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, query_read2);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, query_read3);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, query_read4);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, query_read5);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, query_write1);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, query_write2);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, query_write3);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, query_write4);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, query_write5);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, query_write6);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, query_write7);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, query);
    FRIEND_TEST(TestUT__ucm_lib_utl__FIO_CBuff, miscellaneous);
#endif

private:
    /// @brief Construct a FIO_CBuff object.
    explicit FIO_CBuff(off_t buflen, off_t fiolen) noexcept;

public:
    enum class Mode : unsigned
    {
        kNOP,
        kNRead,         ///< Direct read
        kPRead,         ///< Load cache from file
        kNWrite,        ///< Save cache to file
        kPWrite,        ///< Direct write
    };

    enum class Code : unsigned
    {
        kNOP,
        kReadFile,          ///< Direct read
        kLoadCache,         ///< Load cache from file
        kSaveCache,         ///< Save cache to file
        kWriteFile,         ///< Direct write
        kReadCache,         ///< Read from cache
        kWriteCache,        ///< Write to cache
    };

    struct Command
    {
        Mode  iomode_{Mode::kNOP};      ///< Mode of the I/O operation
        Code  iocode_{Code::kNOP};      ///< Code of the I/O operation
        off_t lastio_{0};               ///< number of bytes from the last operation
        off_t cbytes_{0};               ///< number of I/O bytes so far
        off_t nbytes_{0};               ///< total number of bytes requested
        off_t offset_{0};               ///< FIO offset for the operation
        off_t bufpos_{0};               ///< Position in the cache buffer
        off_t begoff_{0};               ///< Begin offset for the operation
        off_t endoff_{0};               ///< End offset for the operation
    };

    // clang-format off
    template<typename T,
        std::enable_if_t<
            std::is_integral<T>::value &&
           !std::is_same<typename std::remove_cv<T>::type, bool>::value, bool> = true>
    static fun::Result<FIO_CBuff, err::Error>
    create(PosixFIO& fio, T buflen) noexcept
    {
        using Error = err::Error;
        using Result = fun::Result<FIO_CBuff, Error>;

        if (buflen < static_cast<T>(0)) {
            return Result{Error{EINVAL}};
        }

        off_t buffsz{0};
        if (not fun::safe_cast(buffsz, buflen)) {
            return Result{Error{EINVAL}};
        }

        auto res_seek{fio.fd_lseek(0, SEEK_CUR)};
        if (not res_seek) {
            return Result{std::move(res_seek).Error()};
        }
        off_t fpos{res_seek.Value()};

        auto res_size{fio.fd_size()};
        if (not res_size) {
            return Result{std::move(res_size).Error()};
        }

        FIO_CBuff cbuff{buffsz, res_size.Value()};
        cbuff.fiopos(fpos);
        return Result{std::move(cbuff)};
    }
    // clang-format on

    FIO_CBuff(      FIO_CBuff&&) = default;
    FIO_CBuff(const FIO_CBuff& ) = delete;

    FIO_CBuff& operator=(      FIO_CBuff&&) = default;
    FIO_CBuff& operator=(const FIO_CBuff& ) = delete;

    ~FIO_CBuff() = default;

    bool dirty() const noexcept;

    void dirty(bool flag) noexcept;

    bool query(Command& cmd) noexcept;

    void fiopos(off_t newval) noexcept;

    bool update(Command& cmd) noexcept;

    Command makecmd(Mode mode) noexcept;

    Command makecmd(Mode mode, off_t nbytes) noexcept;

    Command makecmd(Mode mode, off_t beg, off_t end) noexcept;

private:

    static bool iswr(Mode mode) noexcept;

    static bool isrd(Mode mode) noexcept;

    static bool isnio(Mode mode) noexcept;

    static bool ispio(Mode mode) noexcept;

    static bool iswr(Command& cmd) noexcept;

    static bool isrd(Command& cmd) noexcept;

    static bool isnio(Command& cmd) noexcept;

    static bool ispio(Command& cmd) noexcept;

private:
    bool query_rd(Command& cmd, off_t beg, off_t end) noexcept;

    bool query_wr(Command& cmd, off_t beg, off_t end) noexcept;

private:
    bool  fdirty_{false};   // Buffer content has changed
    off_t bufbeg_{0};       // Position in file - buffer start
    off_t bufend_{0};       // Position in file - buffer end
    off_t buflen_{0};       // Size of the buffer
    off_t fiopos_{0};       // Position in the file - file descriptor
    off_t fiolen_{0};       // Size of the file
};

inline bool FIO_CBuff::dirty() const noexcept
{
    return fdirty_;
}

inline void FIO_CBuff::dirty(bool flag) noexcept
{
    fdirty_ = flag;
}

inline bool FIO_CBuff::iswr(Mode mode) noexcept
{
    return (mode == Mode::kNWrite) or (mode == Mode::kPWrite);
}

inline bool FIO_CBuff::isrd(Mode mode) noexcept
{
    return (mode == Mode::kNRead) or (mode == Mode::kPRead);
}

inline bool FIO_CBuff::isnio(Mode mode) noexcept
{
    return (mode == Mode::kNRead) or (mode == Mode::kNWrite);
}

inline bool FIO_CBuff::ispio(Mode mode) noexcept
{
    return (mode == Mode::kPRead) or (mode == Mode::kPWrite);
}

// coverity[autosar_cpp14_a0_1_3_violation] This method should be part of the interface, it can be used later
inline bool FIO_CBuff::iswr(Command& cmd) noexcept
{
    return iswr(cmd.iomode_);
}

// coverity[autosar_cpp14_a0_1_3_violation] This method should be part of the interface, it can be used later
inline bool FIO_CBuff::isrd(Command& cmd) noexcept
{
    return isrd(cmd.iomode_);
}

// coverity[autosar_cpp14_a0_1_3_violation] This method should be part of the interface, it can be used later
inline bool FIO_CBuff::isnio(Command& cmd) noexcept
{
    return isnio(cmd.iomode_);
}

// coverity[autosar_cpp14_a0_1_3_violation] This method should be part of the interface, it can be used later
inline bool FIO_CBuff::ispio(Command& cmd) noexcept
{
    return ispio(cmd.iomode_);
}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLARFORM__UCM_LIB_UTL__FIO_CBUFF_H_
