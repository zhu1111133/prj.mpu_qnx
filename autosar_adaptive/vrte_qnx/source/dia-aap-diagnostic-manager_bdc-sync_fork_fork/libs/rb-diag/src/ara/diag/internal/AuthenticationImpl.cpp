//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "AuthenticationImpl.h"
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace ara {

namespace diag {

namespace {

static constexpr std::size_t AUTHENTICATION_COMMUNICATION_CONFIGURATION_OFFSET { 2U };
static constexpr std::size_t AUTHENTICATION_LENGTH_OF_CERTIFICATE_CLIENT_OFFSET_MSB { 3U };
static constexpr std::size_t AUTHENTICATION_LENGTH_OF_CERTIFICATE_CLIENT_OFFSET_LSB { 4U };
static constexpr std::size_t AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET { 5U };
static constexpr std::size_t AUTHENTICATION_BYTE_SHIFT { 8U };

static constexpr uint8_t AUTHENTICATION_RETURN_PARAMETER_CERTIFICATE_VERIFIED_OWNERSHIP_VERIFICATION_NECESSARY { 0x11U };

static constexpr std::size_t LOWER_BYTE_UINT16_OFFSET { 1U };
static constexpr std::size_t ZERO_LENGTH { 0U };
static constexpr std::size_t MAX_SERVER_SIZE { 0xFFFFU };

using bosch::vrte::dia::rb_diag_common::Logger;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode;
using bosch::vrte::dia::rb_diag_udsservices::ServiceResponse;

}

Authentication::Impl::Impl( const ara::core::InstanceSpecifier& f_araDiagInstanceSpecifier, Authentication* f_interfaceObj )
   : AraUdsServiceHandler( f_araDiagInstanceSpecifier ),
     m_interfaceObj( f_interfaceObj ),
     m_authenticationSkeleton{ nullptr }
{
   auto& skeletonFactory { AbstractUdsServiceSkeletonFactory::getConcreteFactory() };

   m_authenticationSkeleton = skeletonFactory.getSkeleton( f_araDiagInstanceSpecifier, UdsServiceRequestType::Authentication );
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

ara::core::Future<ServiceResponse> Authentication::Impl::validateAndCallVerifyCertificateUnidirectional( ara::core::Span<const uint8_t> f_requestData,
                                                                                                         const ara::diag::MetaInfo&     f_metaInfo,
                                                                                                         ara::diag::CancellationHandler f_cancellationHandler ) const
{
   // SID + SubFunction + 1 byte commConfig + 2 byte lengthOfCertificateClient + 1 byte min certificateClient + 2 byte lengthOfChallengeClient + 0 byte min challengeClient
   constexpr std::size_t MIN_LENGTH_VERIFY_CERT_UNI { 8U };

   if( f_requestData.size() < MIN_LENGTH_VERIFY_CERT_UNI )
   {
      Logger::getLogger().LogError() << __func__ << " Minimum length of request not reached";

      return createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   ara::core::Byte communicationConfiguration { f_requestData[AUTHENTICATION_COMMUNICATION_CONFIGURATION_OFFSET] };

   std::size_t lengthOfCertificateClient { static_cast<std::size_t>( f_requestData[AUTHENTICATION_LENGTH_OF_CERTIFICATE_CLIENT_OFFSET_MSB] ) };

   lengthOfCertificateClient = ( lengthOfCertificateClient << AUTHENTICATION_BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_LENGTH_OF_CERTIFICATE_CLIENT_OFFSET_LSB] );

   // SID + SubFunction + 1 byte commConfig + 2 byte lengthOfCertificateClient + 2 byte lengthOfChallengeClient
   constexpr std::size_t MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT { 7U };

   if( lengthOfCertificateClient > ( f_requestData.size() - MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT ) )
   {
      Logger::getLogger().LogError() << __func__ << ": client certificate length is too big";

      return createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto clientCertificate { ara::core::as_bytes( f_requestData.subspan( AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET, lengthOfCertificateClient ) ) };

   std::size_t lengthOfChallengeClient { static_cast<std::size_t>( f_requestData[AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET + lengthOfCertificateClient] ) };

   lengthOfChallengeClient = ( lengthOfChallengeClient << AUTHENTICATION_BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET + lengthOfCertificateClient + LOWER_BYTE_UINT16_OFFSET] );

   if( lengthOfChallengeClient != ( f_requestData.size() - MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT - lengthOfCertificateClient ) )
   {
      Logger::getLogger().LogError() << __func__ << " Invalid client challenge length";

      return createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto clientChallenge { ara::core::Span<const ara::core::Byte>{} };

   if( ZERO_LENGTH != lengthOfChallengeClient )
   {
      clientChallenge = ara::core::as_bytes( f_requestData.subspan( MIN_LENGTH_VERIFY_CERT_CLIENT_UNI_WITHOUT_CERT + lengthOfCertificateClient, lengthOfChallengeClient ) );
   }

   auto authentificationOutputFuture { m_interfaceObj->VerifyCertificateUnidirectional( communicationConfiguration, clientCertificate, clientChallenge, f_metaInfo, std::move( f_cancellationHandler ) ) };

   return authentificationOutputFuture.then( Authentication::Impl::onVerifyCertificateUnidirectionalResultReady );
}

ara::core::Future<ServiceResponse> Authentication::Impl::validateAndCallVerifyCertificateBidirectional( ara::core::Span<const uint8_t> f_requestData,
                                                                                                        const ara::diag::MetaInfo&     f_metaInfo,
                                                                                                        ara::diag::CancellationHandler f_cancellationHandler ) const
{
   // SID + SubFunction + 1 byte commConfig + 2 byte lengthOfCertificateClient + 1 byte min certificateClient + 2 byte lengthOfChallengeClient + 1 byte min challengeClient
   constexpr std::size_t MIN_LENGTH_VERIFY_CERT_BI { 9U };

   if( f_requestData.size() < MIN_LENGTH_VERIFY_CERT_BI )
   {
      Logger::getLogger().LogError() << __func__ << " Minimum length of request not reached";

      return createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   ara::core::Byte communicationConfiguration { ara::core::Byte( f_requestData[AUTHENTICATION_COMMUNICATION_CONFIGURATION_OFFSET] ) };

   std::size_t lengthOfCertificateClient { static_cast<std::size_t>( f_requestData[AUTHENTICATION_LENGTH_OF_CERTIFICATE_CLIENT_OFFSET_MSB] ) };

   lengthOfCertificateClient = ( lengthOfCertificateClient << AUTHENTICATION_BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_LENGTH_OF_CERTIFICATE_CLIENT_OFFSET_LSB] );

   // SID + SubFunction + 1 byte commConfig + 2 byte lengthCertClient  + 2 byte lengthChallengeClient + 1 byte min certChallenge
   constexpr std::size_t MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CHALLENGE { 8U };

   if( lengthOfCertificateClient > ( f_requestData.size() - MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CHALLENGE ) )
   {
      Logger::getLogger().LogError() << __func__ << ": client certificate length is too big";

      return createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto clientCertificate { ara::core::as_bytes( f_requestData.subspan( AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET, lengthOfCertificateClient ) ) };

   std::size_t lengthOfChallengeClient { static_cast<std::size_t>( f_requestData[AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET + lengthOfCertificateClient] ) };

   lengthOfChallengeClient = ( lengthOfChallengeClient << AUTHENTICATION_BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_CERTIFICATE_CLIENT_OFFSET + lengthOfCertificateClient + LOWER_BYTE_UINT16_OFFSET] );

   // SID + SubFunction + 1 byte commConfig + 2 byte lengthCertClient + 2 byte lengthChallengeClient
   constexpr std::size_t MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CERT_AND_CHALLENGE { 7U };

   if( lengthOfChallengeClient != ( f_requestData.size() - MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CERT_AND_CHALLENGE - lengthOfCertificateClient ) )
   {
      Logger::getLogger().LogError() << __func__ << " Invalid client challenge length";

      return createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto clientChallenge { ara::core::as_bytes( f_requestData.subspan( MIN_LENGTH_VERIFY_CERT_BI_WITHOUT_CERT_AND_CHALLENGE + lengthOfCertificateClient, lengthOfChallengeClient ) ) };

   auto authentificationOutputFuture { m_interfaceObj->VerifyCertificateBidirectional( communicationConfiguration, clientCertificate, clientChallenge, f_metaInfo, std::move( f_cancellationHandler ) ) };

   return authentificationOutputFuture.then( Authentication::Impl::onVerifyCertificateBidirectionalResultReady );
}

ara::core::Future<ServiceResponse> Authentication::Impl::validateAndCallVerifyOwnership( ara::core::Span<const uint8_t> f_requestData,
                                                                                         const ara::diag::MetaInfo&     f_metaInfo,
                                                                                         ara::diag::CancellationHandler f_cancellationHandler ) const
{
   // SID + SubFunction + 2 byte lengthOfProofOfOwnershipClient + 1 byte min proofOfOwnershipClient + 2 byte lengthOfEphemeralPublicKeyClient + 0 min ephemeralPublicKeyClient
   static constexpr std::size_t MIN_LENGTH_PROOF_OF_OWNERSHIP { 7U };
   static constexpr std::size_t AUTHENTICATION_OWNERSHIP_PROOF_OF_OWNERSHIP_CLIENT_OFFSET { 4U };
   static constexpr std::size_t AUTHENTICATION_OWNERSHIP_LENGTH_OF_PROOF_OF_OWNERSHIP_OFFSET_LSB { 3U };
   static constexpr std::size_t AUTHENTICATION_OWNERSHIP_LENGTH_OF_PROOF_OF_OWNERSHIP_OFFSET_MSB { 2U };

   if( f_requestData.size() < MIN_LENGTH_PROOF_OF_OWNERSHIP )
   {
      Logger::getLogger().LogError() << __func__ << " Minimum length of request not reached";

      return createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   std::size_t lengthOfProofOfOwnershipClient { static_cast<std::size_t>( f_requestData[AUTHENTICATION_OWNERSHIP_LENGTH_OF_PROOF_OF_OWNERSHIP_OFFSET_MSB] ) };

   lengthOfProofOfOwnershipClient = ( lengthOfProofOfOwnershipClient << AUTHENTICATION_BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_OWNERSHIP_LENGTH_OF_PROOF_OF_OWNERSHIP_OFFSET_LSB] );

   // SID + SubFunction + 2 byte lengthOfProofOfOwnershipClient + 2 byte lengthOfEphemeralPublicKeyClient
   constexpr std::size_t MIN_LENGTH_PROOF_OF_OWNERSHIP_WITHOUT_KEY { 6U };

   if( lengthOfProofOfOwnershipClient > ( f_requestData.size() - MIN_LENGTH_PROOF_OF_OWNERSHIP_WITHOUT_KEY ) )
   {
      Logger::getLogger().LogError() << __func__ << ": proof of ownership client length is too big";

      return createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto proofOfOwnershipClient { ara::core::as_bytes( f_requestData.subspan( AUTHENTICATION_OWNERSHIP_PROOF_OF_OWNERSHIP_CLIENT_OFFSET, lengthOfProofOfOwnershipClient ) ) };

   std::size_t lengthOfEphemeralPublicKeyClient { static_cast<std::size_t>( f_requestData[AUTHENTICATION_OWNERSHIP_PROOF_OF_OWNERSHIP_CLIENT_OFFSET + lengthOfProofOfOwnershipClient] ) };

   lengthOfEphemeralPublicKeyClient = ( lengthOfEphemeralPublicKeyClient << AUTHENTICATION_BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_OWNERSHIP_PROOF_OF_OWNERSHIP_CLIENT_OFFSET + lengthOfProofOfOwnershipClient + LOWER_BYTE_UINT16_OFFSET] );

   if( lengthOfEphemeralPublicKeyClient != ( f_requestData.size() - MIN_LENGTH_PROOF_OF_OWNERSHIP_WITHOUT_KEY - lengthOfProofOfOwnershipClient ) )
   {
      Logger::getLogger().LogError() << __func__ << " Invalid ephemeral public key client length";

      return createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto ephemeralPublicKeyClient { ara::core::Span<const ara::core::Byte>{} };

   if( ZERO_LENGTH != lengthOfEphemeralPublicKeyClient )
   {
      static constexpr std::size_t AUTHENTICATION_LENGTH_BYTES { 2U };

      ephemeralPublicKeyClient = ara::core::as_bytes( f_requestData.subspan( AUTHENTICATION_OWNERSHIP_PROOF_OF_OWNERSHIP_CLIENT_OFFSET + lengthOfProofOfOwnershipClient + AUTHENTICATION_LENGTH_BYTES, lengthOfEphemeralPublicKeyClient ) );
   }

   auto authenticationOutputResult { m_interfaceObj->VerifyOwnership( proofOfOwnershipClient, ephemeralPublicKeyClient, f_metaInfo, std::move( f_cancellationHandler ) ) };

   if( authenticationOutputResult )
   {
      ara::core::Vector<std::uint8_t> intermediateResult {};

      auto                     sessionKeyInfo { authenticationOutputResult.Value() };
      static constexpr uint8_t AUTHENTICATION_RETURN_PARAMETER_OWNERSHIP_VERIFIED_AUTHENTICATION_COMPLETE { 0x12U };

      intermediateResult.push_back( AUTHENTICATION_RETURN_PARAMETER_OWNERSHIP_VERIFIED_AUTHENTICATION_COMPLETE );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( sessionKeyInfo.size() & 0xFF00U ) >> AUTHENTICATION_BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( sessionKeyInfo.size() & 0xFFU ) ) );

      // RULECHECKER_comment(1, 1, check_reinterpret_cast, "reinterpret_cast is used to serialize the ara::core::Bytes into a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
      (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( &( *sessionKeyInfo.begin() ) ), reinterpret_cast<uint8_t*>( &( *sessionKeyInfo.end() ) ) );

      ServiceResponse serviceResponse { std::move( intermediateResult ) };

      auto serviceResponsePromise { ara::core::Promise<ServiceResponse, ara::core::ErrorCode>() };

      serviceResponsePromise.set_value( std::move( serviceResponse ) );

      return serviceResponsePromise.get_future();
   }

   const auto error { authenticationOutputResult.Error() };

   return createServiceResponseWithErrorCode( getErrorCode( error ) );
}

ara::core::Future<ServiceResponse> Authentication::Impl::validateAndCallTransmitCertificate( ara::core::Span<const uint8_t> f_requestData,
                                                                                             const ara::diag::MetaInfo&     f_metaInfo,
                                                                                             ara::diag::CancellationHandler f_cancellationHandler ) const
{
   // SID + SubFunction + 2 byte certificateEvaluationId + 2 byte lengthOfCertificateData + 1 byte min certificateData
   static constexpr std::size_t MIN_LENGTH_TRANSMIT_CERT { 7U };
   static constexpr std::size_t AUTHENTICATION_TRANSMIT_CERTIFICATE_OF_CERTIFICATE_DATA_OFFSET { 6U };
   static constexpr std::size_t AUTHENTICATION_TRANSMIT_CERTIFICATE_LENGTH_OF_CERTIFICATE_DATA_OFFSET_LSB { 5U };
   static constexpr std::size_t AUTHENTICATION_TRANSMIT_CERTIFICATE_LENGTH_OF_CERTIFICATE_DATA_OFFSET_MSB { 4U };

   if( ( f_requestData.size() ) < MIN_LENGTH_TRANSMIT_CERT )
   {
      Logger::getLogger().LogError() << __func__ << " Minimum length of request not reached";

      return createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   std::size_t lengthOfCertificateData { static_cast<std::size_t>( f_requestData[AUTHENTICATION_TRANSMIT_CERTIFICATE_LENGTH_OF_CERTIFICATE_DATA_OFFSET_MSB] ) };

   lengthOfCertificateData = ( lengthOfCertificateData << AUTHENTICATION_BYTE_SHIFT ) | static_cast<std::size_t>( f_requestData[AUTHENTICATION_TRANSMIT_CERTIFICATE_LENGTH_OF_CERTIFICATE_DATA_OFFSET_LSB] );

   // SID + SubFunction + 2 byte certificateEvaluationId + 2 byte lengthOfCertificateData
   constexpr std::size_t MIN_LENGTH_TRANSMIT_CERT_WITHOUT_CERT_DATA { 6U };

   if( lengthOfCertificateData != ( f_requestData.size() - MIN_LENGTH_TRANSMIT_CERT_WITHOUT_CERT_DATA ) )
   {
      Logger::getLogger().LogError() << __func__ << " Invalid certificate data length";

      return createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
   }

   auto certificateData { ara::core::as_bytes( f_requestData.subspan( AUTHENTICATION_TRANSMIT_CERTIFICATE_OF_CERTIFICATE_DATA_OFFSET, lengthOfCertificateData ) ) };

   auto authenticationOutputResult { m_interfaceObj->TransmitCertificate( certificateData, f_metaInfo, std::move( f_cancellationHandler ) ) };

   if( authenticationOutputResult )
   {
      static constexpr uint8_t        AUTHENTICATION_RETURN_PARAMETER_CERTIFICATE_VERIFIED { 0x13U };
      ara::core::Vector<std::uint8_t> intermediateResult {};

      intermediateResult.push_back( AUTHENTICATION_RETURN_PARAMETER_CERTIFICATE_VERIFIED );

      ServiceResponse serviceResponse { std::move( intermediateResult ) };

      auto serviceResponsePromise { ara::core::Promise<ServiceResponse, ara::core::ErrorCode>() };

      serviceResponsePromise.set_value( std::move( serviceResponse ) );

      return serviceResponsePromise.get_future();
   }

   const auto error { authenticationOutputResult.Error() };

   return createServiceResponseWithErrorCode( getErrorCode( error ) );
}

// RULECHECKER_comment(1, 1, check_max_parameters, "refactored with WI #43213", true);
ara::core::Future<ServiceResponse> Authentication::Impl::implProcess( UdsServiceRequestType          f_requestType,
                                                                      ara::core::Span<const uint8_t> f_requestData,
                                                                      const ara::diag::MetaInfo&     f_metaInfo,
                                                                      ara::diag::CancellationHandler f_cancellationHandler )
{
   if( UdsServiceRequestType::Authentication == f_requestType )
   {
      static constexpr uint8_t     VERIFY_CERTIFICATE_UNIDIRECTIONAL { 1U };
      static constexpr uint8_t     VERIFY_CERTIFICATE_BIDIRECTIONAL { 2U };
      static constexpr std::size_t AUTHENTICATION_SUBFUNCTION_OFFSET { 1U };
      static constexpr uint8_t     PROOF_OF_OWNERSHIP { 3U };
      static constexpr uint8_t     TRANSMIT_CERTIFICATE { 4U };
      static constexpr std::size_t AUTHENTICATION_MSG_MIN_LENGTH { 2U };

      if( AUTHENTICATION_MSG_MIN_LENGTH > f_requestData.size() )
      {
         Logger::getLogger().LogError() << __func__ << ": request data size is too small";

         return createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
      }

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
   Logger::getLogger().LogError() << __func__ << " request not supported ";

   return createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode::kGeneralReject );
}

ara::core::Result<ServiceResponse> Authentication::Impl::onVerifyCertificateUnidirectionalResultReady( ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                                                                                                                                    ara::core::Span<ara::core::Byte>>> f_authentificationOutputFuture )
{
   auto getVerifyCertificateUnidirectionalResult { f_authentificationOutputFuture.GetResult() };

   if( getVerifyCertificateUnidirectionalResult )
   {
      ara::core::Vector<std::uint8_t> intermediateResult {};

      intermediateResult.push_back( AUTHENTICATION_RETURN_PARAMETER_CERTIFICATE_VERIFIED_OWNERSHIP_VERIFICATION_NECESSARY );

      auto challengeServer { std::get<0>( getVerifyCertificateUnidirectionalResult.Value() ) };

      if( challengeServer.empty() )
      {
         Logger::getLogger().LogError() << __func__ << " challengeServer is empty";

         return ara::core::Result<ServiceResponse>::FromValue( { ServiceResponse( UdsServiceNegativeResponseCode::kGeneralReject ) } );
      }

      auto ephemeralPublicKeyServer { std::get<1>( getVerifyCertificateUnidirectionalResult.Value() ) };

      if( ( MAX_SERVER_SIZE < challengeServer.size() ) || ( MAX_SERVER_SIZE < ephemeralPublicKeyServer.size() ) )
      {
         Logger::getLogger().LogError() << __func__ << " some return values exceed the maximum allowed size.";

         return ara::core::Result<ServiceResponse>::FromValue( { ServiceResponse( UdsServiceNegativeResponseCode::kGeneralReject ) } );
      }

      intermediateResult.push_back( static_cast<std::uint8_t>( ( challengeServer.size() & 0xFF00U ) >> AUTHENTICATION_BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( challengeServer.size() & 0xFFU ) ) );

      // RULECHECKER_comment(1, 1, check_reinterpret_cast, "reinterpret_cast is used to serialize the ara::core::Bytes into a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
      (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( &( *challengeServer.begin() ) ), reinterpret_cast<uint8_t*>( &( *challengeServer.end() ) ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( ephemeralPublicKeyServer.size() & 0xFF00U ) >> AUTHENTICATION_BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( ephemeralPublicKeyServer.size() & 0xFFU ) ) );

      // RULECHECKER_comment(1, 1, check_reinterpret_cast, "reinterpret_cast is used to serialize the ara::core::Bytes into a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
      (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( &( *ephemeralPublicKeyServer.begin() ) ), reinterpret_cast<uint8_t*>( &( *ephemeralPublicKeyServer.end() ) ) );

      ServiceResponse serviceResponse { std::move( intermediateResult ) };

      return ara::core::Result<ServiceResponse>::FromValue( std::move( serviceResponse ) );
   }

   const auto error { getVerifyCertificateUnidirectionalResult.Error() };

   ServiceResponse serviceResponse { getErrorCode( error ) };

   return ara::core::Result<ServiceResponse>::FromValue( std::move( serviceResponse ) );
}

ara::core::Result<ServiceResponse> Authentication::Impl::onVerifyCertificateBidirectionalResultReady( ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                                                                                                                                   ara::core::Span<ara::core::Byte>,
                                                                                                                                   ara::core::Span<ara::core::Byte>,
                                                                                                                                   ara::core::Span<ara::core::Byte>>> f_authentificationOutputFuture )
{
   auto getVerifyCertificateUnidirectionalResult { f_authentificationOutputFuture.GetResult() };

   if( getVerifyCertificateUnidirectionalResult )
   {
      ara::core::Vector<std::uint8_t> intermediateResult {};
      intermediateResult.push_back( AUTHENTICATION_RETURN_PARAMETER_CERTIFICATE_VERIFIED_OWNERSHIP_VERIFICATION_NECESSARY );

      auto challengeServer { std::get<0>( getVerifyCertificateUnidirectionalResult.Value() ) };
      auto certificateServer { std::get<1>( getVerifyCertificateUnidirectionalResult.Value() ) };
      auto proofOfOwnershipServer { std::get<2>( getVerifyCertificateUnidirectionalResult.Value() ) };

      if( challengeServer.empty() || certificateServer.empty() || proofOfOwnershipServer.empty() )
      {
         Logger::getLogger().LogError() << __func__ << " Return value contains some empty values which are mandatory";

         return ara::core::Result<ServiceResponse>::FromValue( ServiceResponse( UdsServiceNegativeResponseCode::kGeneralReject ) );
      }

      auto ephemeralPublicKeyServer { std::get<3>( getVerifyCertificateUnidirectionalResult.Value() ) };

      if( ( MAX_SERVER_SIZE < challengeServer.size() ) || ( MAX_SERVER_SIZE < certificateServer.size() ) || ( MAX_SERVER_SIZE < proofOfOwnershipServer.size() ) || ( MAX_SERVER_SIZE < ephemeralPublicKeyServer.size() ) )
      {
         Logger::getLogger().LogError() << __func__ << " some return values exceed the maximum allowed size.";

         return ara::core::Result<ServiceResponse>::FromValue( ServiceResponse( UdsServiceNegativeResponseCode::kGeneralReject ) );
      }

      intermediateResult.push_back( static_cast<std::uint8_t>( ( challengeServer.size() & 0xFF00U ) >> AUTHENTICATION_BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( challengeServer.size() & 0xFFU ) ) );

      // RULECHECKER_comment(1, 1, check_reinterpret_cast, "reinterpret_cast is used to serialize the ara::core::Bytes into a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
      (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( &( *challengeServer.begin() ) ), reinterpret_cast<uint8_t*>( &( *challengeServer.end() ) ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( certificateServer.size() & 0xFF00U ) >> AUTHENTICATION_BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( certificateServer.size() & 0xFFU ) ) );

      // RULECHECKER_comment(1, 1, check_reinterpret_cast, "reinterpret_cast is used to serialize the ara::core::Bytes into a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
      (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( &( *certificateServer.begin() ) ), reinterpret_cast<uint8_t*>( &( *certificateServer.end() ) ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( proofOfOwnershipServer.size() & 0xFF00U ) >> AUTHENTICATION_BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( proofOfOwnershipServer.size() & 0xFFU ) ) );

      // RULECHECKER_comment(1, 1, check_reinterpret_cast, "reinterpret_cast is used to serialize the ara::core::Bytes into a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
      (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( &( *proofOfOwnershipServer.begin() ) ), reinterpret_cast<uint8_t*>( &( *proofOfOwnershipServer.end() ) ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( ephemeralPublicKeyServer.size() & 0xFF00U ) >> AUTHENTICATION_BYTE_SHIFT ) );

      intermediateResult.push_back( static_cast<std::uint8_t>( ( ephemeralPublicKeyServer.size() & 0xFFU ) ) );

      if( !ephemeralPublicKeyServer.empty() )
      {
         // RULECHECKER_comment(1, 1, check_reinterpret_cast, "reinterpret_cast is used to serialize the ara::core::Bytes into a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
         (void) intermediateResult.insert( intermediateResult.cend(), reinterpret_cast<uint8_t*>( &( *ephemeralPublicKeyServer.begin() ) ), reinterpret_cast<uint8_t*>( &( *ephemeralPublicKeyServer.end() ) ) );
      }

      ServiceResponse serviceResponse { std::move( intermediateResult ) };

      return ara::core::Result<ServiceResponse>::FromValue( std::move( serviceResponse ) );
   }

   const auto error { getVerifyCertificateUnidirectionalResult.Error() };

   ServiceResponse serviceResponse { getErrorCode( error ) };

   return ara::core::Result<ServiceResponse>::FromValue( std::move( serviceResponse ) );
}

ara::core::Future<ServiceResponse> Authentication::Impl::createServiceResponseWithErrorCode( UdsServiceNegativeResponseCode f_error )
{
   auto serviceResponsePromise { ara::core::Promise<ServiceResponse, ara::core::ErrorCode>() };

   serviceResponsePromise.set_value( ServiceResponse( f_error ) );

   return serviceResponsePromise.get_future();
}

UdsServiceNegativeResponseCode Authentication::Impl::getErrorCode( ara::core::ErrorCode f_error )
{
   UdsServiceNegativeResponseCode responseCode;

   if( f_error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
   {
      responseCode = static_cast<UdsServiceNegativeResponseCode>( f_error.Value() );
   }
   else
   {
      responseCode = UdsServiceNegativeResponseCode::kGeneralReject;
   }

   return responseCode;
}

} // namespace diag

} // namespace ara
