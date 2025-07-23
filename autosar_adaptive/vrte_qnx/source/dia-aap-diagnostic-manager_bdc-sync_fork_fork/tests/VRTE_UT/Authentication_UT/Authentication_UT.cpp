//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "ara/diag/authentication.h"

#include <memory>
#include <tuple>

#include <ara/core/future.h>
#include <ara/core/span.h>
#include <ara/core/utility.h>
#include <ara/diag/cancellation_handler.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/diag/internal/AraUdsServiceHandler.h>
#include <ara/diag/meta_info.h>

#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactoryMock.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeletonMock.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>


using ::testing::_;
using ::testing::Test;

using bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType;

using namespace bosch::vrte::dia::rb_diag_udsservices;
using ara::core::Byte;
using ara::core::Vector;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT
///    :id: Authentication_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * Authentication::Impl::Impl( const ara::core::InstanceSpecifier& f_araDiagInstanceSpecifier, Authentication* f_interfaceObj )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameters, it just initializes some members and calls other external methods,
///              therefore equivalence classes/boundary test technique could not be applied
///
///      * Authentication::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameter, it just passes it to other external methods,
///              therefore equivalence classes/boundary test technique could not be applied
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * Authentication::Impl::implOffer()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls other external methods, therefore equivalence classes/boundary
///              test technique could not be applied.
///
///      * Authentication::Impl::implStopOffer()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls other external methods, therefore equivalence classes/boundary
///              test technique could not be applied.
///
///      * ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::implProcess( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType, ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo, ara::diag::CancellationHandler f_cancellationHandler )
///         * Input: f_requestType[bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType]
///            * Authentication: VerifyCertificateUnidirectional_emptyChallenge_positiveResponse
///            * Invalid: Authentication_implProcess_InvalidRequestType
///         * Input: f_requestData.size()[size_t]
///            * [0..AUTHENTICATION_MSG_MIN_LENGTH - 1]
///               * 0: Authentication_implProcess_EmptyRequestData
///               * AUTHENTICATION_MSG_MIN_LENGTH - 1: Authentication_implProcess_RequestDataTooSmall
///            * [AUTHENTICATION_MSG_MIN_LENGTH..SIZE_MAX]
///               * AUTHENTICATION_MSG_MIN_LENGTH + 11: VerifyOwnership_positiveResponse
///         * Input: f_requestData[AUTHENTICATION_SUBFUNCTION_OFFSET]
///            * VERIFY_CERTIFICATE_UNIDIRECTIONAL: VerifyCertificateUnidirectional_positiveResponse
///            * VERIFY_CERTIFICATE_BIDIRECTIONAL: VerifyCertificateBidirectional_positiveResponse
///            * PROOF_OF_OWNERSHIP: VerifyOwnership_positiveResponse
///            * TRANSMIT_CERTIFICATE: transmitCertificate_positiveResponse
///            * Invalid: Authentication_implProcess_invalidSubfunction
///         * Input: f_metaInfo[const ara::diag::MetaInfo&]
///            * Any: VerifyOwnership_positiveResponse
///         * Input: f_cancellationHandler[ara::diag::CancellationHandler]
///            * Any: transmitCertificate_positiveResponse
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::onVerifyCertificateUnidirectionalResultReady( ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> f_authentificationOutputFuture )
///         * Input: f_authentificationOutputFuture[ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>>]
///            * HasValue: VerifyCertificateUnidirectional_positiveResponse
///            * HasError: VerifyCertificateUnidirectional_applicationError
///         * Input: challengeServer[ara::core::Span<ara::core::Byte>]
///            * ValidSize: VerifyCertificateUnidirectional_positiveResponse
///            * Empty: VerifyCertificateUnidirectional_noChallengeServer
///            * InvalidSize: VerifyCertificateUnidirectional_challengeServerInvalidSize
///         * Input: ephemeralPublicKeyServer[ara::core::Span<ara::core::Byte>]
///            * Valid: VerifyCertificateUnidirectional_positiveResponse
///            * InvalidSize: VerifyCertificateUnidirectional_ephemeralKeyServerInvalidSize
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::onVerifyCertificateBidirectionalResultReady( ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> f_authentificationOutputFuture )
///         * Input: f_authentificationOutputFuture[ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>>]
///            * HasValue: VerifyCertificateBidirectional_positiveResponse
///            * HasError: VerifyCertificateBidirectional_applicationError
///         * Input: challengeServer[ara::core::Span<ara::core::Byte>]
///            * ValidSize: VerifyCertificateBidirectional_positiveResponse
///            * Empty: VerifyCertificateBidirectional_challengeServerEmpty
///            * InvalidSize: VerifyCertificateBidirectional_challengeServerInvalidSize
///         * Input: certificateServer[ara::core::Span<ara::core::Byte>]
///            * ValidSize: VerifyCertificateBidirectional_positiveResponse
///            * Empty: VerifyCertificateBidirectional_certificateServerEmpty
///            * InvalidSize: VerifyCertificateBidirectional_certificateServerInvalidSize
///         * Input: proofOfOwnershipServer[ara::core::Span<ara::core::Byte>]
///            * ValidSize: VerifyCertificateBidirectional_positiveResponses
///            * Empty: VerifyCertificateBidirectional_proofOfOwnershipServerEmpty
///            * InvalidSize: VerifyCertificateBidirectional_proofOfOwnershipServerInvalidSize
///         * Input: ephemeralPublicKeyServer[ara::core::Span<ara::core::Byte>]
///            * ValidSize: VerifyCertificateBidirectional_positiveResponse
///            * Empty: VerifyCertificateBidirectional_positiveResponseNoEphemeralPublicKeyServer
///            * InvalidSize: VerifyCertificateBidirectional_ephemeralPublicKeyServerInvalidSize
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::validateAndCallVerifyCertificateUnidirectional( ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo, ara::diag::CancellationHandler f_cancellationHandler )
///         * Input: f_requestData.size()[size_t]
///            * [0..MIN_LENGTH_VERIFY_CERT_UNI - 1]
///               * MIN_LENGTH_VERIFY_CERT_UNI - 1: VerifyCertificateUnidirectional_InvalidPayloadLength
///            * [MIN_LENGTH_VERIFY_CERT_UNI.. SIZE_MAX]
///               * MIN_LENGTH_VERIFY_CERT_UNI: VerifyCertificateUnidirectional_emptyChallenge_positiveResponse
///               * MIN_LENGTH_VERIFY_CERT_UNI + lengthOfCertificateClient + lengthOfChallengeClient -1: VerifyCertificateUnidirectional_positiveResponse
///         * Input: lengthOfCertificateClient[size_t]
///            * [0..f_requestData.size() - MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT]
///               * f_requestData.size() - MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT: VerifyCertificateUnidirectional_emptyChallenge_positiveResponse
///            * [f_requestData.size() - MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT + 1..UINT16_MAX]
///               * f_requestData.size() - MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT + 1: VerifyCertificateUnidirectional_InvalidPayloadLength
///         * Input: lengthOfChallengeClient[size_t]
///            * != f_requestData.size() - MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT - lengthOfCertificateClient
///               * 3: VerifyCertificateUnidirectional_InvalidPayloadLength
///            * f_requestData.size() - MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT - lengthOfCertificateClient: VerifyCertificateUnidirectional_positiveResponse
///         * Input: f_metaInfo[const ara::diag::MetaInfo&]
///            * Any: VerifyCertificateUnidirectional_positiveResponse
///         * Input: f_cancellationHandler[ara::diag::CancellationHandler]
///            * Any: VerifyCertificateUnidirectional_positiveResponse
///
///      * ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::validateAndCallVerifyCertificateBidirectional( ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo, ara::diag::CancellationHandler f_cancellationHandler )
///         * Input: f_requestData.size()[size_t]
///            * [0..MIN_LENGTH_VERIFY_CERT_BI - 1]
///               * MIN_LENGTH_VERIFY_CERT_BI - 1: VerifyCertificateBidirectional_IncorrectPayloadLength
///            * [MIN_LENGTH_VERIFY_CERT_BI..SIZE_MAX]
///               * MIN_LENGTH_VERIFY_CERT_BI: VerifyCertificateBidirectional_positiveResponseNoEphemeralPublicKeyServer
///         * Input: lengthOfCertificateClient[size_t]
///            * [0..f_requestData.size() - MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CHALLENGE]
///               * f_requestData.size() - MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CHALLENGE: VerifyCertificateBidirectional_positiveResponse
///            * [f_requestData.size() - MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CHALLENGE + 1..UINT16_MAX]
///               * 3: VerifyCertificateBidirectional_IncorrectPayloadLength
///         * Input: lengthOfChallengeClient[size_t]
///            * != f_requestData.size() - MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CERT_AND_CHALLENGE - lengthOfCertificateClient
///               * 2: VerifyCertificateBidirectional_IncorrectPayloadLength
///            * f_requestData.size() - MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CERT_AND_CHALLENGE - lengthOfCertificateClient: VerifyCertificateBidirectional_positiveResponse
///         * Input: f_metaInfo[const ara::diag::MetaInfo&]
///            * Any: VerifyCertificateBidirectional_positiveResponse
///         * Input: f_cancellationHandler[ara::diag::CancellationHandler]
///            * Any: VerifyCertificateBidirectional_positiveResponse
///
///      * ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::validateAndCallVerifyOwnership( ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo, ara::diag::CancellationHandler f_cancellationHandler )
///         * Input: f_requestData.size()[size_t]
///            * [0..MIN_LENGTH_PROOF_OF_OWNERSHIP - 1]
///               * MIN_LENGTH_PROOF_OF_OWNERSHIP - 1: VerifyOwnership_IncorrectPayloadLength
///            * [MIN_LENGTH_PROOF_OF_OWNERSHIP..SIZE_MAX]
///               * MIN_LENGTH_PROOF_OF_OWNERSHIP: VerifyOwnership_positiveResponse_noEphemeralPublicKeyClient
///         * Input: lengthOfProofOfOwnershipClient[size_t]
///            * [0.. f_requestData.size() - MIN_LENGTH_PROOF_OF_OWNERSHIP_WITHOUT_KEY]
///               * f_requestData.size() - MIN_LENGTH_PROOF_OF_OWNERSHIP_WITHOUT_KEY: VerifyOwnership_positiveResponse_noEphemeralPublicKeyClient
///            * [f_requestData.size() - MIN_LENGTH_PROOF_OF_OWNERSHIP_WITHOUT_KEY + 1..SIZE_MAX]
///               * f_requestData.size() - MIN_LENGTH_PROOF_OF_OWNERSHIP_WITHOUT_KEY + 1: VerifyOwnership_IncorrectPayloadLength
///         * Input: lengthOfEphemeralPublicKeyClient[size_t]
///            * != f_requestData.size() - MIN_LENGTH_PROOF_OF_OWNERSHIP_WITHOUT_KEY - lengthOfProofOfOwnershipClient
///               * 5: VerifyOwnership_IncorrectPayloadLength
///            * f_requestData.size() - MIN_LENGTH_PROOF_OF_OWNERSHIP_WITHOUT_KEY - lengthOfProofOfOwnershipClient: VerifyOwnership_positiveResponse
///         * Input: authenticationOutputResult[ara::core::Result<ara::core::Span<ara::core::Byte>>]
///            * HasValue: VerifyOwnership_positiveResponse
///            * HasError: VerifyOwnership_applicationError
///         * Input: f_metaInfo[const ara::diag::MetaInfo&]
///            * Any: VerifyOwnership_positiveResponse
///         * Input: f_cancellationHandler[ara::diag::CancellationHandler]
///            * Any: VerifyOwnership_positiveResponse
///
///      * ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::validateAndCallTransmitCertificate( ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo, ara::diag::CancellationHandler f_cancellationHandler )
///         * Input: f_requestData.size()[size_t]
///            [0..MIN_LENGTH_TRANSMIT_CERT - 1]
///               * MIN_LENGTH_TRANSMIT_CERT - 1: transmitCertificate_incorrectPayloadLength
///            [MIN_LENGTH_TRANSMIT_CERT..SIZE_MAX]
///               * MIN_LENGTH_TRANSMIT_CERT: transmitCertificate_positiveResponse
///         * Input: lengthOfCertificateData[size_t]
///            * != f_requestData.size() - MIN_LENGTH_TRANSMIT_CERT_WITHOUT_CERT_DATA
///               * 3: transmitCertificate_incorrectPayloadLength
///            * f_requestData.size() - MIN_LENGTH_TRANSMIT_CERT_WITHOUT_CERT_DATA: transmitCertificate_positiveResponse
///         * Input: authenticationOutputResult[ara::core::Result<ara::core::Span<ara::core::Byte>>]
///            * HasValue: transmitCertificate_positiveResponse
///            * HasError: transmitCertificate_applicationError
///         * Input: f_metaInfo[const ara::diag::MetaInfo&]
///            * Any: transmitCertificate_positiveResponse
///         * Input: f_cancellationHandler[ara::diag::CancellationHandler]
///            * Any: transmitCertificate_positiveResponse
///
///      * static ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode f_error )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameter, it just returns an error, therefore equivalence classes/boundary test technique could not be applied
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * static bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode Authentication::Impl::getErrorCode( ara::core::ErrorCode f_error )
///         * Input: f_error[ara::core::ErrorCode]
///            * WrongErrorDomain: VerifyCertificateUnidirectional_applicationError_wrongErrorDomain, VerifyCertificateBidirectional_applicationError_wrongErrorDomain, VerifyOwnership_applicationError_wrongErrorDomain, transmitCertificate_applicationError_wrongDomain
///            * DiagUdsNrcDomain: VerifyCertificateBidirectional_applicationError
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///@endverbatim

