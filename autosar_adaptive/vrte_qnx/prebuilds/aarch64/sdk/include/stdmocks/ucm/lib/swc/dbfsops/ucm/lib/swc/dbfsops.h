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

/// @file         src/ucm/lib/swc/dbfsops.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       hbe1lud
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DBFSOPS_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DBFSOPS_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ara/core/result.h"

#include "ucm/lib/arc/archive.h"
#include "ucm/lib/pkg/mnf/model/manifest.h"
#include "ucm/lib/swc/db/service.h"
#include "ucm/lib/swc/db/types.h"
#include "ucm/lib/swc/types.h"
#include "ucm/lib/swc/fs/file_tree.h"

#include "ucm/mock/sequence.h"

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

class DBFSOps
{
public:
    virtual ~DBFSOps() = default;

    using Result = ::ara::core::Result<swc::fs::FileTree, lib::err::Error>;

    virtual Result
    extract_artefact(const fun::string&, const lib::swc::fs::Path&,
                     const lib::swc::fs::Path&,
                     lib::arc::Archive::cb_byte_count_t&& cb_byte_count,
                     lib::arc::Archive::cb_cancel_t&& cb_cancel) noexcept = 0;

    virtual Result move_files(fs::FileTree const&, fs::Path const&) = 0;

    virtual Result remove_files(fs::FileTree const&) = 0;
    virtual lib::err::Error remove_files(fs::PathList const& src_files) = 0;
    virtual lib::err::Error remove_file(fs::Path const& src_file) = 0;

    virtual lib::err::Error copy_file(fs::Path const& src_file, fs::Path const& dst_file) = 0;
    virtual lib::swc::fs::FileDiffList files_diff(const fs::FileTree& new_files, const fs::FileTree& old_files) = 0;
};

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DBFSOPS_H_
