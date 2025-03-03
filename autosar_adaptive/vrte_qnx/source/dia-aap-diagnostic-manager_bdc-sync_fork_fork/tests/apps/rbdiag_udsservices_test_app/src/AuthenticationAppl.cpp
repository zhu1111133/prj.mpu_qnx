//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "AuthenticationAppl.h"
#include "TestApps_fileParser.hpp"
#include <ara/core/promise.h>
#include <iostream>
#include <thread>

namespace ara {

namespace diag {

namespace swc1 {

AuthenticationAppl::AuthenticationAppl( ara::core::String context, ara::diag::ReentrancyType reentrancyType )
   : Authentication( ara::core::InstanceSpecifier( ara::core::String( context ) ), reentrancyType )
{
}

AuthenticationAppl::~AuthenticationAppl()
{
}

ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> AuthenticationAppl::VerifyCertificateUnidirectional( ara::core::Byte                        communicationConfiguration,
                                                                                                                                                       ara::core::Span<const ara::core::Byte> clientCertificate,
                                                                                                                                                       ara::core::Span<const ara::core::Byte> clientChallenge,
                                                                                                                                                       const MetaInfo&                        metaInfo,
                                                                                                                                                       CancellationHandler                    cancellation_handler )
{
   ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>, ara::core::ErrorCode> promise;

   std::cout << "----------------------VerifyCertificateUnidirectional-----------------" << std::endl;
   std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>> operationOutput;
   ara::diag::DiagUdsNrcErrc                                                      responseValue { ara::diag::DiagUdsNrcErrc::kGeneralReject };
   bool                                                                           isResultPositive { false };
   auto                                                                           testerHelper { ara::diag::test::TestAppHelper::getInstanceOfTesterHelper() };

   m_challengeServer.clear();
   m_EPKS.clear();

   // print the received client certificate and challenge certificate on console

   if( metaInfo.GetValue( "kSA" ).has_value() )
   {
      std::cout << "VerifyCertificateUnidirectional :: Tester Address : " << *( metaInfo.GetValue( "kSA" ) ) << std::endl;
   }

   std::cout << "VerifyCertificateUnidirectional :: communicationConfiguration : ";
   std::cout << std::hex;
   std::cout.operator<<( static_cast<uint8_t>( communicationConfiguration ) );
   std::cout << std::endl;

   std::cout << "VerifyCertificateUnidirectional :: clientCertificate :";
   printByteSpan( clientCertificate );

   std::cout << "VerifyCertificateUnidirectional :: clientChallenge :";
   printByteSpan( clientChallenge );

   // Store the id of cancellation_handler to identify this session(cancellation_handler API test)
   uint8_t idOfCancellationHandler = m_cancellationHandlerTest->assignId();

   std::cout << "AuthenticationAppl::VerifyCertificateUnidirectional " << static_cast<uint32_t>( idOfCancellationHandler ) << std::endl;

   cancellation_handler.SetNotifier( [this, idOfCancellationHandler] ()
            {
               std::cout << "AuthenticationAppl::VerifyCertificateUnidirectional::onCancelNotify() : Called" << std::endl;
               // Notify that callback registered using SetNotifier is called
               m_cancellationHandlerTest->callbackNotification( idOfCancellationHandler );
            } );

   // Notify IsCanceled value ( This request have not received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( responseValue );

   if( isResultPositive )
   {
      //Variable to store client Certificate
      ara::core::Vector<ara::core::Byte> storedclientCertificate;

      // Variable to store client Challenge
      ara::core::Vector<ara::core::Byte> storedclientChallenge;

      testerHelper->isInitial( storedclientCertificate, "auth_verifyCertUni", 0U );
      testerHelper->setElementByteValue( storedclientCertificate.begin(), storedclientCertificate.end(), "auth_verifyCertUni", 0U );

      testerHelper->isInitial( storedclientChallenge, "auth_verifyCertUni", 1U );
      testerHelper->setElementByteValue( storedclientChallenge.begin(), storedclientChallenge.end(), "auth_verifyCertUni", 1U );

      testerHelper->isInitial( m_challengeServer, "auth_verifyCertUni", 2U );
      testerHelper->setElementByteValue( m_challengeServer.begin(), m_challengeServer.end(), "auth_verifyCertUni", 2U );

      testerHelper->isInitial( m_EPKS, "auth_verifyCertUni", 3U );
      testerHelper->setElementByteValue( m_EPKS.begin(), m_EPKS.end(), "auth_verifyCertUni", 3U );

      if( !std::equal( clientCertificate.begin(), clientCertificate.end(), storedclientCertificate.begin(), storedclientCertificate.end() ) )
      {
         responseValue = ara::diag::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent;
         std::cout << "AuthenticationAppl::VerifyCertificateUnidirectional : clientCertificate mismatch, Negative Response = 0x" << std::hex << static_cast<uint16_t>( responseValue )
                   << std::endl;

         std::cout << "expected clientCertificate :";
         printByteSpan( storedclientCertificate );

         std::cout << "recieved clientCertificate :";
         printByteSpan( clientCertificate );

         promise.SetError( responseValue );

         return promise.get_future();
      }

      if( !std::equal( clientChallenge.begin(), clientChallenge.end(), storedclientChallenge.begin(), storedclientChallenge.end() ) )
      {
         responseValue = ara::diag::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent;
         std::cout << "AuthenticationAppl::VerifyCertificateUnidirectional : clientChallenge mismatch, Negative Response = 0x" << std::hex << static_cast<uint16_t>( responseValue )
                   << std::endl;

         std::cout << "expected clientChallenge :";
         printByteSpan( storedclientChallenge );

         std::cout << "recieved clientChallenge :";
         printByteSpan( clientChallenge );

         promise.SetError( responseValue );

         return promise.get_future();
      }

      auto challengeServerSpan          = ara::core::MakeSpan( m_challengeServer.data(), m_challengeServer.size() );
      auto ephemeralPublicKeyServerSpan = ara::core::MakeSpan( m_EPKS.data(), m_EPKS.size() );

      std::cout << "ChallengeServer size = " << std::dec << challengeServerSpan.size() << std::endl;
      std::cout << "VerifyCertificateUnidirectional :: ChallengeServer :";
      printByteSpan( challengeServerSpan );

      std::cout << "ephemeralPublicKeyServer size = " << std::dec << ephemeralPublicKeyServerSpan.size() << std::endl;
      std::cout << "VerifyCertificateUnidirectional :: ephemeralPublicKeyServer :";
      printByteSpan( ephemeralPublicKeyServerSpan );

      std::cout << "Server: sending ChallengeServer and ephemeralPublicKeyServer" << std::endl;

      operationOutput = std::make_tuple( challengeServerSpan, ephemeralPublicKeyServerSpan );

      promise.set_value( operationOutput );
   }
   else
   {
      std::cout << "AuthenticationAppl::VerifyCertificateUnidirectional : Negative Response = 0x" << std::hex << static_cast<uint16_t>( responseValue )
                << std::endl;
      promise.SetError( responseValue );
   }

   return promise.get_future();
}

ara::core::Result<ara::core::Span<ara::core::Byte>> AuthenticationAppl::VerifyOwnership(
   ara::core::Span<const ara::core::Byte> clientPOWN,
   ara::core::Span<const ara::core::Byte> clientEphemeralPublicKey,
   const MetaInfo&                        metaInfo,
   CancellationHandler                    cancellation_handler )
{
   std::cout << "----------------------VerifyOwnership-----------------" << std::endl;

   m_sessionKey.clear();

   if( metaInfo.GetValue( "kSA" ).has_value() )
   {
      std::cout << "VerifyOwnership :: Tester Address : " << *( metaInfo.GetValue( "kSA" ) ) << std::endl;
   }

   std::cout << "VerifyOwnership :: clientPOWN :";
   printByteSpan( clientPOWN );

   std::cout << "VerifyOwnership :: clientEphemeralPublicKey :";
   printByteSpan( clientEphemeralPublicKey );

   ara::diag::DiagUdsNrcErrc                           responseValue { ara::diag::DiagUdsNrcErrc::kGeneralReject };
   ara::core::Result<ara::core::Span<ara::core::Byte>> result( responseValue );
   bool                                                isResultPositive { false };
   auto                                                testerHelper { ara::diag::test::TestAppHelper::getInstanceOfTesterHelper() };

   // Store the id of cancellation_handler to identify this session(cancellation_handler API test)
   uint8_t idOfCancellationHandler = m_cancellationHandlerTest->assignId();

   std::cout << "AuthenticationAppl::VerifyOwnership " << static_cast<uint32_t>( idOfCancellationHandler ) << std::endl;

   cancellation_handler.SetNotifier( [this, idOfCancellationHandler] ()
            {
               std::cout << "AuthenticationAppl::VerifyOwnership::onCancelNotify() : Called" << std::endl;
               // Notify that callback registered using SetNotifier is called
               m_cancellationHandlerTest->callbackNotification( idOfCancellationHandler );
            } );

   // Notify IsCanceled value ( This request have not received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( responseValue );

   if( isResultPositive )
   {
      // Variable to store client POWN
      ara::core::Vector<ara::core::Byte> storedclientPOWN;

      // Variable to store client EphemeralPublicKey
      ara::core::Vector<ara::core::Byte> storedclientEphemeralPublicKey;

      testerHelper->isInitial( storedclientPOWN, "auth_verifyOwnership", 0U );
      testerHelper->setElementByteValue( storedclientPOWN.begin(), storedclientPOWN.end(), "auth_verifyOwnership", 0U );

      testerHelper->isInitial( storedclientEphemeralPublicKey, "auth_verifyOwnership", 1U );
      testerHelper->setElementByteValue( storedclientEphemeralPublicKey.begin(), storedclientEphemeralPublicKey.end(), "auth_verifyOwnership", 1U );

      testerHelper->isInitial( m_sessionKey, "auth_verifyOwnership", 2U );
      testerHelper->setElementByteValue( m_sessionKey.begin(), m_sessionKey.end(), "auth_verifyOwnership", 2U );

      if( !std::equal( clientPOWN.begin(), clientPOWN.end(), storedclientPOWN.begin(), storedclientPOWN.end() ) )
      {
         responseValue = ara::diag::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidSignature;
         std::cout << "AuthenticationAppl::VerifyOwnership : client proofOfOwnership mismatch, Negative Response = 0x" << std::hex << static_cast<uint16_t>( responseValue )
                   << std::endl;

         std::cout << "expected clientPOWN : [ ";
         printByteSpan( storedclientPOWN );

         std::cout << "recieved clientPOWN : [ ";
         printByteSpan( clientPOWN );

         result.EmplaceError( responseValue );

         return result;
      }

      if( !std::equal( clientEphemeralPublicKey.begin(), clientEphemeralPublicKey.end(), storedclientEphemeralPublicKey.begin(), storedclientEphemeralPublicKey.end() ) )
      {
         responseValue = ara::diag::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidSignature;
         std::cout << "AuthenticationAppl::VerifyOwnership : client EphemeralPublicKey mismatch, Negative Response = 0x" << std::hex << static_cast<uint16_t>( responseValue )
                   << std::endl;

         std::cout << "expected clientEphemeralPublicKey : [ ";
         printByteSpan( storedclientEphemeralPublicKey );

         std::cout << "recieved clientEphemeralPublicKey : [ ";
         printByteSpan( clientEphemeralPublicKey );

         result.EmplaceError( responseValue );

         return result;
      }
      auto sessionKeyInfoSpan = ara::core::MakeSpan( m_sessionKey.data(), m_sessionKey.size() );

      std::cout << "SessionkeyInfo size = " << std::dec << sessionKeyInfoSpan.size() << std::endl;
      std::cout << "VerifyOwnership :: sessionKeyInfo : ";
      printByteSpan( sessionKeyInfoSpan );

      std::cout << "Server: sending SessionkeyInfo" << std::endl;

      result.EmplaceValue( sessionKeyInfoSpan );
   }
   else
   {
      std::cout << "AuthenticationAppl::VerifyOwnership : Negative Response = 0x" << std::hex << static_cast<uint16_t>( responseValue )
                << std::endl;
      result.EmplaceError( responseValue );
   }

   return result;
}

ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                             ara::core::Span<ara::core::Byte>,
                             ara::core::Span<ara::core::Byte>,
                             ara::core::Span<ara::core::Byte>>> AuthenticationAppl::VerifyCertificateBidirectional( ara::core::Byte                        communicationConfiguration,
                                                                                                                    ara::core::Span<const ara::core::Byte> clientCertificate,
                                                                                                                    ara::core::Span<const ara::core::Byte> clientChallenge,
                                                                                                                    const MetaInfo&                        metaInfo,
                                                                                                                    CancellationHandler                    cancellation_handler )
{
   ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>, ara::core::ErrorCode> promise;

   std::cout << "----------------------VerifyCertificateBidirectional-----------------" << std::endl;
   std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>> operationOutput;
   ara::diag::DiagUdsNrcErrc                                                                                                                          responseValue { DiagUdsNrcErrc::kGeneralReject };
   bool                                                                                                                                               isResultPositive { false };
   auto                                                                                                                                               testerHelper { ara::diag::test::TestAppHelper::getInstanceOfTesterHelper() };

   m_challengeServer.clear();
   m_certificateServer.clear();
   m_proofOfOwnershipServer.clear();
   m_EPKS.clear();

   // print the received client certificate and challenge certificate on console

   if( metaInfo.GetValue( "kSA" ).has_value() )
   {
      std::cout << "VerifyCertificateBidirectional :: Tester Address : " << *( metaInfo.GetValue( "kSA" ) ) << std::endl;
   }

   std::cout << "VerifyCertificateBidirectional :: communicationConfiguration : ";
   std::cout << std::hex;
   std::cout.operator<<( static_cast<uint8_t>( communicationConfiguration ) );
   std::cout << std::endl;

   std::cout << "VerifyCertificateBidirectional :: clientCertificate :";
   printByteSpan( clientCertificate );

   std::cout << "VerifyCertificateBidirectional :: clientChallenge :";
   printByteSpan( clientChallenge );

   // Store the id of cancellation_handler to identify this session(cancellation_handler API test)
   uint8_t idOfCancellationHandler = m_cancellationHandlerTest->assignId();

   std::cout << "AuthenticationAppl::VerifyCertificateBidirectional " << static_cast<uint32_t>( idOfCancellationHandler ) << std::endl;

   cancellation_handler.SetNotifier( [this, idOfCancellationHandler] ()
            {
               std::cout << "AuthenticationAppl::VerifyCertificateBidirectional::onCancelNotify() : Called" << std::endl;
               // Notify that callback registered using SetNotifier is called
               m_cancellationHandlerTest->callbackNotification( idOfCancellationHandler );
            } );

   // Notify IsCanceled value ( This request have not received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( responseValue );

   if( isResultPositive )
   {
      //Variable to store client Certificate
      ara::core::Vector<ara::core::Byte> storedclientCertificate;

      // Variable to store client Challenge
      ara::core::Vector<ara::core::Byte> storedclientChallenge;

      testerHelper->isInitial( storedclientCertificate, "auth_verifyCertBi", 0U );
      testerHelper->setElementByteValue( storedclientCertificate.begin(), storedclientCertificate.end(), "auth_verifyCertBi", 0U );

      testerHelper->isInitial( storedclientChallenge, "auth_verifyCertBi", 1U );
      testerHelper->setElementByteValue( storedclientChallenge.begin(), storedclientChallenge.end(), "auth_verifyCertBi", 1U );

      testerHelper->isInitial( m_challengeServer, "auth_verifyCertBi", 2U );
      testerHelper->setElementByteValue( m_challengeServer.begin(), m_challengeServer.end(), "auth_verifyCertBi", 2U );

      testerHelper->isInitial( m_certificateServer, "auth_verifyCertBi", 3U );
      testerHelper->setElementByteValue( m_certificateServer.begin(), m_certificateServer.end(), "auth_verifyCertBi", 3U );

      testerHelper->isInitial( m_proofOfOwnershipServer, "auth_verifyCertBi", 4U );
      testerHelper->setElementByteValue( m_proofOfOwnershipServer.begin(), m_proofOfOwnershipServer.end(), "auth_verifyCertBi", 4U );

      testerHelper->isInitial( m_EPKS, "auth_verifyCertBi", 5U );
      testerHelper->setElementByteValue( m_EPKS.begin(), m_EPKS.end(), "auth_verifyCertBi", 5U );

      if( !std::equal( clientCertificate.begin(), clientCertificate.end(), storedclientCertificate.begin(), storedclientCertificate.end() ) )
      {
         responseValue = ara::diag::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent;
         std::cout << "AuthenticationAppl::VerifyCertificateBidirectional : clientCertificate mismatch, Negative Response = 0x" << std::hex << static_cast<uint16_t>( responseValue )
                   << std::endl;

         std::cout << "expected clientCertificate :";
         printByteSpan( storedclientCertificate );

         std::cout << "recieved clientCertificate :";
         printByteSpan( clientCertificate );

         promise.SetError( responseValue );

         return promise.get_future();
      }

      if( !std::equal( clientChallenge.begin(), clientChallenge.end(), storedclientChallenge.begin(), storedclientChallenge.end() ) )
      {
         responseValue = ara::diag::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent;
         std::cout << "AuthenticationAppl::VerifyCertificateBidirectional : clientChallenge mismatch, Negative Response = 0x" << std::hex << static_cast<uint16_t>( responseValue )
                   << std::endl;

         std::cout << "expected clientChallenge :";
         printByteSpan( storedclientChallenge );

         std::cout << "recieved clientChallenge :";
         printByteSpan( clientChallenge );

         promise.SetError( responseValue );

         return promise.get_future();
      }

      auto challengeServerSpan          = ara::core::MakeSpan( m_challengeServer.data(), m_challengeServer.size() );
      auto ephemeralPublicKeyServerSpan = ara::core::MakeSpan( m_EPKS.data(), m_EPKS.size() );
      auto certificateServerSpan        = ara::core::MakeSpan( m_certificateServer.data(), m_certificateServer.size() );
      auto proofOfOwnershipServerSpan   = ara::core::MakeSpan( m_proofOfOwnershipServer.data(), m_proofOfOwnershipServer.size() );

      std::cout << "ChallengeServer size = " << std::dec << challengeServerSpan.size() << std::endl;
      std::cout << "VerifyCertificateBidirectional :: ChallengeServer :";
      printByteSpan( challengeServerSpan );

      std::cout << "CertificateServer size = " << std::dec << certificateServerSpan.size() << std::endl;
      std::cout << "VerifyCertificateBidirectional :: CertificateServer :";
      printByteSpan( certificateServerSpan );

      std::cout << "ServerProofOfOwnership size = " << std::dec << proofOfOwnershipServerSpan.size() << std::endl;
      std::cout << "VerifyCertificateBidirectional :: ServerProofOfOwnership :";
      printByteSpan( proofOfOwnershipServerSpan );

      std::cout << "ephemeralPublicKeyServer size = " << std::dec << ephemeralPublicKeyServerSpan.size() << std::endl;
      std::cout << "VerifyCertificateBidirectional :: ephemeralPublicKeyServer :";
      printByteSpan( ephemeralPublicKeyServerSpan );

      std::cout << "Server: sending ChallengeServer , CertificateServer, ProofOfOwnershipServer and ephemeralPublicKeyServer" << std::endl;

      operationOutput = std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan );

      promise.set_value( operationOutput );
   }
   else
   {
      std::cout << "AuthenticationAppl::VerifyCertificateBidirectional : Negative Response = 0x" << std::hex << static_cast<uint16_t>( responseValue )
                << std::endl;
      promise.SetError( responseValue );
   }

