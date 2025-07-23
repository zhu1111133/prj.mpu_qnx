/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "../dia_CorePluginEngines.h"
#include "dia_MockCommChannel.h"
#include "dia_MockUddDriverFacade.h"
#include "dia_MockEngineUds.h"
#include "dia_MockEngineManager.h"
#include "dia_MockContextManager.h"
#include <udd_IDriver.h>
#include <dia_MockMicroCore.h>
#include <dia_MockFactory.h>
#include <dia_ContextManager.h>
#include <dia_ContextManagerFSM.h>
#include <udd_IDriver.h>

using namespace ::testing;

namespace dia {

namespace engine {

class CorePluginEnginesTest
   : public CorePluginEngines
{
public:
   CorePluginEnginesTest()
   {
   };

   ~CorePluginEnginesTest() override
   {
   };

   void initializeEngineUds()
   {
      return CorePluginEngines::initializeEngineUds();
   }

   tDiaResult factoryMethodInstall( UID f_uid ) override
   {
      return CorePluginEngines::factoryMethodInstall( f_uid );
   }

   tDiaResult factoryMethodActivate( UID f_uid ) override
   {
      return CorePluginEngines::factoryMethodActivate( f_uid );
   }

   tDiaResult factoryMethodDeactivate( UID f_uid ) override
   {
      return CorePluginEngines::factoryMethodDeactivate( f_uid );
   }

   tDiaResult factoryMethodDeinstall( UID f_uid ) override
   {
      return CorePluginEngines::factoryMethodDeinstall( f_uid );
   }

   tDiaResult initHandlersAndListeners()
   {
      return CorePluginEngines::initHandlersAndListeners();
   }
};


class UTCorePluginEngines
   : public ::testing::Test
{
public:
   tDiaResult fakeQueryCommChannel( UID /*f_UID*/, udd::CommChannel** f_channel_pp )
   {
      DIA_TR_INF( "UTCorePluginEngines::fakeQueryCommChannel" );
      tDiaResult retCode { DIA_FAILED };

      if( nullptr != f_channel_pp )
      {
         *f_channel_pp = m_testChannelObj_p;
         retCode = DIA_SUCCESS;
      }

      return retCode;
   }

   tDiaResult fakeConnect( UID /*f_Uid*/, udd::udd_IDriver::CbFuncStartOfReception f_startOfReceptionCBFunction, udd::udd_IDriver::CbFuncRx f_rxCBFunction, udd::udd_IDriver::CbFuncNotification f_notifyCBFunction )
   {
      DIA_TR_INF( "UTCorePluginEngines::fakeConnect" );

      // call DiagSessionUds::onDiagnosticRequest
      f_rxCBFunction( nullptr );

      // call DiagSessionUds::onCommChannelNotification
      f_notifyCBFunction( udd::udd_IDriver::eNotification::UNKNOWN, static_cast<uint16_t>( 0x767U ), nullptr );

      // call startOfReception
      f_startOfReceptionCBFunction( nullptr, 0U );

      return DIA_SUCCESS;
   }

   tDiaResult fakeQueryEngineUdsServer( UID /* f_uid */, dia::engine::EngineUds** f_engine_pp )
   {
      DIA_TR_SCOPE();

      if( nullptr != f_engine_pp )
      {
         *f_engine_pp = m_mockEngineUds_p;

         return dia::DIA_SUCCESS;
      }

      return dia::DIA_FAILED;
   }

   static tDiaResult removeFunction()
   {
      return DIA_FAILED;
   }

   static std::shared_ptr<ukernel::Configuration> loadFunction()
   {
      return nullptr;
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:

   std::shared_ptr<CorePluginEnginesTest> m_testObj_sp;
   udd::MockCommChannel*                  m_testChannelObj_p;
   udd::MockDriverFacade*                 m_commChannelMgrObj_p;
   engine::dia_MockEngineUds*             m_mockEngineUds_p { nullptr };

   bool m_preventSingletonCreation_orig { false };
   bool m_useMockSingleton_orig { false };
};

void UTCorePluginEngines::SetUp( void )
{
   m_preventSingletonCreation_orig = MockEngineManager::preventSingletonCreation;
   m_useMockSingleton_orig         = MockEngineManager::useMockSingleton;

   m_testObj_sp = std::make_shared<CorePluginEnginesTest>();
   ASSERT_NE( nullptr, m_testObj_sp );

   udd::MockDriverFacade::useMockSingleton = true;
   m_commChannelMgrObj_p                   = (udd::MockDriverFacade*) udd::getInstanceOfFacadeUDD();
   ASSERT_NE( nullptr, m_commChannelMgrObj_p );

   m_testChannelObj_p = new udd::MockCommChannel();
   ASSERT_NE( nullptr, m_testChannelObj_p );

   m_mockEngineUds_p = (dia_MockEngineUds*) UTgetInstanceOfEngineUDS();
   ASSERT_NE( nullptr, m_mockEngineUds_p );
}

void UTCorePluginEngines::TearDown( void )
{
   DIA_TR_SCOPE();

   m_mockEngineUds_p = nullptr;
   UTreleaseInstanceOfEngineUDS();

   delete m_testChannelObj_p;
   m_testChannelObj_p = nullptr;

   udd::releaseInstanceOfFacadeUDD();
   udd::MockDriverFacade::useMockSingleton = false;

   // cleanup ContextManager
   ukernel::releaseInstanceOfContextManager();

   MockEngineManager::preventSingletonCreation = m_preventSingletonCreation_orig;
   MockEngineManager::useMockSingleton         = m_useMockSingleton_orig;
}

/// Description:
///    Call setup, install, activate, deactivate, deinstall, shutdown on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTCorePluginEngines, setup )
{
   // preparation with ContextManager
   ukernel::ContextManager* contextManagerObject_p { ukernel::getInstanceOfContextManager() };

   ASSERT_NE( nullptr, contextManagerObject_p );
   ASSERT_EQ( DIA_SUCCESS, contextManagerObject_p->setup() );

   // generate a context to get the uid
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->createContext( "testContext", loadFunction, removeFunction, uid ) );
   ASSERT_NE( 0U, uid );

   // Now the actual test follows
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );

