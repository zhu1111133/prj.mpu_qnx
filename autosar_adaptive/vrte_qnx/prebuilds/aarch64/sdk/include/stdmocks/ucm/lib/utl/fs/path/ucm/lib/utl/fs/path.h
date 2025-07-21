// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/utl/fs/path.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       hbe1lud
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_FS_PATH_H_
#define UCM_AAP_LIBRARY_LIB_UTL_FS_PATH_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include <stdexcept>
#include <initializer_list>

#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {
namespace fs {

using Result = lib::fun::Result<fun::string, lib::err::Error>;

namespace impl {

inline bool gt(fun::string const&, fun::string const&, bool)
{
    return ucm::mock::Sequence::pop<bool>();
}

inline Result join(fun::string const&, fun::string const&)
{
    return ucm::mock::Sequence::pop<fun::string>();
}
inline Result join(std::initializer_list<fun::string>)
{
    return ucm::mock::Sequence::pop<fun::string>();
}

}  // namespace impl

inline fun::string dirname(fun::string)
{
    return ucm::mock::Sequence::pop<fun::string>();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
template <typename... U>
Result join(U&&... u) noexcept
{
    auto b = ucm::mock::Sequence::pop<bool>();
    if (b) {
        return Result{ucm::mock::Sequence::pop<fun::string>()};
    }
    else {
        return Result{ucm::mock::Sequence::pop<lib::err::Error>()};
    }
}
#pragma GCC diagnostic pop

inline bool is_normal(fun::string const&)
{
    return ucm::mock::Sequence::pop<bool>();
}
inline bool is_relative(fun::string const&)
{
    return ucm::mock::Sequence::pop<bool>();
}
inline bool is_absolute(fun::string const&)
{
    return ucm::mock::Sequence::pop<bool>();
}

inline bool lt(fun::string const&, fun::string const&)
{
    return ucm::mock::Sequence::pop<bool>();
}  ///< 1nd strictly inside 2st
inline bool gt(fun::string const&, fun::string const&)
{
    return ucm::mock::Sequence::pop<bool>();
}  ///< 2nd strictly inside 1st
inline bool leq(fun::string const&, fun::string const&)
{
    return ucm::mock::Sequence::pop<bool>();
}  ///< 1nd same or inside 2st
inline bool geq(fun::string const&, fun::string const&)
{
    return ucm::mock::Sequence::pop<bool>();
}  ///< 2nd same or inside 1st

/// @brief Keep only maximal paths by means of path::geq comparison.
///
/// With "maximal" means a path including another (smaller) path.
/// A side effect is that paths also get sorted lexicographically. This is for
/// efficiency.
inline fun::vector<fun::string> keep_max(fun::vector<fun::string>)
{
    return ucm::mock::Sequence::pop<fun::vector<fun::string>>();
}

/// @brief Remove dots from path without consulting the file system.
/// I.e. not aware of links.
inline Result normalize(const fun::string&) noexcept
{
    auto b = ucm::mock::Sequence::pop<bool>();
    if (b) {
        return Result{ucm::mock::Sequence::pop<fun::string>()};
    }
    else {
        return Result{ucm::mock::Sequence::pop<lib::err::Error>()};
    }
}

/// @brief Check if two files are disjoint
inline bool is_disjoint(fun::string const&, fun::string const&)
{
    return ucm::mock::Sequence::pop<bool>();
}

/// @brief Check if two file lists are disjoint
inline bool
is_disjoint(fun::vector<fun::string> const&, fun::vector<fun::string> const&)
{
    return ucm::mock::Sequence::pop<bool>();
}

}  // namespace fs
}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_FS_PATH_H_