   return promise.get_future();
}

// TransmitCertificate is not yet Implemented in rbdm
ara::core::Result<void> AuthenticationAppl::TransmitCertificate( ara::core::Span<const ara::core::Byte> certificateData,
                                                                 const MetaInfo&                        metaInfo,
                                                                 CancellationHandler                    cancellation_handler )
{
   (void) cancellation_handler;

   std::cout << "----------------------TransmitCertificate-----------------" << std::endl;

   if( metaInfo.GetValue( "kSA" ).has_value() )
   {
      std::cout << "TransmitCertificate :: Tester Address : " << *( metaInfo.GetValue( "kSA" ) ) << std::endl;
   }
   ara::diag::swc1::MetaInfoUtil::setMetaInfoOfLastUdsRequest( metaInfo );

   std::cout << "TransmitCertificate :: certificateData : ";
   printByteSpan( certificateData );

   ara::diag::DiagUdsNrcErrc responseValue( ara::diag::DiagUdsNrcErrc::kGeneralReject );
   ara::core::Result<void>   result( responseValue );
   bool                      isResultPositive { false };
   auto                      testerHelper { ara::diag::test::TestAppHelper::getInstanceOfTesterHelper() };

   // Store the id of cancellation_handler to identify this session(cancellation_handler API test)
   uint8_t idOfCancellationHandler = m_cancellationHandlerTest->assignId();

   std::cout << "AuthenticationAppl::TransmitCertificate " << static_cast<uint32_t>( idOfCancellationHandler ) << std::endl;

   cancellation_handler.SetNotifier( [this, idOfCancellationHandler] ()
            {
               std::cout << "AuthenticationAppl::TransmitCertificate::onCancelNotify() : Called" << std::endl;
               // Notify that callback registered using SetNotifier is called
               m_cancellationHandlerTest->callbackNotification( idOfCancellationHandler );
            } );

   // Notify IsCanceled value ( This request have not received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( responseValue );

   if( isResultPositive )
   {
      // Variable to store certificateData
      ara::core::Vector<ara::core::Byte> storedcertificateData;

      testerHelper->isInitial( storedcertificateData, "auth_transmitCert", 0U );
      testerHelper->setElementByteValue( storedcertificateData.begin(), storedcertificateData.end(), "auth_transmitCert", 0U );

      if( !std::equal( certificateData.begin(), certificateData.end(), storedcertificateData.begin(), storedcertificateData.end() ) )
      {
         responseValue = ara::diag::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent;
         std::cout << "AuthenticationAppl::TransmitCertificate : client certificateData mismatch, Negative Response = 0x" << std::hex << static_cast<uint16_t>( responseValue )
                   << std::endl;

         std::cout << "expected certificateData : ";
         printByteSpan( storedcertificateData );

         std::cout << "recieved certificateData : ";
         printByteSpan( certificateData );

         result.EmplaceError( responseValue );

         return result;
      }
      result.EmplaceValue();
   }
   else
   {
      std::cout << "AuthenticationAppl::TransmitCertificate : Negative Response = 0x" << std::hex << static_cast<uint16_t>( responseValue )
                << std::endl;
      result.EmplaceError( responseValue );
   }

   return result;
}

void AuthenticationAppl::setCancellationHandlerTest( CancellationHandlerTest* f_cancellationHandlerTest )
{
   m_cancellationHandlerTest = f_cancellationHandlerTest;
}

template<class T>
void AuthenticationAppl::printByteSpan( T& span )
{
   std::cout << " [ ";

   for( const auto value : span )
   {
      std::cout << std::hex;
      std::cout.operator<<( static_cast<uint8_t>( value ) );

      std::cout << " ";
   }
   std::cout << " ]" << std::endl;
}

} // namespace swc

}

}
