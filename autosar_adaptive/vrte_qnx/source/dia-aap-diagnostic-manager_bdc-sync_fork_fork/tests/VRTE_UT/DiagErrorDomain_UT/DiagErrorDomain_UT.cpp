//! @copyright 2021-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <ara/diag/diag_error_domain.h>
#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::Test;
using ::testing::Matcher;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Eq;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::An;

using namespace ara::diag;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DiagErrorDomain_UT
///    :id: DiagErrorDomain_UT
///    :status: accepted
///
///    Test_equi_class / Test_req_based / Test_boundary - Equivalence Classes, Boundaries and Requirement based of Interfaces with Test Case
///    =====================================================================================================================================
///
///      * DiagException::DiagException( ara::core::ErrorCode err )
///         * Input: err[ara::core::ErrorCode]
///            * Any: testDiagException_constructorcall
///
///         *Test techniques rationale:*
///            * boundary testing methods are not applicable in this case because the constructor does nothing, just calls the parent constructor.
///
///      * DiagOfferException::DiagOfferException( ara::core::ErrorCode err )
///         * Input: err[ara::core::ErrorCode]
///            * Any: testDiagOfferException_constructorcall
///
///         *Test techniques rationale:*
///            * boundary testing methods are not applicable in this case because the constructor does nothing, just calls the parent constructor.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * DiagReportingException::DiagReportingException( ara::core::ErrorCode err )
///         * Input: err[ara::core::ErrorCode]
///            * Any: testDiagReportingException_constructorcall
///
///         *Test techniques rationale:*
///            * boundary testing methods is not applicable in this case because the constructor does nothing, just calls the parent constructor.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * const char* DiagErrorDomain::Name()
///         * Input: -
///            * -: testDiagErrorDomain_Name
///
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the function does not have any parameters.
///
///      * const char* DiagErrorDomain::Message( ara::core::ErrorDomain::CodeType errorCode )
///         * Input: errorCode[ara::core::ErrorDomain::CodeType]
///            * DiagErrc: testDiagErrorDomain_Message
///            * < DiagErrc:
///               * 100U: testDiagErrorDomain_Message
///            * > DiagErrc:
///               * 117U: testDiagErrorDomain_Message
///
///      * DiagErrorDomain::ThrowAsException( const ara::core::ErrorCode& errorCode )
///         * Input: errorCode[ara::core::ErrorCode&]
///            * Any: testDiagErrorDomain_ThrowException
///
///         *Test techniques rationale:*
///            * boundary testing methods is not applicable in this case because the method does not manipulate numeric values.
///
///      * const char* DiagOfferErrorDomain::Name()
///         * Input: -
///            * -: testDiagOfferErrorDomain_Name
///
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the function does not have any parameters.
///
///      * const char* DiagOfferErrorDomain::Message( ara::core::ErrorDomain::CodeType errorCode )
///         * Input: errorCode[ara::core::ErrorDomain::CodeType]
///            * DiagOfferErrc: testDiagOfferErrorDomain_Message
///            * < DiagOfferErrc:
///               * 100U: testDiagOfferErrorDomain_Message
///            * > DiagOfferErrc:
///               * 104U: testDiagOfferErrorDomain_Message
///
///      * DiagOfferErrorDomain::ThrowAsException( const ara::core::ErrorCode& errorCode )
///         * Input: errorCode[ara::core::ErrorCode&]
///            * Any: testDiagOfferErrorDomain_ThrowException
///
///         *Test techniques rationale:*
///            * boundary testing methods is not applicable in this case because the method does not manipulate numeric values.
///
///      * const char* DiagReportingErrorDomain::Name()
///         * Input: -
///            * -: testDiagReportingErrorDomain_Name
///
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the function does not have any parameters.
///
///      * const char* DiagReportingErrorDomain::Message( ara::core::ErrorDomain::CodeType errorCode )
///         * Input: errorCode[ara::core::ErrorDomain::CodeType]
///            * DiagReportingErrc: testDiagReportingErrorDomain_Message
///            * < DiagReportingErrc:
///               * 100U: testDiagReportingErrorDomain_Message
///            * > DiagReportingErrc:
///               * 108U: testDiagReportingErrorDomain_Message
///
///      * DiagReportingErrorDomain::ThrowAsException( const ara::core::ErrorCode& errorCode )
///         * Input: errorCode[ara::core::ErrorCode&]
///            * Any: testDiagReportingErrorDomain_ThrowException
///
///         *Test techniques rationale:*
///            * boundary testing methods is not applicable in this case because the method does not manipulate numeric values.
///
///      * constexpr const ara::core::ErrorDomain& ara::diag::GetDiagDomain()
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the method does not have any parameters, any branches.
///
///      * constexpr ara::core::ErrorCode ara::diag::MakeErrorCode( DiagErrc code, ara::core::ErrorDomain::SupportDataType data )
///         * Input: code[DiagErrc]
///            * Any: testDiagErrc_MakeErrorCode
///         * Input: data[ara::core::ErrorDomain::SupportDataType]
///            * Any: testDiagErrc_MakeErrorCode
///
///         *Test techniques rationale:*
///            * boundary testing method is not applicable in this case because the method does not manipulate numeric values.
///
///      * constexpr ara::core::ErrorCode ara::diag::MakeErrorCode( DiagOfferErrc code, ara::core::ErrorDomain::SupportDataType data )
///         * Input: code[DiagOfferErrc]
///            * Any: testDiagOfferErrc_MakeErrorCode
///         * Input: data[ara::core::ErrorDomain::SupportDataType]
///            * Any: testDiagOfferErrc_MakeErrorCode
///
///         *Test techniques rationale:*
///            * boundary testing method is not applicable in this case because the method does not manipulate numeric values.
///
///      * constexpr ara::core::ErrorCode ara::diag::MakeErrorCode( DiagReportingErrc code, ara::core::ErrorDomain::SupportDataType data )
///         * Input: code[DiagReportingErrc]
///            * Any: testDiagReportingErrc_MakeErrorCode
///         * Input: data[ara::core::ErrorDomain::SupportDataType]
///            * Any: testDiagReportingErrc_MakeErrorCode
///
///         *Test techniques rationale:*
///            * boundary testing method is not applicable in this case because the method does not manipulate numeric values.
///
///@endverbatim

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagErrc_UT::testDiagErrc_values
///     :id: TS_UT_DiagErrc_UT_testDiagErrc_values
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_DM_00514, [[tr_link_pubif_testspec()]]
///
///     Test case to check all the DiagErrc enum values are provided in AUTOSAR specification.
///
///     Test Steps
///     ----------
///
///     1. Validate that all the DiagErrc enum values are as mentioned in SWS
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagErrc_UT, testDiagErrc_values )
{
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 101U ), ara::diag::DiagErrc::kAlreadyOffered );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 102U ), ara::diag::DiagErrc::kConfigurationMismatch );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 103U ), ara::diag::DiagErrc::kDebouncingConfigurationInconsistent );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 104U ), ara::diag::DiagErrc::kReportIgnored );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 105U ), ara::diag::DiagErrc::kInvalidArgument );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 106U ), ara::diag::DiagErrc::kNotOffered );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 107U ), ara::diag::DiagErrc::kGenericError );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 108U ), ara::diag::DiagErrc::kNoSuchDTC );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 109U ), ara::diag::DiagErrc::kBusy );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 110U ), ara::diag::DiagErrc::kFailed );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 111U ), ara::diag::DiagErrc::kMemoryError );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 112U ), ara::diag::DiagErrc::kWrongDtc );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 113U ), ara::diag::DiagErrc::kRejected );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 114U ), ara::diag::DiagErrc::kResetTypeNotSupported );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 115U ), ara::diag::DiagErrc::kRequestFailed );
   EXPECT_EQ( static_cast<ara::diag::DiagErrc>( 116U ), ara::diag::DiagErrc::kCustomResetTypeNotSupported );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagOfferErrc_UT::testDiagOfferErrc_values
