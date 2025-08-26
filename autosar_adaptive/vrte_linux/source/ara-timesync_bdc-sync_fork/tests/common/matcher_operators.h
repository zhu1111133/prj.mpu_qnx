
// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      Lib_SynchronizedTimeBaseConsumer_BT.cpp
/// @brief     binary tests - SynchronizedTimeBaseConsumer API
//=============================================================================

#ifndef ARA_TSYNC_MATCHER_OPERATORS_H_
#define ARA_TSYNC_MATCHER_OPERATORS_H_

#include "ara/core/span.h"
#include "ara/core/utility.h"
#include "bosch/vrte/tsync/tsync_ptp_lib_types.h"
#include "internal/TsyncConfigTypes.h"

constexpr bool operator==(const TSync_TimeStampType& v1, const TSync_TimeStampType& v2) {
    return ((v1.timeBaseStatus == v2.timeBaseStatus) && (v1.secondsHi == v2.secondsHi) && (v1.seconds == v2.seconds) &&
            (v1.nanoseconds == v2.nanoseconds));
}

constexpr bool operator!=(const TSync_TimeStampType& v1, const TSync_TimeStampType& v2) {
    return (!(v1 == v2));
}

constexpr bool operator==(const TSync_VirtualLocalTimeType& v1, const TSync_VirtualLocalTimeType& v2) {
    return ((v1.nanosecondsHi == v2.nanosecondsHi) && (v1.nanosecondsLo == v2.nanosecondsLo));
}

constexpr bool operator!=(const TSync_VirtualLocalTimeType& v1, const TSync_VirtualLocalTimeType& v2) {
    return (!(v1 == v2));
}

constexpr bool operator==(const TSync_UserDataType& v1, const TSync_UserDataType& v2) {
    return (v1.userDataLength == v2.userDataLength && v1.userByte0 == v2.userByte0 && v1.userByte1 == v2.userByte1 &&
            v1.userByte2 == v2.userByte2);
}

constexpr bool operator!=(const TSync_UserDataType& v1, const TSync_UserDataType& v2) {
    return (!(v1 == v2));
}

namespace ara {
namespace core {

bool operator==(const ara::core::Span<const ara::core::Byte>& v1, const ara::core::Span<const ara::core::Byte>& v2) {
    return (std::equal(std::begin(v1), std::end(v1), std::begin(v2), std::end(v2)));
}

bool operator!=(const ara::core::Span<const ara::core::Byte>& v1, const ara::core::Span<const ara::core::Byte>& v2) {
    return (!(v1 == v2));
}

}  // namespace core

namespace tsync {
bool operator==(const TsyncConsumerConfig& lhs, const TsyncConsumerConfig& rhs) {
    return ((lhs.isValid == rhs.isValid) &&
        (lhs.followUpTimeoutValue == rhs.followUpTimeoutValue) &&
        (lhs.timeLeapFutureThreshold == rhs.timeLeapFutureThreshold) &&
        (lhs.timeLeapHealingCounter == rhs.timeLeapHealingCounter) &&
        (lhs.timeLeapPastThreshold == rhs.timeLeapPastThreshold));
}

bool operator!=(const TsyncConsumerConfig& lhs, const TsyncConsumerConfig& rhs) {
    return !(lhs == rhs);
}

bool operator==(const TsyncProviderConfig& lhs, const TsyncProviderConfig& rhs) {
    return ((lhs.isValid == rhs.isValid) &&
        (lhs.allowProviderRateCorrection == rhs.allowProviderRateCorrection) &&
        (lhs.immediateResumeTime == rhs.immediateResumeTime) &&
        (lhs.isSystemWideGlobalTimeMaster == rhs.isSystemWideGlobalTimeMaster) &&
        (lhs.isValid == rhs.isValid) &&
        (lhs.numRateCorrectionsPerMeasurementDuration == rhs.numRateCorrectionsPerMeasurementDuration) &&
        (lhs.offsetCorrectionAdaptionInterval == rhs.offsetCorrectionAdaptionInterval) &&
        (lhs.offsetCorrectionJumpThreshold == rhs.offsetCorrectionJumpThreshold) &&
        (lhs.rateDeviationMeasurementDuration == rhs.rateDeviationMeasurementDuration) &&
        (lhs.syncPeriod == rhs.syncPeriod));
}

bool operator!=(const TsyncProviderConfig& lhs, const TsyncProviderConfig& rhs) {
    return !(lhs == rhs);
}

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_MATCHER_OPERATORS_H_
