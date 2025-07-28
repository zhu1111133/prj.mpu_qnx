// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#include "TsyncAccessMediator.h"

namespace ara {
namespace tsync {

SynchronizedTimeBaseStatus TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance() noexcept {
    return SynchronizedTimeBaseStatus();
}

void TsyncAccessMediator::SetSynchronizedTimeBaseStatusCreationTime(SynchronizedTimeBaseStatus& status,
                                                                    const Timestamp& creationTime) noexcept {
    status.creation_time_ = creationTime;
}

void TsyncAccessMediator::SetSynchronizedTimeBaseStatusUserData(
    SynchronizedTimeBaseStatus& status, ara::core::Span<const ara::core::Byte> userData) noexcept {
    status.user_data_ = userData;
}

void TsyncAccessMediator::SetSynchronizedTimeBaseStatusLeapJump(SynchronizedTimeBaseStatus& status,
                                                                LeapJump leapJump) noexcept {
    status.leap_jump_ = leapJump;
}

void TsyncAccessMediator::SetSynchronizedTimeBaseStatusSynchronizationStatus(
    SynchronizedTimeBaseStatus& status, SynchronizationStatus syncStatus) noexcept {
    status.sync_status_ = syncStatus;
}

}  // namespace tsync
}  // namespace ara
