//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file TsyncConfigTypes.h
//==================================================================================

#ifndef ARA_TSYNC_INTERNAL_TSYNCCONFIGTYPES_H_
#define ARA_TSYNC_INTERNAL_TSYNCCONFIGTYPES_H_

#include <chrono>
#include <cstdint>

namespace ara {
namespace tsync {

// Note:
// Ecu-Config uses the unit seconds for most time values given as a
// floating point value. To accomodate this, milliseconds are used below
// to be able to work with fractions of a second. The actual represenation of
// these values is a int64_t.

struct TsyncConsumerConfig {
    std::chrono::milliseconds followUpTimeoutValue;     // eth ? check manifest
    std::chrono::milliseconds timeLeapFutureThreshold;  // eth ? check manifest
    std::chrono::milliseconds timeLeapPastThreshold;    // eth ? check manifest
    std::uint32_t timeLeapHealingCounter = 0;           // eth ? check manifest
    bool isValid = false;                               // set to true when the config values have been initialized
};

struct TsyncProviderConfig {
    std::chrono::milliseconds offsetCorrectionAdaptionInterval;
    std::chrono::milliseconds offsetCorrectionJumpThreshold;
    std::chrono::milliseconds rateDeviationMeasurementDuration;
    std::chrono::milliseconds immediateResumeTime;  // eth
    std::chrono::milliseconds syncPeriod;           // eth
    std::uint32_t numRateCorrectionsPerMeasurementDuration = 0;
    bool allowProviderRateCorrection = false;
    bool isSystemWideGlobalTimeMaster = false;  // eth
    bool isValid = false;                       // set to true when the config values have been initialized
};

struct TsyncConfig {
    TsyncConsumerConfig consumerConfig;
    TsyncProviderConfig providerConfig;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_TSYNCCONFIGTYPES_H_