   EXPECT_CALL( *m_commChannelMgrObj_p, queryCommChannel( _, An<udd::CommChannel**>() ) ).WillRepeatedly( Invoke( this, &UTCorePluginEngines::fakeQueryCommChannel ) );
   EXPECT_CALL( *m_testChannelObj_p, connect( _, _, _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // perform factory methods to ensure that install functions are executed
   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->install() );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->activate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->deactivate() );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->deinstall() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );

   // cleanup ContextManager
   ASSERT_EQ( DIA_SUCCESS, contextManagerObject_p->tearDown() );
   ukernel::releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, initHandlersAndListeners_SUCCESS )
{
   MockEngineManager::preventSingletonCreation = false;
   MockEngineManager::useMockSingleton         = true;

   MockEngineManager* mockEngineManager_p = (MockEngineManager*) getInstanceOfEngineManager();

   EXPECT_CALL( *mockEngineManager_p, queryEngineUdsServer( _, _ ) ).WillOnce( Invoke( this, &UTCorePluginEngines::fakeQueryEngineUdsServer ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->initHandlersAndListeners() );

   releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, setupWithValidMicroCore )
{
   MockEngineManager::preventSingletonCreation = false;
   MockEngineManager::useMockSingleton         = true;
   ukernel::MockMicroCoreHelper m_mockMicroCoreHelper;

   m_mockMicroCoreHelper.initNecessaryMocks();
   m_mockMicroCoreHelper.initExpectCalls();

   dia::ukernel::Factory* factory_p { dia::ukernel::getInstanceOfFactory() };

   ASSERT_NE( nullptr, factory_p );
   dia::ukernel::MicroCore* microCore_p = dia::ukernel::createInstanceOfMicroCore( *factory_p );

   ASSERT_NE( nullptr, microCore_p );

   // uCore needs some time to startup, otherwise a fast shutdown will cause errors
   std::this_thread::sleep_for( std::chrono::milliseconds( 250 ) );

   dia::ukernel::Factory* microCoreFactory_p = microCore_p->getFactory();

   ASSERT_NE( nullptr, microCoreFactory_p );

   auto factoryMethodMakeEngines = [microCoreFactory_p](std::vector<std::string> const&) -> tDiaResult
                                   {
                                      return microCoreFactory_p->makeEngines();
                                   };

   microCoreFactory_p->addFactoryMethod( "makeEngines", factoryMethodMakeEngines );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID uid { 0U };

   MockEngineManager* mockEngineManager_p = (MockEngineManager*) getInstanceOfEngineManager();

   EXPECT_CALL( *mockEngineManager_p, queryEngineUdsServer( _, _ ) ).WillRepeatedly( Invoke( this, &UTCorePluginEngines::fakeQueryEngineUdsServer ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( uid ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( uid ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( uid ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( uid ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );

   releaseInstanceOfEngineManager();

   ukernel::releaseInstanceOfMicroCore();
   ukernel::releaseInstanceOfFactory();
   microCore_p = nullptr;

   m_mockMicroCoreHelper.cleanupExpectCalls();
   m_mockMicroCoreHelper.restoreNecessaryMocks();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, install_WithNullptrContextManager )
{
   // use MockContextManager and get a nullptr on call of getInstanceOfContextManager()
   ukernel::MockContextManager::preventSingletonCreation = true;

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->factoryMethodInstall( 0U ) );

   ukernel::MockContextManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, install_WithNullptrEngineManager )
{
   MockEngineManager::preventSingletonCreation = true;
   MockEngineManager::useMockSingleton         = true;
   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->install() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, factoryMethodDeinstall_WithNullptrEngineManager )
{
   MockEngineManager::preventSingletonCreation = true;
   MockEngineManager::useMockSingleton         = true;
   UID uid { 0U };

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->factoryMethodDeinstall( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, factoryMethodDeactivate_WithNullptrDiagSessionUDS )
{
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   UID uid { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->factoryMethodDeactivate( uid ) );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, factoryMethodDeactivate_WithNullptrFacadeUdd )
{
   udd::MockDriverFacade::preventSingletonCreation = true;

   UID uid { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->factoryMethodDeactivate( uid ) );

   udd::MockDriverFacade::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, factoryMethodDeactivate_WithQueryCommChanneldReturningDiaFailed )
{
   MockEngineManager::preventSingletonCreation = false;
   MockEngineManager::useMockSingleton         = true;

   MockEngineManager* mockEngineManager_p = (MockEngineManager*) getInstanceOfEngineManager();

   EXPECT_CALL( *mockEngineManager_p, queryEngineUdsServer( _, _ ) ).WillOnce( Invoke( this, &UTCorePluginEngines::fakeQueryEngineUdsServer ) );
   EXPECT_CALL( *m_commChannelMgrObj_p, queryCommChannel( _, An<udd::CommChannel**>() ) ).Times( 1 ).WillOnce( Return( DIA_FAILED ) );
   UID uid { 0U };

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->factoryMethodDeactivate( uid ) );

   releaseInstanceOfEngineManager();
}

/// Description:
///    Call activate on this Plugin.
///
/// Expected result:
///    Test functions return DIA_FAILED.
TEST_F( UTCorePluginEngines, activate_DiagSessionUDS_is_nullptr )
{
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   EXPECT_CALL( *m_commChannelMgrObj_p, queryCommChannel( _, An<udd::CommChannel**>() ) ).Times( 0 );
   EXPECT_CALL( *m_testChannelObj_p, connect( _, _, _, _ ) ).Times( 0 );

   // preparation with ContextManager
   ukernel::ContextManager* contextManagerObject_p { ukernel::getInstanceOfContextManager() };

   ASSERT_NE( nullptr, contextManagerObject_p );
   ASSERT_EQ( DIA_SUCCESS, contextManagerObject_p->setup() );

   // generate a context to get the uid
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->createContext( "testContext", loadFunction, removeFunction, uid ) );
   ASSERT_NE( 0U, uid );

   // Now the actual test follows
   m_testObj_sp->initializeEngineUds();
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activateRegisterFactoryMethods() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );

   // perform factory method to ensure that activate function is executed
   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->activate() );

   // evActivate should lead to a failure. I.e. evError will be triggered instead of evActivateFinished
   // This means that the current error status will be different to DIA_E_NO_ERROR
   EXPECT_NE( DIA_E_NO_ERROR, contextManagerObject_p->getErrorStatus() );

   // cleanup ContextManager
   ASSERT_EQ( DIA_SUCCESS, contextManagerObject_p->tearDown() );
   ukernel::releaseInstanceOfContextManager();

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

/// Description:
///    Call activate on this Plugin.
///
/// Expected result:
///    Test functions return DIA_FAILED.
TEST_F( UTCorePluginEngines, activate_CommChannelMgr_is_nullptr )
{
   udd::MockDriverFacade::preventSingletonCreation = true;

   EXPECT_CALL( *m_commChannelMgrObj_p, queryCommChannel( _, An<udd::CommChannel**>() ) ).Times( 0 );
   EXPECT_CALL( *m_testChannelObj_p, connect( _, _, _, _ ) ).Times( 0 );

   // preparation with ContextManager
   ukernel::ContextManager* contextManagerObject_p { ukernel::getInstanceOfContextManager() };

   ASSERT_NE( nullptr, contextManagerObject_p );
   ASSERT_EQ( DIA_SUCCESS, contextManagerObject_p->setup() );

   // generate a context to get the uid
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->createContext( "testContext", loadFunction, removeFunction, uid ) );
   ASSERT_NE( 0U, uid );

   m_testObj_sp->initializeEngineUds();
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activateRegisterFactoryMethods() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );

   // perform factory method to ensure that activate function is executed
   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->activate() );

   // evActivate should lead to a failure. I.e. evError will be triggered instead of evActivateFinished
   // This means that the current error status will be different to DIA_E_NO_ERROR
   EXPECT_NE( DIA_E_NO_ERROR, contextManagerObject_p->getErrorStatus() );

   // cleanup ContextManager
   ASSERT_EQ( DIA_SUCCESS, contextManagerObject_p->tearDown() );
   ukernel::releaseInstanceOfContextManager();

   udd::MockDriverFacade::preventSingletonCreation = false;
}