/// Mock implementation of Authentication interface
class AuthenticationMock
   : public ara::diag::Authentication
{
public:

   AuthenticationMock( const ara::core::InstanceSpecifier& specifier )
      : Authentication( specifier )
   {
   }

   virtual ~AuthenticationMock()
   {
   }

   MOCK_METHOD5( VerifyCertificateUnidirectionalMock, ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>>( ara::core::Byte, ara::core::Span<const ara::core::Byte>, ara::core::Span<const ara::core::Byte>, const ara::diag::MetaInfo&, ara::diag::CancellationHandler && ) );

   MOCK_METHOD5( VerifyCertificateBidirectionalMock, ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>>( ara::core::Byte, ara::core::Span<const ara::core::Byte>, ara::core::Span<const ara::core::Byte>, const ara::diag::MetaInfo&, ara::diag::CancellationHandler && ) );

   MOCK_METHOD4( VerifyOwnershipMock, ara::core::Result<ara::core::Span<ara::core::Byte>>( ara::core::Span<const ara::core::Byte>, ara::core::Span<const ara::core::Byte>, const ara::diag::MetaInfo&, ara::diag::CancellationHandler && ) );

   MOCK_METHOD3( TransmitCertificateMock, ara::core::Result<void>( ara::core::Span<const ara::core::Byte>,
                                                                   const ara::diag::MetaInfo&,
                                                                   ara::diag::CancellationHandler && ) );

   ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                                ara::core::Span<ara::core::Byte>>> VerifyCertificateUnidirectional( ara::core::Byte                        CommunicationConfiguration,
                                                                                                    ara::core::Span<const ara::core::Byte> ClientCertificate,
                                                                                                    ara::core::Span<const ara::core::Byte> ClientChallenge,
                                                                                                    const ara::diag::MetaInfo&             metaInfo,
                                                                                                    ara::diag::CancellationHandler         cancellationHandler )
   {
      return VerifyCertificateUnidirectionalMock( CommunicationConfiguration, ClientCertificate, ClientChallenge, metaInfo, std::move( cancellationHandler ) );
   }

   ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                                ara::core::Span<ara::core::Byte>,
                                ara::core::Span<ara::core::Byte>,
                                ara::core::Span<ara::core::Byte>>> VerifyCertificateBidirectional( ara::core::Byte                        CommunicationConfiguration,
                                                                                                   ara::core::Span<const ara::core::Byte> ClientCertificate,
                                                                                                   ara::core::Span<const ara::core::Byte> ClientChallenge,
                                                                                                   const ara::diag::MetaInfo&             metaInfo,
                                                                                                   ara::diag::CancellationHandler         cancellationHandler )
   {
      return VerifyCertificateBidirectionalMock( CommunicationConfiguration, ClientCertificate, ClientChallenge, metaInfo, std::move( cancellationHandler ) );
   }

   ara::core::Result<ara::core::Span<ara::core::Byte>> VerifyOwnership( ara::core::Span<const ara::core::Byte> ClientPOWN,
                                                                        ara::core::Span<const ara::core::Byte> ClientEphemeralPublicKey,
                                                                        const ara::diag::MetaInfo&             metaInfo,
                                                                        ara::diag::CancellationHandler         cancellationHandler )
   {
      return VerifyOwnershipMock( ClientPOWN, ClientEphemeralPublicKey, metaInfo, std::move( cancellationHandler ) );
   }

   ara::core::Result<void> TransmitCertificate( ara::core::Span<const ara::core::Byte> CertificateData,
                                                const ara::diag::MetaInfo&             metaInfo,
                                                ara::diag::CancellationHandler         cancellationHandler )
   {
      return TransmitCertificateMock( CertificateData, metaInfo, std::move( cancellationHandler ) );
   }
};

