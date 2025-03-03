//! @copyright 2021-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <ara/diag/diag_uds_nrc_error_domain.h>

#include <gtest/gtest.h>

///@verbatim embed:rst:leading-slashes
///.. test_spec:: diag_uds_nrc_error_domain_UT
///    :id: diag_uds_nrc_error_domain_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * DiagUdsNrcException::DiagUdsNrcException(ara::core::ErrorCode err)
///         * Input: err[ara::core::ErrorCode]
///            * Any: DiagUdsNrcExceptionConstructor
///
///         *Test techniques rationale:*
///            * boundary testing methods is not applicable in this case because the method does not manipulate numeric values.
///
///      * DiagUdsNrcErrorDomain::DiagUdsNrcErrorDomain()
///
///         *Test techniques rationale:*
///            * boundary/equivalence testing methods are not applicable in this case because the constructor does nothing, just calls the parent constructor.
///
///      * const char* DiagUdsNrcErrorDomain::Name()
///
///         *Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * equivalence classes testing is not applicable, method doesn't have any parameters.
///
///      * const char* DiagUdsNrcErrorDomain::Message( ara::core::ErrorDomain::CodeType errorCode )
///         * Input: errorCode[ara::core::ErrorDomain::CodeType]
///            * Valid: DiagUdsNrcErrorDomainMessage
///            * Invalid: DiagUdsNrcErrorDomainMessage
///
///         *Test techniques rationale:*
///            * boundary testing methods is not applicable in this case because the method does not manipulate numeric values.
///
///      * DiagUdsNrcErrorDomain::ThrowAsException( const ara::core::ErrorCode& errorCode )
///         * Input: errorCode[ara::core::ErrorCode&]
///            * Any: DiagUdsNrcErrorDomainThrowAsException
///
///         *Test techniques rationale:*
///            * boundary testing methods is not applicable in this case because the method does not manipulate numeric values.
///
///      * constexpr const ara::core::ErrorDomain& GetDiagUdsNrcDomain()
///
///         *Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * equivalence classes testing is not applicable, method doesn't have any parameters.
///
///      * constexpr ara::core::ErrorCode MakeErrorCode( DiagUdsNrcErrc code, ara::core::ErrorDomain::SupportDataType data=0 )
///         * Input: code[DiagUdsNrcErrc]
///            * Any: MakeErrorCodeCheck
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///@endverbatim

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagUdsNrcErrc_UT::DiagUdsNrcErrcEnums
///     :id: TS_UT_DiagUdsNrcErrc_UT_DiagUdsNrcErrcEnums
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_DM_00526_EXT, [[tr_link_pubif_testspec()]]
///
///     Test that the ara::diag::DiagUdsNrcErrc enum values are as per specification
///
///     Test Steps
///     ----------
///
///     1. Compare the enum members with the value from the requirement
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagUdsNrcErrc_UT, DiagUdsNrcErrcEnums )
{
   using ara::diag::DiagUdsNrcErrc;
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kGeneralReject ), 0x10 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kServiceNotSupported ), 0x11 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kSubfunctionNotSupported ), 0x12 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat ), 0x13 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kResponseTooLong ), 0x14 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kBusyRepeatRequest ), 0x21 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kConditionsNotCorrect ), 0x22 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kRequestSequenceError ), 0x24 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kNoResponseFromSubnetComponent ), 0x25 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kFailurePreventsExecutionOfRequestedAction ), 0x26 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kRequestOutOfRange ), 0x31 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kSecurityAccessDenied ), 0x33 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kInvalidKey ), 0x35 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kExceedNumberOfAttempts ), 0x36 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kRequiredTimeDelayNotExpired ), 0x37 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kCertificateVerificationFailedInvalidTimePeriod ), 0x50 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kCertificateVerificationFailedInvalidSignature ), 0x51 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kCertificateVerificationFailedInvalidChainOfTrust ), 0x52 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kCertificateVerificationFailedInvalidType ), 0x53 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kCertificateVerificationFailedInvalidFormat ), 0x54 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent ), 0x55 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kCertificateVerificationFailedInvalidScope ), 0x56 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kCertificateVerificationFailedInvalidCertificateRevoked ), 0x57 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kOwnershipVerificationFailed ), 0x58 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kChallengeCalculationFailed ), 0x59 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kSettingAccessRightsFailed ), 0x5A );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kSessionKeyCreationDerivationFailed ), 0x5B );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kConfigurationDataUsageFailed ), 0x5C );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kDeAuthenticationFailed ), 0x5D );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kUploadDownloadNotAccepted ), 0x70 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kTransferDataSuspended ), 0x71 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kGeneralProgrammingFailure ), 0x72 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kWrongBlockSequenceCounter ), 0x73 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kSubFunctionNotSupportedInActiveSession ), 0x7E );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kServiceNotSupportedInActiveSession ), 0x7F );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kRpmTooHigh ), 0x81 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kRpmTooLow ), 0x82 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kEngineIsRunning ), 0x83 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kEngineIsNotRunning ), 0x84 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kEngineRunTimeTooLow ), 0x85 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kTemperatureTooHigh ), 0x86 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kTemperatureTooLow ), 0x87 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kVehicleSpeedTooHigh ), 0x88 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kVehicleSpeedTooLow ), 0x89 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kThrottlePedalTooHigh ), 0x8A );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kThrottlePedalTooLow ), 0x8B );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kTransmissionRangeNotInNeutral ), 0x8C );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kTransmissionRangeNotInGear ), 0x8D );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kBrakeSwitchNotClosed ), 0x8F );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kShifterLeverNotInPark ), 0x90 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kTorqueConverterClutchLocked ), 0x91 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kVoltageTooHigh ), 0x92 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kVoltageTooLow ), 0x93 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kResourceTemporarilyNotAvailable ), 0x94 );
   ASSERT_EQ( static_cast<int32_t>( DiagUdsNrcErrc::kNoProcessingNoResponse ), 0xFF );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagUdsNrcException_UT::DiagUdsNrcExceptionConstructor
