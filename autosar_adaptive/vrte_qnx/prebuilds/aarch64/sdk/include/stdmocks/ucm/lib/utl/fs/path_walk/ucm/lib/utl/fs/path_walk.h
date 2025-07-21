//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/ppl/fs/path_walk/ucm/lib/ppl/fs/path_walk.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl_fs

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__PATH_WALK_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__PATH_WALK_H_

#include <dirent.h>
#include <sys/stat.h>

#include <functional>

#include "ucm/mock/sequence.h"

#include "ucm/lib/err/error.h"
#include "ucm/lib/utl/fs/root_path.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {
namespace fs {

class PathWalk final : virtual protected ucm::mock::Sequence
{
public:
    constexpr static unsigned f_recursive = 0x01U;
    constexpr static unsigned f_symfollow = 0x02U;
    constexpr static unsigned f_dirreport = 0x04U;
    constexpr static unsigned f_symreport = 0x08U;
    constexpr static unsigned f_filreport = 0x10U;
    constexpr static unsigned f_devreport = 0x04U;
    constexpr static unsigned f_defaults =
        f_recursive | f_dirreport | f_filreport;

    using walk_callback = std::function<err::Error(
            const RootPath& path, const struct stat& st)>;

    explicit PathWalk(RootPath&, std::size_t, unsigned int) noexcept {}

    PathWalk(PathWalk&&)      = default;
    PathWalk(const PathWalk&) = default;

    PathWalk& operator=(PathWalk&&)      = default;
    PathWalk& operator=(const PathWalk&) = default;

    ~PathWalk() = default;

    err::Error walk(walk_callback fn) noexcept
    {
        const RootPath& path = pop<const RootPath&>();
        const struct stat& st = pop<const struct stat&>();
        if(S_ISLNK(st.st_mode)) {
            return err::Error{err::UCMCode::kFailure};
        }
        return fn(path, st);
    }

    err::Error deltree() noexcept
    { return pop<err::Error>(); }
};

}  // namespace fs
}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__PATH_WALK_H_