/// @brief: Test fixture for tests
class Authentication_UT
   : public ::testing::Test
{
public:
   Authentication_UT()
   {
      EXPECT_CALL( *m_udsSkeletonMock, registerHandler ).Times( 1 ).WillRepeatedly(
         [this](auto, auto f_handler)
      {
         m_impl = std::dynamic_pointer_cast<ara::diag::internal::AraUdsServiceHandler>( f_handler );
      } );

      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::Authentication ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );

      m_authenticationMock = std::make_unique<AuthenticationMock>( instSpec );
   }

   AbstractUdsServiceSkeletonFactoryMock&                     m_skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();
   ara::core::InstanceSpecifier                               instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/Authentication" ) };
   std::shared_ptr<IUdsServiceSkeletonMock>                   m_udsSkeletonMock = std::make_shared<IUdsServiceSkeletonMock>();
   std::shared_ptr<ara::diag::internal::AraUdsServiceHandler> m_impl;
   std::unique_ptr<AuthenticationMock>                        m_authenticationMock;
};

/// @brief Test fixture for testing VerifyCertificateUnidirectional subfunction with parameters
class Authentication_VerifyCertificateUnidirectional_UT
   : public Authentication_UT,
     public ::testing::WithParamInterface<std::vector<uint8_t>>
{
};

/// @brief Test fixture for testing VerifyCertificateBidirectional subfunction with parameters
class Authentication_VerifyCertificateBidirectional_UT
   : public Authentication_UT,
     public ::testing::WithParamInterface<std::vector<uint8_t>>
{
};

/// @brief Test fixture for testing VerifyOwnership subfunction with parameters
class Authentication_VerifyOwnership_UT
   : public Authentication_UT,
     public ::testing::WithParamInterface<std::vector<uint8_t>>
{
};

/// @brief Test fixture for testing TransmitCertificate subfunction with parameters
class Authentication_TransmitCertificate_UT
   : public Authentication_UT,
     public ::testing::WithParamInterface<std::vector<uint8_t>>
{
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::constructor
///    :id: TS_UT_Authentication_UT_constructor
///    :status: accepted
///    :tests: SWS_DM_01123, SWS_DM_01124, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that Authentication is constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Check that instance of Authentication class is created and the instance specifier is initalized.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Verify that the created instance can be used.
///
///@endverbatim
TEST_F( Authentication_UT, constructor )
{
   EXPECT_NE( m_authenticationMock, nullptr );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication::destructor
///    :id: TS_UT_Authentication_destructor
///    :status: accepted
///    :tests: SWS_DM_01123, SWS_DM_01125, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that Authentication is destructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_destructible with Authentication as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_destructible with Authentication as template type.
///    2. Verify that the function returns true.
///
///@endverbatim
TEST( Authentication, destructor )
{
   EXPECT_TRUE( std::is_destructible<ara::diag::Authentication>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::Offer
///    :id: TS_UT_Authentication_UT_Offer
///    :status: accepted
///    :tests: SWS_DM_01123, SWS_DM_01130, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Offer API of Authentication class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the Authentication class and call the Offer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that interface is offered on calling the Offer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of Authentication class with required parameters.
///    2. Call Offer API and verify that a valid result is received.
///@endverbatim
TEST_F( Authentication_UT, Offer )
{
   EXPECT_CALL( *m_impl, offer() ).WillOnce( [this]()
   {
      m_impl->implOffer();

      return ara::core::Result<void>::FromValue();
   } );
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );

   auto result = m_authenticationMock->Offer();

   EXPECT_TRUE( result.HasValue() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::Authentication_Offer_Error
///    :id: TS_UT_Authentication_UT_Authentication_Offer_Error
///    :status: accepted
///    :tests: SWS_DM_01123, SWS_DM_01130, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Offer API of Authentication class when the interface is already offered.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the Authentication class, instruct the impl mock to return kAlreadyOffered and then call the Offer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that kAlreadyOffered error can be returned when the interface is already offered.
///
///    Test Steps
///    ----------
///
///    1. Create instance of Authentication class.
///    2. Call Offer API and verify that kAlreadyOffered is returned.
///@endverbatim
TEST_F( Authentication_UT, Authentication_Offer_Error )
{
   EXPECT_CALL( *m_impl, offer() ).WillOnce( [this]()
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kAlreadyOffered );
   } );
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 0 );

   auto result = m_authenticationMock->Offer();

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kAlreadyOffered ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::StopOffer
///    :id: TS_UT_Authentication_UT_StopOffer
///    :status: accepted
///    :tests: SWS_DM_01123, SWS_DM_01131, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the StopOffer API of Authentication class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the Authentication class and call the StopOffer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that interface is unoffered on calling the StopOffer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of Authentication class with required parameters.
///    2. Call StopOffer API and verify that a valid result is received.
///@endverbatim
TEST_F( Authentication_UT, StopOffer )
{
   EXPECT_CALL( *m_impl, stopOffer ).WillOnce( [this]()
   {
      m_impl->implStopOffer();
   } );
   EXPECT_CALL( *m_udsSkeletonMock, stopOffer() ).Times( 1 );

   m_authenticationMock->StopOffer();
}

/// Verify that an NRC 0x13 is received if the requestData is empty
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, Authentication_implProcess_EmptyRequestData )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type { UdsServiceRequestType::Authentication };
   ara::core::Vector<uint8_t>                                   request_data {};

   auto future { m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ) };

   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

/// Verify that an NRC 0x13 is received if the requestData size is too small
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, Authentication_implProcess_RequestDataTooSmall )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type { UdsServiceRequestType::Authentication };
   ara::core::Vector<uint8_t>                                   request_data { 0x01U };

   auto future { m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ) };

   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

/// Verify that an NRC 0x10 is received if the UdsServiceRequestType is not Authentication
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, Authentication_implProcess_InvalidRequestType )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = UdsServiceRequestType::ReadDataByIdentifier;
   ara::core::Vector<uint8_t>                                   request_data { 0x01, 0x00 };

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that an NRC 0x10 is received if an unsupported subfunction is received
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, Authentication_implProcess_invalidSubfunction )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x05 };

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that NRC 0x13 is returned if the payload length is not correct for verifyCertificateUnidirectional subfunction
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_P( Authentication_VerifyCertificateUnidirectional_UT, VerifyCertificateUnidirectional_InvalidPayloadLength )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data = GetParam();

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

#ifndef DOXYGEN_SKIP
INSTANTIATE_TEST_CASE_P(
   VerifyCertificateUnidirectional_invalidPayloadLength_Set,
   Authentication_VerifyCertificateUnidirectional_UT,
   testing::Values( std::vector<uint8_t>{ 0x29, 0x01, 0xBB, 0x00, 0x01, 0x05, 0x00 },
                    std::vector<uint8_t>{ 0x29, 0x01, 0xBB, 0x00, 0x03, 0x05, 0x00, 0x01, 0x0A },
                    std::vector<uint8_t>{ 0x29, 0x01, 0xBB, 0x00, 0x01, 0x05, 0x00, 0x02 } ) );