/// Description:
///    Call activate on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTCorePluginEngines, activate_callback )
{
   MockEngineManager::preventSingletonCreation = false;
   MockEngineManager::useMockSingleton         = true;

   MockEngineManager* mockEngineManager_p = (MockEngineManager*) getInstanceOfEngineManager();

   EXPECT_CALL( *mockEngineManager_p, queryEngineUdsServer( _, _ ) ).WillRepeatedly( Invoke( this, &UTCorePluginEngines::fakeQueryEngineUdsServer ) );
   EXPECT_CALL( *m_commChannelMgrObj_p, queryCommChannel( _, An<udd::CommChannel**>() ) ).WillOnce( Invoke( this, &UTCorePluginEngines::fakeQueryCommChannel ) );

   // check callback registered using connect() at fakeConnect()
   EXPECT_CALL( *m_testChannelObj_p, connect( _, An<udd::udd_IDriver::CbFuncStartOfReception>(), An<udd::udd_IDriver::CbFuncRx>(), An<udd::udd_IDriver::CbFuncNotification>() ) ).WillRepeatedly( Invoke( this, &UTCorePluginEngines::fakeConnect ) );

   // preparation with ContextManager
   ukernel::ContextManager* contextManagerObject_p { ukernel::getInstanceOfContextManager() };

   ASSERT_NE( nullptr, contextManagerObject_p );
   ASSERT_EQ( DIA_SUCCESS, contextManagerObject_p->setup() );

   // generate a context to get the uid
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->createContext( "testContext", loadFunction, removeFunction, uid ) );
   ASSERT_NE( 0U, uid );

   m_testObj_sp->initializeEngineUds();
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activateRegisterFactoryMethods() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   // perform factory method to ensure that activate function is executed
   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->activate() );

   // evActivate should succeed. I.e. evActivateFinished will be triggered
   // This means that the current error status will be DIA_E_NO_ERROR
   EXPECT_EQ( DIA_E_NO_ERROR, contextManagerObject_p->getErrorStatus() );

   // cleanup ContextManager
   ASSERT_EQ( DIA_SUCCESS, contextManagerObject_p->tearDown() );
   ukernel::releaseInstanceOfContextManager();

   releaseInstanceOfEngineManager();
}

