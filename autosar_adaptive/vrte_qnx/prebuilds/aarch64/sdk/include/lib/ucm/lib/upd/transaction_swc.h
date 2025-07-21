// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/upd/transaction_swc.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_SWC_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_SWC_H_

#include <mutex>
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/app/core_context.h"

#include "ucm/lib/upd/types.h"
#include "ucm/lib/upd/phase.h"
#include "ucm/lib/upd/db/info.h"
#include "ucm/lib/upd/db/status.h"
#include "ucm/lib/upd/update_context.h"

#include "ucm/lib/utl/fs/path.h"
#include "ucm/lib/swc/fs/file_tree.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class TransactionSwC
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, ctor);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, get_deprules);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, swc_extraction_path);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, swc_description);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, artefacts_list);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, swc_backup_root);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, swc_action_log1);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, swc_action_log2);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, swc_action_log3);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, swc_action_log4);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_install_check0);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_install_check1);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_install_check2);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_install_check3);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_install_check4);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_install_check5);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_install_check6);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_install_check7);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_install_check8);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_install_check9);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_install_check10);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_update_check);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_remove_check0);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_remove_check1);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_remove_check2);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_remove_check3);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_remove_check4);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_remove_check5);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_remove_check6);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_remove_check7);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_remove_check8);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_activate_check0);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_activate_check1);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_activate_check2);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_activate_check3);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_activate_check4);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_activate_check5);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_activate_check6);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, pre_activate_check7);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, post_activate_check0);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, post_activate_check1);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, post_activate_check2);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, post_activate_check3);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, post_activate_check4);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, post_activate_check5);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, post_activate_check6);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, post_activate_check7);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, post_activate_check8);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, post_activate_check9);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, app_install_put_files_db1);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, app_install_put_files_db2);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, app_install_put_files_db3);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, app_install_put_files_db4);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, app_install_put_files_db5);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, app_install_put_files_db6);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, keep_files_on_update1);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, keep_files_on_update2);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, keep_files_on_update3);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, keep_files_on_update4);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionSwc, keep_files_on_update5);
#endif

protected:
    using SLocation = fun::source_location;

    explicit TransactionSwC(UpdateContext& context);

    TransactionSwC(TransactionSwC&&)      = delete;
    TransactionSwC(const TransactionSwC&) = delete;

    TransactionSwC& operator=(TransactionSwC&&)      = delete;
    TransactionSwC& operator=(const TransactionSwC&) = delete;

    virtual ~TransactionSwC() = default;

    db::Status& dbstatus() noexcept;
    swc::DBFSOps& dbfsops() noexcept;

    err::Error pre_install_check(const TransInfo& transinfo) noexcept;
    err::Error pre_update_check(const TransInfo& transinfo) noexcept;
    err::Error pre_remove_check() noexcept;

    err::Error post_activate_check() noexcept;
    err::Error pre_activate_check() noexcept;

    err::Error app_install_put_files_db(
        const fun::vector<swc::fs::FileTree>& files) noexcept;

    /// @brief Return a collection of the dependencies rules from the manifest.
    fun::vector<swc::DepRule>
    get_deprules(swc::Relation rel = swc::Relation::kGE) noexcept;

    /// @brief Return the extraction path for a SwC or error.
    static lib::utl::fs::Result
    swc_extraction_path(const TransInfo& info) noexcept;

    /// @Return the backup directory for a SwC
    lib::utl::fs::Result swc_backup_root(const TransInfo& info) noexcept;

    /// @brief Create the SwC description from the manifest fields.
    swc::SwcDes swc_description() const noexcept;

    /// @brief Create a list of pkg::mnf::Artefact objects.
    /// The artefact is selected if its index % mod == 0, the index starting from 1.
    fun::vector<pkg::mnf::Artefact> artefacts_list(std::size_t mod) noexcept;

    std::size_t swc_uncompressed_size() noexcept;

    void swc_action_log(const char* prefix, ActionType atype,
                        const err::Error& error) const noexcept;

    void swc_action_log(const char* prefix, PhaseType ptype,
                        const err::Error& error) const noexcept;

    err::Error keep_files_on_update(swc::fs::FileTree& new_ft,
                                    const swc::fs::FileTree& old_ft);

private:
    UpdateContext& ucontext_;
    app::CoreContext& ccontext_;
    swc::Service& swc_service_;
    swc::Factory& swc_factory_;
    swc::db::Service& swcdb_service_;
    const pkg::mnf::Manifest& manifest_;
    swc::DBFSOps& dbfsops_;
    pkg::mnf::SwCluster swc_cluster_;
    fun::string_view swc_version_;
    swc::db::Transaction db_trans_;
    db::Status db_status_;
};

inline db::Status& TransactionSwC::dbstatus() noexcept
{
    return db_status_;
}

inline swc::DBFSOps& TransactionSwC::dbfsops() noexcept
{
    return dbfsops_;
}

inline std::size_t TransactionSwC::swc_uncompressed_size() noexcept
{
    return manifest_.sw_package().uncompressed_software_cluster_size();
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_SWC_H_