///     :id: TS_UT_DiagUdsNrcException_UT_DiagUdsNrcExceptionConstructor
///     :status: accepted
///     :tags: test_equi_class, test_interface, test_req_based
///     :tests: SWS_DM_00527, SWS_DM_00528, [[tr_link_pubif_testspec()]]
///
///     Test the ara::diag::DiagUdsNrcException
///
///     Test Steps
///     ----------
///
///     1. Construct object of ara::diag::DiagUdsNrcException passing ErrorCode
///        check if the constructed object holds same error value that was passed
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagUdsNrcException_UT, DiagUdsNrcExceptionConstructor )
{
   ara::core::ErrorCode           err( ara::diag::DiagUdsNrcErrc::kGeneralReject );
   ara::diag::DiagUdsNrcException digException( err );

   ASSERT_EQ( digException.Error().Value(), static_cast<int>( ara::diag::DiagUdsNrcErrc::kGeneralReject ) );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagUdsNrcErrorDomain_UT::DiagUdsNrcErrorDomainConstructor
///     :id: TS_UT_DiagUdsNrcErrorDomain_UT_DiagUdsNrcErrorDomainConstructor
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_DM_00529, SWS_DM_00532, SWS_DM_00544, [[tr_link_pubif_testspec()]]
///
///     Test the ara::diag::DiagUdsNrcErrorDomain constructor
///
///     Test Steps
///     ----------
///
///     1. Construct object of ara::diag::DiagUdsNrcErrorDomain and compare the kId
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagUdsNrcErrorDomain_UT, DiagUdsNrcErrorDomainConstructor )
{
   ara::diag::DiagUdsNrcErrorDomain diagNrcErrDomain;

   ASSERT_EQ( diagNrcErrDomain.Id(), 0x8000000000000411 );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagUdsNrcErrorDomain_UT::DiagUdsNrcErrorDomainName
///     :id: TS_UT_DiagUdsNrcErrorDomain_UT_DiagUdsNrcErrorDomainName
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_DM_00533, [[tr_link_pubif_testspec()]]
///
///     Test the ara::diag::DiagUdsNrcErrorDomain::Name method
///
///     Test Steps
///     ----------
///
///     1. Construct object of ara::diag::DiagUdsNrcErrorDomain and compare the Name
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagUdsNrcErrorDomain_UT, DiagUdsNrcErrorDomainName )
{
   ara::diag::DiagUdsNrcErrorDomain diagNrcErrDomain;

   ASSERT_STREQ( diagNrcErrDomain.Name(), "DiagUdsNrcErrorDomain" );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagUdsNrcErrorDomain_UT::DiagUdsNrcErrorDomainMessage
///     :id: TS_UT_DiagUdsNrcErrorDomain_UT_DiagUdsNrcErrorDomainMessage
///     :status: accepted
///     :tags: test_equi_class, test_interface, test_req_based
///     :tests: SWS_DM_00530, SWS_DM_00534, [[tr_link_pubif_testspec()]]
///
///     Test the ara::diag::DiagUdsNrcErrorDomain::Message method
///
///     Test Steps
///     ----------
///
///     1. Construct object of ara::diag::DiagUdsNrcErrorDomain and comapare the return value of Message method call for all cases
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagUdsNrcErrorDomain_UT, DiagUdsNrcErrorDomainMessage )
{
   ara::diag::DiagUdsNrcErrorDomain diagNrcErrDomain;

   ASSERT_STREQ( diagNrcErrDomain.Message( 0x10 ), "kGeneralReject" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x11 ), "kServiceNotSupported" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x12 ), "kSubfunctionNotSupported" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x13 ), "kIncorrectMessageLengthOrInvalidFormat" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x14 ), "kResponseTooLong" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x21 ), "kBusyRepeatRequest" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x22 ), "kConditionsNotCorrect" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x24 ), "kRequestSequenceError" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x25 ), "kNoResponseFromSubnetComponent" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x26 ), "kFailurePreventsExecutionOfRequestedAction" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x31 ), "kRequestOutOfRange" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x33 ), "kSecurityAccessDenied" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x35 ), "kInvalidKey" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x36 ), "kExceedNumberOfAttempts" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x37 ), "kRequiredTimeDelayNotExpired" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x50 ), "kCertificateVerificationFailedInvalidTimePeriod" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x51 ), "kCertificateVerificationFailedInvalidSignature" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x52 ), "kCertificateVerificationFailedInvalidChainOfTrust" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x53 ), "kCertificateVerificationFailedInvalidType" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x54 ), "kCertificateVerificationFailedInvalidFormat" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x55 ), "kCertificateVerificationFailedInvalidContent" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x56 ), "kCertificateVerificationFailedInvalidScope" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x57 ), "kCertificateVerificationFailedInvalidCertificateRevoked" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x58 ), "kOwnershipVerificationFailed" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x59 ), "kChallengeCalculationFailed" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x5A ), "kSettingAccessRightsFailed" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x5B ), "kSessionKeyCreationDerivationFailed" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x5C ), "kConfigurationDataUsageFailed" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x5D ), "kDeAuthenticationFailed" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x70 ), "kUploadDownloadNotAccepted" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x71 ), "kTransferDataSuspended" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x72 ), "kGeneralProgrammingFailure" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x73 ), "kWrongBlockSequenceCounter" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x7E ), "kSubFunctionNotSupportedInActiveSession" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x7F ), "kServiceNotSupportedInActiveSession" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x81 ), "kRpmTooHigh" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x82 ), "kRpmTooLow" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x83 ), "kEngineIsRunning" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x84 ), "kEngineIsNotRunning" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x85 ), "kEngineRunTimeTooLow" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x86 ), "kTemperatureTooHigh" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x87 ), "kTemperatureTooLow" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x88 ), "kVehicleSpeedTooHigh" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x89 ), "kVehicleSpeedTooLow" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x8A ), "kThrottlePedalTooHigh" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x8B ), "kThrottlePedalTooLow" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x8C ), "kTransmissionRangeNotInNeutral" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x8D ), "kTransmissionRangeNotInGear" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x8F ), "kBrakeSwitchNotClosed" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x90 ), "kShifterLeverNotInPark" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x91 ), "kTorqueConverterClutchLocked" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x92 ), "kVoltageTooHigh" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x93 ), "kVoltageTooLow" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0x94 ), "kResourceTemporarilyNotAvailable" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0xFF ), "kNoProcessingNoResponse" );
   ASSERT_STREQ( diagNrcErrDomain.Message( 0xEA ), "Unknown error" );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagUdsNrcErrorDomain_UT::DiagUdsNrcErrorDomainThrowAsException