///     :id: TS_UT_DiagOfferErrc_UT_testDiagOfferErrc_values
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_DM_00559, SWS_DM_00544, SWS_DM_00545, [[tr_link_pubif_testspec()]]
///
///     Test case to check all the DiagOfferErrc enum values are provided in AUTOSAR specification.
///
///     Test Steps
///     ----------
///
///     1. Validate that all the DiagOfferErrc enum values are as mentioned in SWS
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagOfferErrc_UT, testDiagOfferErrc_values )
{
   EXPECT_EQ( static_cast<ara::diag::DiagOfferErrc>( 101U ), ara::diag::DiagOfferErrc::kAlreadyOffered );
   EXPECT_EQ( static_cast<ara::diag::DiagOfferErrc>( 102U ), ara::diag::DiagOfferErrc::kConfigurationMismatch );
   EXPECT_EQ( static_cast<ara::diag::DiagOfferErrc>( 103U ), ara::diag::DiagOfferErrc::kDebouncingConfigurationInconsistent );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagReportingErrc_UT::testDiagReportingErrc_values
///     :id: TS_UT_DiagReportingErrc_UT_testDiagReportingErrc_values
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_DM_00560, SWS_DM_00544, SWS_DM_00546, [[tr_link_pubif_testspec()]]
///
///     Test case to check all the DiagReportingErrc enum values are provided in AUTOSAR specification.
///
///     Test Steps
///     ----------
///
///     1. Validate that all the DiagReportingErrc enum values are as mentioned in SWS
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagReportingErrc_UT, testDiagReportingErrc_values )
{
   EXPECT_EQ( static_cast<ara::diag::DiagReportingErrc>( 101U ), ara::diag::DiagReportingErrc::kAlreadyOffered );
   EXPECT_EQ( static_cast<ara::diag::DiagReportingErrc>( 102U ), ara::diag::DiagReportingErrc::kConfigurationMismatch );
   EXPECT_EQ( static_cast<ara::diag::DiagReportingErrc>( 103U ), ara::diag::DiagReportingErrc::kDebouncingConfigurationInconsistent );
   EXPECT_EQ( static_cast<ara::diag::DiagReportingErrc>( 104U ), ara::diag::DiagReportingErrc::kReportIgnored );
   EXPECT_EQ( static_cast<ara::diag::DiagReportingErrc>( 105U ), ara::diag::DiagReportingErrc::kInvalidArgument );
   EXPECT_EQ( static_cast<ara::diag::DiagReportingErrc>( 106U ), ara::diag::DiagReportingErrc::kNotOffered );
   EXPECT_EQ( static_cast<ara::diag::DiagReportingErrc>( 107U ), ara::diag::DiagReportingErrc::kGenericError );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagException_UT::testDiagException_constructorcall
///     :id: TS_UT_DiagException_UT_testDiagException_constructorcall
///     :status: accepted
///     :tags: test_req_based, test_equi_class, test_interface
///     :tests: SWS_DM_00515, SWS_DM_00516, [[tr_link_pubif_testspec()]]
///
///     Validate the constructor call of DiagException.
///
///     Test Steps
///     ----------
///
///     1. Validate that Error code is delegated properly to ara::core::Exception class
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagException_UT, testDiagException_constructorcall )
{
   ara::diag::DiagException diagExeceptionObj( ara::diag::DiagErrc::kAlreadyOffered );

   EXPECT_EQ( static_cast<int>( ara::diag::DiagErrc::kAlreadyOffered ), diagExeceptionObj.Error().Value() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagOfferException_UT::testDiagOfferException_constructorcall
///     :id: TS_UT_DiagOfferException_UT_testDiagOfferException_constructorcall
///     :status: accepted
///     :tags: test_equi_class, test_interface
///
///     Validate the constructor call of DiagOfferException.
///
///     Test Steps
///     ----------
///
///     1. Validate that Error code is delegated properly to ara::core::Exception class
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagOfferException_UT, testDiagOfferException_constructorcall )
{
   ara::diag::DiagOfferException diagOfferExceptionObj( ara::diag::DiagErrc::kAlreadyOffered );

   EXPECT_EQ( static_cast<int>( ara::diag::DiagErrc::kAlreadyOffered ), diagOfferExceptionObj.Error().Value() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagReportingException_UT::testDiagReportingException_constructorcall
///     :id: TS_UT_DiagReportingException_UT_testDiagReportingException_constructorcall
///     :status: accepted
///     :tags: test_equi_class, test_interface
///
///     Validate the constructor call of DiagReportingException.
///
///     Test Steps
///     ----------
///
///     1. Validate that Error code is delegated properly to ara::core::Exception class
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagReportingException_UT, testDiagReportingException_constructorcall )
{
   ara::diag::DiagReportingException diagReportingExceptionObj( ara::diag::DiagErrc::kAlreadyOffered );

   EXPECT_EQ( static_cast<int>( ara::diag::DiagErrc::kAlreadyOffered ), diagReportingExceptionObj.Error().Value() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagErrorDomain_UT::testDiagErrorDomain_Name
///     :id: TS_UT_DiagErrorDomain_UT_testDiagErrorDomain_Name
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_DM_00517, SWS_DM_00518, SWS_DM_00519, SWS_DM_00520, SWS_DM_00521, [[tr_link_pubif_testspec()]]
///
///     Validate the DiagErrorDomain ID and Name values
///
///     Test Steps
///     ----------
///
///     1. Validate that DiagErrorDomain ID is 0x8000000000000401 and Name is "DiagErrorDomain"
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagErrorDomain_UT, testDiagErrorDomain_Name )
{
   ara::diag::DiagErrorDomain diagErrorDomainObj;

   EXPECT_EQ( 0x8000000000000401, diagErrorDomainObj.Id() );
   EXPECT_STREQ( "DiagErrorDomain", diagErrorDomainObj.Name() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagErrorDomain_UT::testDiagErrorDomain_Message
///     :id: TS_UT_DiagErrorDomain_UT_testDiagErrorDomain_Message
///     :status: accepted
///     :tags: test_interface, test_equi_class, test_boundary, test_req_based
///     :tests: SWS_DM_00522, [[tr_link_pubif_testspec()]]
///
///     Validate the constructed messages in DiagErrorDomain class with respect to the equivalent Error values.
///
///     Test Steps
///     ----------
///
///     1. Validate that constructed message corresponds to respective error from DiagErrorDomain
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagErrorDomain_UT, testDiagErrorDomain_Message )
{
   ara::diag::DiagErrorDomain diagErrorDomainObj;

   EXPECT_EQ( 0x8000000000000401, diagErrorDomainObj.Id() );
   EXPECT_STREQ( "kNoError", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kNoError ) ) );
   EXPECT_STREQ( "kAlreadyOffered", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kAlreadyOffered ) ) );
   EXPECT_STREQ( "kConfigurationMismatch", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kConfigurationMismatch ) ) );
   EXPECT_STREQ( "kDebouncingConfigurationInconsistent", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kDebouncingConfigurationInconsistent ) ) );
   EXPECT_STREQ( "kReportIgnored", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kReportIgnored ) ) );
   EXPECT_STREQ( "kInvalidArgument", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kInvalidArgument ) ) );
   EXPECT_STREQ( "kNotOffered", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kNotOffered ) ) );
   EXPECT_STREQ( "kGenericError", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kGenericError ) ) );
   EXPECT_STREQ( "kNoSuchDTC", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kNoSuchDTC ) ) );
   EXPECT_STREQ( "kBusy", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kBusy ) ) );
   EXPECT_STREQ( "kFailed", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kFailed ) ) );
   EXPECT_STREQ( "kMemoryError", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kMemoryError ) ) );
   EXPECT_STREQ( "kWrongDtc", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kWrongDtc ) ) );
   EXPECT_STREQ( "kRejected", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kRejected ) ) );
   EXPECT_STREQ( "kResetTypeNotSupported", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kResetTypeNotSupported ) ) );
   EXPECT_STREQ( "kRequestFailed", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kRequestFailed ) ) );
   EXPECT_STREQ( "kCustomResetTypeNotSupported", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagErrc::kCustomResetTypeNotSupported ) ) );
   EXPECT_STREQ( "Argument_not_supported", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( 100U ) ) );
   EXPECT_STREQ( "Argument_not_supported", diagErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( 117U ) ) );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagErrorDomain_UT::testDiagErrorDomain_ThrowException
