//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_ARA_DIAG_DIAG_UDS_NRC_ERROR_DOMAIN_H_INCLUDED
#define TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_ARA_DIAG_DIAG_UDS_NRC_ERROR_DOMAIN_H_INCLUDED

#include <ara/core/error_code.h>
#include <ara/core/error_domain.h>
#include <ara/core/exception.h>

#include <array>
#include <cstdint>

namespace ara {

namespace diag {

/**
 * @brief Specifies the types of internal errors that can occur upon calling
 * Offer or ReportMonitorAction.
 *
 * @traceid{SWS_DM_00526}@tracestatus{draft}
 * @uptrace{RS_AP_00119}
 * @uptrace{RS_AP_00125}
 */
enum class DiagUdsNrcErrc : int32_t
{
   kGeneralReject                                          = 0x10, ///< According to ISO.
   kServiceNotSupported                                    = 0x11, ///< According to ISO.
   kSubfunctionNotSupported                                = 0x12, ///< According to ISO.
   kIncorrectMessageLengthOrInvalidFormat                  = 0x13, ///< According to ISO.
   kResponseTooLong                                        = 0x14, ///< According to ISO.
   kBusyRepeatRequest                                      = 0x21, ///< According to ISO.
   kConditionsNotCorrect                                   = 0x22, ///< According to ISO.
   kRequestSequenceError                                   = 0x24, ///< According to ISO.
   kNoResponseFromSubnetComponent                          = 0x25, ///< According to ISO.
   kFailurePreventsExecutionOfRequestedAction              = 0x26, ///< According to ISO.
   kRequestOutOfRange                                      = 0x31, ///< According to ISO.
   kSecurityAccessDenied                                   = 0x33, ///< According to ISO.
   kInvalidKey                                             = 0x35, ///< According to ISO.
   kExceedNumberOfAttempts                                 = 0x36, ///< According to ISO.
   kRequiredTimeDelayNotExpired                            = 0x37, ///< According to ISO.
   kCertificateVerificationFailedInvalidTimePeriod         = 0x50, ///< According to ISO.
   kCertificateVerificationFailedInvalidSignature          = 0x51, ///< According to ISO.
   kCertificateVerificationFailedInvalidChainOfTrust       = 0x52, ///< According to ISO.
   kCertificateVerificationFailedInvalidType               = 0x53, ///< According to ISO.
   kCertificateVerificationFailedInvalidFormat             = 0x54, ///< According to ISO.
   kCertificateVerificationFailedInvalidContent            = 0x55, ///< According to ISO.
   kCertificateVerificationFailedInvalidScope              = 0x56, ///< According to ISO.
   kCertificateVerificationFailedInvalidCertificateRevoked = 0x57, ///< According to ISO.
   kOwnershipVerificationFailed                            = 0x58, ///< According to ISO.
   kChallengeCalculationFailed                             = 0x59, ///< According to ISO.
   kSettingAccessRightsFailed                              = 0x5A, ///< According to ISO.
   kSessionKeyCreationDerivationFailed                     = 0x5B, ///< According to ISO.
   kConfigurationDataUsageFailed                           = 0x5C, ///< According to ISO.
   kDeAuthenticationFailed                                 = 0x5D, ///< According to ISO.
   kUploadDownloadNotAccepted                              = 0x70, ///< According to ISO.
   kTransferDataSuspended                                  = 0x71, ///< According to ISO.
   kGeneralProgrammingFailure                              = 0x72, ///< According to ISO.
   kWrongBlockSequenceCounter                              = 0x73, ///< According to ISO.
   kSubFunctionNotSupportedInActiveSession                 = 0x7E, ///< According to ISO.
   kServiceNotSupportedInActiveSession                     = 0x7F, ///< According to ISO.
   kRpmTooHigh                                             = 0x81, ///< According to ISO.
   kRpmTooLow                                              = 0x82, ///< According to ISO.
   kEngineIsRunning                                        = 0x83, ///< According to ISO.
   kEngineIsNotRunning                                     = 0x84, ///< According to ISO.
   kEngineRunTimeTooLow                                    = 0x85, ///< According to ISO.
   kTemperatureTooHigh                                     = 0x86, ///< According to ISO.
   kTemperatureTooLow                                      = 0x87, ///< According to ISO.
   kVehicleSpeedTooHigh                                    = 0x88, ///< According to ISO.
   kVehicleSpeedTooLow                                     = 0x89, ///< According to ISO.
   kThrottlePedalTooHigh                                   = 0x8A, ///< According to ISO.
   kThrottlePedalTooLow                                    = 0x8B, ///< According to ISO.
   kTransmissionRangeNotInNeutral                          = 0x8C, ///< According to ISO.
   kTransmissionRangeNotInGear                             = 0x8D, ///< According to ISO.
   kBrakeSwitchNotClosed                                   = 0x8F, ///< According to ISO.
   kShifterLeverNotInPark                                  = 0x90, ///< According to ISO.
   kTorqueConverterClutchLocked                            = 0x91, ///< According to ISO.
   kVoltageTooHigh                                         = 0x92, ///< According to ISO.
   kVoltageTooLow                                          = 0x93, ///< According to ISO.
   kResourceTemporarilyNotAvailable                        = 0x94, ///< According to ISO 14229-1 Table A.1.14229-1 Table A.1.
   kNoProcessingNoResponse                                 = 0xFF, ///< Deviating from ISO - no further service processing and no
                                                                   ///< response (silently ignore request message).
};


constexpr static const std::array<std::pair<DiagUdsNrcErrc, const char*>, 55> diagUdsNrcErrMessages {
   { { DiagUdsNrcErrc::kGeneralReject, "kGeneralReject" },
      { DiagUdsNrcErrc::kServiceNotSupported, "kServiceNotSupported" },
      { DiagUdsNrcErrc::kSubfunctionNotSupported, "kSubfunctionNotSupported" },
      { DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat, "kIncorrectMessageLengthOrInvalidFormat" },
      { DiagUdsNrcErrc::kResponseTooLong, "kResponseTooLong" },
      { DiagUdsNrcErrc::kBusyRepeatRequest, "kBusyRepeatRequest" },
      { DiagUdsNrcErrc::kConditionsNotCorrect, "kConditionsNotCorrect" },
      { DiagUdsNrcErrc::kRequestSequenceError, "kRequestSequenceError" },
      { DiagUdsNrcErrc::kNoResponseFromSubnetComponent, "kNoResponseFromSubnetComponent" },
      { DiagUdsNrcErrc::kFailurePreventsExecutionOfRequestedAction, "kFailurePreventsExecutionOfRequestedAction" },
      { DiagUdsNrcErrc::kRequestOutOfRange, "kRequestOutOfRange" },
      { DiagUdsNrcErrc::kSecurityAccessDenied, "kSecurityAccessDenied" },
      { DiagUdsNrcErrc::kInvalidKey, "kInvalidKey" },
      { DiagUdsNrcErrc::kExceedNumberOfAttempts, "kExceedNumberOfAttempts" },
      { DiagUdsNrcErrc::kRequiredTimeDelayNotExpired, "kRequiredTimeDelayNotExpired" },
      { DiagUdsNrcErrc::kCertificateVerificationFailedInvalidTimePeriod, "kCertificateVerificationFailedInvalidTimePeriod" },
      { DiagUdsNrcErrc::kCertificateVerificationFailedInvalidSignature, "kCertificateVerificationFailedInvalidSignature" },
      { DiagUdsNrcErrc::kCertificateVerificationFailedInvalidChainOfTrust, "kCertificateVerificationFailedInvalidChainOfTrust" },
      { DiagUdsNrcErrc::kCertificateVerificationFailedInvalidType, "kCertificateVerificationFailedInvalidType" },
      { DiagUdsNrcErrc::kCertificateVerificationFailedInvalidFormat, "kCertificateVerificationFailedInvalidFormat" },
      { DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent, "kCertificateVerificationFailedInvalidContent" },
      { DiagUdsNrcErrc::kCertificateVerificationFailedInvalidScope, "kCertificateVerificationFailedInvalidScope" },
      { DiagUdsNrcErrc::kCertificateVerificationFailedInvalidCertificateRevoked, "kCertificateVerificationFailedInvalidCertificateRevoked" },
      { DiagUdsNrcErrc::kOwnershipVerificationFailed, "kOwnershipVerificationFailed" },
      { DiagUdsNrcErrc::kChallengeCalculationFailed, "kChallengeCalculationFailed" },
      { DiagUdsNrcErrc::kSettingAccessRightsFailed, "kSettingAccessRightsFailed" },
      { DiagUdsNrcErrc::kSessionKeyCreationDerivationFailed, "kSessionKeyCreationDerivationFailed" },
      { DiagUdsNrcErrc::kConfigurationDataUsageFailed, "kConfigurationDataUsageFailed" },
      { DiagUdsNrcErrc::kDeAuthenticationFailed, "kDeAuthenticationFailed" },
      { DiagUdsNrcErrc::kUploadDownloadNotAccepted, "kUploadDownloadNotAccepted" },
      { DiagUdsNrcErrc::kTransferDataSuspended, "kTransferDataSuspended" },
      { DiagUdsNrcErrc::kGeneralProgrammingFailure, "kGeneralProgrammingFailure" },
      { DiagUdsNrcErrc::kWrongBlockSequenceCounter, "kWrongBlockSequenceCounter" },
      { DiagUdsNrcErrc::kSubFunctionNotSupportedInActiveSession, "kSubFunctionNotSupportedInActiveSession" },
      { DiagUdsNrcErrc::kServiceNotSupportedInActiveSession, "kServiceNotSupportedInActiveSession" },
      { DiagUdsNrcErrc::kRpmTooHigh, "kRpmTooHigh" },
      { DiagUdsNrcErrc::kRpmTooLow, "kRpmTooLow" },
      { DiagUdsNrcErrc::kEngineIsRunning, "kEngineIsRunning" },
      { DiagUdsNrcErrc::kEngineIsNotRunning, "kEngineIsNotRunning" },
      { DiagUdsNrcErrc::kEngineRunTimeTooLow, "kEngineRunTimeTooLow" },
      { DiagUdsNrcErrc::kTemperatureTooHigh, "kTemperatureTooHigh" },
      { DiagUdsNrcErrc::kTemperatureTooLow, "kTemperatureTooLow" },
      { DiagUdsNrcErrc::kVehicleSpeedTooHigh, "kVehicleSpeedTooHigh" },
      { DiagUdsNrcErrc::kVehicleSpeedTooLow, "kVehicleSpeedTooLow" },
      { DiagUdsNrcErrc::kThrottlePedalTooHigh, "kThrottlePedalTooHigh" },
      { DiagUdsNrcErrc::kThrottlePedalTooLow, "kThrottlePedalTooLow" },
      { DiagUdsNrcErrc::kTransmissionRangeNotInNeutral, "kTransmissionRangeNotInNeutral" },
      { DiagUdsNrcErrc::kTransmissionRangeNotInGear, "kTransmissionRangeNotInGear" },
      { DiagUdsNrcErrc::kBrakeSwitchNotClosed, "kBrakeSwitchNotClosed" },
      { DiagUdsNrcErrc::kShifterLeverNotInPark, "kShifterLeverNotInPark" },
      { DiagUdsNrcErrc::kTorqueConverterClutchLocked, "kTorqueConverterClutchLocked" },
      { DiagUdsNrcErrc::kVoltageTooHigh, "kVoltageTooHigh" },
      { DiagUdsNrcErrc::kVoltageTooLow, "kVoltageTooLow" },
      { DiagUdsNrcErrc::kResourceTemporarilyNotAvailable, "kResourceTemporarilyNotAvailable" },
      { DiagUdsNrcErrc::kNoProcessingNoResponse, "kNoProcessingNoResponse" } }
};

/**
 * @brief Exception type thrown by Diag classes.
 *
 * @traceid{SWS_DM_00527}@tracestatus{draft}
 * @uptrace{RS_AP_00119}
 * @uptrace{RS_AP_00132}
 */
class DiagUdsNrcException
   : public ara::core::Exception
{
public:

   /**
    * @brief Construct a new DiagException from an ErrorCode.
    * @param err  the ErrorCode
    *
    * @traceid{SWS_DM_00528}@tracestatus{draft}
    * @uptrace{RS_AP_00119}
    * @uptrace{RS_AP_00132}
    */
   using Exception::Exception;
};

/**
 * @brief Error domain for errors originating from several diagnostic classes.
 *
 * @domainid{0x8000'0000'0000'0411}
 * @traceid{SWS_DM_00529}@tracestatus{draft}
 * @uptrace{RS_AP_00119}
 * @uptrace{RS_AP_00132}
 */
class DiagUdsNrcErrorDomain final
   : public ara::core::ErrorDomain
{
   constexpr static ErrorDomain::IdType kId { 0x8000000000000411 };

public:
   /// @brief Alias for the error code value enumeration
   ///
   /// @traceid{SWS_DM_00530}@tracestatus{draft}
   /// @uptrace{RS_AP_00119}
   /// @uptrace{RS_AP_00132}
   using Errc = DiagUdsNrcErrc;

   /// @brief Alias for the exception base class
   ///
   /// @traceid{SWS_DM_00531}@tracestatus{draft}
   /// @uptrace{RS_AP_00119}
   /// @uptrace{RS_AP_00132}
   using Exception = DiagUdsNrcException;

   /// @brief Default constructor
   ///
   /// @traceid{SWS_DM_00532}@tracestatus{draft}
   /// @uptrace{RS_AP_00119}
   /// @uptrace{RS_AP_00132}
   constexpr DiagUdsNrcErrorDomain() noexcept
      : ErrorDomain( kId )
   {
   };

   /// @brief Return the "shortname" ApApplicationErrorDomain.SN of this error
   /// domain.
   /// @returns "DiagUdsNrc"
   ///
   /// @traceid{SWS_DM_00533}@tracestatus{draft}
   /// @uptrace{RS_AP_00119}
   /// @uptrace{RS_AP_00132}
   const char* Name() const noexcept override
   {
      static constexpr char shortName[] { "DiagUdsNrcErrorDomain" };

      return shortName;
   }

   /// @brief Translate an error code value into a text message.
   /// @param errorCode  the error code value
   /// @returns the text message, never nullptr
   ///
   /// @traceid{SWS_DM_00534}@tracestatus{draft}
   /// @uptrace{RS_AP_00119}
   /// @uptrace{RS_AP_00132}
   const char* Message( ara::core::ErrorDomain::CodeType errorCode ) const noexcept override
   {
      Errc const code { static_cast<Errc>( errorCode ) };

      auto elem { std::find_if( diagUdsNrcErrMessages.begin(), diagUdsNrcErrMessages.end(),
                                [code] (const auto& element)->bool
               {
                  return element.first == code;
               } ) };

      if( elem != diagUdsNrcErrMessages.end() )
      {
         return elem->second;
      }
      else
      {
         static constexpr char errMsg[] { "Unknown error" };

         return errMsg;
      }
   }

   /// @brief Throw the exception type corresponding to the given ErrorCode.
   /// @param errorCode  the ErrorCode instance
   ///
   /// @traceid{SWS_DM_00535}@tracestatus{draft}
   /// @uptrace{RS_AP_00119}
   /// @uptrace{RS_AP_00132}
   // RULECHECKER_comment(1, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
   void ThrowAsException( const ara::core::ErrorCode& errorCode ) const noexcept( false ) override
   {
      ara::core::ThrowOrTerminate<Exception>( errorCode );
      NONCOVERED_BRANCH( UT cannot cover the closing bracket because of the exception thrown above )
   }
};
namespace internal {

constexpr DiagUdsNrcErrorDomain g_DiagUdsNrcErrorDomain {};

}

/**
 * @brief Obtain the reference to the single global DiagUdsNrcErrorDomain
 * instance.
 * @returns reference to the DiagUdsNrcErrorDomain instance
 *
 * @traceid{SWS_DM_00536}@tracestatus{draft}
 * @uptrace{RS_AP_00119}
 * @uptrace{RS_AP_00132}
 */
constexpr const ara::core::ErrorDomain& GetDiagUdsNrcDomain() noexcept
{
   return internal::g_DiagUdsNrcErrorDomain;
}

/**
 * @brief Create a new ErrorCode for DiagUdsNrcErrorDomain with the given
 * support data type and message.
 *
 * @param code  an enumeration value from diag_errc
 * @param data  a vendor-defined supplementary value
 * @returns the new ErrorCode instance
 *
 * @traceid{SWS_DM_00537}@tracestatus{draft}
 * @uptrace{RS_AP_00119}
 * @uptrace{RS_AP_00132}
 */
constexpr ara::core::ErrorCode MakeErrorCode( DiagUdsNrcErrc code, ara::core::ErrorDomain::SupportDataType data ) noexcept
{
   return core::ErrorCode( static_cast<core::ErrorDomain::CodeType>( code ), GetDiagUdsNrcDomain(), data );
}

} //namespace diag

} //namespace ara

#endif // TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_ARA_DIAG_DIAG_UDS_NRC_ERROR_DOMAIN_H_INCLUDED
