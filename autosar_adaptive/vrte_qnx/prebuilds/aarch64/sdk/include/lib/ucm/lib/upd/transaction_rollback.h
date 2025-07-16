//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/transaction_rollback.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza (lma1mi)
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_ROLLBACK_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_ROLLBACK_H_

#include <mutex>
#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/app/core_context.h"

#include "ucm/lib/upd/types.h"
#include "ucm/lib/upd/phase.h"
#include "ucm/lib/upd/update_context.h"

#include "ucm/lib/upd/db/status.h"
#include "ucm/lib/swc/fs/file_tree.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class TransactionRollback final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, rollback);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, app_rollback);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, img_rollback);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, dev_rollback);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, app_rollback_install);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, img_rollback_install);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, dev_rollback_install);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, app_rollback_update);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, img_rollback_update);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, dev_rollback_update);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, app_rollback_remove);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, img_rollback_remove);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, dev_rollback_remove);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, pre_rollback_check);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_rollback, cleanup_new_per_uris);
#endif

public:
    explicit TransactionRollback(UpdateContext& context);

    TransactionRollback(TransactionRollback&&)      = delete;
    TransactionRollback(const TransactionRollback&) = delete;

    TransactionRollback& operator=(TransactionRollback&&)      = delete;
    TransactionRollback& operator=(const TransactionRollback&) = delete;

    ~TransactionRollback() = default;

    ara_error_type rollback() noexcept;

private:
    UpdateContext& ucontext_;
    app::CoreContext& ccontext_;
    const pkg::mnf::Manifest& mnf_;
    TargetType target_{};
    std::shared_ptr<Phase> phase_{};

    swc::DBFSOps& fsops_;

    swc::db::Transaction db_trans_;
    db::Status status_;

    fun::string err_msg_{};

    ara_error_type app_rollback() noexcept;
    ara_error_type img_rollback() noexcept;
    ara_error_type dev_rollback() noexcept;

    ara_error_type app_rollback_install() noexcept;
    ara_error_type img_rollback_install() noexcept;
    ara_error_type dev_rollback_install() noexcept;

    ara_error_type app_rollback_update() noexcept;
    ara_error_type img_rollback_update() noexcept;
    ara_error_type dev_rollback_update() noexcept;

    ara_error_type app_rollback_remove() noexcept;
    ara_error_type img_rollback_remove() noexcept;
    ara_error_type dev_rollback_remove() noexcept;

    ara_error_type pre_rollback_check() noexcept;
    ara_error_type cleanup_new_per_uris() noexcept;

    void error_msg(fun::string&& msg) noexcept;
    const fun::string& error_msg() const;
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_ROLLBACK_H_
