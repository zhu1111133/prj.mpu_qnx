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

/// @file         ucm/lib/upd/transaction_revert.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmBH 2024
/// @author       Maurizio Lanza (lma1mi)
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_REVERT_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_REVERT_H_

#include <mutex>
#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/app/core_context.h"

#include "ucm/lib/err/error.h"
#include "ucm/lib/upd/phase.h"
#include "ucm/lib/upd/update_context.h"

#include "ucm/lib/upd/db/status.h"
#include "ucm/lib/swc/fs/file_tree.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class TransactionRevert final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, revert);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, app_revert);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, img_revert);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, dev_revert);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, app_revert_install);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, img_revert_install);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, dev_revert_install);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, app_revert_update);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, img_revert_update);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, dev_revert_update);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, app_revert_remove);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, img_revert_remove);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, dev_revert_remove);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, pre_revert_check);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_revert, phase_execute);
#endif

public:
    explicit TransactionRevert(UpdateContext& context);

    TransactionRevert(TransactionRevert&&)      = delete;
    TransactionRevert(const TransactionRevert&) = delete;

    TransactionRevert& operator=(TransactionRevert&&)      = delete;
    TransactionRevert& operator=(const TransactionRevert&) = delete;

    ~TransactionRevert() = default;

    ara_error_type revert() noexcept;

private:
    UpdateContext& ucontext_;
    app::CoreContext& ccontext_;
    const pkg::mnf::Manifest& mnf_;
    TargetType target_{};

    swc::DBFSOps& fsops_;

    swc::db::Transaction db_trans_;
    db::Status status_;

    fun::string err_msg_{};

    err::Error phase_execute() noexcept;

    ara_error_type app_revert() noexcept;
    ara_error_type img_revert() noexcept;
    ara_error_type dev_revert() noexcept;

    ara_error_type app_revert_install() noexcept;
    ara_error_type img_revert_install() noexcept;
    ara_error_type dev_revert_install() noexcept;

    ara_error_type app_revert_update() noexcept;
    ara_error_type img_revert_update() noexcept;
    ara_error_type dev_revert_update() noexcept;

    ara_error_type app_revert_remove() noexcept;
    ara_error_type img_revert_remove() noexcept;
    ara_error_type dev_revert_remove() noexcept;

    ara_error_type pre_revert_check() noexcept;

    void error_msg(fun::string&& msg) noexcept;
    const fun::string& error_msg() const noexcept;
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_REVERT_H_