///     :id: TS_UT_DiagErrorDomain_UT_testDiagErrorDomain_ThrowException
///     :status: accepted
///     :tags: test_equi_class, test_req_based, test_interface
///     :tests: SWS_DM_00523, [[tr_link_pubif_testspec()]]
///
///     Validate functionality of ThrowAsException
///
///     Test Steps
///     ----------
///
///     1. Validate that exception is thrown with respective error code and expected exception i.e ara::diag::DiagErrorDomain::Exception.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagErrorDomain_UT, testDiagErrorDomain_ThrowException )
{
   ara::diag::DiagErrorDomain diagErrorDomainObj;
   ara::core::ErrorCode       errorCodeObj( ara::diag::DiagErrc::kAlreadyOffered );

   EXPECT_EQ( 0x8000000000000401, diagErrorDomainObj.Id() );
   EXPECT_THROW( diagErrorDomainObj.ThrowAsException( errorCodeObj ), ara::diag::DiagErrorDomain::Exception );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagOfferErrorDomain_UT::testDiagOfferErrorDomain_Name
///     :id: TS_UT_DiagOfferErrorDomain_UT_testDiagOfferErrorDomain_Name
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_DM_00989, SWS_DM_00990, SWS_DM_00991, SWS_DM_00992, SWS_DM_00993, [[tr_link_pubif_testspec()]]
///
///     Validate the DiagOfferErrorDomain ID and Name values
///
///     Test Steps
///     ----------
///
///     1. Validate that DiagOfferErrorDomain ID is 0x8000000000000403 and Name is "DiagOfferErrorDomain"
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagOfferErrorDomain_UT, testDiagOfferErrorDomain_Name )
{
   ara::diag::DiagOfferErrorDomain diagOfferErrorDomainObj;

   EXPECT_EQ( 0x8000000000000403, diagOfferErrorDomainObj.Id() );
   EXPECT_STREQ( "DiagOfferErrorDomain", diagOfferErrorDomainObj.Name() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagOfferErrorDomain_UT::testDiagOfferErrorDomain_Message
///     :id: TS_UT_DiagOfferErrorDomain_UT_testDiagOfferErrorDomain_Message
///     :status: accepted
///     :tags: test_interface, test_equi_class, test_boundary, test_req_based
///     :tests: SWS_DM_00994, [[tr_link_pubif_testspec()]]
///
///     Validate the constructed messages in DiagOfferErrorDomain class with respect to the equivalent Error values.
///
///     Test Steps
///     ----------
///
///     1. Validate that constructed message corresponds to respective error from DiagOfferErrorDomain
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagOfferErrorDomain_UT, testDiagOfferErrorDomain_Message )
{
   ara::diag::DiagOfferErrorDomain diagOfferErrorDomainObj;

   EXPECT_EQ( 0x8000000000000403, diagOfferErrorDomainObj.Id() );
   EXPECT_STREQ( "kNoError", diagOfferErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagOfferErrc::kNoError ) ) );
   EXPECT_STREQ( "kAlreadyOffered", diagOfferErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagOfferErrc::kAlreadyOffered ) ) );
   EXPECT_STREQ( "kConfigurationMismatch", diagOfferErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagOfferErrc::kConfigurationMismatch ) ) );
   EXPECT_STREQ( "kDebouncingConfigurationInconsistent", diagOfferErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagOfferErrc::kDebouncingConfigurationInconsistent ) ) );
   EXPECT_STREQ( "Argument_not_supported", diagOfferErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( 100U ) ) );
   EXPECT_STREQ( "Argument_not_supported", diagOfferErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( 104U ) ) );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagOfferErrorDomain_UT::testDiagOfferErrorDomain_ThrowException
