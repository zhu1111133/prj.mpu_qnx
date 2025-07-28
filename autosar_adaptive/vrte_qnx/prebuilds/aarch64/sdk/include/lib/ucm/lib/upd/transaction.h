// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/upd/transaction.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_H_

#include <chrono>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/utl/fs/path.h"
#include "ucm/lib/utl/unique_id.h"
#include "ucm/lib/app/core_context.h"
#include "ucm/lib/utl/upgrade_lock.h"
#include "ucm/lib/utl/object_locker.h"
#include "ucm/lib/utl/cancel_handler.h"
#include "ucm/lib/log/class_logger.h"

#include "ucm/lib/upd/types.h"
#include "ucm/lib/upd/db/status.h"
#include "ucm/lib/upd/swpackage.h"
#include "ucm/lib/upd/object_store.h"
#include "ucm/lib/upd/transfer_info.h"
#include "ucm/lib/upd/upload_manager.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/lib/upd/transaction_fsdir.h"
#include "ucm/lib/upd/transaction_state.h"
#include "ucm/lib/upd/transaction_install.h"
#include "ucm/lib/upd/transaction_cancel.h"
#include "ucm/lib/fun/promise.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class Transaction final : public log::ClassLogger
{
#if defined(UCMS_GTEST_SOURCES)
    friend class Test__ucm_lib_upd__Transaction;
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, ctor);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, ctor1);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, dtor);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, exm_fg_verify_ok);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, exm_fg_verify_ok_1);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, exm_fg_verify_ok_2);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, exm_fg_verify_ok_3);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction,
                exm_fg_verify_preactivationfailed_1);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction,
                exm_fg_verify_preactivationfailed_2);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, sec_fg_verify);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, process_tar);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, process_bin_ok);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, process_bin_no_swpkg_bin);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, process_bin_auth_fail);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, process_bin_invalid_manifest);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, process_bin_extraction_err);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, rollback);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, activate);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, install);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, install_cancel);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swc_install);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, finish);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, verify);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swc_checkdeps);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, revert);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, cancel);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, upload_start_nolock);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, upload_start);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, upload_block);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, upload_close);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, transfer_info);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, manifest);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swpackage_except);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_remove);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, progress);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kInvalid);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kIdle);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kUploading);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kUploadReady);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kUploadDone);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kInstalling1);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kInstalling2);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kInstalling3);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kInstalling4);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kInstalling5);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kInstallingStream);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kCanceling);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kInstalled);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kActivating);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kActivated);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kVerifing);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kVerified);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kRollingBack);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kRolledBack);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kCleaning);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, recover_kFinish);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, run_recover);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, restore_object_0);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload1);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload2);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload3);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload4);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload5);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload6);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload7);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload8);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload_object);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload_object1);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload_object2);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload_object3);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload_object4);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, swp_reload_object5);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, log_prefix);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, transaction_mode);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, check_processing_stream_ok);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, check_processing_stream_fail);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, check_batch_transfer_ok);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, check_batch_transfer_fail);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction,
                revert_on_stream_failure_success);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction,
                revert_on_stream_failure_success_2);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction,
                revert_on_stream_failure_failure_on_invalid_id);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction,
                revert_on_stream_failure_failure_on_revert);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, update_state_counters);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, set_max_block_counters);
    FRIEND_TEST(Test__ucm_lib_upd__Transaction, revert_on_stream_failure);
#endif