///     :id: TS_UT_DiagUdsNrcErrorDomain_UT_DiagUdsNrcErrorDomainThrowAsException
///     :status: accepted
///     :tags: test_equi_class, test_interface, test_req_based
///     :tests: SWS_DM_00531, SWS_DM_00535, [[tr_link_pubif_testspec()]]
///
///     Test the ara::diag::DiagUdsNrcErrorDomain::ThrowAsException method
///
///     Test Steps
///     ----------
///
///     1. Construct object of ara::diag::DiagUdsNrcErrorDomain and check if the ThrowAsException method call throws exception
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagUdsNrcErrorDomain_UT, DiagUdsNrcErrorDomainThrowAsException )
{
   ara::diag::DiagUdsNrcErrorDomain diagNrcErrDomain;
   ara::core::ErrorCode             err( ara::diag::DiagUdsNrcErrc::kGeneralReject );

   EXPECT_THROW( diagNrcErrDomain.ThrowAsException( err ), ara::diag::DiagUdsNrcErrorDomain::Exception );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GetDiagUdsNrcDomain_UT::GetDiagUdsNrcDomainCheck
///     :id: TS_UT_GetDiagUdsNrcDomain_UT_GetDiagUdsNrcDomainCheck
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_DM_00536, [[tr_link_pubif_testspec()]]
///
///     Test the ara::diag::GetDiagUdsNrcDomain method
///
///     Test Steps
///     ----------
///
///     1. Create ErrorCode object and comapre the Domain
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( GetDiagUdsNrcDomain_UT, GetDiagUdsNrcDomainCheck )
{
   ara::core::ErrorCode err( ara::diag::DiagUdsNrcErrc::kGeneralReject );

   ASSERT_EQ( err.Domain(), ara::diag::GetDiagUdsNrcDomain() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MakeErrorCode_UT::MakeErrorCodeCheck
///     :id: TS_UT_MakeErrorCode_UT_MakeErrorCodeCheck
///     :status: accepted
///     :tags: test_equi_class, test_interface, test_req_based
///     :tests: SWS_DM_00537, [[tr_link_pubif_testspec()]]
///
///     Test the ara::diag::MakeErrorCode method
///
///     Test Steps
///     ----------
///
///     1. Call MakeErrorCode and check if The ErrorCode returned with same Value and SupportedData that was passed
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( MakeErrorCode_UT, MakeErrorCodeCheck )
{
   ASSERT_EQ( ara::diag::MakeErrorCode( ara::diag::DiagUdsNrcErrc::kGeneralReject, 0 ).Value(), 0x10 );
   ASSERT_EQ( ara::diag::MakeErrorCode( ara::diag::DiagUdsNrcErrc::kGeneralReject, 0 ).SupportData(), 0 );
}
