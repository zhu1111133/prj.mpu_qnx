// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/upd/transaction_stream.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_STREAM_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_STREAM_H_

#include <mutex>
#include "ucm/lib/fun/string.h"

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
#include "ucm/lib/utl/upgrade_lock.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class TransactionStream final  //: public TransactionSwC
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, Ctor);

    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_install_check0);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_install_check1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_install_check2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_install_check3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_install_check4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_install_check5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_install_check6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_install_check7);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_install_check8);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_install_check9);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_update_check0);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_install_check10);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_install_check11);

    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_remove_check0);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_remove_check1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_remove_check2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_remove_check3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_remove_check4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_remove_check5);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_remove_check6);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_remove_check7);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, pre_remove_check8);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, img_install_successful);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                img_install_successful_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                img_install_failure_on_updatesetmax);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                img_install_failure_on_createphase);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                img_install_failure_on_acquire);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                img_install_failure_on_setup);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                img_install_failure_on_startoff);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                img_install_failure_on_artefacts_at);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, dev_install_successful);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, img_update_successful);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, dev_update_successful);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, img_remove_successful);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                img_remove_failure_on_update_setmax);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                img_remove_failure_on_update_setcurr);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                img_remove_failure_on_exception);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, dev_remove_successful);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, install_image_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, install_image_success_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, install_device_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                install_application_failure);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                install_invalid_type_failure);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                install_invalid_type_failure_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                install_pre_install_check_failure);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, update_image_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, update_image_success_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, update_device_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                update_application_failure);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                update_invalid_type_failure);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                update_invalid_type_failure_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                update_pre_install_check_failure);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, remove_image_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, remove_image_success_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, remove_device_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                remove_application_failure);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                remove_invalid_type_failure);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                remove_invalid_type_failure_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                remove_pre_remove_check_failure);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                remove_pre_remove_check_failure_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, start_update);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, start_install);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, start_remove);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, start_failure);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, start_failure_app);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, finish_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, finish_success_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                finish_failure_on_shutdown);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                finish_failure_on_shutdown_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                finish_failure_on_perform);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                finish_failure_on_release);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                finish_failure_on_flush_tokens);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, feed);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, feed_cancel_1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, feed_cancel_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, flush_tokens_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, flush_tokens_success_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                flush_tokens_failure_ppl);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                flush_tokens_failure_block_sz);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                flush_tokens_failure_tok_reply);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, resume_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, restart_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, restart_fail_finish);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, restart_fail_start);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, update_counters_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                update_counters_success_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                update_counters_success_3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                update_counters_success_4);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                update_counters_fail_flush_tok);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                update_counters_fail_sub_ovf);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                update_counters_fail_sub_ovf);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                update_counters_fail_diff);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream,
                update_counters_fail_add_bytes);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, verify_ok);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, verify_error);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, cancel_1);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, cancel_2);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, cancel_3);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_stream, cancel_4);
#endif

public:
    explicit TransactionStream(UpdateContext& context,
                               TransInfo&& trans_info) noexcept;

    TransactionStream(TransactionStream&&)      = delete;
    TransactionStream(const TransactionStream&) = delete;

    TransactionStream& operator=(TransactionStream&&)      = delete;
    TransactionStream& operator=(const TransactionStream&) = delete;

    ~TransactionStream();

    err::Error start() noexcept;
    err::Error feed(const uint8_t* data, size_t size) noexcept;
    err::Error finish() noexcept;
    err::Error restart() noexcept;
    err::Error resume() noexcept;
    err::Error verify() noexcept;

    static std::unique_ptr<TransactionStream>
    make_transaction_stream(UpdateContext& context,
                            TransInfo&& trans_info) noexcept;

    err::Error update_counters(size_t written) noexcept;

    err::Error cancel(bool en) noexcept;

private:
    using Lock = utl::UpgradeLock;

    UpdateContext& ucontext_;
    app::CoreContext& ccontext_;
    const pkg::mnf::Manifest& manifest_;
    const pkg::mnf::ArtefactList artefacts_;
    const std::size_t artefacts_count_;
    TransInfo trans_info_;
    std::shared_ptr<Phase> phase_{};
    std::size_t swc_uncompressed_size_{};
    bool pipeline_started_{};
    size_t tot_wr_bytes_{};
    size_t tot_wr_blks_{};

    bool pre_install_check_done{false};
    bool pre_update_check_done{false};
    bool pre_remove_check_done{false};

    utl::CancelHandler::CancelPair cancel_info_{false, 0};
    mutable utl::UpgradeMutex mutex_{};

    err::Error install() noexcept;
    err::Error update() noexcept;
    err::Error remove() noexcept;

    err::Error finish(Lock& lock) noexcept;

    err::Error img_install() noexcept;
    err::Error dev_install() noexcept;

    err::Error img_update() noexcept;
    err::Error dev_update() noexcept;

    err::Error img_remove() noexcept;
    err::Error dev_remove() noexcept;

    err::Error pre_install_check(const TransInfo& transinfo) noexcept;
    swc::SwcDes swc_description() const noexcept;
    fun::vector<swc::DepRule>
    get_deprules(swc::Relation rel = swc::Relation::kGE) noexcept;
    err::Error pre_update_check(const TransInfo& transinfo) noexcept;
    err::Error pre_remove_check() noexcept;
    err::Error flush_tokens() noexcept;
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_STREAM_H_
