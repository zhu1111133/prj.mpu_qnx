//! @copyright 2023 ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "AuthenticationImpl.h"
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace ara {

namespace diag {

namespace {

static constexpr std::size_t AUTHENTICATION_SUBFUNCTION_OFFSET { 1U };
static constexpr std::size_t AUTHENTICATION_COMMUNICATION_CONFIGURATION_OFFSET { 2U };
static constexpr std::size_t AUTHENTICATION_LENGTH_OF_CERTIFICATE_CLIENT_OFFSET_MSB { 3U };
static constexpr std::size_t AUTHENTICATION_LENGTH_OF_CERTIFICATE_CLIENT_OFFSET_LSB { 4U };
static constexpr std::size_t AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET { 5U };
static constexpr std::size_t AUTHENTICATION_LENGTH_BYTES { 2U };
static constexpr std::size_t BYTE_SHIFT { 8U };

static constexpr uint8_t AUTHENTICATION_RETURN_PARAMETER_CERTIFICATE_VERIFIED_OWNERSHIP_VERIFICATION_NECESSARY { 0x11U };
static constexpr uint8_t AUTHENTICATION_RETURN_PARAMETER_OWNERSHIP_VERIFIED_AUTHENTICATION_COMPLETE { 0x12U };
static constexpr uint8_t AUTHENTICATION_RETURN_PARAMETER_CERTIFICATE_VERIFIED { 0x13U };


static constexpr std::size_t AUTHENTICATION_OWNERSHIP_LENGTH_OF_PROOF_OF_OWNERSHIP_OFFSET_MSB { 2U };
static constexpr std::size_t AUTHENTICATION_OWNERSHIP_LENGTH_OF_PROOF_OF_OWNERSHIP_OFFSET_LSB { 3U };
static constexpr std::size_t AUTHENTICATION_OWNERSHIP_PROOF_OF_OWNERSHIP_CLIENT_OFFSET { 4U };

static constexpr std::size_t AUTHENTICATION_TRANSMIT_CERTIFICATE_LENGTH_OF_CERTIFICATE_DATA_OFFSET_MSB { 4U };
static constexpr std::size_t AUTHENTICATION_TRANSMIT_CERTIFICATE_LENGTH_OF_CERTIFICATE_DATA_OFFSET_LSB { 5U };
static constexpr std::size_t AUTHENTICATION_TRANSMIT_CERTIFICATE_OF_CERTIFICATE_DATA_OFFSET { 6U };

static constexpr uint8_t VERIFY_CERTIFICATE_UNIDIRECTIONAL { 1U };
static constexpr uint8_t VERIFY_CERTIFICATE_BIDIRECTIONAL { 2U };
static constexpr uint8_t PROOF_OF_OWNERSHIP { 3U };
static constexpr uint8_t TRANSMIT_CERTIFICATE { 4U };

}

Authentication::Impl::Impl( const ara::core::InstanceSpecifier& f_araDiagInstanceSpecifier, Authentication* f_interfaceObj )
   : AraUdsServiceHandler( f_araDiagInstanceSpecifier ),
     m_interfaceObj( f_interfaceObj ),
     m_authenticationSkeleton{ nullptr }
{
   auto& skeletonFactory = AbstractUdsServiceSkeletonFactory::getConcreteFactory();

   m_authenticationSkeleton = skeletonFactory.getSkeleton( f_araDiagInstanceSpecifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication );
}

void Authentication::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
{
   m_authenticationSkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
}

void Authentication::Impl::implOffer()
{
   m_authenticationSkeleton->offer();
}

void Authentication::Impl::implStopOffer()
{
   m_authenticationSkeleton->stopOffer();
}

// TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::validateAndCallVerifyCertificateUnidirectional( ara::core::Span<const uint8_t> f_requestData,
                                                                                                                                                const ara::diag::MetaInfo&     f_metaInfo,
                                                                                                                                                ara::diag::CancellationHandler f_cancellationHandler ) const
{
   // SID + SubFunction + 1 byte commConfig + 2 byte lengthOfCertificateClient + 1 byte min certificateClient + 2 byte lengthOfChallengeClient + 0 byte min challengeClient
   constexpr std::size_t MIN_LENGTH_VERIFY_CERT_UNI { 8U };

   if( f_requestData.size() < MIN_LENGTH_VERIFY_CERT_UNI )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Minimum length of request not reached";

      return createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   ara::core::Byte communicationConfiguration { f_requestData[AUTHENTICATION_COMMUNICATION_CONFIGURATION_OFFSET] };

   auto lengthOfCertificateClient = static_cast<std::size_t>( f_requestData[AUTHENTICATION_LENGTH_OF_CERTIFICATE_CLIENT_OFFSET_MSB] );

   lengthOfCertificateClient = ( lengthOfCertificateClient << BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_LENGTH_OF_CERTIFICATE_CLIENT_OFFSET_LSB] );

   // SID + SubFunction + 1 byte commConfig + 2 byte lengthOfCertificateClient + 2 byte lengthOfChallengeClient
   constexpr std::size_t MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT { 7U };

   if( f_requestData.size() < MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT + lengthOfCertificateClient )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Invalid client certificate length";

      return createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto clientCertificate = ara::core::as_bytes( f_requestData.subspan( AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET, lengthOfCertificateClient ) );

   std::size_t lengthOfChallengeClient = static_cast<std::size_t>( f_requestData[AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET + lengthOfCertificateClient] );

   lengthOfChallengeClient = ( lengthOfChallengeClient << BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET + lengthOfCertificateClient + 1U] );

   if( f_requestData.size() != ( MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT + lengthOfCertificateClient + lengthOfChallengeClient ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Invalid client challenge length";

      return createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto clientChallenge = ara::core::Span<const ara::core::Byte>{};

   if( lengthOfChallengeClient != 0U )
   {
      clientChallenge = ara::core::as_bytes( f_requestData.subspan( MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT + lengthOfCertificateClient, lengthOfChallengeClient ) );
   }

   auto authentificationOutputFuture = m_interfaceObj->VerifyCertificateUnidirectional( communicationConfiguration, clientCertificate, clientChallenge, f_metaInfo, std::move( f_cancellationHandler ) );

   return authentificationOutputFuture.then( Authentication::Impl::onVerifyCertificateUnidirectionalResultReady );
}

// TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::validateAndCallVerifyCertificateBidirectional( ara::core::Span<const uint8_t> f_requestData,
                                                                                                                                               const ara::diag::MetaInfo&     f_metaInfo,
                                                                                                                                               ara::diag::CancellationHandler f_cancellationHandler ) const
{
   // SID + SubFunction + 1 byte commConfig + 2 byte lengthOfCertificateClient + 1 byte min certificateClient + 2 byte lengthOfChallengeClient + 1 byte min challengeClient
   constexpr std::size_t MIN_LENGTH_VERIFY_CERT_BI { 9U };

   if( f_requestData.size() < MIN_LENGTH_VERIFY_CERT_BI )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Minimum length of request not reached";

      return createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   ara::core::Byte communicationConfiguration = ara::core::Byte( f_requestData[AUTHENTICATION_COMMUNICATION_CONFIGURATION_OFFSET] );

   std::size_t lengthOfCertificateClient = static_cast<std::size_t>( f_requestData[AUTHENTICATION_LENGTH_OF_CERTIFICATE_CLIENT_OFFSET_MSB] );

   lengthOfCertificateClient = ( lengthOfCertificateClient << BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_LENGTH_OF_CERTIFICATE_CLIENT_OFFSET_LSB] );

   // SID + SubFunction + 1 byte commConfig + 2 byte lengthCertClient  + 2 byte lengthChallengeClient + 1 byte min certClient
   constexpr std::size_t MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CHALLENGE { 8U };

   if( f_requestData.size() < ( MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CHALLENGE + lengthOfCertificateClient ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Invalid client certificate length";

      return createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto clientCertificate = ara::core::as_bytes( f_requestData.subspan( AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET, lengthOfCertificateClient ) );

   std::size_t lengthOfChallengeClient = static_cast<std::size_t>( f_requestData[AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET + lengthOfCertificateClient] );

   lengthOfChallengeClient = ( lengthOfChallengeClient << BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET + lengthOfCertificateClient + 1U] );

   // SID + SubFunction + 1 byte commConfig + 2 byte lengthCertClient + 2 byte lengthChallengeClient
   constexpr std::size_t MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CERT_AND_CHALLENGE { 7U };

   if( f_requestData.size() != ( MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CERT_AND_CHALLENGE + lengthOfCertificateClient + lengthOfChallengeClient ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Invalid client challenge length";

      return createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto clientChallenge = ara::core::as_bytes( f_requestData.subspan( MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CERT_AND_CHALLENGE + lengthOfCertificateClient, lengthOfChallengeClient ) );

   auto authentificationOutputFuture = m_interfaceObj->VerifyCertificateBidirectional( communicationConfiguration, clientCertificate, clientChallenge, f_metaInfo, std::move( f_cancellationHandler ) );

   return authentificationOutputFuture.then( Authentication::Impl::onVerifyCertificateBidirectionalResultReady );
}

// TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::validateAndCallVerifyOwnership( ara::core::Span<const uint8_t> f_requestData,
                                                                                                                                const ara::diag::MetaInfo&     f_metaInfo,
                                                                                                                                ara::diag::CancellationHandler f_cancellationHandler ) const
{
   // SID + SubFunction + 2 byte lengthOfProofOfOwnershipClient + 1 byte min proofOfOwnershipClient + 2 byte lengthOfEphemeralPublicKeyClient + 0 min ephemeralPublicKeyClient
   constexpr std::size_t MIN_LENGTH_PROOF_OF_OWNERSHIP { 7U };

   if( f_requestData.size() < MIN_LENGTH_PROOF_OF_OWNERSHIP )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Minimum length of request not reached";

      return createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   std::size_t lengthOfProofOfOwnershipClient = static_cast<std::size_t>( f_requestData[AUTHENTICATION_OWNERSHIP_LENGTH_OF_PROOF_OF_OWNERSHIP_OFFSET_MSB] );

   lengthOfProofOfOwnershipClient = ( lengthOfProofOfOwnershipClient << BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_OWNERSHIP_LENGTH_OF_PROOF_OF_OWNERSHIP_OFFSET_LSB] );

   // SID + SubFunction + 2 byte lengthOfProofOfOwnershipClient + 2 byte lengthOfEphemeralPublicKeyClient
   constexpr std::size_t MIN_LENGTH_PROOF_OF_OWNERSHIP_WITHOUT_KEY { 6U };

   if( f_requestData.size() < ( MIN_LENGTH_PROOF_OF_OWNERSHIP_WITHOUT_KEY + lengthOfProofOfOwnershipClient ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Invalid proof of ownership client length";

      return createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto proofOfOwnershipClient = ara::core::as_bytes( f_requestData.subspan( AUTHENTICATION_OWNERSHIP_PROOF_OF_OWNERSHIP_CLIENT_OFFSET, lengthOfProofOfOwnershipClient ) );

   std::size_t lengthOfEphemeralPublicKeyClient = static_cast<std::size_t>( f_requestData[AUTHENTICATION_OWNERSHIP_PROOF_OF_OWNERSHIP_CLIENT_OFFSET + lengthOfProofOfOwnershipClient] );

   lengthOfEphemeralPublicKeyClient = ( lengthOfEphemeralPublicKeyClient << BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_OWNERSHIP_PROOF_OF_OWNERSHIP_CLIENT_OFFSET + lengthOfProofOfOwnershipClient + 1U] );

   if( f_requestData.size() != ( MIN_LENGTH_PROOF_OF_OWNERSHIP_WITHOUT_KEY + lengthOfProofOfOwnershipClient + lengthOfEphemeralPublicKeyClient ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Invalid ephemeral public key client length";

      return createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto ephemeralPublicKeyClient = ara::core::Span<const ara::core::Byte>{};

   if( lengthOfEphemeralPublicKeyClient != 0U )
   {
      ephemeralPublicKeyClient = ara::core::as_bytes( f_requestData.subspan( AUTHENTICATION_OWNERSHIP_PROOF_OF_OWNERSHIP_CLIENT_OFFSET + lengthOfProofOfOwnershipClient + AUTHENTICATION_LENGTH_BYTES, lengthOfEphemeralPublicKeyClient ) );
   }

   auto authenticationOutputResult = m_interfaceObj->VerifyOwnership( proofOfOwnershipClient, ephemeralPublicKeyClient, f_metaInfo, std::move( f_cancellationHandler ) );

   if( authenticationOutputResult )
   {
      ara::core::Vector<std::uint8_t> intermediateResult {};

      auto sessionKeyInfo = authenticationOutputResult.Value();

      intermediateResult.push_back( AUTHENTICATION_RETURN_PARAMETER_OWNERSHIP_VERIFIED_AUTHENTICATION_COMPLETE );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( sessionKeyInfo.size() & 0xFF00U ) >> BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( sessionKeyInfo.size() & 0xFFU ) ) );

      // RULECHECKER_comment(1, 1, check_reinterpret_cast, "analyzed with PWI #39534", true);
      (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( sessionKeyInfo.data() ), reinterpret_cast<uint8_t*>( sessionKeyInfo.data() + sessionKeyInfo.size() ) );

      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( std::move( intermediateResult ) );

      auto serviceResponsePromise = ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>();

      serviceResponsePromise.set_value( std::move( serviceResponse ) );

      return serviceResponsePromise.get_future();
   }

   const auto error = authenticationOutputResult.Error();

   return createServiceResponseWithErrorCode( getErrorCode( error ) );
}

// TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::validateAndCallTransmitCertificate( ara::core::Span<const uint8_t> f_requestData,
                                                                                                                                    const ara::diag::MetaInfo&     f_metaInfo,
                                                                                                                                    ara::diag::CancellationHandler f_cancellationHandler ) const
{
   // SID + SubFunction + 2 byte certificateEvaluationId + 2 byte lengthOfCertificateData + 1 byte min certificateData
   constexpr std::size_t MIN_LENGTH_TRANSMIT_CERT { 7U };

   if( ( f_requestData.size() ) < MIN_LENGTH_TRANSMIT_CERT )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Minimum length of request not reached";

      return createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   std::size_t lengthOfCertificateData = static_cast<std::size_t>( f_requestData[AUTHENTICATION_TRANSMIT_CERTIFICATE_LENGTH_OF_CERTIFICATE_DATA_OFFSET_MSB] );

   lengthOfCertificateData = ( lengthOfCertificateData << BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_TRANSMIT_CERTIFICATE_LENGTH_OF_CERTIFICATE_DATA_OFFSET_LSB] );

   // SID + SubFunction + 2 byte certificateEvaluationId + 2 byte lengthOfCertificateData
   constexpr std::size_t MIN_LENGTH_TRANSMIT_CERT_WITHOUT_CERT_DATA { 6U };

   if( f_requestData.size() != ( MIN_LENGTH_TRANSMIT_CERT_WITHOUT_CERT_DATA + lengthOfCertificateData ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Invalid certificate data length";

      return createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto certificateData = ara::core::as_bytes( f_requestData.subspan( AUTHENTICATION_TRANSMIT_CERTIFICATE_OF_CERTIFICATE_DATA_OFFSET, lengthOfCertificateData ) );

   auto authenticationOutputResult = m_interfaceObj->TransmitCertificate( certificateData, f_metaInfo, std::move( f_cancellationHandler ) );

   if( authenticationOutputResult )
   {
      ara::core::Vector<std::uint8_t> intermediateResult {};

      intermediateResult.push_back( AUTHENTICATION_RETURN_PARAMETER_CERTIFICATE_VERIFIED );

      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( std::move( intermediateResult ) );

      auto serviceResponsePromise = ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>();

      serviceResponsePromise.set_value( std::move( serviceResponse ) );

      return serviceResponsePromise.get_future();
   }

   const auto error = authenticationOutputResult.Error();

   return createServiceResponseWithErrorCode( getErrorCode( error ) );
}

// TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
// RULECHECKER_comment(1, 1, check_max_parameters, "refactored with WI #43213", true);
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::implProcess( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
                                                                                                             ara::core::Span<const uint8_t>                               f_requestData,
                                                                                                             const ara::diag::MetaInfo&                                   f_metaInfo,
                                                                                                             ara::diag::CancellationHandler                               f_cancellationHandler )
{
   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication == f_requestType )
   {
      if( VERIFY_CERTIFICATE_UNIDIRECTIONAL == f_requestData[AUTHENTICATION_SUBFUNCTION_OFFSET] )
      {
         return validateAndCallVerifyCertificateUnidirectional( f_requestData, f_metaInfo, std::move( f_cancellationHandler ) );
      }

      if( VERIFY_CERTIFICATE_BIDIRECTIONAL == f_requestData[AUTHENTICATION_SUBFUNCTION_OFFSET] )
      {
         return validateAndCallVerifyCertificateBidirectional( f_requestData, f_metaInfo, std::move( f_cancellationHandler ) );
      }

      if( PROOF_OF_OWNERSHIP == f_requestData[AUTHENTICATION_SUBFUNCTION_OFFSET] )
      {
         return validateAndCallVerifyOwnership( f_requestData, f_metaInfo, std::move( f_cancellationHandler ) );
      }

      if( TRANSMIT_CERTIFICATE == f_requestData[AUTHENTICATION_SUBFUNCTION_OFFSET] )
      {
         return validateAndCallTransmitCertificate( f_requestData, f_metaInfo, std::move( f_cancellationHandler ) );
      }
   }

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " request not supported ";

   return createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::onVerifyCertificateUnidirectionalResultReady( ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                                                                                                                                                                           ara::core::Span<ara::core::Byte>>> f_authentificationOutputFuture )
{
   ara::core::Vector<std::uint8_t> intermediateResult {};

   auto getVerifyCertificateUnidirectionalResult = f_authentificationOutputFuture.GetResult();

   if( getVerifyCertificateUnidirectionalResult )
   {
      intermediateResult.push_back( AUTHENTICATION_RETURN_PARAMETER_CERTIFICATE_VERIFIED_OWNERSHIP_VERIFICATION_NECESSARY );

      auto challengeServer = std::get<0>( getVerifyCertificateUnidirectionalResult.Value() );

      if( challengeServer.empty() )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " challengeServer is empty";

         return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( { bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) } );
      }

      auto ephemeralPublicKeyServer = std::get<1>( getVerifyCertificateUnidirectionalResult.Value() );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( challengeServer.size() & 0xFF00U ) >> BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( challengeServer.size() & 0xFFU ) ) );

      (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( challengeServer.data() ), reinterpret_cast<uint8_t*>( challengeServer.data() + challengeServer.size() ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( ephemeralPublicKeyServer.size() & 0xFF00U ) >> BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( ephemeralPublicKeyServer.size() & 0xFFU ) ) );

      (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( ephemeralPublicKeyServer.data() ), reinterpret_cast<uint8_t*>( ephemeralPublicKeyServer.data() + ephemeralPublicKeyServer.size() ) );

      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( std::move( intermediateResult ) );

      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
   }

   const auto error = getVerifyCertificateUnidirectionalResult.Error();

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( getErrorCode( error ) );

   return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
}

ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::onVerifyCertificateBidirectionalResultReady( ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                                                                                                                                                                          ara::core::Span<ara::core::Byte>,
                                                                                                                                                                          ara::core::Span<ara::core::Byte>,
                                                                                                                                                                          ara::core::Span<ara::core::Byte>>> f_authentificationOutputFuture )
{
   ara::core::Vector<std::uint8_t> intermediateResult {};

   auto getVerifyCertificateUnidirectionalResult = f_authentificationOutputFuture.GetResult();

   if( getVerifyCertificateUnidirectionalResult )
   {
      intermediateResult.push_back( AUTHENTICATION_RETURN_PARAMETER_CERTIFICATE_VERIFIED_OWNERSHIP_VERIFICATION_NECESSARY );

      auto challengeServer        = std::get<0>( getVerifyCertificateUnidirectionalResult.Value() );
      auto certificateServer      = std::get<1>( getVerifyCertificateUnidirectionalResult.Value() );
      auto proofOfOwnershipServer = std::get<2>( getVerifyCertificateUnidirectionalResult.Value() );

      if( challengeServer.empty() || certificateServer.empty() || proofOfOwnershipServer.empty() )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Return value contains some empty values which are mandatory";

         return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
      }

      auto ephemeralPublicKeyServer = std::get<3>( getVerifyCertificateUnidirectionalResult.Value() );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( challengeServer.size() & 0xFF00U ) >> BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( challengeServer.size() & 0xFFU ) ) );

      (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( challengeServer.data() ), reinterpret_cast<uint8_t*>( challengeServer.data() + challengeServer.size() ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( certificateServer.size() & 0xFF00U ) >> BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( certificateServer.size() & 0xFFU ) ) );

      (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( certificateServer.data() ), reinterpret_cast<uint8_t*>( certificateServer.data() + certificateServer.size() ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( proofOfOwnershipServer.size() & 0xFF00U ) >> BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( proofOfOwnershipServer.size() & 0xFFU ) ) );

      (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( proofOfOwnershipServer.data() ), reinterpret_cast<uint8_t*>( proofOfOwnershipServer.data() + proofOfOwnershipServer.size() ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( ephemeralPublicKeyServer.size() & 0xFF00U ) >> BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( ephemeralPublicKeyServer.size() & 0xFFU ) ) );

      if( ephemeralPublicKeyServer.size() != 0U )
      {
         (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( ephemeralPublicKeyServer.data() ), reinterpret_cast<uint8_t*>( ephemeralPublicKeyServer.data() + ephemeralPublicKeyServer.size() ) );
      }

      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( std::move( intermediateResult ) );

      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
   }

   const auto error = getVerifyCertificateUnidirectionalResult.Error();

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( getErrorCode( error ) );

   return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
}

ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> Authentication::Impl::createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode f_error )
{
   auto serviceResponsePromise = ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>();

   serviceResponsePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( f_error ) );

   return serviceResponsePromise.get_future();
}

bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode Authentication::Impl::getErrorCode( ara::core::ErrorCode f_error )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode responseCode;

   if( f_error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
   {
      responseCode = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( f_error.Value() );
   }
   else
   {
      responseCode = bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject;
   }

   return responseCode;
}

} // namespace diag

} // namespace ara
