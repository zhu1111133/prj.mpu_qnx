//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/utl/fs/filesystem.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       hbe1lud
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_FS_FILESYSTEM_H_
#define UCM_AAP_LIBRARY_LIB_UTL_FS_FILESYSTEM_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/utl/fs/root_path.h"

#include <sys/mock_stat.h>
#include "ucm/mock/sequence.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {
namespace fs {

/// @brief Check if path exists on file system.
inline bool exist(fun::string const&)
{
    return ucm::mock::Sequence::pop<bool>();
}

/// @brief Get part of path which exists on file system.
inline fun::string existing_part(fun::string)
{
    return ucm::mock::Sequence::pop<fun::string>();
}

/// @brief Get first part of path which does not exist on file system.
inline fun::string first_non_existing_part(fun::string)
{
    return ucm::mock::Sequence::pop<fun::string>();
}

/// @brief recursive mkdir (mkdir -p)
inline void mkdirp(fun::string, mode_t = S_IRWXU)
{
    return ucm::mock::Sequence::pop<void>();
}

/// @brief recursive file removal (rm -rf)
inline void rmrf(fun::string const&)
{
    return ucm::mock::Sequence::pop<void>();
}

/// @brief move file
/// @pre not re-entrant
inline void move(fun::string const&, fun::string const&)
{
    return ucm::mock::Sequence::pop<void>();
}

void cleanup_path(fun::string& path) noexcept;

inline fun::vector<fun::string> tokenize_path(const fun::string&) noexcept
{
    return ucm::mock::Sequence::pop<fun::vector<fun::string>>();
}

inline lib::err::Error setstat(const fun::string&, struct stat&) noexcept
{
    return ucm::mock::Sequence::pop<lib::err::Error>();
}

inline lib::err::Error
fsclone(const fun::string&, const fun::string&, struct stat&)
{
    return ucm::mock::Sequence::pop<lib::err::Error>();
}

inline lib::err::Error fs_clonedir(const RootPath&, const RootPath&)
{
    return ucm::mock::Sequence::pop<lib::err::Error>();
}

}  // namespace fs
}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_FS_FILESYSTEM_H_
