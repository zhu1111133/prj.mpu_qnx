//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_RBDIAG_UDSSERVICES_TEST_APP_SRC_AUTHENTICATIONAPPL_H_
#define TESTS_RBDIAG_UDSSERVICES_TEST_APP_SRC_AUTHENTICATIONAPPL_H_

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "CancellationHandlerTest.h"
#include "ara/core/utility.h"
#include <ara/diag/authentication.h>

namespace ara {

namespace diag {

namespace swc1 {

class AuthenticationAppl
   : public ara::diag::Authentication
{
public:
   AuthenticationAppl( ara::core::String context, ara::diag::ReentrancyType reentrancyType = ara::diag::ReentrancyType::kNot );

   ~AuthenticationAppl() override;

   virtual ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> VerifyCertificateUnidirectional( ara::core::Byte                        communicationConfiguration,
                                                                                                                                              ara::core::Span<const ara::core::Byte> clientCertificate,
                                                                                                                                              ara::core::Span<const ara::core::Byte> clientChallenge,
                                                                                                                                              const MetaInfo&                        metaInfo,
                                                                                                                                              CancellationHandler                    cancellationHandler ) override;

   virtual ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                                        ara::core::Span<ara::core::Byte>,
                                        ara::core::Span<ara::core::Byte>,
                                        ara::core::Span<ara::core::Byte>>> VerifyCertificateBidirectional( ara::core::Byte                        communicationConfiguration,
                                                                                                           ara::core::Span<const ara::core::Byte> clientCertificate,
                                                                                                           ara::core::Span<const ara::core::Byte> clientChallenge,
                                                                                                           const MetaInfo&                        metaInfo,
                                                                                                           CancellationHandler                    cancellationHandler ) override;

   virtual ara::core::Result<ara::core::Span<ara::core::Byte>> VerifyOwnership(
      ara::core::Span<const ara::core::Byte> clientPOWN,
      ara::core::Span<const ara::core::Byte> clientEphemeralPublicKey,
      const MetaInfo&                        metaInfo,
      CancellationHandler                    cancellationHandler ) override;


   virtual ara::core::Result<void> TransmitCertificate( ara::core::Span<const ara::core::Byte> certificateData,
                                                        const MetaInfo&                        metaInfo,
                                                        CancellationHandler                    cancellationHandler ) override;


   //! To record the CancellationHandler status for BT
   //! Status is:
   //!   - the value of CancellationHandler.IsCanceled()
   //!   - the callback that is registered with CancellationHandler.SetNotifier() is called or not
   void setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test );

private:
   CancellationHandlerTest* m_cancellationHandlerTest; //!< Storage class of CancellationHandler status

   template<class T>
   void printByteSpan( T& vec );

   // Variable to store session key
   ara::core::Vector<ara::core::Byte> m_sessionKey;

   //Variable to store challenge server
   ara::core::Vector<ara::core::Byte> m_challengeServer;

   //Variable to store Certificate Server
   ara::core::Vector<ara::core::Byte> m_certificateServer;

   //Variable to store Proof Of Ownership Server
   ara::core::Vector<ara::core::Byte> m_proofOfOwnershipServer;

   // Variable to store ephemeralPublicKeyserver
   ara::core::Vector<ara::core::Byte> m_EPKS;
};

} // namespace swc

} // namespace diag

} // namespace ara
#endif // include protection