public:
    using Error             = lib::err::Error;
    using UCMError          = lib::err::UCMCode;
    using ARAError          = lib::err::ARACode;
    using State             = TransactionState::Type;
    using Step              = TransactionState::Step;
    using ara_error_promise = lib::fun::promise<ara_error_type>;
    using ProcessingCounter = UpdateContext::ProcessingCounter;
    using TransferCounter   = UpdateContext::TransferCounter;
    using StreamingCounter  = UpdateContext::StreamingCounter;

    /// @brief Timeout for the transaction to be canceled.
    constexpr static uint32_t cancel_timeout{30U};

    using Lock = utl::UpgradeLock;

    struct Specs
    {
        id_type key_{0U};
        id_type group_{0U};
        timestamp_type created_on_{0, 0};
    };

    struct Args
    {
        Specs specs_{};
        std::unique_ptr<TransactionFsdir> fsdir_{};
        std::unique_ptr<TransactionState> state_{};
    };

    enum class TransactionMode : uint8_t
    {
        kNone,
        kBatch,
        kStream
    };

    enum class ProcessingStage : uint8_t
    {
        kNone,
        kProcessed,
        kInstalled
    };

    explicit Transaction(Args&& args) noexcept;

    Transaction(Transaction&&)      = delete;
    Transaction(Transaction const&) = delete;

    Transaction& operator=(Transaction&&)      = delete;
    Transaction& operator=(Transaction const&) = delete;

    ~Transaction();

    const id_type& key() const noexcept;
    const id_type& group() const noexcept;
    const fun::string& fsroot() const noexcept;
    const timestamp_type& created_on() const noexcept;
    const timestamp_type& updated_on() const noexcept;

    UpdateContext& ucontext() noexcept;

    const UpdateContext& ucontext() const noexcept;

    /// @brief Run recover operations based on the TransactionState.
    Error run_recover() noexcept;

    uint8_t progress() noexcept;

    void touch() noexcept;

    bool need_reset() noexcept;

    State state() const noexcept;
    Step step() const noexcept;
    void state(State state) noexcept;
    void state(State state, Step step) noexcept;
    void step(Step step) noexcept;

    ara_error_type upload_close() noexcept;

    ara_error_type upload_start(const usize_type size) noexcept;

    ara_error_type
    upload_block(const ara_data_type& buff, const usize_type block) noexcept;

    ara_error_type upload_block(const uint8_t* data, const usize_type size,
                                const usize_type block) noexcept;

    ara_error_type verify() noexcept;

    ara_error_type cancel(bool wait_sync = true) noexcept;

    ara_error_type finish();

    err::Error install() noexcept;

    ara_error_type activate() noexcept;

    ara_error_type rollback() noexcept;

    ara_error_type revert();

    ara_error_type swc_checkdeps() noexcept;

    TransferInfo transfer_info() const;

    const pkg::mnf::Manifest& manifest() const noexcept;

    void last_error(const lib::swc::aerror_type& error) noexcept;
    const lib::swc::aerror_type& last_error() const noexcept;

    bool create_hrecord(lib::swc::result_type const resolution,
                        lib::swc::aerror_type const error);

    ProcessingCounter& pcounter() noexcept;

    void autoclean(bool enable);

    TransactionMode transaction_mode() const noexcept;
    void transaction_mode(TransactionMode mode) noexcept;

    bool check_processing_stream() noexcept;
    bool check_batch_transfer() noexcept;

    ara_error_type
    revert_on_stream_failure() noexcept;

    ara_error_type
    revert_on_stream_failure(Lock& lock, const Error& error) noexcept;

private:
    Specs specs_;
    bool autoclean_{false};
    std::unique_ptr<TransactionFsdir> fsdir_{};
    std::unique_ptr<TransactionState> state_{};
    std::uint8_t progress_{0xffU};
    timestamp_type updated_on_{0, 0};

    mutable utl::UpgradeMutex mutex_{};
    mutable utl::UpgradeMutex cancel_mutex_{};

    // To avoid expensive initializations
    UpdateContext ucontext_;
    app::CoreContext& ccontext_;
    UploadManager upload_manager_;
    ara_error_type ara_error_{ara_error_type::Ok};
    std::unique_ptr<SWPackage> swpackage_{};

    std::unique_ptr<TransactionInstall> install_{};
    std::unique_ptr<TransactionCancel> cancel_{};

    std::atomic<TransactionMode> mode_{TransactionMode::kNone};
    ProcessingStage proc_stage_{ProcessingStage::kNone};

