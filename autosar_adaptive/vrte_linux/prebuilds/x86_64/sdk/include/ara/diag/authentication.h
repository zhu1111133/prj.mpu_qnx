// --------------------------------------------------------------------------
// |              _    _ _______     .----.      _____         _____        |
// |         /\  | |  | |__   __|  .  ____ .    / ____|  /\   |  __ \       |
// |        /  \ | |  | |  | |    .  / __ \ .  | (___   /  \  | |__) |      |
// |       / /\ \| |  | |  | |   .  / / / / v   \___ \ / /\ \ |  _  /       |
// |      / /__\ \ |__| |  | |   . / /_/ /  .   ____) / /__\ \| | \ \       |
// |     /________\____/   |_|   ^ \____/  .   |_____/________\_|  \_\      |
// |                              . _ _  .                                  |
// --------------------------------------------------------------------------
//
// All Rights Reserved.
// Any use of this source code is subject to a license agreement with the
// AUTOSAR development cooperation.
// More information is available at www.autosar.org.
//
// Disclaimer
//
// This work (specification and/or software implementation) and the material
// contained in it, as released by AUTOSAR, is for the purpose of information
// only. AUTOSAR and the companies that have contributed to it shall not be
// liable for any use of the work.
//
// The material contained in this work is protected by copyright and other
// types of intellectual property rights. The commercial exploitation of the
// material contained in this work requires a license to such intellectual
// property rights.
//
// This work may be utilized or reproduced without any modification, in any
// form or by any means, for informational purposes only. For any other
// purpose, no part of the work may be utilized or reproduced, in any form
// or by any means, without permission in writing from the publisher.
//
// The work has been developed for automotive applications only. It has
// neither been developed, nor tested for non-automotive applications.
//
// The word AUTOSAR and the AUTOSAR logo are registered trademarks.
// --------------------------------------------------------------------------
#ifndef ARA_DIAG_AUTHENTICATION_H_INCLUDED
#define ARA_DIAG_AUTHENTICATION_H_INCLUDED


#include <chrono>
#include <memory>

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/utility.h"

#include "ara/diag/reentrancy.h"
#include <ara/diag/cancellation_handler.h>
#include <ara/diag/meta_info.h>

#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/span.h>

namespace ara {

namespace diag {

/**
 * @brief Class to implement the Service Authentication interfaces to
 * application
 *
 * @traceid{SWS_DM_01123}@tracestatus{draft}
 * @uptrace{RS_Diag_04251}
 */
class Authentication
{
public:

   /**
    * @brief Constructor of Authentication
    *
    * @param specifier InstanceSpecifier to a PortPrototype of a
    * DiagnosticAuthentication service instance in the manifest
    * @param reentrancyType specifies if interface is callable fully- or
    * non-reentrant
    *
    * @traceid{SWS_DM_01124}@tracestatus{draft}
    * @uptrace{RS_Diag_04251}
    */

   explicit Authentication( const ara::core::InstanceSpecifier& specifier,
                            ReentrancyType                      reentrancyType = ara::diag::ReentrancyType::kNot );

   /**
    * @brief Destructor of Authentication
    *
    * @traceid{SWS_DM_01125}@tracestatus{draft}
    * @uptrace{RS_Diag_04251}
    */
   virtual ~Authentication() noexcept;

