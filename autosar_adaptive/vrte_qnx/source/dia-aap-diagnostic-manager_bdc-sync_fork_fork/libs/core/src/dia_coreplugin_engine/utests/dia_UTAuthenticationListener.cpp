/*!
 * \file
 *
 * \brief      Contains unit tests for class dia::IAuthenticationListener
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <memory>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <dia_error.h>

#include <dia_IAuthenticationListener.h>
#include <interfaces/dia_IMockAuthenticationListener.h>
#include "dia_InterfaceManager.h"

using namespace ::testing;

namespace dia {

namespace engine {

class UTAuthenticationListener
   : public ::testing::Test
{
public:
   UTAuthenticationListener()
      : ::testing::Test()
   {
   }

protected:
   void SetUp() override
   {
   }

   void TearDown()  override
   {
   }
};

TEST_F( UTAuthenticationListener, test_IAuthenticationListener_onVerificationCertificateUnidirectionalOk )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IAuthenticationListener, IAuthenticationNotifier>() ) );
   IMockAuthenticationListener mockAuthenticationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IAuthenticationListener>( &mockAuthenticationListener ) );

   EXPECT_CALL( mockAuthenticationListener, onVerificationCertificateUnidirectionalOk( testing::An<std::vector<uint8_t>>(), testing::An<std::vector<uint8_t>>() ) ).Times( 1 );

   IAuthenticationListener* pListener { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryListener<IAuthenticationListener>( &pListener ) ) && ( nullptr != pListener ) )
   {
      std::vector<uint8_t> const challenge { 0x01U, 0x02U, 0x03U };
      std::vector<uint8_t> const publicKey { 0x04U, 0x05U, 0x06U };
      pListener->onVerificationCertificateUnidirectionalOk( challenge, publicKey );
   }

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IAuthenticationListener>( &mockAuthenticationListener ) );
}

// test several empty IAuthenticationListenerImpl functions to increase code coverage
TEST_F( UTAuthenticationListener, test_IAuthenticationListenerImpl_differentEmpyFunctions )
{
   // derive class IMockAuthenticationListenerImpl from IAuthenticationListenerImpl with a public destructor
   class IMockAuthenticationListenerImpl
      : public IAuthenticationListenerImpl
   {
public:
      ~IMockAuthenticationListenerImpl()
      {
      }
   };

   IMockAuthenticationListenerImpl mockAuthenticationListenerImpl;

   std::vector<uint8_t> challenge {};
   std::vector<uint8_t> publicKey {};
   std::vector<uint8_t> proofOfOwnership {};
   std::vector<uint8_t> certificate {};
   std::vector<uint8_t> sessionKey {};
   tDiaResult           errorCode { DIA_SUCCESS };

   mockAuthenticationListenerImpl.onVerificationCertificateUnidirectionalOk( challenge, publicKey );
   mockAuthenticationListenerImpl.onVerificationCertificateUnidirectionalFailed( errorCode );
   mockAuthenticationListenerImpl.onVerificationCertificateBidirectionalOk( challenge, certificate, proofOfOwnership, publicKey );
   mockAuthenticationListenerImpl.onVerificationCertificateBidirectionalFailed( errorCode );
   mockAuthenticationListenerImpl.onVerificationProofOfOwnershipOk( sessionKey );
   mockAuthenticationListenerImpl.onVerificationProofOfOwnershipFailed( errorCode );
}

TEST_F( UTAuthenticationListener, test_IAuthenticationListener_onVerificationCertificateUnidirectionalFailed )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IAuthenticationListener, IAuthenticationNotifier>() ) );
   IMockAuthenticationListener mockAuthenticationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IAuthenticationListener>( &mockAuthenticationListener ) );

   EXPECT_CALL( mockAuthenticationListener, onVerificationCertificateUnidirectionalFailed( testing::An<tDiaResult>() ) ).Times( 1 );

   IAuthenticationListener* pListener { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryListener<IAuthenticationListener>( &pListener ) ) && ( nullptr != pListener ) )
   {
      pListener->onVerificationCertificateUnidirectionalFailed( DIA_FAILED );
   }

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IAuthenticationListener>( &mockAuthenticationListener ) );
}

TEST_F( UTAuthenticationListener, test_IAuthenticationListener_onVerificationCertificateBidirectionalOk )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IAuthenticationListener, IAuthenticationNotifier>() ) );
   IMockAuthenticationListener mockAuthenticationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IAuthenticationListener>( &mockAuthenticationListener ) );

   EXPECT_CALL( mockAuthenticationListener, onVerificationCertificateBidirectionalOk( testing::An<std::vector<uint8_t>>(), testing::An<std::vector<uint8_t>>(), testing::An<std::vector<uint8_t>>(), testing::An<std::vector<uint8_t>>() ) ).Times( 1 );

   IAuthenticationListener* pListener { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryListener<IAuthenticationListener>( &pListener ) ) && ( nullptr != pListener ) )
   {
      std::vector<uint8_t> const challenge { 0x01U, 0x02U, 0x03U };
      std::vector<uint8_t> const certificate { 0x04U, 0x05U, 0x06U };
      std::vector<uint8_t> const proofOfOwnership { 0x07U, 0x08U, 0x09U };
      std::vector<uint8_t> const publicKey { 0x0AU, 0x0BU, 0x0CU };
      pListener->onVerificationCertificateBidirectionalOk( challenge, certificate, proofOfOwnership, publicKey );
   }

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IAuthenticationListener>( &mockAuthenticationListener ) );
}

TEST_F( UTAuthenticationListener, test_IAuthenticationListener_onVerificationCertificateBidirectionalFailed )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IAuthenticationListener, IAuthenticationNotifier>() ) );
   IMockAuthenticationListener mockAuthenticationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IAuthenticationListener>( &mockAuthenticationListener ) );

   EXPECT_CALL( mockAuthenticationListener, onVerificationCertificateBidirectionalFailed( testing::An<tDiaResult>() ) ).Times( 1 );

   IAuthenticationListener* pListener { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryListener<IAuthenticationListener>( &pListener ) ) && ( nullptr != pListener ) )
   {
      pListener->onVerificationCertificateBidirectionalFailed( DIA_FAILED );
   }

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IAuthenticationListener>( &mockAuthenticationListener ) );
}

TEST_F( UTAuthenticationListener, test_IAuthenticationListener_onVerificationProofOfOwnershipOk )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IAuthenticationListener, IAuthenticationNotifier>() ) );
   IMockAuthenticationListener mockAuthenticationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IAuthenticationListener>( &mockAuthenticationListener ) );

   EXPECT_CALL( mockAuthenticationListener, onVerificationProofOfOwnershipOk( testing::An<std::vector<uint8_t>>() ) ).Times( 1 );

   IAuthenticationListener* pListener { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryListener<IAuthenticationListener>( &pListener ) ) && ( nullptr != pListener ) )
   {
      std::vector<uint8_t> const sessionKey { 0x01U, 0x02U, 0x03U };
      pListener->onVerificationProofOfOwnershipOk( sessionKey );
   }

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IAuthenticationListener>( &mockAuthenticationListener ) );
}

TEST_F( UTAuthenticationListener, test_IAuthenticationListener_onVerificationProofOfOwnershipFailed )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IAuthenticationListener, IAuthenticationNotifier>() ) );
   IMockAuthenticationListener mockAuthenticationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IAuthenticationListener>( &mockAuthenticationListener ) );

   EXPECT_CALL( mockAuthenticationListener, onVerificationProofOfOwnershipFailed( testing::An<tDiaResult>() ) ).Times( 1 );

   IAuthenticationListener* pListener { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryListener<IAuthenticationListener>( &pListener ) ) && ( nullptr != pListener ) )
   {
      pListener->onVerificationProofOfOwnershipFailed( DIA_FAILED );
   }

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IAuthenticationListener>( &mockAuthenticationListener ) );
}

} // namespace engine

} // namespace dia
