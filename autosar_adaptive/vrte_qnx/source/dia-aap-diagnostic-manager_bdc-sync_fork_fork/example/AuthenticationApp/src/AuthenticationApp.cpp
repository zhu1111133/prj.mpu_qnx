// @copyright 2023 ETAS GmbH. All rights reserved.

#include "AuthenticationApp.h"

#include <ara/core/promise.h>
#include <ara/core/vector.h>

namespace etas {

namespace vrte {

namespace dia {

namespace example {

namespace AuthenticationApp {

// ara::diag::Authentication interface is instantiated using the provided port and its context.
AuthenticationApp::AuthenticationApp( ara::core::String f_context )
   : ara::diag::Authentication( ara::core::InstanceSpecifier( f_context + "/pAuthenticationService" ) ),
     m_clientAddress{ 0 },
     m_roles{},
     m_externalAuthentication{ ara::core::InstanceSpecifier( f_context + "/rExternalAuthentication" ) }
{
}

ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                             ara::core::Span<ara::core::Byte>>> AuthenticationApp::VerifyCertificateUnidirectional( ara::core::Byte                        CommunicationConfiguration,
                                                                                                                    ara::core::Span<const ara::core::Byte> ClientCertificate,
                                                                                                                    ara::core::Span<const ara::core::Byte> ClientChallenge,
                                                                                                                    const ara::diag::MetaInfo&,
                                                                                                                    ara::diag::CancellationHandler )
{
   // Create promise to hold the return value.
   // The first element of the tuple is server challenge.
   // The second element of the tuple is ephemeral public key of server . It is only needed if the client indicates the usage of Session key using the communication configuration value.
   // A value of 0 means that session key is not needed. The usage of session key is not supported by DM.
   ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> promise {};

   // Validate the Communication Configuration. Return NRC 0x31 or OEM specific NRC, if the config is not supported.
   static_cast<void>( CommunicationConfiguration );

   // Verify client certificate
   // NOTE: ara::crypto APIs are used to verify the client certificate.
   // Read the authentication roles as well as dynamic access list info from the certificate.
   static_cast<void>( ClientCertificate );

   // The establishment of session key for secure diagnostic service is not supported by DM.
   static_cast<void>( ClientChallenge );

   // If the client certificate validation is successful, create server challenge
   // NOTE: ara::crypto APIs are used to create the server challenge
   m_serverChallenge = ara::core::Vector<ara::core::Byte> { ara::core::Byte { 0xFF }, ara::core::Byte { 0xFF } };

   auto serverChallengeSpan = ara::core::MakeSpan( m_serverChallenge );

   // Ephemeral public key of server is not needed as the establishment of session key for secure diagnostic service is not supported by DM.
   ara::core::Span<ara::core::Byte> ephemeralPubKeyServerSpan {};

   auto verifyCertificateUnidirectionalResponse { std::make_tuple( serverChallengeSpan, ephemeralPubKeyServerSpan ) };

   promise.set_value( verifyCertificateUnidirectionalResponse );

   return promise.get_future();
}

ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                             ara::core::Span<ara::core::Byte>,
                             ara::core::Span<ara::core::Byte>,
                             ara::core::Span<ara::core::Byte>>> AuthenticationApp::VerifyCertificateBidirectional( ara::core::Byte                        communicationConfiguration,
                                                                                                                   ara::core::Span<const ara::core::Byte> clientCertificate,
                                                                                                                   ara::core::Span<const ara::core::Byte> clientChallenge,
                                                                                                                   const ara::diag::MetaInfo&,
                                                                                                                   ara::diag::CancellationHandler )
{
   // Create promise to hold the return value.
   // The first element of the tuple is server challenge.
   // The second element of the tuple is the server certificate.
   // The third element of the tuple is ProofOfOwnership calculated by server.
   // The fourth element of the tuple is ephemeral public key of server. It is only needed if the client indicates the usage of Session key using the communication configuration value.
   // A value of 0 means that session key is not needed. The usage of session key is not supported by DM.
   ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> promise {};

   // Validate the Communication Configuration. Return NRC 0x31 or OEM specific NRC, if the config is not supported.
   static_cast<void>( communicationConfiguration );

   // Verify client certificate
   // NOTE: ara::crypto APIs are used to verify the client certificate
   // Read the authentication roles as well as dynamic access list info from the certificate.
   static_cast<void>( clientCertificate );

   // Store the ClientChallenge for further usage
   static_cast<void>( clientChallenge );

   // If the client certificate validation is successful, create server challenge
   // NOTE: ara::crypto APIs are used to create the server challenge
   m_serverChallenge = ara::core::Vector<ara::core::Byte> { ara::core::Byte { 0xFF }, ara::core::Byte { 0xFF } };

   // Fetch the server certificate
   // NOTE: ara::crypto APIs are used to fetch the server certificate.
   m_serverCertificate = ara::core::Vector<ara::core::Byte> { ara::core::Byte { 0xAA }, ara::core::Byte { 0xBB } };

   // Calculate server proof of ownership using the client challenge
   // NOTE: ara::crypto APIs are used to calculate the server proof of ownership.
   m_serverProofOfOwnership = ara::core::Vector<ara::core::Byte>  { ara::core::Byte { 0xCC }, ara::core::Byte { 0xDD } };

   // Ephemeral public key of server is not needed as the establishment of session key for secure diagnostic service is not supported by DM.
   ara::core::Vector<ara::core::Byte> ephemeralPubKeyServer {};

   auto verifyCertificateBidirectionalResponse { std::make_tuple( ara::core::MakeSpan( m_serverChallenge ),
                                                                  ara::core::MakeSpan( m_serverCertificate ),
                                                                  ara::core::MakeSpan( m_serverProofOfOwnership ),
                                                                  ara::core::Span<ara::core::Byte> {} ) };

   promise.set_value( verifyCertificateBidirectionalResponse );

   return promise.get_future();
}

ara::core::Result<ara::core::Span<ara::core::Byte>> AuthenticationApp::VerifyOwnership( ara::core::Span<const ara::core::Byte> clientPOWN,
                                                                                        ara::core::Span<const ara::core::Byte> clientEphemeralPublicKey,
                                                                                        const ara::diag::MetaInfo&             metaInfo,
                                                                                        ara::diag::CancellationHandler )
{
   // Verify the client proof of ownership.
   // NOTE: ara::crypto APIs are used to verify client's proof of ownership.
   static_cast<void>( clientPOWN );

   // The usage of clientEphemeralPublicKey is not supported.
   static_cast<void>( clientEphemeralPublicKey );

   // If the verification of proof of ownership is successful, notify DM about successful authentication and set roles (and Dynamic Access list) on the client.
   // Fetch the ClientAuthentication instance using the metaInfo of this request.
   auto clientAuthenticationResult { m_externalAuthentication.Get( metaInfo ) };

   if( clientAuthenticationResult.HasValue() )
   {
      m_clientAuthentication = std::move( clientAuthenticationResult ).Value();

      // Set the roles for the client and authenticate.
      auto authenticateResult = m_clientAuthentication->Authenticate( m_roles );

      if( authenticateResult.HasValue() )
      {
         // Authentication successful. Retrieve the ClientAuthenticationHandle to perform further authentication operations.
         m_clientAuthenticationHandle = std::move( authenticateResult ).Value();

         // Set the dynamic access list for the client by first creating a dynamic access list object
         ara::diag::DiagnosticServiceDynamicAccessList dynamicAccessList {};

         // Reserves space for up to 3 elements in the dynamic access list, with element sizes varying between 1 to 4 bytes.
         // The second parameter of the Reserve function is not utilized.
         dynamicAccessList.Reserve( 3, 4 );

         // Initialize a builder to populate the dynamic access list, starting with a pattern starting with 0x34
         ara::diag::DynamicAccessListDiagServiceBuilder dynamicAccessListBuilder { dynamicAccessList.MakeServiceBuilder( ara::diag::DynamicAccessListDiagServiceBuilder::Byte{ 0x34 } ) };

         // Add a byte string pattern that represents a routine control request with subfunction 0x01 and routine id 0x01F1.
         std::vector<ara::diag::DynamicAccessListDiagServiceBuilder::Byte> byteString { 0x31, 0x01, 0x01, 0xF1 };

         // The dynamic access list now contains 2 patterns:
         // - {0x34}: Represents an exact match for the byte 0x34.
         // - {0x31, 0x01, 0x01, 0xF1}: Represents an exact match for the bytes 0x31, 0x01, 0x01, 0xF1.
         dynamicAccessListBuilder.Add( byteString );

         // Finalise building the dynamic access list.
         dynamicAccessListBuilder.Build();

         // Set the dynamic access list on the client by calling the Set method of ClientAuthenticationHandle.
         m_clientAuthenticationHandle->Set( dynamicAccessList );
      }
   }
   else
   {
      // If the returned result contains an error, this could potentially mean an issue in configuration of
      // 1. Instance specifier used for creating ara::diag::ExternalAuthentication object.
      // 2. The address of the client is not configured in the Sw Cluster config as DiagnosticExternalAuthenticationIdentification class.
   }

   return ara::core::Result<ara::core::Span<ara::core::Byte>>::FromValue( {} );
}

ara::core::Result<void> AuthenticationApp::TransmitCertificate( ara::core::Span<const ara::core::Byte> CertificateData,
                                                                const ara::diag::MetaInfo&,
                                                                ara::diag::CancellationHandler )
{
   // Verify the certificate data.
   // NOTE: ara::crypto APIs are used to verify the certificate data.
   static_cast<void>( CertificateData );

   // Return result or error based on the verification result.

   return ara::core::Result<void>::FromValue();
}

} // namespace AuthenticationApp

} // namespace example

} // namespace dia

} // namespace vrte

} // namespace etas