   /**
    * @brief This function accepts the certificate received from the tester,
    * verifies it, and creates a challenge and ephemeral public key that must be
    * returned to the tester
    *
    * @returns Challenge created by the application, Ephemeral Public Key of
    * Server
    * @param communicationConfiguration As defined in ISO14229-1:2020, this
    * parameter provides information about how to proceed with security in
    * further diagnostic communication after the Authentication.
    * @param clientCertificate The certificate that is received from the tester
    * during Unidirectional Authentication.
    * @param clientChallenge As defined in ISO14229-1:2020, this parameter
    * provides the challenge received fom the tester during Unidirectional
    * Authentication. This parameter has a dependency on the
    * CommunicationConfiguration used
    * @param metaInfo MetaInfo of the request.
    * @param cancellationHandler Set if the current conversation is canceled.
    *
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidTimePeriod
    * Date and time of the server does not match the validity period of the
    * Certificate.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidSignature
    * Signature of the Certificate could not be verified.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidChainOfTrust
    * Certificate could not be verified against stored information about the
    * issuing authority.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidType
    * Certificate does not match the current requested use case.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidFormat
    * Certificate could not be evaluated because the format requirement has not
    * been met.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent
    * Certificate could not be verified because the content does not match.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidScope
    * The scope of the Certificate does not match the contents of the server.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidCert
    * Certificate received from client is invalid, because the server has revoked
    * access for some reason.
    * @error DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kChallengeCalculationFailed
    * The challenge could not be calculated on the server side.
    *
    * @traceid{SWS_DM_01126}@tracestatus{draft}
    * @uptrace{RS_Diag_04251}
    * @uptrace{RS_AP_00128}
    */
   // RULECHECKER_comment(4, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
   virtual ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> VerifyCertificateUnidirectional( ara::core::Byte                        CommunicationConfiguration,
                                                                                                                                              ara::core::Span<const ara::core::Byte> ClientCertificate,
                                                                                                                                              ara::core::Span<const ara::core::Byte> ClientChallenge,
                                                                                                                                              const MetaInfo&                        metaInfo,
                                                                                                                                              CancellationHandler                    cancellationHandler ) = 0;

   /**
    * @brief This function accepts the certificate and challenge received from
    * the tester, verifies the certificate, and creates a challenge, Ephemeral
    * Public Key  and Proof Of Ownership that must be returned to the tester. The
    * function also returns the server certificate that will be used by the
    * tester to verify the Proof Of Ownership
    *
    * @returns Challenge created by the application, Certificate of the server,
    * ProofOfOwnership calculated by the server, Ephemeral Public Key of server
    * @param communicationConfiguration As defined in ISO14229-1:2020, this
    * parameter provides information about how to proceed with security in
    * further diagnostic communication after the Authentication.
    * @param clientCertificate The certificate that is received from the tester
    * during Bidirectional Authentication.
    * @param clientChallenge As defined in ISO14229-1:2020, this parameter
    * provides the challenge received from the tester during Bidirectional
    * Authentication.
    * @param metaInfo MetaInfo of the request.
    * @param cancellationHandler Set if the current conversation is canceled.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidTimePeriod
    * Date and time of the server does not match the validity period of the
    * Certificate.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidSignature
    * Signature of the Certificate could not be verified.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidChainOfTrust
    * Certificate could not be verified against stored information about the
    * issuing authority.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidType
    * Certificate does not match the current requested use case.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidFormat
    * Certificate could not be evaluated because the format requirement has not
    * been met.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent
    * Certificate could not be verified because the content does not match.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidScope
    * The scope of the Certificate does not match the contents of the server.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidCert
    * Certificate received from client is invalid, because the server has revoked
    * access for some reason.
    * @error DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kChallengeCalculationFailed
    * The challenge could not be calculated on the server side.
    *
    * @traceid{SWS_DM_01127}@tracestatus{draft}
    * @uptrace{RS_Diag_04251}
    * @uptrace{RS_AP_00128}
    */
   // RULECHECKER_comment(7, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
   virtual ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                                        ara::core::Span<ara::core::Byte>,
                                        ara::core::Span<ara::core::Byte>,
                                        ara::core::Span<ara::core::Byte>>> VerifyCertificateBidirectional( ara::core::Byte                        communicationConfiguration,
                                                                                                           ara::core::Span<const ara::core::Byte> clientCertificate,
                                                                                                           ara::core::Span<const ara::core::Byte> clientChallenge,
                                                                                                           const MetaInfo&                        metaInfo,
                                                                                                           CancellationHandler                    cancellationHandler ) = 0;

