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

/// @file         ucm/app/swc/dbfsops.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       hbe1lud
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_swc

#ifndef UCM_AAP_PROCESSING__UCM_APP_SWC__DBFSOPS_H_
#define UCM_AAP_PROCESSING__UCM_APP_SWC__DBFSOPS_H_

#include <stdexcept>
#include <system_error>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/app/core_context.h"
#include "ucm/lib/arc/archive.h"
#include "ucm/lib/cfg/table.h"
#include "ucm/lib/swc/dbfsops.h"
#include "ucm/lib/utl/fs/path.h"
#include "ucm/lib/swc/fs/types.h"

/// @addtogroup bosch_vrte_ucm_app_swc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace swc {

/// @brief Database file system handling implementation.
///

class DBFSOpsImpl final : public ucm::lib::swc::DBFSOps
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, CheckOverwrite_unary);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, CheckOverwrite_binary);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, archive_extract);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, manifest_exist_fail);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, archive_list);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, manifest_option_empty);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, manifest_success);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, transaction_fail);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, transaction_success);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, install_status_pending_true);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, install_next_state_not_added_updated);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, install_curr_not_ok);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, install_curr_version_equal);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, install_next_version_not_equal);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, install_not_next);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, install_success);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, remove_pending_true);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, remove_has_next);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, remove_not_present);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, remove_version_differs);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, remove_present_not_ok);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, remove_success);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, revert_pending);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, revert_not_next);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, revert_remove_version_differs);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, revert_remove_success);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, revert_install_not_added_or_updated);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, revert_install_version_differs);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, revert_install_success);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, check_dependencies_not_next);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, check_dependencies_version_differs);
    FRIEND_TEST(Test_ucm_app_swc_dbfsops, check_dependencies_remove_fail);

    FRIEND_TEST(Test__ucm_app_swc__dbfsops, extract_artefact);
    FRIEND_TEST(Test__ucm_app_swc__dbfsops, move_files);
    FRIEND_TEST(Test__ucm_app_swc__dbfsops, remove_files);
    FRIEND_TEST(Test__ucm_app_swc__dbfsops, backup_root);
    FRIEND_TEST(Test__ucm_app_swc__dbfsops, CheckOverwrite_binary);
    FRIEND_TEST(Test__ucm_app_swc__dbfsops, CheckOverwrite_unary);
#endif
    using DBTr = ucm::lib::swc::db::Transaction;
    using Unit = ucm::lib::swc::DepUnit;

    /// @brief Get Transaction object type.
    /// @return Transaction object type.
    DBTr transaction();

    /// @brief Extract the archive.
    /// @param[in] root path of folder where archive will be extracted.
    /// @param[in] name Archive file name.
    /// @return if the extraction was successfull
    bool archive_extract(ucm::lib::fun::string const& root,
                         ucm::lib::fun::string const& name);

    std::unique_ptr<lib::arc::Archive> archive_;

    const ucm::lib::cfg::Table& config_;

    ucm::lib::utl::fs::Result extract_root() noexcept;

public:
    virtual ~DBFSOpsImpl() = default;

    explicit DBFSOpsImpl(ucm::lib::arc::Service&, const ucm::lib::cfg::Table&);

public:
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
    Result extract_artefact(
        const ucm::lib::fun::string& src_artefact,
        const lib::swc::fs::Path& arc_xtr_root_dir,
        const lib::swc::fs::Path& dst_root_dir,
        lib::arc::Archive::cb_byte_count_t&& cb_byte_count,
        lib::arc::Archive::cb_cancel_t&& cb_cancel) noexcept override;

    /// @brief Move files in the FileTree object to a new destination.
    /// @param[in] src_files A FileTree object containing files to be moved.
    /// @param[in] dst_root A Path object containing location of directory
    ///            where file are to be moved.
    /// @return A DBFSOps::Result object which will contain FileTree object if
    ///         move is successful. If move failed, result object
    ///         will contain an exception.
    Result move_files(const lib::swc::fs::FileTree& src_files,
                      const lib::swc::fs::Path& dst_root) override;

    /// @brief Remove files in the FileTree object.
    /// @param[in] src_files A FileTree object containing files to be removed.
    /// @return A DBFSOps::Result object which will contain FileTree object if
    ///         remove is successful. If move failed, result object
    ///         will contain an exception.
    Result remove_files(const lib::swc::fs::FileTree& src_files) override;

    /// @brief Remove files in the PathList object.
    /// @param[in] src_files A PathList object containing files to be removed.
    /// @return A lib::err::Error object.
    lib::err::Error
    remove_files(const lib::swc::fs::PathList& src_files) override;

    /// @brief Remove a file
    /// @param[in] src_file A Path object containing file to be removed.
    /// @return A lib::err::Error object.
    lib::err::Error remove_file(const lib::swc::fs::Path& src_file) override;

    /// @brief Copy a file
    /// @param[in] src_file A Path object containing file to be copyed.
    /// @return A lib::err::Error object.
    lib::err::Error copy_file(const lib::swc::fs::Path& src_file,
                              const lib::swc::fs::Path& dst_file) override;

    /// @brief Computes the differences between two file trees.
    ///
    /// This function compares the files in the new file tree with those in the old file tree
    /// and returns a list of differences. The differences indicate whether files have been
    /// added, updated, or removed.
    ///
    /// @param[in] new_files A reference to the new file tree.
    /// @param[in] old_files A reference to the old file tree.
    /// @return A FileDiffList object containing the differences between the new and old file trees.
    lib::swc::fs::FileDiffList
    files_diff(const lib::swc::fs::FileTree& new_files,
               const lib::swc::fs::FileTree& old_files) override;

private:
    static ara::core::Result<lib::fun::vector<ucm::lib::fun::string>,
                             lib::err::Error>
    filelist_from_folder(const ucm::lib::fun::string& root);
};

}  // namespace swc
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING__UCM_APP_SWC__DBFSOPS_H_