#endif

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::VerifyCertificateUnidirectional_emptyChallenge_positiveResponse
///    :id: TS_UT_Authentication_UT_VerifyCertificateUnidirectional_emptyChallenge_positiveResponse
///    :status: accepted
///    :tests: SWS_DM_01123, SWS_DM_01126_EXT, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the VerifyCertificateUnidirectional API of Authentication class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the Authentication class and call the VerifyCertificateUnidirectional API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that a positive response is received with correct length encodings for VerifyCertificateUnidirectional request with no challengeClient.
///
///    Test Steps
///    ----------
///
///    1. Create instance of Authentication class with required parameters.
///    2. Call VerifyCertificateUnidirectional API and verify that a valid result is received.
///@endverbatim
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_emptyChallenge_positiveResponse )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x01, 0xBB, 0x00, 0x01, 0x05, 0x00, 0x00 };

   ara::core::Vector<ara::core::Byte> challengeServer { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };

   ara::core::Vector<ara::core::Byte> ephemeralKeyServer { ara::core::Byte( 0x10 ), ara::core::Byte( 0x11 ), ara::core::Byte( 0x12 ), ara::core::Byte( 0x13 ), ara::core::Byte( 0x14 ) };
   auto                               ephemeralKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralKeyServer.data(), ephemeralKeyServer.size() ) };
   auto                               returnTuple { std::make_tuple( challengeServerSpan, ephemeralKeyServerSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( [&returnTuple](ara::core::Byte arg0, ara::core::Span<const ara::core::Byte> arg1, ara::core::Span<const ara::core::Byte> arg2, const ara::diag::MetaInfo& arg3, ara::diag::CancellationHandler arg4)
   {
      EXPECT_EQ( arg0, ara::core::Byte( 0XBB ) );
      EXPECT_EQ( arg1.size(), 1 );
      EXPECT_EQ( arg1[0], ara::core::Byte( 0x05 ) );
      EXPECT_EQ( arg2.size(), 0 );
      static_cast<void>( arg3 );
      static_cast<void>( arg4 );

      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( output.getResponseData().size(), 15 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x11, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00, 0x05, 0x10, 0x11, 0x12, 0x13, 0x14 };

   ASSERT_EQ( output.getResponseData(), expectedPositiveResponse );
}

/// Verify that a positive response is received with correct length encodings for VerifyCertificateUnidirectional request
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_positiveResponse )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x01, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };

   ara::core::Vector<ara::core::Byte> challengeServer { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };

   ara::core::Vector<ara::core::Byte> ephemeralKeyServer { ara::core::Byte( 0x10 ), ara::core::Byte( 0x11 ), ara::core::Byte( 0x12 ), ara::core::Byte( 0x13 ), ara::core::Byte( 0x14 ) };
   auto                               ephemeralKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralKeyServer.data(), ephemeralKeyServer.size() ) };
   auto                               returnTuple { std::make_tuple( challengeServerSpan, ephemeralKeyServerSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( [&returnTuple](ara::core::Byte arg0, ara::core::Span<const ara::core::Byte> arg1, ara::core::Span<const ara::core::Byte> arg2, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
   {
      EXPECT_EQ( arg0, ara::core::Byte( 0xAB ) );
      EXPECT_EQ( arg1.size(), 0x04 );
      EXPECT_EQ( arg2.size(), 0x03 );

      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( output.getResponseData().size(), 15 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x11, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00, 0x05, 0x10, 0x11, 0x12, 0x13, 0x14 };

   ASSERT_EQ( output.getResponseData(), expectedPositiveResponse );
}

/// Verify that a positive response is received with correct length encodings for VerifyCertificateUnidirectional request if the application does not sends an ephemeralKeyServer
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_positiveResponse_noEphemeralPublicKeyServer )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x01, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Vector<ara::core::Byte>                           challengeServer { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                                                         challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };
   ara::core::Vector<ara::core::Byte>                           ephemeralKeyServer {};
   auto                                                         ephemeralKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralKeyServer.data(), ephemeralKeyServer.size() ) };
   auto                                                         returnTuple { std::make_tuple( challengeServerSpan, ephemeralKeyServerSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( output.getResponseData().size(), 10 );
   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x11, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00, 0x00 };

   ASSERT_EQ( output.getResponseData(), expectedPositiveResponse );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::VerifyCertificateUnidirectional_noChallengeServer
///    :id: TS_UT_Authentication_UT_VerifyCertificateUnidirectional_noChallengeServer
///    :status: accepted
///    :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_90005, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Verify that a negative response is received for VerifyCertificateUnidirectional request when the application sends an empty challengeServer.
///
///    Procedure
///    ~~~~~~~~~
///
///    1. Set up necessary mock expectations for the `VerifyCertificateUnidirectionalMock` method.
///    2. Call the `implProcess` method with necessary parameters.
///    3. Extract and validate the output.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Confirm that the future returned from `implProcess` is ready and its response code is `kGeneralReject`.
///
///    Test Steps
///    ----------
///
///    1. Initialize necessary parameters: `request_type`, `request_data`, etc.
///    2. Set expectations for the `VerifyCertificateUnidirectionalMock` method.
///    3. Execute the `implProcess` method.
///    4. Validate that the returned future is ready.
///    5. Extract the output from the future and validate the response code.
///
///@endverbatim
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_noChallengeServer )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x01, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Vector<ara::core::Byte>                           challengeServer {};
   auto                                                         challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };
   ara::core::Vector<ara::core::Byte>                           ephemeralKeyServer {};
   auto                                                         ephemeralKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralKeyServer.data(), ephemeralKeyServer.size() ) };
   auto                                                         returnTuple { std::make_tuple( challengeServerSpan, ephemeralKeyServerSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );
   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that a negative response is received for VerifyCertificateUnidirectional request when the  challengeServer size is too big.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_challengeServerInvalidSize )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication };
   ara::core::Vector<uint8_t>                                   request_data { 0x29U, 0x01U, 0xABU, 0x00U, 0x04U, 0x01U, 0x02U, 0x03U, 0x04U, 0x00U, 0x03U, 0x11U, 0x22U, 0x33U };
   ara::core::Vector<ara::core::Byte>                           challengeServer( 0x10000U, Byte( 0x01U ) );
   auto                                                         challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };
   ara::core::Vector<ara::core::Byte>                           ephemeralKeyServer {};
   auto                                                         ephemeralKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralKeyServer.data(), ephemeralKeyServer.size() ) };
   auto                                                         returnTuple { std::make_tuple( challengeServerSpan, ephemeralKeyServerSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );
   auto future { m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ) };

   EXPECT_TRUE( future.is_ready() );
   auto output { future.get() };

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that a negative response is received for VerifyCertificateUnidirectional request when the  ephemeralKeyServer size is too big.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_ephemeralKeyServerInvalidSize )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication };
   ara::core::Vector<uint8_t>                                   request_data { 0x29U, 0x01U, 0xABU, 0x00U, 0x04U, 0x01U, 0x02U, 0x03U, 0x04U, 0x00U, 0x03U, 0x11U, 0x22U, 0x33U };
   ara::core::Vector<ara::core::Byte>                           challengeServer { Byte( 0x01U ), Byte( 0x02U ), Byte( 0x03U ), Byte( 0x04U ), Byte( 0x05U ) };
   auto                                                         challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };
   ara::core::Vector<ara::core::Byte>                           ephemeralKeyServer( 0x10000U, Byte( 0x01U ) );
   auto                                                         ephemeralKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralKeyServer.data(), ephemeralKeyServer.size() ) };
   auto                                                         returnTuple { std::make_tuple( challengeServerSpan, ephemeralKeyServerSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );
   auto future { m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ) };

   ASSERT_EQ( future.is_ready(), true );
   auto output { future.get() };

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::VerifyCertificateUnidirectional_applicationError
///    :id: TS_UT_Authentication_UT_VerifyCertificateUnidirectional_applicationError
///    :status: accepted
///    :tests: SWS_DM_01123, SWS_DM_01126_EXT, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the VerifyCertificateUnidirectional API of Authentication class and verify the Errors returned by the API.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the Authentication class and call the VerifyCertificateUnidirectional API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the NRC sent by application is received by tester if it is allowed for the method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of Authentication class with required parameters.
///    2. Call VerifyCertificateUnidirectional API and set an error code to be returned.
///    3. Verify that the final negative response has the same error code set by the application.
///@endverbatim
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_applicationError )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x01, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( []()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.SetError( ara::diag::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidCertificateRevoked );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );
   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kCertificateVerificationFailedInvalidCertificateRevoked );
}

