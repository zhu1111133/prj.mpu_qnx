// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <internal/TsyncAccessMediator.h>

namespace ara {
namespace tsync {

SynchronizedTimeBaseStatus TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance() noexcept {
    return SynchronizedTimeBaseStatus();
}

void TsyncAccessMediator::SetSynchronizedTimeBaseStatusCreationTime(SynchronizedTimeBaseStatus& status,
                                                                    const Timestamp& creationTime) noexcept {
    status._creationTime = creationTime;
}

void TsyncAccessMediator::SetSynchronizedTimeBaseStatusUserData(
    SynchronizedTimeBaseStatus& status, ara::core::Span<const ara::core::Byte> userData) noexcept {
    status._userData = userData;
}

void TsyncAccessMediator::SetSynchronizedTimeBaseStatusLeapJump(SynchronizedTimeBaseStatus& status,
                                                                LeapJump leapJump) noexcept {
    status._leapJump = leapJump;
}

void TsyncAccessMediator::SetSynchronizedTimeBaseStatusSynchronizationStatus(
    SynchronizedTimeBaseStatus& status, SynchronizationStatus syncStatus) noexcept {
    status._syncStatus = syncStatus;
}

}  // namespace tsync
}  // namespace ara