/// Description:
///    Call activate on this Plugin.
///
/// Expected result:
///    Test functions return DIA_FAILED.
TEST_F( UTCorePluginEngines, activate_callback_WithFAILEDCommChannel )
{
   MockEngineManager::preventSingletonCreation = false;
   MockEngineManager::useMockSingleton         = true;

   MockEngineManager* mockEngineManager_p = (MockEngineManager*) getInstanceOfEngineManager();

   EXPECT_CALL( *mockEngineManager_p, queryEngineUdsServer( _, _ ) ).WillOnce( Invoke( this, &UTCorePluginEngines::fakeQueryEngineUdsServer ) );
   EXPECT_CALL( *m_commChannelMgrObj_p, queryCommChannel( _, An<udd::CommChannel**>() ) ).WillOnce( Return( DIA_FAILED ) );

   // preparation with ContextManager
   ukernel::ContextManager* contextManagerObject_p { ukernel::getInstanceOfContextManager() };

   ASSERT_NE( nullptr, contextManagerObject_p );
   ASSERT_EQ( DIA_SUCCESS, contextManagerObject_p->setup() );

   // generate a context to get the uid
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->createContext( "testContext", loadFunction, removeFunction, uid ) );
   ASSERT_NE( 0U, uid );

   m_testObj_sp->initializeEngineUds();
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activateRegisterFactoryMethods() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   // perform factory method to ensure that activate function is executed
   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->activate() );

   // evActivate should succeed. I.e. evActivateFinished will be triggered
   // This means that the current error status will be DIA_E_NO_ERROR
   EXPECT_NE( DIA_E_NO_ERROR, contextManagerObject_p->getErrorStatus() );

   // cleanup ContextManager
   ASSERT_EQ( DIA_SUCCESS, contextManagerObject_p->tearDown() );
   ukernel::releaseInstanceOfContextManager();

   releaseInstanceOfEngineManager();
}

} // namespace engine

} // namespace dia
