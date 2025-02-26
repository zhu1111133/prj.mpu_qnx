/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security_UT
 *
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_SecurityManager.h>
#include <dia_core.h>
#include <dia_Factory.h>
#include <dia_defsUds.h>
#include <dia_MockMessageBuffer.h>
#include "interfaces/dia_IMockSecurityListener.h"
#include "dia_MockSecurityManager.h"
#include "dia_MockSecurityLevel.h"
// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>
// C++ standard headers
#include <limits.h>

using namespace ::testing;

namespace dia {

namespace security {

class UTSecurityManager
   : public ::testing::Test,
     public SecurityManager
{
protected:
   void SetUp() override;
   void TearDown() override;

   SecurityManager*       mpTestObj;
   MockSecurityManager*   mpMockSecurityManager;
   IMockSecurityListener* mpMockListener;
};

// MockIPermissionCheckSupplierListenerImpl is created to test IPermissionCheckSupplierListenerImpl
class MockISecurityLevelListenerImpl
   : public ISecurityLevelListenerImpl
{
public:
   MockISecurityLevelListenerImpl()
   {
   }

   ~MockISecurityLevelListenerImpl()
   {
   }
};

class TestSecurityLevelListener
   : public ISecurityLevelListener,
     public ukernel::Notifier<ISecurityLevelListener>
{
public:
   TestSecurityLevelListener()
   {
   }

   ~TestSecurityLevelListener()
   {
   }

   // mock methods
   MOCK_METHOD3( vOnSecurityLevelChange, void ( const SecurityLevel&, SecurityLevelStatus, SecurityLevelStatus ) );
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTSecurityManager::SetUp( void )
{
   //mpSAFacade = getInstanceOfSystemAdapterFacade();
   mpMockListener = new IMockSecurityListener;
   ASSERT_NE( nullptr, mpMockListener );

   mpTestObj = UTgetInstanceOfSecurityManager();
   ASSERT_NE( nullptr, mpTestObj );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTSecurityManager::TearDown( void )
{
   delete mpMockListener;
   mpMockListener = nullptr;
   UTreleaseInstanceOfSecurityManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityManager, addListener_Listener_NOK )
{
   std::shared_ptr<ISecurityLevelListener> pListener;

   EXPECT_EQ( DIA_FAILED, mpTestObj->addListener( pListener ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityManager, addListener_Listener_OK )
{
   std::shared_ptr<ISecurityLevelListener> pListener { new IMockSecurityListener() };

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->addListener( pListener ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityManager, removeListener_Listener_NOK )
{
   std::shared_ptr<ISecurityLevelListener> pListener;

   EXPECT_EQ( DIA_FAILED, mpTestObj->removeListener( pListener ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityManager, removeListener_Without_Listener )
{
   std::shared_ptr<ISecurityLevelListener> pListener { new IMockSecurityListener() };

   EXPECT_EQ( DIA_FAILED, mpTestObj->removeListener( pListener ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityManager, removeListener_OK )
{
   std::shared_ptr<ISecurityLevelListener> pListener { new IMockSecurityListener() };

   mpTestObj->addListener( pListener );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->removeListener( pListener ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityManager, unsetInterfaceListener )
{
   mpTestObj->unsetInterfaceListener();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityManager, acceptKey_GoodCase )
{
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );


   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   mpTestObj->addSecurityLevel( secLevel_A_sp );

   auto secLevel_B_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_B", levelConfig ) };

   mpTestObj->addSecurityLevel( secLevel_B_sp );

   EXPECT_CALL( *secLevel_A_sp, acceptKey( testing::An<std::vector<uint8_t>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   std::vector<uint8_t> keyValue {};

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->acceptKey( secLevel_A_sp, keyValue ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityManager, acceptKey_BadCase )
{
   std::vector<uint8_t> keyValue {};

   EXPECT_EQ( DIA_E_INVALID_POINTER, mpTestObj->acceptKey( nullptr, keyValue ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// only for coverage
TEST_F( UTSecurityManager, dumpPluginRepository )
{
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );


   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   mpTestObj->addSecurityLevel( secLevel_A_sp );

   auto secLevel_B_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_B", levelConfig ) };

   mpTestObj->addSecurityLevel( secLevel_B_sp );

   mpTestObj->dumpPluginRepository();
}

// ----------------------------------------------------------------------------------------------------------------- //


TEST_F( UTSecurityManager, test_vOnValidatedRequestResult )
{
   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };
   std::vector<uint8_t> const                     byteBuffer1 { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO };
   engine::MockMessageBuffer const                msgBuffer1( byteBuffer1, pFuncResponseSend );

   mpTestObj->vOnValidatedRequestResult( DIA_SUCCESS, msgBuffer1 );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_sp = std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL", levelConfig );

   mpTestObj->addSecurityLevel( secLevel_sp );

   std::vector<uint8_t> const      byteBuffer2 { engine::defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS };
   engine::MockMessageBuffer const msgBuffer2( byteBuffer2, pFuncResponseSend );

   mpTestObj->vOnValidatedRequestResult( DIA_SUCCESS, msgBuffer2 );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for getAccessTypeMapping()
///
/// Expected result:
///    size of return value is 0
TEST_F( UTSecurityManager, getAccessTypeMapping_OK )
{
   auto retVal = mpTestObj->getAccessTypeMapping();

   EXPECT_EQ( 0U, retVal.size() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for finalize()
///
/// Expected result:
///    return value is DIA_SUCCESS
TEST_F( UTSecurityManager, finalize_OK )
{
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->finalize() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityManager, requestSeed_goodCase )
{
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   mpTestObj->addSecurityLevel( secLevel_A_sp );

   auto secLevel_B_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_B", levelConfig ) };

   mpTestObj->addSecurityLevel( secLevel_B_sp );

   EXPECT_CALL( *secLevel_A_sp, getSeed() ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *secLevel_A_sp, onSeedKeyPolicyStarted( testing::An<SecurityLevel const&>() ) ).Times( 1 );
   EXPECT_CALL( *secLevel_B_sp, onSeedKeyPolicyStarted( testing::An<SecurityLevel const&>() ) ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->requestSeed( secLevel_A_sp ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityManager, requestSeed_badCase_SecurityLevelIsNullptr )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, mpTestObj->requestSeed( nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityManager, onKeyValidationResult_GoodCase )
{
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   mpTestObj->addSecurityLevel( secLevel_A_sp );

   auto secLevel_B_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_B", levelConfig ) };

   mpTestObj->addSecurityLevel( secLevel_B_sp );

   tDiaResult resultCode { DIA_SUCCESS };

   EXPECT_CALL( *secLevel_A_sp, onSecurityLevelActivated( testing::An<SecurityLevel const&>() ) ).Times( 1 );
   EXPECT_CALL( *secLevel_B_sp, onSecurityLevelActivated( testing::An<SecurityLevel const&>() ) ).Times( 1 );

   mpTestObj->onKeyValidationResult( resultCode, *secLevel_A_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Test is only for coverage, a return code of onKeyValidationResult is not available
TEST_F( UTSecurityManager, onKeyValidationResult_BadCase_resultCodeIsFailed )
{
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   mpTestObj->addSecurityLevel( secLevel_A_sp );

   tDiaResult resultCode { DIA_FAILED };

   mpTestObj->onKeyValidationResult( resultCode, *secLevel_A_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTSecurityManager, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   MockSecurityManager::useMockSingleton = false;
   UID                   l_uid = 0;
   std::vector<uint16_t> l_accessTypes;
   SecurityManager*      mpTestObj = getInstanceOfSecurityManager();

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->initialize() );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->lock() );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->unlock() );

   EXPECT_EQ( DIA_FAILED, mpTestObj->addSecurityLevel( nullptr ) );
   EXPECT_EQ( DIA_FAILED, mpTestObj->removeSecurityLevel( l_uid ) );
   ASSERT_EQ( nullptr, mpTestObj->pGetLevel( l_uid ) );
   ASSERT_EQ( nullptr, mpTestObj->pGetLevelUDS( 0U ) );
   mpTestObj->vOnSessionChanged( 0U, 0U );
   ASSERT_EQ( SecurityLevelStatus::UNKNOWN, mpTestObj->getStatus( l_uid ) );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->getAccessTypes( l_accessTypes ) );
   std::list<std::shared_ptr<SecurityLevel>> activeLevels;

   mpTestObj->getActiveLevels( activeLevels );
   EXPECT_EQ( 0U, activeLevels.size() );

   MockSecurityManager::useMockSingleton = true;
   releaseInstanceOfSecurityManager();
}

/// Description:
///
///  Test is only for the purpose for code coverage
TEST_F( UTSecurityManager, ISecurityLevelListener_coverage )
{
   security::SecurityLevelConfiguration levelConfig;
   security::MockSecurityLevel          mockObj( "UT_TEST_SEC_LEVEL", levelConfig );

   // testing ISecurityLevelListenerImpl::vOnSecurityLevelChange and ISecurityLevelListener::getUID
   MockISecurityLevelListenerImpl testObj;

   ASSERT_EQ( IID_SECURITY_LISTENER, testObj.getUID() );
   // function is empty no result is expected
   testObj.vOnSecurityLevelChange( mockObj, SecurityLevelStatus::UNKNOWN, SecurityLevelStatus::UNKNOWN );

   // call ISecurityLevelNotifier::vOnSecurityLevelChange to reach the coverage
   auto iSecurityLevelNotifier_up { std::make_unique<ISecurityLevelNotifier>() };
   auto testSecurityLevelNotifier_up { std::make_unique<TestSecurityLevelListener>() };

   ASSERT_NE( nullptr, iSecurityLevelNotifier_up );
   ASSERT_NE( nullptr, testSecurityLevelNotifier_up );

   iSecurityLevelNotifier_up->attachListener( testSecurityLevelNotifier_up.get() );

   EXPECT_CALL( *testSecurityLevelNotifier_up, vOnSecurityLevelChange( _, _, _ ) ).Times( 1 );
   iSecurityLevelNotifier_up->vOnSecurityLevelChange( mockObj, SecurityLevelStatus::UNKNOWN, SecurityLevelStatus::UNKNOWN );
}

// ----------------------------------------------------------------------------------------------------------------- //

//TEST_F(UTSecurityManager, setLevel_Listener_Not_Added)
//{
//   MockSecurityManager* mpMockSecurityManager = new MockSecurityManager;
//
//   EXPECT_CALL(*mpMockSecurityManager, pGetLevel(_)).Times(2);
//   EXPECT_CALL(*mpMockListener, vOnSecurityLevelChange(_,_,_)).Times(0);
//   EXPECT_EQ(DIA_SUCCESS, mpMockSecurityManager->setLevel (DIA_EN_SECURITY_LEVEL_BOSCH));
//
//   OSAL_DELETE mpMockSecurityManager;
//}
//
//TEST_F(UTSecurityManager, setLevel_Listener_OK)
//{
//   MockSecurityManager* mpMockSecurityManager = new MockSecurityManager;
//
//   mpMockSecurityManager->addListener(mpMockListener);
//
//   EXPECT_CALL(*mpMockSecurityManager, pGetLevel(_)).Times(2);
//   EXPECT_CALL(*mpMockListener, vOnSecurityLevelChange(_,_,_)).Times(1);
//   EXPECT_EQ(DIA_SUCCESS, mpMockSecurityManager->setLevel (DIA_EN_SECURITY_LEVEL_BOSCH));
//
//   OSAL_DELETE mpMockSecurityManager;
//}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace security

} // namespace dia
