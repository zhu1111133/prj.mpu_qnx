// @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef EXAMPLE_AUTHENTICATIONAPP_SRC_AUTHENTICATIONAPP_H_INCLUDED
#define EXAMPLE_AUTHENTICATIONAPP_SRC_AUTHENTICATIONAPP_H_INCLUDED

#include <ara/core/initialization.h>
#include <ara/core/optional.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <ara/diag/authentication.h>
#include <ara/diag/client_authentication.h>
#include <ara/diag/client_authentication_handle.h>
#include <ara/diag/external_authentication.h>

namespace etas {

namespace vrte {

namespace dia {

namespace example {

namespace AuthenticationApp {

/// @brief This class implements the APIs of ara::diag::Authentication and authenticates a client using the ara::diag::ClientAuthentication API.
/// @note The implementation covers only the diagnostic specific API implementation. The calls to ara::crypto used to do certificate and key handling are not shown.
/// @details The ara::diag::Authentication APIs are used for verification of certificate (unidirectional or bidirectional) and ProofOfOwnership (POWN).
///          On successful verification of POWN, an instance of ara::diag::ClientAuthentication is used to authenticate the client.
class AuthenticationApp
   : public ara::diag::Authentication
{
public:
   /// @brief Constructor
   /// @param f_context: The context for the interface
   AuthenticationApp( ara::core::String f_context );

   ~AuthenticationApp() override = default;

   /// @brief This function accepts the certificate received from the tester, verifies it, and creates a challenge and ephemeral public key that must be returned to the tester.
   /// @returns Challenge created by the application, Ephemeral Public Key of Server
   /// @param communicationConfiguration As defined in ISO14229 - 1 : 2020, this parameter provides information about how to proceed with security in further diagnostic communication after the authentication.
   /// @param clientCertificate The certificate that is received from the tester during unidirectional authentication.
   /// @param clientChallenge As defined in ISO14229 - 1 : 2020, this parameter provides the challenge received fom the tester during unidirectional authentication. This parameter has a dependency on the CommunicationConfiguration used.
   /// @param metaInfo MetaInfo of the request.
   /// @param cancellationHandler Set if the current conversation is canceled.
   ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                                ara::core::Span<ara::core::Byte>>> VerifyCertificateUnidirectional( ara::core::Byte                        CommunicationConfiguration,
                                                                                                    ara::core::Span<const ara::core::Byte> ClientCertificate,
                                                                                                    ara::core::Span<const ara::core::Byte> ClientChallenge,
                                                                                                    const ara::diag::MetaInfo&             metaInfo,
                                                                                                    ara::diag::CancellationHandler         cancellationHandler ) override;


   /// @brief This function accepts the certificate and challenge received from the tester, verifies the certificate, and creates a challenge, Ephemeral Public Key and Proof Of Ownership that must be returned to the tester.
   ///        The function also returns the server certificate that will be used by the tester to verify the Proof Of Ownership.
   /// @returns Challenge created by the application, Certificate of the server, ProofOfOwnership calculated by the server, Ephemeral Public Key of server.
   /// @param communicationConfiguration As defined in ISO14229 - 1 : 2020, this parameter provides information about how to proceed with security in further diagnostic communication after the Authentication.
   /// @param clientCertificate The certificate that is received from the tester during Bidirectional Authentication.
   /// @param clientChallenge As defined in ISO14229 - 1 : 2020, this parameter provides the challenge received from the tester during Bidirectional Authentication.
   /// @param metaInfo MetaInfo of the request.
   /// @param cancellationHandler Set if the current conversation is canceled.
   ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                                ara::core::Span<ara::core::Byte>,
                                ara::core::Span<ara::core::Byte>,
                                ara::core::Span<ara::core::Byte>>> VerifyCertificateBidirectional( ara::core::Byte                        communicationConfiguration,
                                                                                                   ara::core::Span<const ara::core::Byte> clientCertificate,
                                                                                                   ara::core::Span<const ara::core::Byte> clientChallenge,
                                                                                                   const ara::diag::MetaInfo&             metaInfo,
                                                                                                   ara::diag::CancellationHandler         cancellationHandler ) override;


   /// @brief This function accepts the Proof Of Ownership received from the tester and verifies it with the Public Key of the certificate received in the verifycertificateunidirectional / verifycertificatebidirectional against
   ///        the server challenge created in the last call to verifycertificateunidirectional / verifycertificatebidirectional
   /// @returns Session Key Info or error
   /// @param clientPOWN The Proof Of Ownership provided by the Tester to the previously exchanged Server Challenge
   /// @param clientEphemeralPublicKey As defined in ISO14229 - 1 : 2020, this is the Ephemeral public key generated by the client for Diffie - Hellman key agreement.
   /// @param metaInfo MetaInfo of the request.
   /// @param cancellationHandler Set if the current conversation is canceled.
   ara::core::Result<ara::core::Span<ara::core::Byte>> VerifyOwnership( ara::core::Span<const ara::core::Byte> clientPOWN,
                                                                        ara::core::Span<const ara::core::Byte> clientEphemeralPublicKey,
                                                                        const ara::diag::MetaInfo&             metaInfo,
                                                                        ara::diag::CancellationHandler         cancellationHandler ) override;


   /// @brief This function accepts the certificate received from the tester, verifies it, and takes necessary actions in the applications. Typical use cases include updates to the access - rights provided to a tester that is already authenticated.
   /// @returns void
   /// @param certificateData Certificate to be verified, transmitted by the tester
   /// @param metaInfo MetaInfo of the request.
   /// @param cancellationHandler Set if the current conversation is canceled.
   ara::core::Result<void> TransmitCertificate( ara::core::Span<const ara::core::Byte> CertificateData,
                                                const ara::diag::MetaInfo&             metaInfo,
                                                ara::diag::CancellationHandler         cancellationHandler ) override;

private:
   std::uint16_t                        m_clientAddress;
   ara::core::Vector<ara::core::String> m_roles;

   // Member variable to hold the ClientAuthentication object
   ara::core::Optional<ara::diag::ClientAuthentication> m_clientAuthentication;

   // Member variable to hold the ClientAuthenticationHandle object
   ara::core::Optional<ara::diag::ClientAuthenticationHandle> m_clientAuthenticationHandle;

   // Instance of ara::diag::ExternalAuthentication interface
   ara::diag::ExternalAuthentication m_externalAuthentication;

   // Member variable to store the created server challenge
   ara::core::Vector<ara::core::Byte> m_serverChallenge {};

   // Member variable to store the parsed server certificate
   ara::core::Vector<ara::core::Byte> m_serverCertificate {};

   // Member variable to store the created server proof of ownership
   ara::core::Vector<ara::core::Byte> m_serverProofOfOwnership {};
};

} // namespace AuthenticationApp

} // namespace example

} // namespace dia

} // namespace vrte

} // namespace etas

#endif // EXAMPLE_AUTHENTICATIONAPP_SRC_AUTHENTICATIONAPP_H_INCLUDED
