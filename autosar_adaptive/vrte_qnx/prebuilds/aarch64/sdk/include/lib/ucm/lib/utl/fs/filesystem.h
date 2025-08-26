// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/utl/fs/filesystem.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       hbe1lud
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_FS_FILESYSTEM_H_
#define UCM_AAP_LIBRARY_LIB_UTL_FS_FILESYSTEM_H_

#include <unistd.h>
#include <sys/types.h>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/utl/posix_fd.h"
#include "ucm/lib/utl/posix_dir.h"
#include "ucm/lib/utl/fs/path_walk.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {
namespace fs {

/// @brief Check if path exists on file system.
bool exist(fun::string const& arg);

/// @brief Get part of path which exists on file system.
fun::string existing_part(fun::string path);

/// @brief Get first part of path which does not exist on file system.
fun::string first_non_existing_part(fun::string path);

/// @brief recursive mkdir (mkdir -p)
void mkdirp(fun::string path, mode_t mode = static_cast<mode_t>(S_IRWXU));

/// @brief recursive file removal (rm -rf)
void rmrf(fun::string const& path);

/// @brief move file
/// @pre not re-entrant
void move(fun::string const& src, fun::string const& dst);

void cleanup_path(fun::string& path) noexcept;

fun::vector<fun::string> tokenize_path(const fun::string& path) noexcept;

lib::err::Error setstat(const fun::string& dst, struct stat& st) noexcept;

lib::err::Error fsclone(const fun::string& src,
                        const fun::string& dst, struct stat& st);

lib::err::Error fs_clonedir(const RootPath& dst_root,
                            const RootPath& src_root);

//=============================================================================
//
// details exposed for unit tests

namespace impl {

bool str_exist(char const* arg);
char* str_existing_part(char* str, bool next);
fun::string existing_part_helper(fun::string& path, bool next);

class MoveByCopy
{
public:
    fun::string root_{};
    std::size_t offset_{};

    void move(fun::string const& src, fun::string const& dst);

    static lib::err::Error
    callback(const RootPath& dst_root, const RootPath& src_root,
             const struct stat& stbuff) noexcept;
};

}  // namespace impl

//=============================================================================

}  // namespace fs
}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_FS_FILESYSTEM_H_