///     :id: TS_UT_DiagOfferErrorDomain_UT_testDiagOfferErrorDomain_ThrowException
///     :status: accepted
///     :tags: test_equi_class, test_req_based, test_interface
///     :tests: SWS_DM_00995, [[tr_link_pubif_testspec()]]
///
///     Validate functionality of ThrowAsException
///
///     Test Steps
///     ----------
///
///     1. Validate that exception is thrown with respective error code and expected exception i.e ara::diag::DiagOfferErrorDomain::Exception.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagOfferErrorDomain_UT, testDiagOfferErrorDomain_ThrowException )
{
   ara::diag::DiagOfferErrorDomain diagOfferErrorDomainObj;
   ara::core::ErrorCode            errorCodeObj( ara::diag::DiagErrc::kAlreadyOffered );

   EXPECT_EQ( 0x8000000000000403, diagOfferErrorDomainObj.Id() );
   EXPECT_THROW( diagOfferErrorDomainObj.ThrowAsException( errorCodeObj ), ara::diag::DiagOfferErrorDomain::Exception );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagReportingErrorDomain_UT::testDiagReportingErrorDomain_Name
///     :id: TS_UT_DiagReportingErrorDomain_UT_testDiagReportingErrorDomain_Name
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_DM_00996, SWS_DM_00997, SWS_DM_00998, SWS_DM_00999, SWS_DM_01000, [[tr_link_pubif_testspec()]]
///
///     Validate the DiagReportingErrorDomain ID and Name values
///
///     Test Steps
///     ----------
///
///     1. Validate that -DiagReportingErrorDomain ID is 0x8000000000000402 and Name is "DiagReportingErrorDomain"
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagReportingErrorDomain_UT, testDiagReportingErrorDomain_Name )
{
   ara::diag::DiagReportingErrorDomain diagReportingErrorDomainObj;

   EXPECT_EQ( 0x8000000000000402, diagReportingErrorDomainObj.Id() );
   EXPECT_STREQ( "DiagReportingErrorDomain", diagReportingErrorDomainObj.Name() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagReportingErrorDomain_UT::testDiagReportingErrorDomain_Message
///     :id: TS_UT_DiagReportingErrorDomain_UT_testDiagReportingErrorDomain_Message
///     :status: accepted
///     :tags: test_interface, test_equi_class, test_boundary, test_req_based
///     :tests: SWS_DM_01001, [[tr_link_pubif_testspec()]]
///
///     Validate the constructed messages in DiagReportingErrorDomain class with respect to the equivalent Error values.
///
///     Test Steps
///     ----------
///
///     1. Validate that constructed message corresponds to respective error from DiagReportingErrorDomain
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagReportingErrorDomain_UT, testDiagReportingErrorDomain_Message )
{
   ara::diag::DiagReportingErrorDomain diagReportingErrorDomainObj;

   EXPECT_EQ( 0x8000000000000402, diagReportingErrorDomainObj.Id() );
   EXPECT_STREQ( "kNoError", diagReportingErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagReportingErrc::kNoError ) ) );
   EXPECT_STREQ( "kAlreadyOffered", diagReportingErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagReportingErrc::kAlreadyOffered ) ) );
   EXPECT_STREQ( "kConfigurationMismatch", diagReportingErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagReportingErrc::kConfigurationMismatch ) ) );
   EXPECT_STREQ( "kDebouncingConfigurationInconsistent", diagReportingErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagReportingErrc::kDebouncingConfigurationInconsistent ) ) );
   EXPECT_STREQ( "kReportIgnored", diagReportingErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagReportingErrc::kReportIgnored ) ) );
   EXPECT_STREQ( "kInvalidArgument", diagReportingErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagReportingErrc::kInvalidArgument ) ) );
   EXPECT_STREQ( "kNotOffered", diagReportingErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagReportingErrc::kNotOffered ) ) );
   EXPECT_STREQ( "kGenericError", diagReportingErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( ara::diag::DiagReportingErrc::kGenericError ) ) );

   EXPECT_STREQ( "Argument_not_supported", diagReportingErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( 100U ) ) );
   EXPECT_STREQ( "Argument_not_supported", diagReportingErrorDomainObj.Message( static_cast<ara::core::ErrorDomain::CodeType>( 108U ) ) );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DiagReportingErrorDomain_UT::testDiagReportingErrorDomain_ThrowException
