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

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/transaction_cancel/ucm/lib/upd/transaction_cancel.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_CANCEL_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_CANCEL_H_

#include <functional>
#include "ucm/lib/err/error.h"
#include "ucm/lib/app/core_context.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/lib/upd/transaction_state.h"
#include "ucm/lib/upd/transaction_install.h"
#include "ucm/lib/upd/upload_manager.h"
#include "ucm/lib/utl/upgrade_lock.h"
#include "ucm/lib/utl/cancel_handler.h"
#include "ucm/lib/fun/promise.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class TransactionCancel final : virtual protected ucm::mock::Sequence
{
public:
    using State           = TransactionState::Type;
    using Lock            = utl::UpgradeLock;
    using TransInstallPtr = std::unique_ptr<TransactionInstall>;

    explicit TransactionCancel(UpdateContext&) noexcept {};

    TransactionCancel(TransactionCancel&&)      = delete;
    TransactionCancel(const TransactionCancel&) = delete;

    TransactionCancel& operator=(TransactionCancel&&)      = delete;
    TransactionCancel& operator=(const TransactionCancel&) = delete;

    ~TransactionCancel() = default;

    enum class CancelStatus : uint8_t
    {
        kSuccess,
        kFailure
    };

    bool is_canceled() const noexcept { return pop<bool>(); };

    void set_status(CancelStatus) noexcept {};

    err::Error
    cancel_processing_and_trans_install(TransInstallPtr&, bool) noexcept
    {
        return pop<err::Error>();
    };

    ara_error_type wait_future(uint32_t) noexcept
    {
        return pop<ara_error_type>();
    };

    err::Error
    cancel_install(TransInstallPtr&, State, Lock&,
                   std::function<err::Error()>&& on_installed) noexcept
    {
        bool run_cb = pop<bool>();
        if (run_cb) {
            return on_installed();
        }
        return pop<err::Error>();
    };

    err::Error
    cancel_streaming(UploadManager&, State, Lock&,
                     std::function<err::Error()>&& on_cancelled) noexcept
    {
        bool run_cb = pop<bool>();
        if (run_cb) {
            return on_cancelled();
        }
        return pop<err::Error>();
    };
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_CANCEL_H_