/// Verify that the NRC 0x10 is received by tester if application sends an error from an incorrect error domain
///
/// Test Methods:
/// test_equi_class
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_applicationError_wrongErrorDomain )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x01, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( []()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.SetError( ara::diag::DiagErrc::kRejected );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );
   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::VerifyCertificateBidirectional_positiveResponse
///    :id: TS_UT_Authentication_UT_VerifyCertificateBidirectional_positiveResponse
///    :status: accepted
///    :tests: SWS_DM_01123, SWS_DM_01127_EXT, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the VerifyCertificateBidirectional API of Authentication class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the Authentication class and call the VerifyCertificateBidirectional API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that a positive response is received with correct length encodings for VerifyCertificateBidirectional request.
///
///    Test Steps
///    ----------
///
///    1. Create instance of Authentication class with required parameters.
///    2. Call VerifyCertificateBidirectional API and verify that a valid result is received.
///@endverbatim
TEST_F( Authentication_UT, VerifyCertificateBidirectional_positiveResponse )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication };
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x02, 0xAB, 0x00, 0x02, 0x01, 0x02, 0x00, 0x01, 0x11 };

   ara::core::Vector<ara::core::Byte> challengeServer { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };

   ara::core::Vector<ara::core::Byte> certificateServer { ara::core::Byte( 0x10 ), ara::core::Byte( 0x11 ), ara::core::Byte( 0x12 ), ara::core::Byte( 0x13 ), ara::core::Byte( 0x14 ) };
   auto                               certificateServerSpan { ara::core::Span<ara::core::Byte>( certificateServer.data(), certificateServer.size() ) };

   ara::core::Vector<ara::core::Byte> proofOfOwnershipServer { ara::core::Byte( 0x18 ), ara::core::Byte( 0x19 ), ara::core::Byte( 0x20 ), ara::core::Byte( 0x21 ), ara::core::Byte( 0x22 ) };
   auto                               proofOfOwnershipServerSpan { ara::core::Span<ara::core::Byte>( proofOfOwnershipServer.data(), proofOfOwnershipServer.size() ) };


   ara::core::Vector<ara::core::Byte> ephemeralPublicKeyServer { ara::core::Byte( 0x26 ), ara::core::Byte( 0x27 ), ara::core::Byte( 0x28 ), ara::core::Byte( 0x29 ), ara::core::Byte( 0x30 ) };
   auto                               ephemeralPublicKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralPublicKeyServer.data(), ephemeralPublicKeyServer.size() ) };


   auto returnTuple { std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>>> verifyCertificateBidirectionalResponsePromise;

      verifyCertificateBidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateBidirectionalResponsePromise.get_future();
   } );

   auto future { m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ) };

   EXPECT_TRUE( future.is_ready() );
   auto output { future.get() };

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( output.getResponseData().size(), 29 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x11, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00, 0x05, 0x10, 0x11, 0x12, 0x13, 0x14, 0x00, 0x05, 0x18, 0x19, 0x20, 0x21, 0x22, 0x00, 0x05, 0x26, 0x27, 0x28, 0x29, 0x30 };

   ASSERT_EQ( output.getResponseData(), expectedPositiveResponse );
}

/// Verify that a positive response is received with correct length encodings for VerifyCertificateBidirectional request with no ephemeralPublicKeyServer
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, VerifyCertificateBidirectional_positiveResponseNoEphemeralPublicKeyServer )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication };
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x02, 0xAB, 0x00, 0x01, 0x01, 0x00, 0x01, 0x11 };

   ara::core::Vector<ara::core::Byte> challengeServer { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };

   ara::core::Vector<ara::core::Byte> certificateServer { ara::core::Byte( 0x10 ), ara::core::Byte( 0x11 ), ara::core::Byte( 0x12 ), ara::core::Byte( 0x13 ), ara::core::Byte( 0x14 ) };
   auto                               certificateServerSpan { ara::core::Span<ara::core::Byte>( certificateServer.data(), certificateServer.size() ) };

   ara::core::Vector<ara::core::Byte> proofOfOwnershipServer { ara::core::Byte( 0x18 ), ara::core::Byte( 0x19 ), ara::core::Byte( 0x20 ), ara::core::Byte( 0x21 ), ara::core::Byte( 0x22 ) };
   auto                               proofOfOwnershipServerSpan { ara::core::Span<ara::core::Byte>( proofOfOwnershipServer.data(), proofOfOwnershipServer.size() ) };


   ara::core::Vector<ara::core::Byte> ephemeralPublicKeyServer {};
   auto                               ephemeralPublicKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralPublicKeyServer.data(), ephemeralPublicKeyServer.size() ) };


   auto returnTuple { std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>>> verifyCertificateBidirectionalResponsePromise;

      verifyCertificateBidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateBidirectionalResponsePromise.get_future();
   } );

   auto future { m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ) };

   EXPECT_TRUE( future.is_ready() );
   auto output { future.get() };

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( output.getResponseData().size(), 24 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x11, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00, 0x05, 0x10, 0x11, 0x12, 0x13, 0x14, 0x00, 0x05, 0x18, 0x19, 0x20, 0x21, 0x22, 0x00, 0x00 };

   ASSERT_EQ( output.getResponseData(), expectedPositiveResponse );
}

/// Verify that a negative response is received for VerifyCertificateBidirectional request when the  ephemeralPublicKeyServer size is too big.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, VerifyCertificateBidirectional_ephemeralPublicKeyServerInvalidSize )
{
   Vector<ara::core::Byte>            nonEmptyData { Byte( 0x01U ), Byte( 0x02U ), Byte( 0x03U ), Byte( 0x04U ) };
   ara::core::Vector<ara::core::Byte> challengeServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   challengeServerSpan( challengeServer.data(), challengeServer.size() );
   ara::core::Vector<ara::core::Byte> certificateServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   certificateServerSpan { certificateServer.data(), certificateServer.size() };
   ara::core::Vector<ara::core::Byte> proofOfOwnershipServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   proofOfOwnershipServerSpan { proofOfOwnershipServer.data(), proofOfOwnershipServer.size() };
   ara::core::Vector<ara::core::Byte> ephemeralPublicKeyServer( 0x10000U, Byte( 0x01U ) );
   ara::core::Span<ara::core::Byte>   ephemeralPublicKeyServerSpan { ephemeralPublicKeyServer.data(), ephemeralPublicKeyServer.size() };

   auto returnTuple { std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>>> promise;

      promise.set_value( returnTuple );

      return promise.get_future();
   } );

   UdsServiceRequestType request_type { UdsServiceRequestType::Authentication };
   Vector<uint8_t>       request_data { 0x29U, 0x02U, 0xABU, 0x00U, 0x04U, 0x01U, 0x02U, 0x03U, 0x04U, 0x00U, 0x03U, 0x11U, 0x22U, 0x33U };
   auto                  future { m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ) };

   EXPECT_TRUE( future.is_ready() );
   auto output { future.get() };

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::VerifyCertificateBidirectional_applicationError
///    :id: TS_UT_Authentication_UT_VerifyCertificateBidirectional_applicationError
///    :status: accepted
///    :tests: SWS_DM_01123, SWS_DM_01127_EXT, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the VerifyCertificateBidirectional API of Authentication class and verify the Errors returned by the API.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the Authentication class and call the VerifyCertificateBidirectional API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the NRC sent by application is received by tester if it is allowed for the method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of Authentication class with required parameters.
///    2. Call VerifyCertificateBidirectional API and set an error code to be returned.
///    3. Verify that the final negative response has the same error code set by the application.
///@endverbatim
TEST_F( Authentication_UT, VerifyCertificateBidirectional_applicationError )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x02, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( []()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>>> verifyCertificateBidirectionalResponsePromise;

      verifyCertificateBidirectionalResponsePromise.SetError( ara::diag::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidChainOfTrust );

      return verifyCertificateBidirectionalResponsePromise.get_future();
   } );

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kCertificateVerificationFailedInvalidChainOfTrust );
}