private:
    fun::vector<Object>& objects() noexcept;
    Object& last_object() noexcept;
    ObjectStore& object_store() noexcept;

    ara_error_type ara_error(const ara_error_type&) noexcept;

    err::Error swc_install() noexcept;
    ara_error_type swc_activate() noexcept;
    ara_error_type swc_rollback() noexcept;
    ara_error_type swc_revert() noexcept;
    ara_error_type swc_check_deps() noexcept;

    ara_error_type exm_fg_verify() noexcept;
    ara_error_type sec_fg_verify() noexcept;

    ara_error_type process_bin() noexcept;
    ara_error_type swpackage_bin() noexcept;

    ara_error_type revert(Lock& lock);
    ara_error_type revert_on_cancel() noexcept;

    ara_error_type manifest_process(const fun::string& mfile) noexcept;

    ara_error_type
    object_create(const usize_type bytes, const Object::Method method) noexcept;

    lib::err::Error restore_object_0() noexcept;

    ara_error_type upload_start_nolock(const usize_type size) noexcept;

    lib::utl::fs::Result extraction_path() noexcept;

    bool is_canceled();

    std::pair<ara_error_type, bool> finish_nolock();
    err::Error install_perform(Lock& lock) noexcept;
    ara_error_type rollback_nolock() noexcept;

    Error swp_reload(bool extract) noexcept;
    Error swp_reload_object() noexcept;
    ara_error_type swp_remove(bool remove_root) noexcept;

    Error recover_kInvalid() noexcept;
    Error recover_kIdle() noexcept;
    Error recover_kUploading() noexcept;
    Error recover_kUploadReady() noexcept;
    Error recover_kUploadDone() noexcept;
    Error recover_kInstalling() noexcept;
    Error recover_kStreaming() noexcept;
    Error recover_kCanceling() noexcept;
    Error recover_kInstalled() noexcept;
    Error recover_kActivating() noexcept;
    Error recover_kActivated() noexcept;
    Error recover_kVerifing() noexcept;
    Error recover_kVerified() noexcept;
    Error recover_kRollingBack() noexcept;
    Error recover_kRolledBack() noexcept;
    Error recover_kCleaning() noexcept;
    Error recover_kFinish() noexcept;

    //    bool discard_on_counters(State cstate) noexcept;

    static fun::string mk_logname(const Specs& specs) noexcept;

    lib::err::Error update_state_counters() noexcept;

    bool set_max_block_counters(size_t max_blocks) noexcept;
};

inline const id_type& Transaction::key() const noexcept
{
    return specs_.key_;
}

inline const id_type& Transaction::group() const noexcept
{
    return specs_.group_;
}

inline const fun::string& Transaction::fsroot() const noexcept
{
    return fsdir_->root();
}

inline const timestamp_type& Transaction::created_on() const noexcept
{
    return specs_.created_on_;
}

inline const timestamp_type& Transaction::updated_on() const noexcept
{
    return updated_on_;
}

inline UpdateContext& Transaction::ucontext() noexcept
{
    return ucontext_;
}

inline const UpdateContext& Transaction::ucontext() const noexcept
{
    return ucontext_;
}

inline fun::vector<Object>& Transaction::objects() noexcept
{
    return object_store().objects();
}

inline ObjectStore& Transaction::object_store() noexcept
{
    return ucontext_.object_store();
}

inline Object& Transaction::last_object() noexcept
{
    return object_store().objects().back();
}

inline Transaction::TransactionMode
Transaction::transaction_mode() const noexcept
{
    return mode_.load();
}

inline ara_error_type
Transaction::ara_error(const ara_error_type& value) noexcept
{
    ara_error_ = value;
    return ara_error_;
}

inline void Transaction::last_error(const lib::swc::aerror_type& error) noexcept
{
    touch();
    ucontext_.last_error(error);
}

inline const lib::swc::aerror_type& Transaction::last_error() const noexcept
{
    return ucontext_.last_error();
}

inline Transaction::ProcessingCounter& Transaction::pcounter() noexcept
{
    touch();
    return ucontext_.processingcounter();
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_H_
