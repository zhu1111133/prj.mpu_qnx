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

/// @file         ucm/lib/upd/transaction_install.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_INSTALL_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_INSTALL_H_

#include <mutex>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/upd/transaction_swc.h"

#include "ucm/lib/types.h"
#include "ucm/lib/app/core_context.h"

#include "ucm/lib/upd/types.h"
#include "ucm/lib/upd/phase.h"
#include "ucm/lib/upd/update_context.h"

#include "ucm/lib/swc/fs/file_tree.h"
#include "ucm/lib/upd/db/status.h"
#include "ucm/lib/utl/fs/path.h"
#include "ucm/lib/utl/cancel_handler.h"

#include "ucm/lib/fun/string.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class TransactionInstall final : public TransactionSwC
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, Ctor);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, install1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, install2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, install3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, install4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, install5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, install6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, update1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, update2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, update3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, update4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, update5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, update6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, remove1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, remove2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, remove3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, remove4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, remove5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, remove6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, remove6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, remove6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install7);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install7);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install8);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install9);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install10);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install11);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install12);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install13);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install14);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install,
                img_install_curr_item_overflow);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_remove1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_remove2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_remove3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_remove4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_remove_cancel_1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_remove_cancel_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_remove);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, dev_remove);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install_artefact1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install_artefact2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install_artefact3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install_artefact4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install_artefact5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install_artefact6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install_artefact7);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install,
                app_install_artefact_cancel_1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install,
                app_install_artefact_cancel_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install,
                app_install_artefact_cancel_3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install,
                app_install_artefact_cancel_4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install,
                app_install_artefact_cancel_5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install_cancel_1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install_cancel_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install_cancel_3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install_cancel_4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install_cancel_5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, app_install_cancel_6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install_cancel_1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install_cancel_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install_cancel_3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install_cancel_4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install_cancel_5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install_cancel_6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, img_install_cancel_7);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, cancel_1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_install, cancel_2);
#endif

public:
    explicit TransactionInstall(UpdateContext& context, TransInfo&& trans_info);

    TransactionInstall(TransactionInstall&&)      = delete;
    TransactionInstall(const TransactionInstall&) = delete;

    TransactionInstall& operator=(TransactionInstall&&)      = delete;
    TransactionInstall& operator=(const TransactionInstall&) = delete;

    ~TransactionInstall() = default;

    err::Error install() noexcept;
    err::Error update() noexcept;
    err::Error remove() noexcept;

    err::Error cancel(bool en) noexcept;

private:
    UpdateContext& ucontext_;
    app::CoreContext& ccontext_;
    const pkg::mnf::Manifest& manifest_;
    const pkg::mnf::ArtefactList artefacts_;
    const std::size_t artefacts_count_;
    TransInfo trans_info_;
    std::shared_ptr<Phase> phase_{};
    std::size_t swc_uncompressed_size_{};
    utl::CancelHandler::CancelPair cancel_info_{false, 0};

    err::Error app_install() noexcept;
    err::Error img_install() noexcept;
    err::Error dev_install() noexcept;
    err::Error img_install(UpdatePipeline& ppl) noexcept;

    err::Error app_update() noexcept;
    err::Error img_update() noexcept;
    err::Error dev_update() noexcept;

    err::Error app_remove() noexcept;
    err::Error img_remove() noexcept;
    err::Error dev_remove() noexcept;

    err::Error
    app_install_artefact(size_t idx, const lib::pkg::mnf::Artefact& art,
                         fun::vector<swc::fs::FileTree>& ext_files);

    err::Error processing_swp_artefact(bool& wverify, UpdatePipeline& ppl,
                                       upd::Service& service, id_type& aidx,
                                       const lib::pkg::mnf::Artefact& art);
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_INSTALL_H_
