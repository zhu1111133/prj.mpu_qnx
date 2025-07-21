//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/dbs/io_cache.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_dbs

#ifndef UCMS_PLATFORM__UCM_LIB_DBS__IO_CACHE_H_
#define UCMS_PLATFORM__UCM_LIB_DBS__IO_CACHE_H_

#include <climits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/fun/cpputils.h"

/// @addtogroup bosch_vrte_ucm_lib_dbs
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dbs {

/// @class IOCache io_cache.h ucm/lib/dbs/io_cache.h
/// @ingroup bosch_vrte_ucm_lib_dbs
/// @brief I/O Cache management
///
class IOCache final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, psize_adjust1);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, psize_adjust2);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, psize_adjust3);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, psize_adjust4);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, psize_adjust5);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, psize_adjust6);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, pages_adjust1);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, pages_adjust2);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, pages_adjust3);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, ctor1);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, mark_clean);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, is_dirty1);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, is_dirty2);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, is_dirty3);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, is_dirty4);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, mark_clean);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, pagesize);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, get_filesize);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, set_filesize);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, mapblock);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, merge1);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, merge2);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, merge3);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, merge4);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, merge5);
    FRIEND_TEST(Test__ucm_lib_dbs__IOCache, merge6);
#endif

    // clang-format off
    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    static std::size_t psize_adjust(T value) noexcept
    {
        const std::size_t max_pagesize{1U << 20U};
        const std::size_t min_pagesize{1U << 10U};
        std::size_t psize{static_cast<std::size_t>(value)};
        psize = fun::gt(psize, max_pagesize) ? max_pagesize : psize;
        psize = fun::lt(psize, min_pagesize) ? min_pagesize : psize;
        return fun::align_up(psize, std::size_t(4096));
    }

    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    static std::size_t pages_adjust(T value) noexcept
    {
        const std::size_t min_pagesnum{1U};
        const std::size_t max_pagesnum{1024U};
        std::size_t svalue{static_cast<std::size_t>(value)};
        svalue = svalue > max_pagesnum ? max_pagesnum : svalue;
        svalue = svalue < min_pagesnum ? min_pagesnum : svalue;
        return svalue;
    }
    // clang-format on

    off_t align_beg(off_t offset) noexcept
    {
        std::size_t offt{static_cast<std::size_t>(offset)};
        return static_cast<off_t>(fun::align_down(offt, psize_));
    }

    off_t align_end(off_t offset) noexcept
    {
        std::size_t offt{static_cast<std::size_t>(offset)};
        return static_cast<off_t>(fun::align_up(offt, psize_));
    }

public:
    // clang-format off
    /// @brief Create an I/O Cache object.
    /// The following adjustments are made (in order):
    ///     - The psize is limited to <= 2^20 (i.e. 1MB)
    ///     - The psize is limited to >= 2^10 (i.e. 1KB)
    ///     - The psize is rouned up to the nearest power of 2.
    ///     - The pages is limited to <= 1024
    ///     - The pages is limited to >= 1
    /// It is the responsibility of the caller to pass reasonable values of the
    /// parameters, to avoid adjustments and achieve more predictable behaviour.
    /// @param[in] psize Page size
    /// @param[in] pages Number of pages
    template<typename T, typename U,
        std::enable_if_t<(std::is_integral<T>::value &&
                          std::is_integral<U>::value), bool> = true>
    explicit IOCache(T psize, U pages) noexcept
        : psize_{psize_adjust(psize)}
        , pages_{pages_adjust(pages)}
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644: Because the implementation is designed not to overflow,previous function will limit the psize_,pages_ value
        , bsize_{psize_ * pages_}
    {}
    // clang-format on

    IOCache(IOCache&&)      = delete;
    IOCache(const IOCache&) = delete;

    IOCache& operator=(IOCache&&)      = delete;
    IOCache& operator=(const IOCache&) = delete;

    ~IOCache() = default;

    bool is_dirty() noexcept;

    /// @brief Declare cache clean by setting dirty offsets to 0.
    void mark_clean() noexcept;

    /// @brief Invalidate cache by setting all offsets to 0.
    void invalidate() noexcept;

    off_t get_io_offset() const noexcept;

    std::size_t get_io_length() const noexcept;

    // clang-format off

    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    T pagesize() const noexcept
    {
        return static_cast<T>(psize_);
    }

    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    T blocksize() const noexcept
    {
        return static_cast<T>(bsize_);
    }

    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    T get_filesize() const noexcept
    {
        return static_cast<T>(filesize_);
    }

    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    err::Error set_filesize(T value) noexcept
    {
        if (not fun::safe_cast(filesize_, value)) {
            return err::Error{err::UCMCode::kOverflow};
        }
        return err::no_ucm_error();
    }


    template<typename R, typename T, typename S,
        std::enable_if_t<(std::is_integral<R>::value &&
                          std::is_integral<T>::value &&
                          std::is_integral<S>::value), bool> = true>
    fun::Result<R, err::Error> mapblock(T offset, S size) noexcept
    {
        using Error = err::Error;
        using ECode = err::UCMCode;
        using Result = fun::Result<R, Error>;

        if (offset < static_cast<decltype(offset)>(0) or
            size < static_cast<decltype(size)>(0)) {
            return Result{Error{ECode::kFailure}};
        }

        off_t sofft{};
        if (not fun::safe_cast(sofft, offset)) {
            return Result{Error{ECode::kOverflow}};
        }

        off_t eofft{};
        if (fun::add_overflow(offset, size, &eofft)) {
            return Result{Error{ECode::kOverflow}};
        }

        auto offtbeg{align_beg(sofft)};
        auto offtend{align_end(eofft)};
        if (not merge(offtbeg, offtend)) {
            return Result{Error{ECode::kOverflow}};
        }

        off_t relofft{sofft - cleanbeg_};

        return Result{static_cast<R>(relofft)};
    }

    // clang-format on

private:
    off_t cleanbeg_{0};            ///< Clean region begin(aligned)
    off_t cleanend_{0};            ///< Clean region end(aligned)
    off_t dirtybeg_{0};            ///< Dirty region begin
    off_t dirtyend_{0};            ///< Dirty region end
    off_t filesize_{0};            ///< Cached file size
    const std::size_t psize_{0U};  ///< Page size
    const std::size_t pages_{0U};  ///< Number of pages
    const std::size_t bsize_{0U};  ///< Managed block (psize_ * pages_)

private:
    bool merge(off_t offtbeg, off_t offtend) noexcept;
};

inline bool IOCache::is_dirty() noexcept
{
    return (dirtybeg_ != 0) or (dirtyend_ != 0);
}

inline void IOCache::invalidate() noexcept
{
    cleanbeg_ = cleanend_ = dirtybeg_ = dirtyend_ = 0;
}

inline off_t IOCache::get_io_offset() const noexcept
{
    return static_cast<off_t>(dirtybeg_);
}

inline std::size_t IOCache::get_io_length() const noexcept
{
    // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644: Because the implementation is designed not to overflow.
    return static_cast<std::size_t>(dirtyend_ - dirtybeg_);
}

inline void IOCache::mark_clean() noexcept
{
    dirtybeg_ = 0;
    dirtyend_ = 0;
}

}  // namespace dbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_DBS__IO_CACHE_H_
