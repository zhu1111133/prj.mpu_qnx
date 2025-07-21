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
#include <stdexcept>
#include <initializer_list>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {
namespace fs {

using Result = lib::fun::Result<fun::string, lib::err::Error>;

namespace impl {

bool gt(fun::string const& u, fun::string const& v, bool eq);

Result join(const fun::string& u, const fun::string& v) noexcept;
Result join(std::initializer_list<fun::string> arg) noexcept;

}  // namespace impl

fun::string dirname(fun::string arg);

template <typename... U>
Result join(U&&... u) noexcept
{
    return impl::join(
        std::initializer_list<fun::string>{static_cast<U&&>(u)...});
}

bool is_normal(fun::string const& arg);
bool is_relative(fun::string const& arg);
bool is_absolute(fun::string const& arg);

bool lt(fun::string const& u,
        fun::string const& v);  ///< 1nd strictly inside 2st
bool gt(fun::string const& u,
        fun::string const& v);  ///< 2nd strictly inside 1st
bool leq(fun::string const& u,
         fun::string const& v);  ///< 1nd same or inside 2st
bool geq(fun::string const& u,
         fun::string const& v);  ///< 2nd same or inside 1st

/// @brief Keep only maximal paths by means of path::geq comparison.
///
/// With "maximal" means a path including another (smaller) path.
/// A side effect is that paths also get sorted lexicographically. This is for
/// efficiency.
fun::vector<fun::string> keep_max(fun::vector<fun::string> list);

/// @brief Remove dots from path without consulting the file system.
/// I.e. not aware of links.
Result normalize(const fun::string& arg) noexcept;

/// @brief Check if two files are disjoint
bool is_disjoint(fun::string const& u, fun::string const& v);

/// @brief Check if two file lists are disjoint
bool is_disjoint(fun::vector<fun::string> const& u,
                 fun::vector<fun::string> const& v);

}  // namespace fs
}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_FS_PATH_H_
