// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_INTERNAL_TSYNCACCESMEDIATOR_H_
#define ARA_TSYNC_INTERNAL_TSYNCACCESMEDIATOR_H_

#include <ara/tsync/synchronized_time_base_status.h>

namespace ara {
namespace tsync {

class TsyncAccessMediator {
   public:
    TsyncAccessMediator() = delete;
    static SynchronizedTimeBaseStatus GetSynchronizedTimeBaseStatusInstance() noexcept;
    static void SetSynchronizedTimeBaseStatusCreationTime(SynchronizedTimeBaseStatus& status,
                                                          const Timestamp& creationTime) noexcept;
    static void SetSynchronizedTimeBaseStatusUserData(SynchronizedTimeBaseStatus& status,
                                                      ara::core::Span<const ara::core::Byte> userData) noexcept;
    static void SetSynchronizedTimeBaseStatusLeapJump(SynchronizedTimeBaseStatus& status, LeapJump leapJump) noexcept;
    static void SetSynchronizedTimeBaseStatusSynchronizationStatus(SynchronizedTimeBaseStatus& status,
                                                                   SynchronizationStatus syncStatus) noexcept;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_TSYNCACCESMEDIATOR_H_
