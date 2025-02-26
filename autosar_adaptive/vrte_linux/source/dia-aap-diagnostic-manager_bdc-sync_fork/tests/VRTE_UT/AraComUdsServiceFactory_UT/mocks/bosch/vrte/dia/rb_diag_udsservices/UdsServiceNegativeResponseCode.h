/*
 * UdsServiceNegativeResponseCode.h
 *
 *  Created on: 13.07.2020
 *      Author: SOG1WA3
 */

#ifndef LIBS_RB_DIAG_SRC_RBA_DIA_UDSSERVICENEGATIVERESPONSECODE_H_
#define LIBS_RB_DIAG_SRC_RBA_DIA_UDSSERVICENEGATIVERESPONSECODE_H_

#include <cstdint>

namespace bosch {
namespace vrte {
namespace dia {
namespace rb_diag_udsservices {

enum class UdsServiceNegativeResponseCode: uint8_t {
    kPositiveResponse = 0x00U,
    kGeneralReject = 0x10U,
    kServiceNotSupported = 0x11U,
    kSubfunctionNotSupported = 0x12U,
    kIncorrectMessageLengthOrInvalidFormat = 0x13U,
    kResponseTooLong = 0x14U,
    kBusyRepeatRequest = 0x21U,
    kConditionsNotCorrect = 0x22U,
    kRequestSequenceError = 0x24U,
    kNoResponseFromSubnetComponent = 0x25U,
    kFailurePreventsExecutionOfRequestedAction = 0x26U,
    kRequestOutOfRange = 0x31U,
    kSecurityAccessDenied = 0x33U,
    kInvalidKey = 0x35U,
    kExceedNumberOfAttempts = 0x36U,
    kRequiredTimeDelayNotExpired = 0x37U,
    kUploadDownloadNotAccepted = 0x70U,
    kTransferDataSuspended = 0x71U,
    kGeneralProgrammingFailure = 0x72U,
    kWrongBlockSequenceCounter = 0x73U,
    kSubFunctionNotSupportedInActiveSession = 0x7EU,
    kServiceNotSupportedInActiveSession = 0x7FU,
    kRpmTooHigh = 0x81U,
    kRpmTooLow = 0x82U,
    kEngineIsRunning = 0x83U,
    kEngineIsNotRunning = 0x84U,
    kEngineRunTimeTooLow = 0x85U,
    kTemperatureTooHigh = 0x86U,
    kTemperatureTooLow = 0x87U,
    kVehicleSpeedTooHigh = 0x88U,
    kVehicleSpeedTooLow = 0x89U,
    kThrottlePedalTooHigh = 0x8AU,
    kThrottlePedalTooLow = 0x8BU,
    kTransmissionRangeNotInNeutral = 0x8CU,
    kTransmissionRangeNotInGear = 0x8DU,
    kBrakeSwitchNotClosed = 0x8FU,
    kShifterLeverNotInPark = 0x90U,
    kTorqueConverterClutchLocked = 0x91U,
    kVoltageTooHigh = 0x92U,
    kVoltageTooLow = 0x93U,
    kNoProcessingNoResponse = 0xFFU
};

} // namespace rb_diag_udsservices
} // namespace dia
} // namespace vrte
} // namespace bosch

#endif // include protection