/// Verify that the NRC 0x10 is received by tester if application sends an error from an incorrect error domain
///
/// Test Methods:
/// test_equi_class
TEST_F( Authentication_UT, VerifyCertificateBidirectional_applicationError_wrongErrorDomain )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x02, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( []()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>>> verifyCertificateBidirectionalResponsePromise;

      verifyCertificateBidirectionalResponsePromise.SetError( ara::diag::DiagErrc::kRejected );

      return verifyCertificateBidirectionalResponsePromise.get_future();
   } );

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::VerifyCertificateBidirectional_proofOfOwnershipServerEmpty
///    :id: TS_UT_Authentication_UT_VerifyCertificateBidirectional_proofOfOwnershipServerEmpty
///    :status: accepted
///    :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_90006, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Ensure the response is negative when  VerifyCertificateUnidirectional() returns empty proofOfOwnershipServer.
///
///    Procedure
///    ~~~~~~~~~
///
///    1. Set up the necessary mock expectations for the `VerifyCertificateBidirectionalMock` method.
///    2. Call the `implProcess` method with specific parameters.
///    3. Extract and validate the output
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Confirm that the future returned from `implProcess` is ready and its response code is `kGeneralReject`.
///
///    Test Steps
///    ----------
///
///    1. Initialize necessary parameters: `request_type`, `request_data`, and empty proofOfOwnershipServer.
///    2. Set expectations for the `VerifyCertificateBidirectionalMock` method.
///    3. Execute the `implProcess` method.
///    4. Validate that the returned future is ready.
///    5. Extract the output from the future and validate the response code.
///
///@endverbatim
TEST_F( Authentication_UT, VerifyCertificateBidirectional_proofOfOwnershipServerEmpty )
{
   Vector<ara::core::Byte>            nonEmptyData { Byte( 0x01 ), Byte( 0x02 ), Byte( 0x03 ), Byte( 0x04 ) };
   ara::core::Vector<ara::core::Byte> challengeServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   challengeServerSpan( challengeServer.data(), challengeServer.size() );
   ara::core::Vector<ara::core::Byte> certificateServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   certificateServerSpan { certificateServer.data(), certificateServer.size() };
   ara::core::Vector<ara::core::Byte> proofOfOwnershipServer {};
   ara::core::Span<ara::core::Byte>   proofOfOwnershipServerSpan { proofOfOwnershipServer.data(), proofOfOwnershipServer.size() };
   ara::core::Vector<ara::core::Byte> ephemeralPublicKeyServer {};
   ara::core::Span<ara::core::Byte>   ephemeralPublicKeyServerSpan { ephemeralPublicKeyServer.data(), ephemeralPublicKeyServer.size() };

   auto returnTuple { std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>>> promise;

      promise.set_value( returnTuple );

      return promise.get_future();
   } );

   UdsServiceRequestType request_type = UdsServiceRequestType::Authentication;
   Vector<uint8_t>       request_data { 0x29, 0x02, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   auto                  future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that a negative response is received for VerifyCertificateBidirectional request when the  proofOfOwnershipServerSize size is too big.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, VerifyCertificateBidirectional_proofOfOwnershipServerInvalidSize )
{
   Vector<ara::core::Byte>            nonEmptyData { Byte( 0x01U ), Byte( 0x02U ), Byte( 0x03U ), Byte( 0x04U ) };
   ara::core::Vector<ara::core::Byte> challengeServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   challengeServerSpan( challengeServer.data(), challengeServer.size() );
   ara::core::Vector<ara::core::Byte> certificateServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   certificateServerSpan { certificateServer.data(), certificateServer.size() };
   ara::core::Vector<ara::core::Byte> proofOfOwnershipServer( 0x10000U, Byte( 0x01U ) );
   ara::core::Span<ara::core::Byte>   proofOfOwnershipServerSpan { proofOfOwnershipServer.data(), proofOfOwnershipServer.size() };
   ara::core::Vector<ara::core::Byte> ephemeralPublicKeyServer {};
   ara::core::Span<ara::core::Byte>   ephemeralPublicKeyServerSpan { ephemeralPublicKeyServer.data(), ephemeralPublicKeyServer.size() };

   auto returnTuple { std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>>> promise;

      promise.set_value( returnTuple );

      return promise.get_future();
   } );

   UdsServiceRequestType request_type { UdsServiceRequestType::Authentication };
   Vector<uint8_t>       request_data { 0x29U, 0x02U, 0xABU, 0x00U, 0x04U, 0x01U, 0x02U, 0x03U, 0x04U, 0x00U, 0x03U, 0x11U, 0x22U, 0x33U };
   auto                  future { m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ) };

   EXPECT_TRUE( future.is_ready() );
   auto output { future.get() };

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::VerifyCertificateBidirectional_certificateServerEmpty
///    :id: TS_UT_Authentication_UT_VerifyCertificateBidirectional_certificateServerEmpty
///    :status: accepted
///    :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_90006, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Ensure the response is negative when  VerifyCertificateBidirectional() returns empty certificateServer.
///
///    Procedure
///    ~~~~~~~~~
///
///    1. Set up the necessary mock expectations for the `VerifyCertificateBidirectionalMock` method.
///    2. Call the `implProcess` method with specific parameters.
///    3. Extract and validate the output
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Confirm that the future returned from `implProcess` is ready and its response code is `kGeneralReject`.
///
///    Test Steps
///    ----------
///
///    1. Initialize necessary parameters: `request_type`, `request_data`, and empty certificateServer.
///    2. Set expectations for the `VerifyCertificateBidirectionalMock` method.
///    3. Execute the `implProcess` method.
///    4. Validate that the returned future is ready.
///    5. Extract the output from the future and validate the response code.
///
///@endverbatim
TEST_F( Authentication_UT, VerifyCertificateBidirectional_certificateServerEmpty )
{
   Vector<ara::core::Byte>            nonEmptyData { Byte( 0x01 ), Byte( 0x02 ), Byte( 0x03 ), Byte( 0x04 ) };
   ara::core::Vector<ara::core::Byte> challengeServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   challengeServerSpan( challengeServer.data(), challengeServer.size() );
   ara::core::Vector<ara::core::Byte> certificateServer {};
   ara::core::Span<ara::core::Byte>   certificateServerSpan { certificateServer.data(), certificateServer.size() };
   ara::core::Vector<ara::core::Byte> proofOfOwnershipServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   proofOfOwnershipServerSpan { proofOfOwnershipServer.data(), proofOfOwnershipServer.size() };
   ara::core::Vector<ara::core::Byte> ephemeralPublicKeyServer {};
   ara::core::Span<ara::core::Byte>   ephemeralPublicKeyServerSpan { ephemeralPublicKeyServer.data(), ephemeralPublicKeyServer.size() };

   auto returnTuple = std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan );

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>>> promise;

      promise.set_value( returnTuple );

      return promise.get_future();
   } );

   UdsServiceRequestType request_type = UdsServiceRequestType::Authentication;
   Vector<uint8_t>       request_data { 0x29, 0x02, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   auto                  future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that a negative response is received for VerifyCertificateBidirectional request when the  certificateServer size is too big.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, VerifyCertificateBidirectional_certificateServerInvalidSize )
{
   Vector<ara::core::Byte>            nonEmptyData { Byte( 0x01U ), Byte( 0x02U ), Byte( 0x03U ), Byte( 0x04U ) };
   ara::core::Vector<ara::core::Byte> challengeServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   challengeServerSpan( challengeServer.data(), challengeServer.size() );
   ara::core::Vector<ara::core::Byte> certificateServer( 0x10000U, Byte( 0x01U ) );
   ara::core::Span<ara::core::Byte>   certificateServerSpan { certificateServer.data(), certificateServer.size() };
   ara::core::Vector<ara::core::Byte> proofOfOwnershipServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   proofOfOwnershipServerSpan { proofOfOwnershipServer.data(), proofOfOwnershipServer.size() };
   ara::core::Vector<ara::core::Byte> ephemeralPublicKeyServer {};
   ara::core::Span<ara::core::Byte>   ephemeralPublicKeyServerSpan { ephemeralPublicKeyServer.data(), ephemeralPublicKeyServer.size() };

   auto returnTuple { std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>>> promise;

      promise.set_value( returnTuple );

      return promise.get_future();
   } );

   UdsServiceRequestType request_type { UdsServiceRequestType::Authentication };
   Vector<uint8_t>       request_data { 0x29U, 0x02U, 0xABU, 0x00U, 0x04U, 0x01U, 0x02U, 0x03U, 0x04U, 0x00U, 0x03U, 0x11U, 0x22U, 0x33U };
   auto                  future { m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ) };

   EXPECT_TRUE( future.is_ready() );
   auto output { future.get() };

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::VerifyCertificateBidirectional_challengeServerEmpty
///    :id: TS_UT_Authentication_UT_VerifyCertificateBidirectional_challengeServerEmpty
///    :status: accepted
///    :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_90006, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Ensure the response is negative when  VerifyCertificateBidirectional() returns empty challengeServer.
///
///    Procedure
///    ~~~~~~~~~
///
///    1. Set up the necessary mock expectations for the `VerifyCertificateBidirectionalMock` method.
///    2. Call the `implProcess` method with specific parameters.
///    3. Extract and validate the output.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Confirm that the future returned from `implProcess` is ready and its response code is `kGeneralReject`.
///
///    Test Steps
///    ----------
///
///    1. Initialize necessary parameters: `request_type`, `request_data`, and empty challengeServer.
///    2. Set expectations for the `VerifyCertificateBidirectionalMock` method.
///    3. Execute the `implProcess` method.
///    4. Validate that the returned future is ready.
///    5. Extract the output from the future and validate the response code.
///
///@endverbatim
TEST_F( Authentication_UT, VerifyCertificateBidirectional_challengeServerEmpty )
{
   Vector<ara::core::Byte>            nonEmptyData { Byte( 0x01 ), Byte( 0x02 ), Byte( 0x03 ), Byte( 0x04 ) };
   ara::core::Vector<ara::core::Byte> challengeServer {};
   ara::core::Span<ara::core::Byte>   challengeServerSpan( challengeServer.data(), challengeServer.size() );
   ara::core::Vector<ara::core::Byte> certificateServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   certificateServerSpan { certificateServer.data(), certificateServer.size() };
   ara::core::Vector<ara::core::Byte> proofOfOwnershipServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   proofOfOwnershipServerSpan { proofOfOwnershipServer.data(), proofOfOwnershipServer.size() };
   ara::core::Vector<ara::core::Byte> ephemeralPublicKeyServer {};
   ara::core::Span<ara::core::Byte>   ephemeralPublicKeyServerSpan { ephemeralPublicKeyServer.data(), ephemeralPublicKeyServer.size() };

   auto returnTuple = std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan );

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>>> promise;

      promise.set_value( returnTuple );

      return promise.get_future();
   } );

   UdsServiceRequestType request_type = UdsServiceRequestType::Authentication;
   Vector<uint8_t>       request_data { 0x29, 0x02, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   auto                  future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that a negative response is received for VerifyCertificateBidirectional request when the  challengeServer size is too big.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, VerifyCertificateBidirectional_challengeServerInvalidSize )
{
   Vector<ara::core::Byte>            nonEmptyData { Byte( 0x01U ), Byte( 0x02U ), Byte( 0x03U ), Byte( 0x04U ) };
   ara::core::Vector<ara::core::Byte> challengeServer( 0x10000U, Byte( 0x01U ) );
   ara::core::Span<ara::core::Byte>   challengeServerSpan( challengeServer.data(), challengeServer.size() );
   ara::core::Vector<ara::core::Byte> certificateServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   certificateServerSpan { certificateServer.data(), certificateServer.size() };
   ara::core::Vector<ara::core::Byte> proofOfOwnershipServer { nonEmptyData };
   ara::core::Span<ara::core::Byte>   proofOfOwnershipServerSpan { proofOfOwnershipServer.data(), proofOfOwnershipServer.size() };
   ara::core::Vector<ara::core::Byte> ephemeralPublicKeyServer {};
   ara::core::Span<ara::core::Byte>   ephemeralPublicKeyServerSpan { ephemeralPublicKeyServer.data(), ephemeralPublicKeyServer.size() };

   auto returnTuple { std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>>> promise;

      promise.set_value( returnTuple );

      return promise.get_future();
   } );

   UdsServiceRequestType request_type { UdsServiceRequestType::Authentication };
   Vector<uint8_t>       request_data { 0x29U, 0x02U, 0xABU, 0x00U, 0x04U, 0x01U, 0x02U, 0x03U, 0x04U, 0x00U, 0x03U, 0x11U, 0x22U, 0x33U };
   auto                  future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   EXPECT_TRUE( future.is_ready() );
   auto output { future.get() };

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::VerifyCertificateBidirectional_emptyReturnValue
///    :id: TS_UT_Authentication_UT_VerifyCertificateBidirectional_emptyReturnValue
///    :status: accepted
///    :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_90006, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Ensure the response is negative when  VerifyCertificateBidirectional() returns empty challengeServer, certificateServer, proofOfOwnershipServer.
///
///    Procedure
///    ~~~~~~~~~
///
///    1. Set up the necessary mock expectations for the `VerifyCertificateBidirectionalMock` method.
///    2. Call the `implProcess` method with specific parameters.
///    3. Extract and validate the output.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Confirm that the future returned from `implProcess` is ready and its response code is `kGeneralReject`.
///
///    Test Steps
///    ----------
///
///    1. Initialize necessary parameters: `request_type`, `request_data`, and empty VerifyCertificateBidirectional responses.
///    2. Set expectations for the `VerifyCertificateBidirectionalMock` method.
///    3. Execute the `implProcess` method.
///    4. Validate that the returned future is ready.
///    5. Extract the output from the future and validate the response code.
///
///@endverbatim
TEST_F( Authentication_UT, VerifyCertificateBidirectional_emptyReturnValue )
{
   ara::core::Vector<ara::core::Byte> challengeServer {};
   ara::core::Span<ara::core::Byte>   challengeServerSpan( challengeServer.data(), challengeServer.size() );
   ara::core::Vector<ara::core::Byte> certificateServer {};
   ara::core::Span<ara::core::Byte>   certificateServerSpan { certificateServer.data(), certificateServer.size() };
   ara::core::Vector<ara::core::Byte> proofOfOwnershipServer {};
   ara::core::Span<ara::core::Byte>   proofOfOwnershipServerSpan { proofOfOwnershipServer.data(), proofOfOwnershipServer.size() };
   ara::core::Vector<ara::core::Byte> ephemeralPublicKeyServer {};
   ara::core::Span<ara::core::Byte>   ephemeralPublicKeyServerSpan { ephemeralPublicKeyServer.data(), ephemeralPublicKeyServer.size() };

   auto returnTuple = std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan );

   EXPECT_CALL( *m_authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>,
                                    ara::core::Span<Byte>>> promise;

      promise.set_value( returnTuple );

      return promise.get_future();
   } );
   UdsServiceRequestType request_type = UdsServiceRequestType::Authentication;
   Vector<uint8_t>       request_data { 0x29, 0x02, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   auto                  future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Test that incorrect payload length for VerifyCertificateBidirectional gives an NRC 0x13.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_P( Authentication_VerifyCertificateBidirectional_UT, VerifyCertificateBidirectional_IncorrectPayloadLength )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data = GetParam();

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

#ifndef DOXYGEN_SKIP
INSTANTIATE_TEST_CASE_P(
   VerifyCertificateBidirectional_IncorrectPayloadLength_Set,
   Authentication_VerifyCertificateBidirectional_UT,
   testing::Values( std::vector<uint8_t>{ 0x29, 0x02, 0xBB, 0x00, 0x01, 0xFF, 0x00, 0x01 },
                    std::vector<uint8_t>{ 0x29, 0x02, 0xAB, 0x00, 0x03, 0x01, 0x02, 0x00, 0x01, 0x11 },
                    std::vector<uint8_t>{ 0x29, 0x02, 0xBB, 0x00, 0x01, 0x05, 0x00, 0x02, 0x00, 0x55, 0x23 } ) );
#endif

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::VerifyOwnership_positiveResponse
///    :id: TS_UT_Authentication_UT_VerifyOwnership_positiveResponse
///    :status: accepted
///    :tests: SWS_DM_01123, SWS_DM_01128_EXT, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the ProofOfOwnership API of Authentication class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the Authentication class and call the ProofOfOwnership API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that a positive response is received for ProofOfOwnership subfunction if the payload length is correct.
///
///    Test Steps
///    ----------
///
///    1. Create instance of Authentication class with required parameters.
///    2. Call ProofOfOwnership API and verify that a valid result is received.
///@endverbatim
TEST_F( Authentication_UT, VerifyOwnership_positiveResponse )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x03, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };

   ara::core::Vector<ara::core::Byte> sessionKeyInfo { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               sessionKeyInfoSpan { ara::core::Span<ara::core::Byte>( sessionKeyInfo.data(), sessionKeyInfo.size() ) };

   auto returnValue { ara::core::Result<ara::core::Span<ara::core::Byte>>( sessionKeyInfoSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyOwnershipMock ).WillOnce( [&returnValue]()
   {
      return returnValue;
   } );

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( output.getResponseData().size(), 8 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x12, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05 };

   ASSERT_EQ( output.getResponseData(), expectedPositiveResponse );
}

/// Verify that a positive response is received for ProofOfOwnership subfunction if the payload length is correct
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( Authentication_UT, VerifyOwnership_positiveResponse_noEphemeralPublicKeyClient )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication };
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x03, 0x00, 0x01, 0x01, 0x00, 0x00 };

   ara::core::Vector<ara::core::Byte> sessionKeyInfo { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               sessionKeyInfoSpan { ara::core::Span<ara::core::Byte>( sessionKeyInfo.data(), sessionKeyInfo.size() ) };

   auto returnValue { ara::core::Result<ara::core::Span<ara::core::Byte>>( sessionKeyInfoSpan ) };

   EXPECT_CALL( *m_authenticationMock, VerifyOwnershipMock ).WillOnce( [&returnValue]()
   {
      return returnValue;
   } );

   auto future { m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ) };

   EXPECT_TRUE( future.is_ready() );
   auto output { future.get() };

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( output.getResponseData().size(), 8 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x12, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05 };

   ASSERT_EQ( output.getResponseData(), expectedPositiveResponse );
}