///     :id: TS_UT_DiagReportingErrorDomain_UT_testDiagReportingErrorDomain_ThrowException
///     :status: accepted
///     :tags: test_equi_class, test_req_based, test_interface
///     :tests: SWS_DM_01002, [[tr_link_pubif_testspec()]]
///
///     Validate functionality of ThrowAsException
///
///     Test Steps
///     ----------
///
///     1. Validate that exception is thrown with respective error code and expected exception i.e ara::diag::DiagReportingErrorDomain::Exception.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DiagReportingErrorDomain_UT, testDiagReportingErrorDomain_ThrowException )
{
   ara::diag::DiagReportingErrorDomain diagReportingErrorDomainObj;
   ara::core::ErrorCode                errorCodeObj( ara::diag::DiagErrc::kAlreadyOffered );

   EXPECT_EQ( 0x8000000000000402, diagReportingErrorDomainObj.Id() );
   EXPECT_THROW( diagReportingErrorDomainObj.ThrowAsException( errorCodeObj ), ara::diag::DiagReportingErrorDomain::Exception );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GetDiagDomain_UT::testDiagReportingErrorDomain_GetDiagDomain
///     :id: TS_UT_GetDiagDomain_UT_testDiagReportingErrorDomain_GetDiagDomain
///     :status: accepted
///     :tags: test_req_based, test_interface
///     :tests: SWS_DM_00524, [[tr_link_pubif_testspec()]]
///
///     Validate functionality of GetDiagDomain
///
///     Test Steps
///     ----------
///
///     1. Validate that GetDiagDomain returns respective domain i.e. g_DiagErrorDomain.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( GetDiagDomain_UT, testDiagReportingErrorDomain_GetDiagDomain )
{
   EXPECT_EQ( ara::diag::internal::g_DiagErrorDomain, ara::diag::GetDiagDomain() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MakeErrorCode_UT::testDiagErrc_MakeErrorCode
///     :id: TS_UT_MakeErrorCode_UT_testDiagErrc_MakeErrorCode
///     :status: accepted
///     :tags: test_equi_class, test_req_based, test_interface
///     :tests: SWS_DM_00525, [[tr_link_pubif_testspec()]]
///
///     Validate functionality of MakeErrorCode with codeType DiagErrc
///
///     Test Steps
///     ----------
///
///     1. Validate that object of ara::core::ErrorCode is created with DiagErrorDomain, DiagErrc code type and Data Provided.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( MakeErrorCode_UT, testDiagErrc_MakeErrorCode )
{
   ara::core::ErrorCode errorCode = ara::diag::MakeErrorCode( ara::diag::DiagErrc::kAlreadyOffered, 0x12345678U );

   EXPECT_EQ( ara::diag::internal::g_DiagErrorDomain, errorCode.Domain() );
   EXPECT_EQ( static_cast<std::int32_t>( ara::diag::DiagErrc::kAlreadyOffered ), errorCode.Value() );
   EXPECT_EQ( 0x12345678U, errorCode.SupportData() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MakeErrorCode_UT::testDiagOfferErrc_MakeErrorCode
///     :id: TS_UT_MakeErrorCode_UT_testDiagOfferErrc_MakeErrorCode
///     :status: accepted
///     :tags: test_equi_class, test_req_based, test_interface
///     :tests: SWS_DM_01005, [[tr_link_pubif_testspec()]]
///
///     Validate functionality of MakeErrorCode with codeType DiagOfferErrc
///
///     Test Steps
///     ----------
///
///     1. Validate that object of ara::core::ErrorCode is created with DiagOfferErrorDomain, DiagOfferErrc code type and Data Provided.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( MakeErrorCode_UT, testDiagOfferErrc_MakeErrorCode )
{
   ara::core::ErrorCode errorCode = ara::diag::MakeErrorCode( ara::diag::DiagOfferErrc::kAlreadyOffered, 0x12345678U );

   EXPECT_EQ( ara::diag::internal::g_DiagOfferErrorDomain, errorCode.Domain() );
   EXPECT_EQ( static_cast<std::int32_t>( ara::diag::DiagOfferErrc::kAlreadyOffered ), errorCode.Value() );
   EXPECT_EQ( 0x12345678U, errorCode.SupportData() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MakeErrorCode_UT::testDiagReportingErrc_MakeErrorCode
///     :id: TS_UT_MakeErrorCode_UT_testDiagReportingErrc_MakeErrorCode
///     :status: accepted
///     :tags: test_equi_class, test_req_based, test_interface
///     :tests: SWS_DM_01006, [[tr_link_pubif_testspec()]]
///
///     Validate functionality of MakeErrorCode with codeType DiagReportingErrc
///
///     Test Steps
///     ----------
///
///     1. Validate that object of ara::core::ErrorCode is created with DiagReportingErrorDomain, DiagReportingErrc code type and Data Provided.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( MakeErrorCode_UT, testDiagReportingErrc_MakeErrorCode )
{
   ara::core::ErrorCode errorCode = ara::diag::MakeErrorCode( ara::diag::DiagReportingErrc::kAlreadyOffered, 0x12345678U );

   EXPECT_EQ( ara::diag::internal::g_DiagReportingErrorDomain, errorCode.Domain() );
   EXPECT_EQ( static_cast<std::int32_t>( ara::diag::DiagReportingErrc::kAlreadyOffered ), errorCode.Value() );
   EXPECT_EQ( 0x12345678U, errorCode.SupportData() );
}
