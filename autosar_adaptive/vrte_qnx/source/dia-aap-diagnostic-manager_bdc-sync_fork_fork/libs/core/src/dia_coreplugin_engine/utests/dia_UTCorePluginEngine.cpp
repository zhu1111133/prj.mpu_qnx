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
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_CorePluginEngines.h"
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

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers
#include <thread>

using namespace ::testing;

namespace dia {

namespace engine {

class CorePluginEnginesTest
   : public CorePluginEngines
{
public:
   CorePluginEnginesTest()
      : CorePluginEngines( "dia_coreplugin_engine_UT" )
   {
   }

   ~CorePluginEnginesTest() override
   {
   }

   void initializeEngineUds()
   {
      return CorePluginEngines::initializeEngineUds();
   }

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return CorePluginEngines::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return CorePluginEngines::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return CorePluginEngines::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return CorePluginEngines::factoryMethodDeinstall( f_ctxtId );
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

   tDiaResult fakeConnect( UID /*f_uid*/, udd::udd_IDriver::CbFuncStartOfReception f_startOfReceptionCBFunction, udd::udd_IDriver::CbFuncRx f_rxCBFunction, udd::udd_IDriver::CbFuncNotification f_notifyCBFunction )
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
};

void UTCorePluginEngines::SetUp( void )
{
   udd::MockDriverFacade::s_settings.storeAndSet( true );

   m_testObj_sp = std::make_shared<CorePluginEnginesTest>();
   ASSERT_NE( nullptr, m_testObj_sp );

   m_commChannelMgrObj_p = (udd::MockDriverFacade*) udd::getInstanceOfFacadeUDD();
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

   // cleanup ContextManager
   ukernel::releaseInstanceOfContextManager();

   udd::MockDriverFacade::s_settings.restore();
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

   // generate a context to get the ctxtId
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->createContext( "testContext", loadFunction, removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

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
   MockEngineManager::s_settings.m_preventSingletonCreation = false;
   MockEngineManager::s_settings.m_useMockSingleton         = true;

   MockEngineManager* mockEngineManager_p = (MockEngineManager*) getInstanceOfEngineManager();

   EXPECT_CALL( *mockEngineManager_p, queryEngineUdsServer( _, _ ) ).WillOnce( Invoke( this, &UTCorePluginEngines::fakeQueryEngineUdsServer ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->initHandlersAndListeners() );

   releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, initHandlersAndListeners_INVALID_POINTER )
{
   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   MockEngineManager::s_settings.m_useMockSingleton         = true;

   MockEngineManager* mockEngineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   EXPECT_EQ( nullptr, mockEngineManager_p );

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->initHandlersAndListeners() );

   releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, setupWithValidMicroCore )
{
   MockEngineManager::s_settings.m_preventSingletonCreation = false;
   MockEngineManager::s_settings.m_useMockSingleton         = true;
   MockEngineManager* mockEngineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   EXPECT_CALL( *mockEngineManager_p, setup() ).WillOnce( Return( DIA_SUCCESS ) );

   ukernel::MockMicroCoreHelper m_mockMicroCoreHelper;

   m_mockMicroCoreHelper.initNecessaryMocks();
   m_mockMicroCoreHelper.initExpectCalls();

   dia::ukernel::Factory* factory_p { dia::ukernel::getInstanceOfFactory() };

   ASSERT_NE( nullptr, factory_p );

   dia::ukernel::MicroCore* microCore_p { dia::ukernel::createInstanceOfMicroCore( *factory_p ) };

   ASSERT_NE( nullptr, microCore_p );
   EXPECT_CALL( *static_cast<dia::ukernel::MockMicroCore*>( microCore_p ), getFactory() ).WillRepeatedly( Return( factory_p ) );

   // uCore needs some time to startup, otherwise a fast shutdown will cause errors
   std::this_thread::sleep_for( std::chrono::milliseconds( 250 ) );

   dia::ukernel::Factory* microCoreFactory_p { microCore_p->getFactory() };

   ASSERT_NE( nullptr, microCoreFactory_p );

   auto factoryMethodMakeEngines = [microCoreFactory_p](std::vector<std::string> const&) -> tDiaResult
                                   {
                                      return microCoreFactory_p->makeEngines();
                                   };

   microCoreFactory_p->addFactoryMethod( "makeEngines", factoryMethodMakeEngines );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   EXPECT_CALL( *mockEngineManager_p, queryEngineUdsServer( _, _ ) ).WillRepeatedly( Invoke( this, &UTCorePluginEngines::fakeQueryEngineUdsServer ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );

   releaseInstanceOfEngineManager();

   ukernel::releaseInstanceOfMicroCore();
   ukernel::releaseInstanceOfFactory();
   microCore_p = nullptr;

   m_mockMicroCoreHelper.cleanupExpectCalls();
   m_mockMicroCoreHelper.restoreNecessaryMocks();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, setupWithValidMicroCore_queryCommChannel_SUCCESS )
{
   MockEngineManager::s_settings.m_preventSingletonCreation = false;
   MockEngineManager::s_settings.m_useMockSingleton         = true;
   MockEngineManager* mockEngineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   EXPECT_CALL( *mockEngineManager_p, setup() ).WillOnce( Return( DIA_SUCCESS ) );

   ukernel::MockMicroCoreHelper m_mockMicroCoreHelper;

   m_mockMicroCoreHelper.initNecessaryMocks();
   m_mockMicroCoreHelper.initExpectCalls();

   dia::ukernel::Factory* factory_p { dia::ukernel::getInstanceOfFactory() };

   ASSERT_NE( nullptr, factory_p );

   dia::ukernel::MicroCore* microCore_p { dia::ukernel::createInstanceOfMicroCore( *factory_p ) };

   ASSERT_NE( nullptr, microCore_p );
   EXPECT_CALL( *static_cast<dia::ukernel::MockMicroCore*>( microCore_p ), getFactory() ).WillRepeatedly( Return( factory_p ) );

   // uCore needs some time to startup, otherwise a fast shutdown will cause errors
   std::this_thread::sleep_for( std::chrono::milliseconds( 250 ) );

   dia::ukernel::Factory* microCoreFactory_p { microCore_p->getFactory() };

   ASSERT_NE( nullptr, microCoreFactory_p );

   auto factoryMethodMakeEngines = [microCoreFactory_p](std::vector<std::string> const&) -> tDiaResult
                                   {
                                      return microCoreFactory_p->makeEngines();
                                   };

   microCoreFactory_p->addFactoryMethod( "makeEngines", factoryMethodMakeEngines );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   EXPECT_CALL( *mockEngineManager_p, queryEngineUdsServer( _, _ ) ).WillRepeatedly( Invoke( this, &UTCorePluginEngines::fakeQueryEngineUdsServer ) );
   EXPECT_CALL( *m_commChannelMgrObj_p, queryCommChannel( _, An<udd::CommChannel**>() ) ).WillRepeatedly( Invoke( this, &UTCorePluginEngines::fakeQueryCommChannel ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );

   releaseInstanceOfEngineManager();

   ukernel::releaseInstanceOfMicroCore();
   ukernel::releaseInstanceOfFactory();
   microCore_p = nullptr;

   m_mockMicroCoreHelper.cleanupExpectCalls();
   m_mockMicroCoreHelper.restoreNecessaryMocks();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, setupWithValidMicroCore_FacadeUddNullptr )
{
   udd::MockDriverFacade::s_settings.m_preventSingletonCreation = true;

   MockEngineManager::s_settings.m_preventSingletonCreation = false;
   MockEngineManager::s_settings.m_useMockSingleton         = true;
   MockEngineManager* mockEngineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   EXPECT_CALL( *mockEngineManager_p, setup() ).WillOnce( Return( DIA_SUCCESS ) );

   ukernel::MockMicroCoreHelper m_mockMicroCoreHelper;

   m_mockMicroCoreHelper.initNecessaryMocks();
   m_mockMicroCoreHelper.initExpectCalls();

   dia::ukernel::Factory* factory_p { dia::ukernel::getInstanceOfFactory() };

   ASSERT_NE( nullptr, factory_p );

   dia::ukernel::MicroCore* microCore_p { dia::ukernel::createInstanceOfMicroCore( *factory_p ) };

   ASSERT_NE( nullptr, microCore_p );
   EXPECT_CALL( *static_cast<dia::ukernel::MockMicroCore*>( microCore_p ), getFactory() ).WillRepeatedly( Return( factory_p ) );

   // uCore needs some time to startup, otherwise a fast shutdown will cause errors
   std::this_thread::sleep_for( std::chrono::milliseconds( 250 ) );

   dia::ukernel::Factory* microCoreFactory_p { microCore_p->getFactory() };

   ASSERT_NE( nullptr, microCoreFactory_p );

   auto factoryMethodMakeEngines = [microCoreFactory_p](std::vector<std::string> const&) -> tDiaResult
                                   {
                                      return microCoreFactory_p->makeEngines();
                                   };

   microCoreFactory_p->addFactoryMethod( "makeEngines", factoryMethodMakeEngines );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   EXPECT_CALL( *mockEngineManager_p, queryEngineUdsServer( _, _ ) ).WillRepeatedly( Invoke( this, &UTCorePluginEngines::fakeQueryEngineUdsServer ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->factoryMethodActivate( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );

   releaseInstanceOfEngineManager();

   ukernel::releaseInstanceOfMicroCore();
   ukernel::releaseInstanceOfFactory();
   microCore_p = nullptr;

   m_mockMicroCoreHelper.cleanupExpectCalls();
   m_mockMicroCoreHelper.restoreNecessaryMocks();

   udd::MockDriverFacade::s_settings.m_preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, setupWithValidMicroCore_InvalidFactoryMethod_makeEngines )
{
   MockEngineManager::s_settings.m_preventSingletonCreation = false;
   MockEngineManager::s_settings.m_useMockSingleton         = true;
   MockEngineManager* mockEngineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   EXPECT_CALL( *mockEngineManager_p, setup() ).WillOnce( Return( DIA_SUCCESS ) );

   ukernel::MockMicroCoreHelper m_mockMicroCoreHelper;

   m_mockMicroCoreHelper.initNecessaryMocks();
   m_mockMicroCoreHelper.initExpectCalls();

   dia::ukernel::Factory* factory_p { dia::ukernel::getInstanceOfFactory() };

   ASSERT_NE( nullptr, factory_p );

   dia::ukernel::MicroCore* microCore_p { dia::ukernel::createInstanceOfMicroCore( *factory_p ) };

   ASSERT_NE( nullptr, microCore_p );
   EXPECT_CALL( *static_cast<dia::ukernel::MockMicroCore*>( microCore_p ), getFactory() ).WillRepeatedly( Return( factory_p ) );

   // uCore needs some time to startup, otherwise a fast shutdown will cause errors
   std::this_thread::sleep_for( std::chrono::milliseconds( 250 ) );

   dia::ukernel::Factory* microCoreFactory_p { microCore_p->getFactory() };

   ASSERT_NE( nullptr, microCoreFactory_p );

   microCoreFactory_p->addFactoryMethod( "makeEngines", nullptr );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   EXPECT_CALL( *mockEngineManager_p, queryEngineUdsServer( _, _ ) ).WillRepeatedly( Invoke( this, &UTCorePluginEngines::fakeQueryEngineUdsServer ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( ctxtId ) );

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
   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   MockEngineManager::s_settings.m_useMockSingleton         = true;
   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->install() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, factoryMethodDeinstall_WithNullptrEngineManager )
{
   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   MockEngineManager::s_settings.m_useMockSingleton         = true;
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->factoryMethodDeinstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, factoryMethodDeactivate_WithNullptrDiagSessionUDS )
{
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   UID ctxtId { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, factoryMethodDeactivate_WithNullptrFacadeUdd )
{
   udd::MockDriverFacade::s_settings.m_preventSingletonCreation = true;

   UID ctxtId { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );

   udd::MockDriverFacade::s_settings.m_preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEngines, factoryMethodDeactivate_WithQueryCommChanneldReturningDiaFailed )
{
   MockEngineManager::s_settings.m_preventSingletonCreation = false;
   MockEngineManager::s_settings.m_useMockSingleton         = true;

   MockEngineManager* mockEngineManager_p = (MockEngineManager*) getInstanceOfEngineManager();

   EXPECT_CALL( *mockEngineManager_p, queryEngineUdsServer( _, _ ) ).WillOnce( Invoke( this, &UTCorePluginEngines::fakeQueryEngineUdsServer ) );
   EXPECT_CALL( *m_commChannelMgrObj_p, queryCommChannel( _, An<udd::CommChannel**>() ) ).Times( 1 ).WillOnce( Return( DIA_FAILED ) );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );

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

   // generate a context to get the ctxtId
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->createContext( "testContext", loadFunction, removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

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
   udd::MockDriverFacade::s_settings.m_preventSingletonCreation = true;

   EXPECT_CALL( *m_commChannelMgrObj_p, queryCommChannel( _, An<udd::CommChannel**>() ) ).Times( 0 );
   EXPECT_CALL( *m_testChannelObj_p, connect( _, _, _, _ ) ).Times( 0 );

   // preparation with ContextManager
   ukernel::ContextManager* contextManagerObject_p { ukernel::getInstanceOfContextManager() };

   ASSERT_NE( nullptr, contextManagerObject_p );
   ASSERT_EQ( DIA_SUCCESS, contextManagerObject_p->setup() );

   // generate a context to get the ctxtId
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->createContext( "testContext", loadFunction, removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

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

   udd::MockDriverFacade::s_settings.m_preventSingletonCreation = false;
}

/// Description:
///    Call activate on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTCorePluginEngines, activate_callback )
{
   MockEngineManager::s_settings.m_preventSingletonCreation = false;
   MockEngineManager::s_settings.m_useMockSingleton         = true;

   MockEngineManager* mockEngineManager_p = (MockEngineManager*) getInstanceOfEngineManager();

   EXPECT_CALL( *mockEngineManager_p, queryEngineUdsServer( _, _ ) ).WillRepeatedly( Invoke( this, &UTCorePluginEngines::fakeQueryEngineUdsServer ) );
   EXPECT_CALL( *m_commChannelMgrObj_p, queryCommChannel( _, An<udd::CommChannel**>() ) ).WillOnce( Invoke( this, &UTCorePluginEngines::fakeQueryCommChannel ) );

   // check callback registered using connect() at fakeConnect()
   EXPECT_CALL( *m_testChannelObj_p, connect( _, An<udd::udd_IDriver::CbFuncStartOfReception>(), An<udd::udd_IDriver::CbFuncRx>(), An<udd::udd_IDriver::CbFuncNotification>() ) ).WillRepeatedly( Invoke( this, &UTCorePluginEngines::fakeConnect ) );

   // preparation with ContextManager
   ukernel::ContextManager* contextManagerObject_p { ukernel::getInstanceOfContextManager() };

   ASSERT_NE( nullptr, contextManagerObject_p );
   ASSERT_EQ( DIA_SUCCESS, contextManagerObject_p->setup() );

   // generate a context to get the ctxtId
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->createContext( "testContext", loadFunction, removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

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
   MockEngineManager::s_settings.m_preventSingletonCreation = false;
   MockEngineManager::s_settings.m_useMockSingleton         = true;

   MockEngineManager* mockEngineManager_p = (MockEngineManager*) getInstanceOfEngineManager();

   EXPECT_CALL( *mockEngineManager_p, queryEngineUdsServer( _, _ ) ).WillOnce( Invoke( this, &UTCorePluginEngines::fakeQueryEngineUdsServer ) );
   EXPECT_CALL( *m_commChannelMgrObj_p, queryCommChannel( _, An<udd::CommChannel**>() ) ).WillOnce( Return( DIA_FAILED ) );

   // preparation with ContextManager
   ukernel::ContextManager* contextManagerObject_p { ukernel::getInstanceOfContextManager() };

   ASSERT_NE( nullptr, contextManagerObject_p );
   ASSERT_EQ( DIA_SUCCESS, contextManagerObject_p->setup() );

   // generate a context to get the ctxtId
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, contextManagerObject_p->createContext( "testContext", loadFunction, removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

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
