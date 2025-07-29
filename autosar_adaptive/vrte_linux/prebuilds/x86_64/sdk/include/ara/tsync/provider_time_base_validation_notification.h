// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
/// @copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file provider_time_base_validation_notification.h
/// @brief A callback interface for validator notification
///
/// @attention Disclaimer - This is currently under development, therefore
/// it should not be used by clients
//==============================================================================

#ifndef ARA_TSYNC_PROVIDER_TIME_BASE_VALIDATION_NOTIFICATION_H_
#define ARA_TSYNC_PROVIDER_TIME_BASE_VALIDATION_NOTIFICATION_H_

#include "ara/tsync/time_validation_measurement_types.h"

namespace ara {
namespace tsync {

/// @brief Callback interface to notify (Validator) Application about the availability of a new data block recorded for
/// the Time Base.
///
/// @traceid{SWS_TS_00419}
class ProviderTimeBaseValidationNotification {
   public:
    /// @brief Destructor
    /// @traceid{SWS_TS_01301}
    virtual ~ProviderTimeBaseValidationNotification() = default;

    /// @brief Provide the recorded data block for the pPelay Responder of the Time Base.
    /// @param[in] measurementData Detailed timing data for the pDelay Responder
    /// @traceid{SWS_TS_00423}
    virtual void SetPdelayResponderData(const PdelayResponderMeasurementType& measurementData) = 0;

    /// @brief Provide the recorded data block for the Time Master of the Time Base.
    /// @param[in] measurementData Detailed data for validation of the Time Master
    /// @traceid{SWS_TS_00421}
    virtual void SetMasterTimingData(const TimeMasterMeasurementType& measurementData) = 0;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_PROVIDER_TIME_BASE_VALIDATION_NOTIFICATION_H_
