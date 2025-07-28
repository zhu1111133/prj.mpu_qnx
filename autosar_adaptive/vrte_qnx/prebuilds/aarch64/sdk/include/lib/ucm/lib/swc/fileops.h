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

/// @file         ucm/lib/swc/fileops.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       hbe1lud
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_FILEOPS_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_FILEOPS_H_

#include <stdexcept>
#include <system_error>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/frecord.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

using ResultStrVec =
    lib::fun::Result<fun::vector<fun::string>, lib::err::Error>;
using ResultFRecord = lib::fun::Result<FRecord, lib::err::Error>;

lib::err::Error move_files(const FRecord& src_, const FRecord& dst_) noexcept;
lib::err::Error remove_files(const FRecord& arg) noexcept;

/// @brief Create chrooted file record, but don't move files.
/// @pre Must be in non-re-entrant state
ResultFRecord chroot(const FRecord& arg, const fun::string& root) noexcept;

/// @brief Create derooted file record, but don't move files.
/// @pre Must be in non-re-entrant state
/// @param[in] arg FRecord object.
ResultFRecord deroot(const FRecord& arg) noexcept;

/// @brief Normalize path list
///
/// Transforms list of paths to a collection of disjoint root dirs
/// @param[in] root_ Root directory path.
/// @param[in] list_ List of files.
ResultStrVec normalize(const fun::string& root_,
                       const fun::vector<fun::string>& list_) noexcept;

/// @brief Get absolute paths of files as part of FRecord
/// @note The FSRoot field which is part of FRecord is considered as the
///       root directory
/// @param[in] arg FRecord object.
ResultStrVec join_root(const FRecord& arg) noexcept;

/// @brief Get absolute paths of files as part of FRecord
/// @param[in] arg FRecord object.
/// @param[in] root Path to the root directory.
ResultStrVec join_root(const FRecord& arg, const fun::string& root) noexcept;

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_FILEOPS_H_
