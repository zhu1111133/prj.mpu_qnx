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

/// @file         ucm/lib/upd/transaction_activate.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Maurizio Lanza (lma1mi)
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_ACTIVATE_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_ACTIVATE_H_

#include <mutex>
#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/app/core_context.h"
#include "ucm/lib/err/error.h"

#include "ucm/lib/utl/fs/path.h"
#include "ucm/lib/upd/db/status.h"
#include "ucm/lib/swc/fs/file_tree.h"

#include "ucm/lib/upd/types.h"
#include "ucm/lib/upd/phase.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/lib/upd/transaction_swc.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class TransactionActivate final : TransactionSwC
{
#if defined(UCMS_GTEST_SOURCES)
    friend class Test__ucm_lib_upd__transaction_activate;
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, Ctor);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, activate_install1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, activate1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, activate2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, activate3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, activate4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, activate5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, activate6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, activate7);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, activate8);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, activate9);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, activate10);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate7);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, img_activate1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, img_activate2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, img_activate3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, img_activate4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, img_activate5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, img_activate6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, img_activate7);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, dev_activate1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, dev_activate2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, dev_activate3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, dev_activate4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, dev_activate5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, dev_activate6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, dev_activate7);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_install1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_install2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_install3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_install4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_install5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_install6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_install7);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, img_activate_install1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, img_activate_install2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, img_activate_install3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, img_activate_install4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_remove1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_remove2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_remove3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_remove4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_remove5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_remove6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_remove7);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_remove8);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, app_activate_remove9);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, verify_files1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, verify_files2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, verify_files3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_activate, backup_current_files);
#endif

public:
    explicit TransactionActivate(UpdateContext& context);

    TransactionActivate(TransactionActivate&&)      = delete;
    TransactionActivate(const TransactionActivate&) = delete;

    TransactionActivate& operator=(TransactionActivate&&)      = delete;
    TransactionActivate& operator=(const TransactionActivate&) = delete;

    ~TransactionActivate() = default;

    ara_error_type activate() noexcept;

private:
    UpdateContext& ucontext_;
    app::CoreContext& ccontext_;
    const pkg::mnf::Manifest& mnf_;
    TransInfo trans_info_{};
    std::shared_ptr<Phase> phase_{};

    fun::string err_msg_{};

    ara_error_type app_activate() noexcept;
    ara_error_type img_activate() noexcept;
    ara_error_type dev_activate() noexcept;

    ara_error_type app_activate_install() noexcept;
    ara_error_type activate_install(TargetType target) noexcept;
    ara_error_type img_activate_install() noexcept;
    ara_error_type dev_activate_install() noexcept;

    ara_error_type app_activate_update() noexcept;
    ara_error_type img_activate_update() noexcept;
    ara_error_type dev_activate_update() noexcept;

    ara_error_type app_activate_remove() noexcept;
    ara_error_type img_activate_remove() noexcept;
    ara_error_type dev_activate_remove() noexcept;

    void error_msg(fun::string&& msg) noexcept;
    const fun::string& error_msg() const noexcept;

    err::Error verify_files(const lib::swc::fs::FileTree& ft) noexcept;

    ara_error_type backup_current_files(db::Status::Optional<db::Info>& curr);
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_ACTIVATE_H_