   /**
    * @brief This function accepts the Proof Of Ownership received from the
    * tester and verifies it with the Public Key of the certificate received in
    * the verifycertificateunidirectional/ verifycertificatebidirectional against
    * the server challenge created in the last call to
    * verifycertificateunidirectional/ verifycertificatebidirectional
    *
    * @returns Session Key Info or error
    * @param clientPOWN The Proof Of Ownership provided by the Tester to the
    * previously exchanged Server Challenge
    * @param clientEphemeralPublicKey As defined in ISO14229-1:2020, this is the
    * Ephemeral public key generated by the client for Diffie-Hellman key
    * agreement.
    * @param metaInfo MetaInfo of the request.
    * @param cancellationHandler Set if the current conversation is canceled.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidTimePeriod
    * Date and time of the server does not match the validity period of the
    * Certificate.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidSignature
    * Signature of the Certificate could not be verified.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidChainOfTrust
    * Certificate could not be verified against stored information about the
    * issuing authority.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidType
    * Certificate does not match the current requested use case.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidFormat
    * Certificate could not be evaluated because the format requirement has not
    * been met.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent
    * Certificate could not be verified because the content does not match.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidScope
    * The scope of the Certificate does not match the contents of the server.
    * @error
    * DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidCert
    * Certificate received from client is invalid, because the server has revoked
    * access for some reason.
    * @error DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kChallengeCalculationFailed
    * The challenge could not be calculated on the server side.
    *
    * @traceid{SWS_DM_01128}@tracestatus{draft}
    * @uptrace{RS_Diag_04251}
    * @uptrace{RS_AP_00128}
    */
   // RULECHECKER_comment(4, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
   virtual ara::core::Result<ara::core::Span<ara::core::Byte>> VerifyOwnership( ara::core::Span<const ara::core::Byte> clientPOWN,
                                                                                ara::core::Span<const ara::core::Byte> clientEphemeralPublicKey,
                                                                                const MetaInfo&                        metaInfo,
                                                                                CancellationHandler                    cancellationHandler ) = 0;

   /**
    * @brief This function accepts the certificate received from the tester,
    * verifies it, and takes necessary actions in the applications. Typical use
    * cases include updates to the access-rights provided to a tester that is
    * already authenticated
    *
    * @returns void
    * @param certificateData Certificate to be verified, transmitted by the
    * tester
    * @param metaInfo MetaInfo of the request.
    * @param cancellationHandler Set if the current conversation is canceled.
    * @error DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kOwnershipVerificationFailed
    * Delivered Ownership does not match the provided challenge or could not
    * verified with the own private key.
    *
    * @traceid{SWS_DM_01129}@tracestatus{draft}
    * @uptrace{RS_Diag_04251}
    */
   // RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
   virtual ara::core::Result<void> TransmitCertificate( ara::core::Span<const ara::core::Byte> CertificateData,
                                                        const MetaInfo&                        metaInfo,
                                                        CancellationHandler                    cancellationHandler ) = 0;

   /**
    * @brief This Offer will enable the DM to forward request messages to this
    * handler
    *
    * @error DiagErrorDomain::DiagReportingErrc::kGenericError General error
    * occurred.
    * @error DiagErrorDomain::DiagOfferErrc::kAlreadyOffered  This service was
    * already offered.
    *
    * @traceid{SWS_DM_01130}@tracestatus{draft}
    * @uptrace{RS_Diag_04251}
    */
   ara::core::Result<void> Offer() const;

   /**
    * @brief This StopOffer will disable the forwarding of request messages from
    * DM
    *
    * @traceid{SWS_DM_01131}@tracestatus{draft}
    * @uptrace{RS_Diag_04251}
    */
   void StopOffer() const;

private:

   Authentication() = delete;                                   // delete default constructor

   Authentication( const Authentication& ) = delete;            // delete copy constructor

   Authentication( Authentication&& ) = delete;                 // delete move constructor

   Authentication& operator=( const Authentication& ) = delete; // delete copy assignment operator

   Authentication& operator=( Authentication&& ) = delete;      // delete move assignment operator

   class Impl;
   std::shared_ptr<Impl> m_impl;
};

}  // namespace diag

}  // namespace ara

#endif // include protection
