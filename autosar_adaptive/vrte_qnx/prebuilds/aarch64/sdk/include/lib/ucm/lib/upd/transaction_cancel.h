// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/upd/transaction_cancel.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_CANCEL_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_CANCEL_H_

#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/app/core_context.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/lib/upd/transaction_state.h"
#include "ucm/lib/upd/transaction_install.h"
#include "ucm/lib/upd/upload_manager.h"
#include "ucm/lib/utl/upgrade_lock.h"
#include "ucm/lib/utl/cancel_handler.h"
#include "ucm/lib/fun/promise.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class TransactionCancel final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__transaction_cancel,
                cancel_processing_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_cancel, cancel_processing_fail);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_cancel,
                cancel_trans_install_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_cancel,
                cancel_trans_install_fail);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_cancel,
                cancel_streaming_invalid_state);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_cancel,
                cancel_streaming_cancel_handler_fails);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_cancel,
                cancel_streaming_mgr_cancel_fails);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_cancel,
                cancel_streaming_on_cancelled_fails);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_cancel,
                cancel_streaming_success);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_cancel,
                set_status_fail_exception);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_cancel,
                cancel_install_future_exception);
    FRIEND_TEST(Test__ucm_lib_upd__transaction_cancel, wait_future);
#endif

public:
    using State           = TransactionState::Type;
    using Lock            = utl::UpgradeLock;
    using TransInstallPtr = std::unique_ptr<TransactionInstall>;

    explicit TransactionCancel(UpdateContext& context) noexcept;

    TransactionCancel(TransactionCancel&&)      = delete;
    TransactionCancel(const TransactionCancel&) = delete;

    TransactionCancel& operator=(TransactionCancel&&)      = delete;
    TransactionCancel& operator=(const TransactionCancel&) = delete;

    ~TransactionCancel();

    /// Enum class representing the possible outcomes of a cancellation operation.
    enum class CancelStatus : uint8_t
    {
        kSuccess, ///< Operation was successfully cancelled.
        kFailure  ///< Operation failed to cancel.
    };

    /// @brief Checks if the current transaction has been cancelled.
    /// @return True if the transaction is cancelled, false otherwise.
    bool is_canceled() const noexcept;

    /// @brief Sets the cancellation status of the current transaction.
    /// @param res The cancellation status to be set.
    void set_status(CancelStatus res) noexcept;

    /// @brief wait future-signal for the current transaction
    /// @param timeout time to wait to execute the operation requested for cancelling
    ara_error_type wait_future(uint32_t sec) noexcept;

    /// @brief Attempts to cancel the installation process of a transaction.
    /// @param trans A unique pointer to the transaction installation object.
    /// @param state The current state of the transaction.
    /// @param lock An upgrade lock to ensure thread safety.
    /// @param on_installed A callback function to be called if the transaction is successfully installed.
    /// @return An error code indicating the result of the cancellation attempt.
    err::Error
    cancel_install(TransInstallPtr& trans, State state, Lock& lock,
                   std::function<err::Error()>&& on_installed) noexcept;

    /// @brief Attempts to cancel the streaming process of a transaction.
    /// @param mgr Reference to the upload manager handling the streaming.
    /// @param state The current state of the transaction.
    /// @param lock An upgrade lock to ensure thread safety.
    /// @param on_cancelled A callback function to be called if the transaction is successfully cancelled.
    /// @return An error code indicating the result of the cancellation attempt.
    err::Error
    cancel_streaming(UploadManager& mgr, State state, Lock& lock,
                     std::function<err::Error()>&& on_cancelled) noexcept;

    /// @brief Cancel phase and reset cancel request
    /// @param trans A unique pointer to the transaction installation object.
    /// @param en set true to cancel phase and false to reset cancellation request currently active.
    /// @return An error code indicating the result of the cancellation attempt.
    err::Error cancel_processing_and_trans_install(TransInstallPtr& trans,
                                                   bool en) noexcept;

private:

    mutable utl::UpgradeMutex mutex_{};
    UpdateContext& ucontext_;

    app::CoreContext& ccontext_;
    lib::fun::promise<CancelStatus> cancel_res_;
    lib::fun::future<CancelStatus> cancel_fut_{};
    utl::CancelHandler::CancelPair cancel_info_;
    lib::utl::CancelHandler cancel_handler_;

    err::Error cancel_processing(bool en);
    err::Error cancel_trans_install(TransInstallPtr& trans, bool en);
};

inline bool TransactionCancel::is_canceled() const noexcept
{
    return cancel_handler_.is_canceled();
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_CANCEL_H_