/// Verify that a negative response (0x13) is received for ProofOfOwnership subfunction if the payload length is incorrect
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_P( Authentication_VerifyOwnership_UT, VerifyOwnership_IncorrectPayloadLength )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data = GetParam();

   ara::core::Vector<ara::core::Byte> sessionKeyInfo { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               sessionKeyInfoSpan { ara::core::Span<ara::core::Byte>( sessionKeyInfo.data(), sessionKeyInfo.size() ) };

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

#ifndef DOXYGEN_SKIP
INSTANTIATE_TEST_CASE_P(
   VerifyOwnership_IncorrectPayloadLength_Set,
   Authentication_VerifyOwnership_UT,
   testing::Values( std::vector<uint8_t>{ 0x29, 0x03, 0x00, 0x01, 0xFF, 0x00 },
                    std::vector<uint8_t>{ 0x29, 0x03, 0x00, 0x03, 0xFF, 0x00, 0x01, 0xDD },
                    std::vector<uint8_t>{ 0x29, 0x03, 0x00, 0x03, 0x05, 0x00, 0x02, 0x00, 0x05, 0x23 } ) );
#endif

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::VerifyOwnership_applicationError
///    :id: TS_UT_Authentication_UT_VerifyOwnership_applicationError
///    :status: accepted
///    :tests: SWS_DM_01123, SWS_DM_01128_EXT, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the VerifyOwnership API of Authentication class and verify the Errors returned by the API.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the Authentication class and call the VerifyOwnership API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the NRC sent by application is received by tester if it is allowed for the method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of Authentication class with required parameters.
///    2. Call VerifyOwnership API and set an error code to be returned.
///    3. Verify that the final negative response has the same error code set by the application.
///@endverbatim
TEST_F( Authentication_UT, VerifyOwnership_applicationError )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x03, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };

   EXPECT_CALL( *m_authenticationMock, VerifyOwnershipMock ).WillOnce( [] ( ) -> ara::core::Result<ara::core::Span<ara::core::Byte>>
   {
      return ara::core::Result<ara::core::Span<ara::core::Byte>>::FromError( ara::diag::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent );
   } );

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kCertificateVerificationFailedInvalidContent );
}

