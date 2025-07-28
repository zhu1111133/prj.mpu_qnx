//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/transaction_finish.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza (lma1mi)
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_FINISH_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_FINISH_H_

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

class TransactionFinish final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, finish);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, app_finish);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, img_finish);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, dev_finish);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, app_finish_install);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, img_finish_install);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, dev_finish_install);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, app_finish_update);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, img_finish_update);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, dev_finish_update);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, app_finish_remove);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, img_finish_remove);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, dev_finish_remove);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_finish, pre_finish_check);
#endif

public:
    explicit TransactionFinish(UpdateContext& context);

    TransactionFinish(TransactionFinish&&)      = delete;
    TransactionFinish(const TransactionFinish&) = delete;

    TransactionFinish& operator=(TransactionFinish&&)      = delete;
    TransactionFinish& operator=(const TransactionFinish&) = delete;

    ~TransactionFinish() = default;

    ara_error_type finish() noexcept;

    bool file_remove_failed() const noexcept;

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
    bool file_remove_failed_{false};

    ara_error_type app_finish() noexcept;
    ara_error_type img_finish() noexcept;
    ara_error_type dev_finish() noexcept;

    ara_error_type app_finish_install() noexcept;
    ara_error_type img_finish_install() noexcept;
    ara_error_type dev_finish_install() noexcept;

    ara_error_type app_finish_update() noexcept;
    ara_error_type img_finish_update() noexcept;
    ara_error_type dev_finish_update() noexcept;

    ara_error_type app_finish_remove() noexcept;
    ara_error_type img_finish_remove() noexcept;
    ara_error_type dev_finish_remove() noexcept;

    ara_error_type pre_finish_check() noexcept;

    void error_msg(fun::string&& msg) noexcept;
    const fun::string& error_msg() const;
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_FINISH_H_
