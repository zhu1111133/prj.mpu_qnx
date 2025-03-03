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
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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

   SecurityManager*       m_testObj_p { nullptr };
   MockSecurityManager*   m_mockSecurityManager_p { nullptr };
   IMockSecurityListener* m_mockListener_p { nullptr };

   bool m_useMockSingleton_orig { false };
   bool m_preventSingletonCreation_orig { false };

   void fillNullptrIntoPluginRep()
   {
      m_pluginRep[100U] = nullptr;
   }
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

// ------------------------------------------------------------------------------------------------

void UTSecurityManager::SetUp()
{
   m_useMockSingleton_orig         = MockSecurityManager::useMockSingleton;
   m_preventSingletonCreation_orig = MockSecurityManager::preventSingletonCreation;

   //mpSAFacade = getInstanceOfSystemAdapterFacade();
   m_mockListener_p = new IMockSecurityListener;
   ASSERT_NE( nullptr, m_mockListener_p );

   m_testObj_p = UTgetInstanceOfSecurityManager();
   ASSERT_NE( nullptr, m_testObj_p );
}

// ------------------------------------------------------------------------------------------------

void UTSecurityManager::TearDown()
{
   delete m_mockListener_p;
   m_mockListener_p = nullptr;
   UTreleaseInstanceOfSecurityManager();
   MockSecurityManager::useMockSingleton         = m_useMockSingleton_orig;
   MockSecurityManager::preventSingletonCreation = m_preventSingletonCreation_orig;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, addListener_Listener_NOK )
{
   std::shared_ptr<ISecurityLevelListener> listener_sp;

   EXPECT_EQ( DIA_FAILED, m_testObj_p->addListener( listener_sp ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, addListener_Listener_OK )
{
   std::shared_ptr<ISecurityLevelListener> listener_sp { new IMockSecurityListener() };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->addListener( listener_sp ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, removeListener_Listener_NOK )
{
   std::shared_ptr<ISecurityLevelListener> listener_sp;

   EXPECT_EQ( DIA_FAILED, m_testObj_p->removeListener( listener_sp ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, removeListener_Without_Listener )
{
   std::shared_ptr<ISecurityLevelListener> listener_sp { new IMockSecurityListener() };

   EXPECT_EQ( DIA_FAILED, m_testObj_p->removeListener( listener_sp ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, removeListener_OK )
{
   std::shared_ptr<ISecurityLevelListener> listener_sp { new IMockSecurityListener() };

   m_testObj_p->addListener( listener_sp );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->removeListener( listener_sp ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, unsetInterfaceListener )
{
   m_testObj_p->unsetInterfaceListener();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, acceptKey_GoodCase )
{
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );


   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   m_testObj_p->addSecurityLevel( secLevel_A_sp );

   auto secLevel_B_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_B", levelConfig ) };

   m_testObj_p->addSecurityLevel( secLevel_B_sp );

   EXPECT_CALL( *secLevel_A_sp, acceptKey( testing::An<std::vector<uint8_t>&>(), testing::An<const std::shared_ptr<ukernel::Message>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   std::vector<uint8_t> keyValue {};

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->acceptKey( secLevel_A_sp, keyValue ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, acceptKey_BadCase )
{
   std::vector<uint8_t> keyValue {};

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_testObj_p->acceptKey( nullptr, keyValue ) );
}

// ------------------------------------------------------------------------------------------------

// only for coverage
TEST_F( UTSecurityManager, dumpPluginRepository )
{
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   m_testObj_p->addSecurityLevel( secLevel_A_sp );

   auto secLevel_B_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_B", levelConfig ) };

   m_testObj_p->addSecurityLevel( secLevel_B_sp );

   m_testObj_p->dumpPluginRepository();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, test_vOnValidatedRequestResult_mocks )
{
   MockSecurityManager* mockSecurityManager_p { new MockSecurityManager };

   ASSERT_NE( nullptr, mockSecurityManager_p );
   engine::MessageBuffer::tFuncSendResponse const funcResponseSend_p { nullptr };

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_sp = std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL", levelConfig );

   std::vector<uint8_t> const      byteBuffer3 { engine::defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS, 1U };
   engine::MockMessageBuffer const msgBuffer3( byteBuffer3, funcResponseSend_p );

   EXPECT_CALL( msgBuffer3, getDataU8( 0U ) ).WillRepeatedly( testing::Return( engine::defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS ) );
   EXPECT_CALL( msgBuffer3, u32GetDataLength() ).WillRepeatedly( testing::Return( 2U ) );
   EXPECT_CALL( msgBuffer3, getDataU8( 1U ) ).WillRepeatedly( testing::Return( 0x61U ) );

   EXPECT_CALL( *mockSecurityManager_p, pGetLevelUDS( 0x61U ) ).WillRepeatedly( testing::Return( secLevel_sp ) );
   mockSecurityManager_p->vOnValidatedRequestResult( DIA_FAILED, msgBuffer3 );

   delete mockSecurityManager_p;
   mockSecurityManager_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, test_vOnValidatedRequestResult )
{
   engine::MessageBuffer::tFuncSendResponse const funcResponseSend_p { nullptr };
   std::vector<uint8_t> const                     byteBuffer1 { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO };
   engine::MockMessageBuffer const                msgBuffer1( byteBuffer1, funcResponseSend_p );

   EXPECT_CALL( msgBuffer1, getDataU8( 0U ) ).WillRepeatedly( testing::Return( engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO ) );
   m_testObj_p->vOnValidatedRequestResult( DIA_SUCCESS, msgBuffer1 );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_sp = std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL", levelConfig );

   m_testObj_p->addSecurityLevel( secLevel_sp );

   std::vector<uint8_t> const      byteBuffer2 { engine::defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS };
   engine::MockMessageBuffer const msgBuffer2( byteBuffer2, funcResponseSend_p );

   EXPECT_CALL( msgBuffer2, getDataU8( 0U ) ).WillRepeatedly( testing::Return( engine::defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS ) );
   EXPECT_CALL( msgBuffer2, u32GetDataLength() ).WillRepeatedly( testing::Return( 1U ) );

   m_testObj_p->vOnValidatedRequestResult( DIA_SUCCESS, msgBuffer2 );
   m_testObj_p->vOnValidatedRequestResult( DIA_FAILED, msgBuffer2 );

   std::vector<uint8_t> const      byteBuffer3 { engine::defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS, 1U };
   engine::MockMessageBuffer const msgBuffer3( byteBuffer3, funcResponseSend_p );

   EXPECT_CALL( msgBuffer3, getDataU8( 0U ) ).WillRepeatedly( testing::Return( engine::defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS ) );
   EXPECT_CALL( msgBuffer3, u32GetDataLength() ).WillRepeatedly( testing::Return( 2U ) );
   EXPECT_CALL( msgBuffer3, getDataU8( 1U ) ).WillOnce( testing::Return( 2U ) ).WillRepeatedly( testing::Return( 1U ) );

   m_testObj_p->vOnValidatedRequestResult( DIA_FAILED, msgBuffer3 );
   m_testObj_p->vOnValidatedRequestResult( DIA_FAILED, msgBuffer3 );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test for getAccessTypeMapping()
///
/// Expected result:
///    size of return value is 0
TEST_F( UTSecurityManager, getAccessTypeMapping_OK )
{
   auto retVal = m_testObj_p->getAccessTypeMapping();

   EXPECT_EQ( 0U, retVal.size() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test for finalize()
///
/// Expected result:
///    return value is DIA_SUCCESS
TEST_F( UTSecurityManager, finalize_OK )
{
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->finalize() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, requestSeed_goodCase )
{
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   m_testObj_p->addSecurityLevel( secLevel_A_sp );

   auto secLevel_B_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_B", levelConfig ) };

   m_testObj_p->addSecurityLevel( secLevel_B_sp );

   EXPECT_CALL( *secLevel_A_sp, getSeed() ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *secLevel_A_sp, onSeedKeyPolicyStarted( testing::An<SecurityLevel const&>() ) ).Times( 1 );
   EXPECT_CALL( *secLevel_B_sp, onSeedKeyPolicyStarted( testing::An<SecurityLevel const&>() ) ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->requestSeed( secLevel_A_sp ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, requestSeed_badCase_SecurityLevelIsNullptr )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_testObj_p->requestSeed( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, onKeyValidationResult_GoodCase )
{
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   m_testObj_p->addSecurityLevel( secLevel_A_sp );

   auto secLevel_B_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_B", levelConfig ) };

   m_testObj_p->addSecurityLevel( secLevel_B_sp );

   tDiaResult resultCode { DIA_SUCCESS };

   EXPECT_CALL( *secLevel_A_sp, onSecurityLevelActivated( testing::An<SecurityLevel const&>() ) ).Times( 1 );
   EXPECT_CALL( *secLevel_B_sp, onSecurityLevelActivated( testing::An<SecurityLevel const&>() ) ).Times( 1 );

   m_testObj_p->onKeyValidationResult( resultCode, *secLevel_A_sp );
}

// ------------------------------------------------------------------------------------------------

// Test is only for coverage, a return code of onKeyValidationResult is not available
TEST_F( UTSecurityManager, onKeyValidationResult_BadCase_resultCodeIsFailed )
{
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   m_testObj_p->addSecurityLevel( secLevel_A_sp );

   tDiaResult resultCode { DIA_FAILED };

   m_testObj_p->onKeyValidationResult( resultCode, *secLevel_A_sp );
}

// ------------------------------------------------------------------------------------------------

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
   SecurityManager*      m_testObj_p = getInstanceOfSecurityManager();

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->initialize() );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->lock() );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->unlock() );

   EXPECT_EQ( DIA_FAILED, m_testObj_p->addSecurityLevel( nullptr ) );
   EXPECT_EQ( DIA_FAILED, m_testObj_p->removeSecurityLevel( l_uid ) );
   ASSERT_EQ( nullptr, m_testObj_p->pGetLevel( l_uid ) );
   ASSERT_EQ( nullptr, m_testObj_p->pGetLevelUDS( 0U ) );
   m_testObj_p->vOnSessionChanged( 0U, 0U );
   ASSERT_EQ( SecurityLevelStatus::UNKNOWN, m_testObj_p->getStatus( l_uid ) );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->getAccessTypes( l_accessTypes ) );
   std::list<std::shared_ptr<SecurityLevel>> activeLevels;

   m_testObj_p->getActiveLevels( activeLevels );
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

// ------------------------------------------------------------------------------------------------

//TEST_F(UTSecurityManager, setLevel_Listener_Not_Added)
//{
//   MockSecurityManager* m_mockSecurityManager_p { new MockSecurityManager };
//
//   EXPECT_CALL(*m_mockSecurityManager_p, pGetLevel(_)).Times(2);
//   EXPECT_CALL(*m_mockListener_p, vOnSecurityLevelChange(_,_,_)).Times(0);
//   EXPECT_EQ(DIA_SUCCESS, m_mockSecurityManager_p->setLevel (DIA_EN_SECURITY_LEVEL_BOSCH));
//
//   OSAL_DELETE m_mockSecurityManager_p;
//}
//
//TEST_F(UTSecurityManager, setLevel_Listener_OK)
//{
//   MockSecurityManager* m_mockSecurityManager_p { new MockSecurityManager };
//
//   m_mockSecurityManager_p->addListener(m_mockListener_p);
//
//   EXPECT_CALL(*m_mockSecurityManager_p, pGetLevel(_)).Times(2);
//   EXPECT_CALL(*m_mockListener_p, vOnSecurityLevelChange(_,_,_)).Times(1);
//   EXPECT_EQ(DIA_SUCCESS, m_mockSecurityManager_p->setLevel (DIA_EN_SECURITY_LEVEL_BOSCH));
//
//   OSAL_DELETE m_mockSecurityManager_p;
//}

// ------------------------------------------------------------------------------------------------

// for coverage
TEST_F( UTSecurityManager, double_delete )
{
   MockSecurityManager::useMockSingleton = false;
   UTreleaseInstanceOfSecurityManager();
   UTreleaseInstanceOfSecurityManager();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, removeSecurityLevel_LevelExisting )
{
   MockSecurityManager::useMockSingleton = false;
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   SecurityManager* testObj_p { UTgetInstanceOfSecurityManager() };

   ASSERT_NE( nullptr, testObj_p );

   testObj_p->addSecurityLevel( secLevel_A_sp );

   auto secLevel_B_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_B", levelConfig ) };

   testObj_p->addSecurityLevel( secLevel_B_sp );

   EXPECT_CALL( *secLevel_A_sp, acceptKey( testing::An<std::vector<uint8_t>&>(), testing::An<const std::shared_ptr<ukernel::Message>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   std::vector<uint8_t> keyValue {};

   EXPECT_EQ( DIA_SUCCESS, testObj_p->acceptKey( secLevel_A_sp, keyValue ) );

   testObj_p->dumpPluginRepository();
   EXPECT_EQ( DIA_SUCCESS, testObj_p->removeSecurityLevel( 4153879486U ) );

   UTreleaseInstanceOfSecurityManager();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, removeSecurityLevel_LevelNotExisting )
{
   MockSecurityManager::useMockSingleton = false;
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   SecurityManager* testObj_p { UTgetInstanceOfSecurityManager() };

   ASSERT_NE( nullptr, testObj_p );

   testObj_p->addSecurityLevel( secLevel_A_sp );

   auto secLevel_B_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_B", levelConfig ) };

   testObj_p->addSecurityLevel( secLevel_B_sp );

   EXPECT_CALL( *secLevel_A_sp, acceptKey( testing::An<std::vector<uint8_t>&>(), testing::An<const std::shared_ptr<ukernel::Message>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   std::vector<uint8_t> keyValue {};

   EXPECT_EQ( DIA_SUCCESS, testObj_p->acceptKey( secLevel_A_sp, keyValue ) );

   std::shared_ptr<security::MockSecurityLevel> secLevel_C_sp { nullptr };

   testObj_p->addSecurityLevel( secLevel_C_sp );

   EXPECT_NE( nullptr, testObj_p->pGetLevelUDS( 0x61U ) );
   EXPECT_EQ( nullptr, testObj_p->pGetLevelUDS( 0x60U ) );

   std::vector<uint16_t> accessTypes;

   testObj_p->getAccessTypes( accessTypes );
   EXPECT_EQ( 1U, accessTypes.size() );

   testObj_p->dumpPluginRepository();
   EXPECT_EQ( DIA_FAILED, testObj_p->removeSecurityLevel( 1U ) );

   UTreleaseInstanceOfSecurityManager();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, onSecurityLevelUpdate_LevelExisting )
{
   MockSecurityManager::useMockSingleton = false;

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   SecurityManager* testObj_p { UTgetInstanceOfSecurityManager() };

   ASSERT_NE( nullptr, testObj_p );
   testObj_p->addSecurityLevel( secLevel_A_sp );

   auto secLevel_B_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_B", levelConfig ) };

   testObj_p->addSecurityLevel( secLevel_B_sp );

   EXPECT_CALL( *secLevel_A_sp, acceptKey( testing::An<std::vector<uint8_t>&>(), testing::An<const std::shared_ptr<ukernel::Message>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   std::vector<uint8_t> keyValue {};

   EXPECT_EQ( DIA_SUCCESS, testObj_p->acceptKey( secLevel_A_sp, keyValue ) );

   testObj_p->onSecurityLevelUpdate( *secLevel_A_sp.get() );
   secLevel_A_sp->mock_setSecurityLevelStatus( SecurityLevelStatus::ACTIVE );
   testObj_p->onSecurityLevelUpdate( *secLevel_A_sp.get() );
   std::list<std::shared_ptr<SecurityLevel>> activeLevels {};

   testObj_p->getActiveLevels( activeLevels );
   EXPECT_EQ( 1U, activeLevels.size() );
   secLevel_A_sp->mock_setSecurityLevelStatus( SecurityLevelStatus::ACTIVE );
   testObj_p->onSecurityLevelUpdate( *secLevel_A_sp.get() );
   activeLevels.clear();
   testObj_p->getActiveLevels( activeLevels );
   EXPECT_EQ( 1U, activeLevels.size() );
   secLevel_A_sp->mock_setSecurityLevelStatus( SecurityLevelStatus::NOT_ACTIVE );
   testObj_p->onSecurityLevelUpdate( *secLevel_A_sp.get() );

   // add listener to cover further branches
   std::shared_ptr<ISecurityLevelListener> listener_sp { new IMockSecurityListener() };

   EXPECT_EQ( DIA_SUCCESS, testObj_p->addListener( listener_sp ) );

   activeLevels.clear();
   testObj_p->getActiveLevels( activeLevels );
   EXPECT_EQ( 0U, activeLevels.size() );
   secLevel_A_sp->mock_setSecurityLevelStatus( SecurityLevelStatus::ACTIVE );
   testObj_p->onSecurityLevelUpdate( *secLevel_A_sp.get() );
   activeLevels.clear();
   testObj_p->getActiveLevels( activeLevels );
   EXPECT_EQ( 1U, activeLevels.size() );
   secLevel_B_sp->mock_setSecurityLevelStatus( SecurityLevelStatus::ACTIVE );
   testObj_p->onSecurityLevelUpdate( *secLevel_B_sp.get() );
   activeLevels.clear();
   testObj_p->getActiveLevels( activeLevels );
   EXPECT_EQ( 2U, activeLevels.size() );

   UTreleaseInstanceOfSecurityManager();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, lock_unlock_initialize_onSessionChanged )
{
   MockSecurityManager::useMockSingleton = false;
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2U );
   levelConfig.setLoginLockTime( 10U );
   levelConfig.setAccessTypeSeed( 0x61 );

   auto secLevel_A_sp { std::make_shared<security::MockSecurityLevel>( "UT_TEST_SEC_LEVEL_A", levelConfig ) };

   SecurityManager* testObj_p { UTgetInstanceOfSecurityManager() };

   ASSERT_NE( nullptr, testObj_p );

   testObj_p->addSecurityLevel( secLevel_A_sp );

   EXPECT_CALL( *secLevel_A_sp, acceptKey( testing::An<std::vector<uint8_t>&>(), testing::An<const std::shared_ptr<ukernel::Message>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   std::vector<uint8_t> keyValue {};

   EXPECT_EQ( DIA_SUCCESS, testObj_p->acceptKey( secLevel_A_sp, keyValue ) );

   EXPECT_EQ( DIA_SUCCESS, testObj_p->lock() );
   EXPECT_EQ( DIA_SUCCESS, testObj_p->initialize() );
   testObj_p->vOnSessionChanged( 1U, 2U );
   testObj_p->dumpPluginRepository();
   EXPECT_EQ( DIA_SUCCESS, testObj_p->unlock() );

   UTreleaseInstanceOfSecurityManager();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityManager, lock_unlock_initialize_onSessionChanged_WithNullptrPlugin )
{
   fillNullptrIntoPluginRep(); // to cover branches with a nullptr plugin entry

   EXPECT_EQ( DIA_SUCCESS, lock() );
   EXPECT_EQ( DIA_SUCCESS, initialize() );
   vOnSessionChanged( 1U, 2U );
   dumpPluginRepository();
   EXPECT_EQ( DIA_SUCCESS, unlock() );

   UTreleaseInstanceOfSecurityManager();
}

} // namespace security

} // namespace dia
