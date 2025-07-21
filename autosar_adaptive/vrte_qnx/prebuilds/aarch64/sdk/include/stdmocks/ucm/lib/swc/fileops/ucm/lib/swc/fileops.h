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

#include "ucm/mock/sequence.h"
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

inline lib::err::Error move_files(const FRecord&, const FRecord&) noexcept
{
    return ucm::mock::Sequence::pop<lib::err::Error>();
}
inline lib::err::Error remove_files(const FRecord&) noexcept
{
    return ucm::mock::Sequence::pop<lib::err::Error>();
}

/// @brief Create chrooted file record, but don't move files.
/// @pre Must be in non-re-entrant state
inline ResultFRecord chroot(const FRecord&, const fun::string&) noexcept
{
    auto b = ucm::mock::Sequence::pop<bool>();
    if (b) {
        return ResultFRecord{ucm::mock::Sequence::pop<FRecord>()};
    }
    else {
        return ResultFRecord{ucm::mock::Sequence::pop<lib::err::Error>()};
    }
}

/// @brief Create derooted file record, but don't move files.
/// @pre Must be in non-re-entrant state
inline ResultFRecord deroot(const FRecord&) noexcept
{
    auto b = ucm::mock::Sequence::pop<bool>();
    if (b) {
        return ResultFRecord{ucm::mock::Sequence::pop<FRecord>()};
    }
    else {
        return ResultFRecord{ucm::mock::Sequence::pop<lib::err::Error>()};
    }
}

/// @brief Get unit directory
inline fun::string unit_dir(FRecord const&)
{
    return ucm::mock::Sequence::pop<fun::string>();
}

/// @brief Get backup root directory
inline fun::string backup_root(FRecord const&)
{
    return ucm::mock::Sequence::pop<fun::string>();
}

/// @brief Get temporary extraction root directory
inline fun::string extract_root(FRecord const&)
{
    return ucm::mock::Sequence::pop<fun::string>();
}

/// @brief Normalize path list
///
/// Transforms list of paths to a collection of disjoint root dirs
inline ResultStrVec
normalize(const fun::string&, const fun::vector<fun::string>&) noexcept
{
    auto b = ucm::mock::Sequence::pop<bool>();
    if (b) {
        return ResultStrVec{
            ucm::mock::Sequence::pop<fun::vector<fun::string>>()};
    }
    else {
        return ResultStrVec{ucm::mock::Sequence::pop<lib::err::Error>()};
    }
}

inline ResultStrVec join_root(const FRecord&) noexcept
{
    auto b = ucm::mock::Sequence::pop<bool>();
    if (b) {
        return ResultStrVec{
            ucm::mock::Sequence::pop<fun::vector<fun::string>>()};
    }
    else {
        return ResultStrVec{ucm::mock::Sequence::pop<lib::err::Error>()};
    }
}
inline ResultStrVec join_root(const FRecord&, const fun::string&) noexcept
{
    auto b = ucm::mock::Sequence::pop<bool>();
    if (b) {
        return ResultStrVec{
            ucm::mock::Sequence::pop<fun::vector<fun::string>>()};
    }
    else {
        return ResultStrVec{ucm::mock::Sequence::pop<lib::err::Error>()};
    }
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_FILEOPS_H_
