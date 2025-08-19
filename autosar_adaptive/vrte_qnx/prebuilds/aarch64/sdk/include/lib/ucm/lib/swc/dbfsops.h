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
#include "ucm/lib/swc/fs/file_tree.h"
#include "ucm/lib/err/error.h"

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

    /// @brief Extract tar artefact in a directory and copy it to a destination
    ///        directory.
    /// @param[in] src_artefact A string object containing path to a tar artefact.
    /// @param[in] arc_xtr_root_dir A Path object containing location of
    ///            directory where tar extraction is to be done.
    /// @param[in] dst_root_dir A Path object containing location of directory
    ///            where tar extracted files are to be copied.
    /// @param[in] cb_byte_count A callback to get the current number of bytes
    ///            processes during extraction
    /// @return A DBFSOps::Result object which will contain FileTree object if
    ///         extraction is successful. If extraction failed, result object
    ///         will contain an exception.
    virtual Result
    extract_artefact(const fun::string& src_artefact,
                     const lib::swc::fs::Path& arc_xtr_root_dir,
                     const lib::swc::fs::Path& dst_root_dir,
                     lib::arc::Archive::cb_byte_count_t&& cb_byte_count,
                     lib::arc::Archive::cb_cancel_t&& cb_cancel) noexcept = 0;

    /// @brief Move files in the FileTree object to a new destination.
    /// @param[in] src_files A FileTree object containing files to be moved.
    /// @param[in] dst_root A Path object containing location of directory
    ///            where file are to be moved.
    /// @return A DBFSOps::Result object which will contain FileTree object if
    ///         move is successful. If move failed, result object
    ///         will contain an exception.
    virtual Result
    move_files(fs::FileTree const& src_files, fs::Path const& dst_root) = 0;

    /// @brief Remove files in the FileTree object.
    /// @param[in] src_files A FileTree object containing files to be removed.
    /// @return A DBFSOps::Result object which will contain FileTree object if
    ///         remove is successful. If move failed, result object
    ///         will contain an exception.
    virtual Result remove_files(fs::FileTree const& src_files) = 0;

    /// @brief Remove files in the PathList object.
    /// @param[in] src_files A PathList object containing files to be removed.
    /// @return A lib::err::Error object.
    virtual lib::err::Error remove_files(fs::PathList const& src_files) = 0;

    /// @brief Remove a file
    /// @param[in] src_file A Path object containing file to be removed.
    /// @return A lib::err::Error object.
    virtual lib::err::Error remove_file(fs::Path const& src_file) = 0;


    /// @brief Copy a file
    /// @param[in] src_file A Path object containing file to be copyed.
    /// @return A lib::err::Error object.
    virtual lib::err::Error copy_file(fs::Path const& src_file, fs::Path const& dst_file) = 0;

    /// @brief Computes the differences between two file trees.
    ///
    /// This function compares the files in the new file tree with those in the old file tree
    /// and returns a list of differences. The differences indicate whether files have been
    /// added, updated, or removed.
    ///
    /// @param[in] new_files A reference to the new file tree.
    /// @param[in] old_files A reference to the old file tree.
    /// @return A FileDiffList object containing the differences between the new and old file trees.
    virtual lib::swc::fs::FileDiffList files_diff(const fs::FileTree& new_files, const fs::FileTree& old_files) = 0;
};

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DBFSOPS_H_
