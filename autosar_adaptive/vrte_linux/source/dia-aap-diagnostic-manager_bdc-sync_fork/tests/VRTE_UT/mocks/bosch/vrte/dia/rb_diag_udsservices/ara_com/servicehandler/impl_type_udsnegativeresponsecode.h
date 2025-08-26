#ifndef IMPL_TYPE_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_UDSNEGATIVERESPONSECODE_H
#define IMPL_TYPE_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_UDSNEGATIVERESPONSECODE_H

/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_udsnegativeresponsecode.h
 * \\authors This file was generated with VRTE DataTypes Generator
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace servicehandler {

using UDSNegativeResponseCode = enum class UDSNegativeResponseCode:uint8_t
{
   kPositiveResponse                                       = 0x00U,
   kGeneralReject                                          = 0x10U,
   kServiceNotSupported                                    = 0x11U,
   kSubfunctionNotSupported                                = 0x12U,
   kIncorrectMessageLengthOrInvalidFormat                  = 0x13U,
   kResponseTooLong                                        = 0x14U,
   kBusyRepeatRequest                                      = 0x21U,
   kConditionsNotCorrect                                   = 0x22U,
   kRequestSequenceError                                   = 0x24U,
   kNoResponseFromSubnetComponent                          = 0x25U,
   kFailurePreventsExecutionOfRequestedAction              = 0x26U,
   kRequestOutOfRange                                      = 0x31U,
   kSecurityAccessDenied                                   = 0x33U,
   kAuthenticationRequired                                 = 0x34U,
   kInvalidKey                                             = 0x35U,
   kExceedNumberOfAttempts                                 = 0x36U,
   kRequiredTimeDelayNotExpired                            = 0x37U,
   kCertificateVerificationFailedInvalidTimePeriod         = 0x50U,
   kCertificateVerificationFailedInvalidSignature          = 0x51U,
   kCertificateVerificationFailedInvalidChainOfTrust       = 0x52U,
   kCertificateVerificationFailedInvalidType               = 0x53U,
   kCertificateVerificationFailedInvalidFormat             = 0x54U,
   kCertificateVerificationFailedInvalidContent            = 0x55U,
   kCertificateVerificationFailedInvalidScope              = 0x56U,
   kCertificateVerificationFailedInvalidCertificateRevoked = 0x57U,
   kOwnershipVerificationFailed                            = 0x58U,
   kChallengeCalculationFailed                             = 0x59U,
   kSettingAccessRightsFailed                              = 0x5AU,
   kSessionKeyCreationDerivationFailed                     = 0x5BU,
   kConfigurationDataUsageFailed                           = 0x5CU,
   kDeAuthenticationFailed                                 = 0x5DU,
   kUploadDownloadNotAccepted                              = 0x70U,
   kTransferDataSuspended                                  = 0x71U,
   kGeneralProgrammingFailure                              = 0x72U,
   kWrongBlockSequenceCounter                              = 0x73U,
   kSubFunctionNotSupportedInActiveSession                 = 0x7EU,
   kServiceNotSupportedInActiveSession                     = 0x7FU,
   kRpmTooHigh                                             = 0x81U,
   kRpmTooLow                                              = 0x82U,
   kEngineIsRunning                                        = 0x83U,
   kEngineIsNotRunning                                     = 0x84U,
   kEngineRunTimeTooLow                                    = 0x85U,
   kTemperatureTooHigh                                     = 0x86U,
   kTemperatureTooLow                                      = 0x87U,
   kVehicleSpeedTooHigh                                    = 0x88U,
   kVehicleSpeedTooLow                                     = 0x89U,
   kThrottlePedalTooHigh                                   = 0x8AU,
   kThrottlePedalTooLow                                    = 0x8BU,
   kTransmissionRangeNotInNeutral                          = 0x8CU,
   kTransmissionRangeNotInGear                             = 0x8DU,
   kBrakeSwitchNotClosed                                   = 0x8FU,
   kShifterLeverNotInPark                                  = 0x90U,
   kTorqueConverterClutchLocked                            = 0x91U,
   kVoltageTooHigh                                         = 0x92U,
   kVoltageTooLow                                          = 0x93U,
   kNoProcessingNoResponse                                 = 0xFFU
};

} // namespace servicehandler

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // IMPL_TYPE_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_UDSNEGATIVERESPONSECODE_H