/// Verify that a negative response NRC 0x10 is received for ProofOfOwnership subfunction if application raises an error from wrong error domain
///
/// Test Methods:
/// test_equi_class
TEST_F( Authentication_UT, VerifyOwnership_applicationError_wrongErrorDomain )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x03, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };

   EXPECT_CALL( *m_authenticationMock, VerifyOwnershipMock ).WillOnce( [] ( ) -> ara::core::Result<ara::core::Span<ara::core::Byte>>
   {
      return ara::core::Result<ara::core::Span<ara::core::Byte>>::FromError( ara::diag::DiagErrc::kRejected );
   } );

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Authentication_UT::transmitCertificate_positiveResponse
///    :id: TS_UT_Authentication_UT_transmitCertificate_positiveResponse
///    :status: accepted
///    :tests: SWS_DM_01123, SWS_DM_01129_EXT, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the TransmitCertificate API of Authentication class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the Authentication class and call the TransmitCertificate API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that a positive response is received with correct length encodings for TransmitCertificate request.
///
///    Test Steps
///    ----------
///
///    1. Create instance of Authentication class with required parameters.
///    2. Call TransmitCertificate API and verify that a valid result is received.
///@endverbatim
TEST_F( Authentication_UT, transmitCertificate_positiveResponse )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication };
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x04, 0xAB, 0xCD, 0x00, 0x01, 0x11 };

   auto returnValue { ara::core::Result<void>() };

   EXPECT_CALL( *m_authenticationMock, TransmitCertificateMock ).WillOnce( [&returnValue]()
   {
      return returnValue;
   } );

   auto future { m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ) };

   EXPECT_TRUE( future.is_ready() );
   auto output { future.get() };

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( output.getResponseData().size(), 1 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x13 };

   ASSERT_EQ( output.getResponseData(), expectedPositiveResponse );
}

/// Verify that a negative response 0x13 is received for TransmitCertificate request if the length of the payload is incorrect
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_P( Authentication_TransmitCertificate_UT, transmitCertificate_incorrectPayloadLength )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data = GetParam();

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

#ifndef DOXYGEN_SKIP
INSTANTIATE_TEST_CASE_P(
   transmitCertificate_incorrectPayloadLength_Set,
   Authentication_TransmitCertificate_UT,
   testing::Values( std::vector<uint8_t>{ 0x29, 0x04, 0x0a, 0x0b, 0x01, 0xFF },
                    std::vector<uint8_t>{ 0x29, 0x04, 0x0a, 0x0b, 0x00, 0x03, 0xFF, 0x00 } ) );
#endif

/// Verify that a negative response is received for TransmitCertificate subfunction if application raises an error
TEST_F( Authentication_UT, transmitCertificate_applicationError )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   request_data { 0x29, 0x04, 0xAB, 0xCD, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04 };


   EXPECT_CALL( *m_authenticationMock, TransmitCertificateMock ).WillOnce( []()
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagUdsNrcErrc::kOwnershipVerificationFailed );
   } );

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kOwnershipVerificationFailed );
}

/// Verify that a negative response NRC 0x10 is received for TransmitCertificate subfunction if application raises an error from wrong error domain
///
/// Test Methods:
/// test_equi_class
TEST_F( Authentication_UT, transmitCertificate_applicationError_wrongDomain )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication };
   ara::core::Vector<uint8_t>                                   request_data { 0x29U, 0x04U, 0xABU, 0xCDU, 0x00U, 0x04U, 0x01U, 0x02U, 0x03U, 0x04U };

   EXPECT_CALL( *m_authenticationMock, TransmitCertificateMock ).WillOnce( []()
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kRejected );
   } );

   auto future { m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ) };

   EXPECT_TRUE( future.is_ready() );
   auto output { future.get() };

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}
