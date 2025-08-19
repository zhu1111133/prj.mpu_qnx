//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/ucm/lib/dbs/io_cache/ucm/lib/dbs/io_cache.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_dbs

#ifndef UCMS_PLATFORM__UCM_LIB_DBS__IO_CACHE_H_
#define UCMS_PLATFORM__UCM_LIB_DBS__IO_CACHE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/fun/cpputils.h"
#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dbs {

class IOCache final : virtual protected ucm::mock::Sequence
{
public:
    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<(std::is_integral<T>::value &&
                          std::is_integral<U>::value), bool> = true>
    explicit IOCache(T, U) noexcept {}
    // clang-format on

    IOCache(IOCache&&)      = delete;
    IOCache(const IOCache&) = delete;

    IOCache& operator=(IOCache&&)      = delete;
    IOCache& operator=(const IOCache&) = delete;

    ~IOCache() = default;

    bool is_dirty() noexcept
    { return pop<bool>(); }

    void mark_clean() noexcept {}

    void invalidate() noexcept {}

    off_t get_io_offset() const noexcept
    { return pop<off_t>(); }

    std::size_t get_io_length() const noexcept
    { return pop<std::size_t>(); }

    // clang-format off

    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    T pagesize() const noexcept
    { return pop<T>(); }

    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    T blocksize() const noexcept
    { return pop<T>(); }

    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    T get_filesize() const noexcept
    { return pop<T>(); }

    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    err::Error set_filesize(T) noexcept
    { return pop<err::Error>(); }

    template<typename R, typename T, typename S,
        std::enable_if_t<(std::is_integral<R>::value &&
                          std::is_integral<T>::value &&
                          std::is_integral<S>::value), bool> = true>
    fun::Result<R, err::Error> mapblock(T, S) noexcept
    {
        using Error = lib::err::Error;
        using Result = lib::fun::Result<R, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<R>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    // clang-format on
};

}  // namespace dbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_DBS__IO_CACHE_H_
