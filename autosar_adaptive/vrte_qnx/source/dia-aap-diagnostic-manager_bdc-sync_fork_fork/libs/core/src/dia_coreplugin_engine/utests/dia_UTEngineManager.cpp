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
// C++ standard library headers
#include <memory>

// 3rd library headers
#include <gtest/gtest.h>


// project headers
#include <dia_MockEngineManager.h>
#include <dia_MockEngine.h>
#include <dia_MockThreadMonitor.h>
#include <dia_MockEngineClientConfiguration.h>
#include <dia_MockEngineServerConfiguration.h>
#include <dia_EngineClient.h>
#include <dia_MockEngineServer.h>
#include <dia_MockEngineUds.h>

#include <dia_Functor.h>
#include <dia_DiagSession.h>

#include <dia_ConfigurationManager.h>
#include <dia_utilities.h>

using namespace ::testing;


namespace dia {

namespace engine {

// ----------------------------------------------------------------------------

class testEventHandler
   : public ukernel::EventHandler
{
public:
   testEventHandler( std::string const f_Name )
      : EventHandler( std::move( f_Name ) )
   {
   }

   tDiaResult handleEvent( std::shared_ptr<ukernel::Event> /*f_pEvent*/ ) override
   {
      DIA_TR_SCOPE();
      m_handleEventWasCalled = true;

      return DIA_SUCCESS;
   }

   bool get_handleEventWasCalled() const
   {
      return m_handleEventWasCalled;
   }

private:
   bool m_handleEventWasCalled { false };
};

class UTEngineManager
   : public ::testing::Test
{
public:

   void acceptEvent( std::string f_stringValue )
   {
      DIA_TR_SCOPE();
      DIA_TR_INF( f_stringValue.c_str() );
      m_acceptEventWasCalled = true;
   }

   void handleFunctor()
   {
      DIA_TR_SCOPE();
      m_handleFunctorWasCalled = true;
   }

   bool get_acceptEventWasCalled() const
   {
      return m_acceptEventWasCalled;
   }

   bool get_handleFunctorWasCalled() const
   {
      return m_handleFunctorWasCalled;
   }

protected:
   void SetUp() override;
   void TearDown() override;

   EngineManager*              m_pTestObj { nullptr };
   ukernel::MockThreadMonitor* m_pThreadMonitor { nullptr };

private:
   bool m_acceptEventWasCalled { false };
   bool m_handleFunctorWasCalled { false };
   bool m_threadMonitor_useMockSingleton_org { false };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTEngineManager::SetUp()
{
   // init mocks
   m_threadMonitor_useMockSingleton_org         = ukernel::MockThreadMonitor::useMockSingleton;
   ukernel::MockThreadMonitor::useMockSingleton = true;

   MockEngineManager::s_settings.storeAndSet( false );

   const std::string           name( "EngineManager_Thread" );
   ukernel::MockThreadMonitor* m_pThreadMonitor = ukernel::MockThreadMonitor::getInstance();

   ASSERT_NE( nullptr, m_pThreadMonitor );
   EXPECT_CALL( *m_pThreadMonitor, registerThread( name ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   m_pTestObj = getInstanceOfEngineManager();

   ASSERT_NE( nullptr, m_pTestObj );

   m_acceptEventWasCalled   = false;
   m_handleFunctorWasCalled = false;
   m_pThreadMonitor->deleteInstance();
   m_pThreadMonitor = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTEngineManager::TearDown()
{
   m_pTestObj = nullptr;
   releaseInstanceOfEngineManager();

   // cleanup mocks
   ukernel::MockThreadMonitor::useMockSingleton = m_threadMonitor_useMockSingleton_org;
   MockEngineManager::s_settings.restore();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call setup and shutdown on Engine Manager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTEngineManager, setup_shutdown )
{
   // mock registerThread
   ukernel::MockThreadMonitor* pThreadMonitor { ukernel::MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->setup() );
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );

   // make sure ActiveObject::vThreadEntrypoint() completed before instance is deleted
   ukernel::utils::sleep_ms( 10U );

   // cleanup
   pThreadMonitor->deleteInstance();
   pThreadMonitor = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setup and shutdown on Engine Manager with ConfigItem available.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTEngineManager, setup_shutdown_withConfigEntry )
{
   // mock registerThread
   ukernel::MockThreadMonitor* pThreadMonitor { ukernel::MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   // add Configuration entries
   std::string const configName { "ROOT_Config" };
   auto              configuration { std::make_unique<ukernel::Configuration>( configName ) };

   auto configItem_Uds { std::make_unique<ukernel::ConfigurationItem>( "UDS" ) };
   auto configItem_UdsEngine { std::make_unique<ukernel::ConfigurationItem>( "Engine" ) };
   auto configItem_UdsEngineThread { std::make_unique<ukernel::ConfigurationItem>( "Thread" ) };

   configItem_UdsEngineThread->setAttributeByID( "Priority", 0 );
   configItem_UdsEngineThread->setAttributeByID( "Scheduler", SCHED_OTHER );

   configItem_UdsEngine->addChild( configItem_UdsEngineThread );
   configItem_Uds->addChild( configItem_UdsEngine );

   configuration->addConfigItem( configItem_Uds );

   auto pConfigMgr = ukernel::getInstanceOfConfigurationManager();

   pConfigMgr->addConfiguration( "TestConfig", std::move( configuration ) );


   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->setup() );
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );

   // make sure ActiveObject::vThreadEntrypoint() completed before instance is deleted
   ukernel::utils::sleep_ms( 10U );

   // cleanup
   pThreadMonitor->deleteInstance();
   pThreadMonitor = nullptr;

   ukernel::releaseInstanceOfConfigurationManager();
}

// ----------------------------------------------------------------------------

/// Description:
///    post event with only a name
///
/// Expected result:
///    post event returns DIA_SUCCESS
TEST_F( UTEngineManager, postEvent_string )
{
   // mock registerThread
   ukernel::MockThreadMonitor* pThreadMonitor { ukernel::MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->setup() );

   // send event to EngineManager
   auto myEvent = std::make_shared<ukernel::Event>( "EV_TEST" );

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->postEvent( myEvent ) );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );

   // make sure ActiveObject::vThreadEntrypoint() completed before instance is deleted
   ukernel::utils::sleep_ms( 10U );

   // cleanup
   pThreadMonitor->deleteInstance();
   pThreadMonitor = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    post event with callback lambda function
///
/// Expected result:
///    lambda function was called (acceptEvent())
TEST_F( UTEngineManager, postEvent_CbFuncEvent )
{
   // mock registerThread
   ukernel::MockThreadMonitor* pThreadMonitor { ukernel::MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->setup() );

   // send event to EngineManager
   auto myEvent = std::make_shared<ukernel::Event>(
      std::string( "EV_CBFUNC_TEST" ),
      [this]()
         {
            this->acceptEvent( "Callback_Test" );
         }
      );

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->postEvent( myEvent ) );

   uint32_t counter { 500U }; // polling for call of acceptEvent for max 5s

   while( ( counter > 0 ) && !get_acceptEventWasCalled() )
   {
      ukernel::utils::sleep_ms( 10U );
      --counter;
   }
   EXPECT_TRUE( get_acceptEventWasCalled() );


   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );

   // make sure ActiveObject::vThreadEntrypoint() completed before instance is deleted
   ukernel::utils::sleep_ms( 10U );

   // cleanup
   pThreadMonitor->deleteInstance();
   pThreadMonitor = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    post event with callback functor
///
/// Expected result:
///    functor function was called
TEST_F( UTEngineManager, postEvent_Functor )
{
   // mock registerThread
   ukernel::MockThreadMonitor* pThreadMonitor { ukernel::MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->setup() );

   std::shared_ptr<ukernel::Functor> spFunctor = std::make_shared<ukernel::FunctorNoArgsNoReturnValue<UTEngineManager>>( this, &UTEngineManager::handleFunctor );
   auto                              myEvent   = std::make_shared<ukernel::Event>( "EV_TEST", spFunctor );

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->postEvent( myEvent ) );

   uint32_t counter { 500U }; // polling for call of acceptEvent for max 5s

   while( ( counter > 0 ) && !get_handleFunctorWasCalled() )
   {
      ukernel::utils::sleep_ms( 10U );
      --counter;
   }
   EXPECT_TRUE( get_handleFunctorWasCalled() );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );

   // make sure ActiveObject::vThreadEntrypoint() completed before instance is deleted
   ukernel::utils::sleep_ms( 10U );

   // cleanup
   pThreadMonitor->deleteInstance();
   pThreadMonitor = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    post event with EventHandler
///
/// Expected result:
///    handleEvent of EventHandler was called
TEST_F( UTEngineManager, postEvent_EventHandler )
{
   // mock registerThread
   ukernel::MockThreadMonitor* pThreadMonitor { ukernel::MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->setup() );

   testEventHandler* pHandler = new testEventHandler( "testEventHandler" );

   ASSERT_NE( nullptr, pHandler );
   auto myEvent = std::make_shared<ukernel::Event>( "EV_TEST", pHandler );

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->postEvent( myEvent ) );

   uint32_t counter { 500U }; // polling for call of acceptEvent for max 5s

   while( ( counter > 0 ) && !pHandler->get_handleEventWasCalled() )
   {
      ukernel::utils::sleep_ms( 10U );
      --counter;
   }
   EXPECT_TRUE( pHandler->get_handleEventWasCalled() );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );

   // make sure ActiveObject::vThreadEntrypoint() completed before instance is deleted
   ukernel::utils::sleep_ms( 10U );

   // cleanup
   delete pHandler;
   pThreadMonitor->deleteInstance();
   pHandler       = nullptr;
   pThreadMonitor = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, postEvent_tclEvent_enEvIdUnknown )
{
   // mock registerThread
   ukernel::MockThreadMonitor* pThreadMonitor { ukernel::MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->setup() );

   auto myEvent = std::make_shared<dia::ukernel::Event>();

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->postEvent( myEvent ) );
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );

   // make sure ActiveObject::vThreadEntrypoint() completed before instance is deleted
   ukernel::utils::sleep_ms( 10U );

   // cleanup
   pThreadMonitor->deleteInstance();
   pThreadMonitor = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, postEvent_tclEventIntMsgRxGeneric_Functor )
{
   // mock registerThread
   ukernel::MockThreadMonitor* pThreadMonitor { ukernel::MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->setup() );

   // create functor as raw pointer
   auto pFunctor { std::make_shared<ukernel::FunctorNoArgsNoReturnValue<UTEngineManager>>( this, &UTEngineManager::handleFunctor ) };

   // test functor
   auto myEvent { std::make_shared<ukernel::EventIntMsgRxGeneric>( pFunctor ) };

   // post event
   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->postEvent( myEvent ) );

   // check if functor was called
   uint32_t counter { 500U }; // polling for call of acceptEvent for max 5s

   while( ( counter > 0 ) && !get_handleFunctorWasCalled() )
   {
      ukernel::utils::sleep_ms( 10U );
      --counter;
   }
   EXPECT_TRUE( get_handleFunctorWasCalled() );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );

   // make sure ActiveObject::vThreadEntrypoint() completed before instance is deleted
   ukernel::utils::sleep_ms( 10U );

   // cleanup
   pThreadMonitor->deleteInstance();
   pThreadMonitor = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, postEvent_tclEventIntMsgRxGeneric_CbFuncEvent )
{
   // mock registerThread
   ukernel::MockThreadMonitor* pThreadMonitor { ukernel::MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->setup() );


   // send event to EngineManager with CallbackFunction
   auto myEvent = std::make_shared<ukernel::EventIntMsgRxGeneric>(
      [this]()
         {
            this->acceptEvent( "Callback_Test" );
         }
      );

   // post event
   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->postEvent( myEvent ) );

   // check if CallbackFunction was called
   uint32_t counter { 500U }; // polling for call of acceptEvent for max 5s

   while( ( counter > 0 ) && !get_acceptEventWasCalled() )
   {
      ukernel::utils::sleep_ms( 10U );
      --counter;
   }
   EXPECT_TRUE( get_acceptEventWasCalled() );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );

   // make sure ActiveObject::vThreadEntrypoint() completed before instance is deleted
   ukernel::utils::sleep_ms( 10U );

   // cleanup
   pThreadMonitor->deleteInstance();
   pThreadMonitor = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    post and remove event from the queue
///
/// Expected result:
///    post and remove event returns DIA_SUCCESS
TEST_F( UTEngineManager, postAndRemoveEvent )
{
   // mock registerThread
   ukernel::MockThreadMonitor* threadMonitor_p { ukernel::MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, threadMonitor_p );
   EXPECT_CALL( *threadMonitor_p, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->setup() );

   auto myEvent = std::make_shared<ukernel::Event>( "EV_TEST" );

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->postEvent( myEvent ) );
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->postEvent( 0U, myEvent ) );
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->postEvent( 0x100U, myEvent ) );

   // The result of removeAllEventsFromQueue wil be ignored here because dependent from the current runtime situation at this point
   // it could be that all events of the queue are already processed or that some elements are left over in the queue.
   // Hence the result could be DIA_SUCCESS or DIA_E_NOT_FOUND.
   (void) m_pTestObj->removeAllEventsFromQueue( 0x100U );

   // The 2nd call of removeAllEventsFromQueue() must alwayas return DIA_E_NOT_FOUND because the queue must be empty now.
   ASSERT_EQ( DIA_E_NOT_FOUND, m_pTestObj->removeAllEventsFromQueue( 0x100U ) );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );

   // make sure ActiveObject::vThreadEntrypoint() completed before instance is deleted
   ukernel::utils::sleep_ms( 10U );

   // cleanup
   threadMonitor_p->deleteInstance();
   threadMonitor_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call adding Engine on Engine Manager twice.
///
/// Expected result:
///    DIA_SUCCESS and DIA_FAILED
TEST_F( UTEngineManager, addEngine_twice )
{
   MockEngine l_Engine;

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->addEngine( l_Engine ) );
   ASSERT_EQ( DIA_FAILED, m_pTestObj->addEngine( l_Engine ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call adding Engine on Engine Manager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTEngineManager, addEngine )
{
   MockEngine l_Engine;

   EXPECT_CALL( l_Engine, setup() ).WillOnce( Return( DIA_SUCCESS ) );

   // mock registerThread
   ukernel::MockThreadMonitor* pThreadMonitor { ukernel::MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->addEngine( l_Engine ) );
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->setup() );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );

   // make sure ActiveObject::vThreadEntrypoint() completed before instance is deleted
   ukernel::utils::sleep_ms( 10U );

   // cleanup
   pThreadMonitor->deleteInstance();
   pThreadMonitor = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call adding Engine (will fail on setup) on Engine Manager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTEngineManager, addEngine_failOnSetup )
{
   MockEngine l_Engine;

   EXPECT_CALL( l_Engine, setup() ).WillOnce( Return( DIA_FAILED ) );

   // mock registerThread
   ukernel::MockThreadMonitor* pThreadMonitor { ukernel::MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->addEngine( l_Engine ) );
   ASSERT_EQ( DIA_FAILED, m_pTestObj->setup() );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );

   // make sure ActiveObject::vThreadEntrypoint() completed before instance is deleted
   ukernel::utils::sleep_ms( 10U );

   // cleanup
   pThreadMonitor->deleteInstance();
   pThreadMonitor = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call adding Engine on Engine Manager twice.
///
/// Expected result:
///    DIA_SUCCESS and DIA_FAILED
TEST_F( UTEngineManager, addAndRemoveEngine )
{
   MockEngine l_Engine;

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->addEngine( l_Engine ) );
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->removeEngine( l_Engine ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call query Engine on Engine Manager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTEngineManager, queryEngine )
{
   dia_MockEngineConfiguration l_EngineConfiguration;
   Engine                      l_Engine( "TEST", l_EngineConfiguration );

   Engine* l_EngineQuery { nullptr };

   UID const l_uid = ukernel::getHashCodeFromString( l_Engine.getName() );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->addEngine( l_Engine ) );
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->queryEngine( l_Engine.getName(), &l_EngineQuery ) );
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->queryEngine( l_uid, &l_EngineQuery ) );

   UID const tmpUID1 = l_Engine.getUID();
   UID const tmpUID2 = l_EngineQuery->getUID();

   ASSERT_EQ( tmpUID1, tmpUID2 );
   ASSERT_STREQ( l_Engine.getName(), l_EngineQuery->getName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call query EngineServer on Engine Manager.
///
/// Expected result:
///    DIA_FAILED
TEST_F( UTEngineManager, queryEngineServer_Empty )
{
   EngineServer* l_EngineQuery { nullptr };

   ASSERT_EQ( DIA_FAILED, m_pTestObj->queryEngineServer( 0U, &l_EngineQuery ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call query EngineServer on Engine Manager.
///
/// Expected result:
///    DIA_FAILED
TEST_F( UTEngineManager, queryEngineServer )
{
   MockEngine    l_Engine;
   EngineServer* l_EngineQuery { nullptr };

   EXPECT_CALL( l_Engine, getName() ).WillOnce( Return( "TEST" ) );

   UID const l_uid = ukernel::getHashCodeFromString( l_Engine.getName() );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->addEngine( l_Engine ) );

   ASSERT_EQ( DIA_FAILED, m_pTestObj->queryEngineServer( l_uid, &l_EngineQuery ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call query EngineUdsServer on Engine Manager.
///
/// Expected result:
///    DIA_FAILED
TEST_F( UTEngineManager, queryEngineUdsServer_Empty )
{
   EngineUds* engineUdsServerQuery { nullptr };

   ASSERT_EQ( DIA_FAILED, m_pTestObj->queryEngineUdsServer( 0U, &engineUdsServerQuery ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call query EngineUdsServer on Engine Manager.
///
/// Expected result:
///    DIA_FAILED
TEST_F( UTEngineManager, queryEngineUdsServer )
{
   MockEngine mockEngine;
   EngineUds* engineUdsServerQuery { nullptr };

   EXPECT_CALL( mockEngine, getName() ).WillOnce( Return( "TEST" ) );

   UID const uid = ukernel::getHashCodeFromString( mockEngine.getName() );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->addEngine( mockEngine ) );

   ASSERT_EQ( DIA_FAILED, m_pTestObj->queryEngineUdsServer( uid, &engineUdsServerQuery ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that addEngine fails when two engines with same uid are added.
///
/// Expected result:
///    Return DIA_E_UID_COLLISION
TEST_F( UTEngineManager, addEngineSameUid )
{
   dia_MockEngineConfiguration l_EngineConfiguration;
   Engine                      l_Engine( "TEST", l_EngineConfiguration );
   Engine                      l_Engine2( "TERu", l_EngineConfiguration ); // same hashcode as l_Engine

   UID const l_uid = ukernel::getHashCodeFromString( l_Engine.getName() );

   DIA_TR_INF( "first uid : %d", l_uid );
   DIA_TR_INF( "first engine : %s", l_Engine.getName() );
   UID const l_uid2 = ukernel::getHashCodeFromString( l_Engine2.getName() );

   DIA_TR_INF( "second uid : %d", l_uid2 );
   DIA_TR_INF( "second engine : %s", l_Engine2.getName() );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->addEngine( l_Engine ) );
   ASSERT_EQ( DIA_E_UID_COLLISION, m_pTestObj->addEngine( l_Engine2 ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that removeEngine fails when engine wasn't added before.
///
/// Expected result:
///    Return DIA_E_NOT_FOUND
TEST_F( UTEngineManager, removeEngineFail )
{
   MockEngine l_Engine;

   ASSERT_EQ( DIA_E_NOT_FOUND, m_pTestObj->removeEngine( l_Engine ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that qureyEngine fails when ppEngine is a nullptr.
///
/// Expected result:
///    Return DIA_E_INVALID_POINTER
TEST_F( UTEngineManager, queryEngineNullptr )
{
   Engine** l_EngineQuery { nullptr };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_pTestObj->queryEngine( 0x00U, l_EngineQuery ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that queryEngineClient fails when uid is invalid.
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTEngineManager, queryEngineClientUidInvalid )
{
   EngineClient** l_EngineController { nullptr };

   ASSERT_EQ( DIA_FAILED, m_pTestObj->queryEngineClient( 0x00U, l_EngineController ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, queryEngineClient_ValidClient )
{
   std::string                   configName { "MyConfigName" };
   MockEngineClientConfiguration clientConfig( configName );

   std::string   clientName { "MyClientName" };
   EngineClient* engineClient_p { new EngineClient( clientName, clientConfig ) };

   EXPECT_TRUE( engineClient_p->isClient() );

   m_pTestObj->addEngine( *engineClient_p );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->queryEngineClient( engineClient_p->getUID(), &engineClient_p ) );

   delete engineClient_p;
   engineClient_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, queryEngineUdsServer_ValidServer )
{
   EngineUds* mockEngineUds_p { static_cast<dia_MockEngineUds*>( UTgetInstanceOfEngineUDS() ) };

   ASSERT_NE( nullptr, mockEngineUds_p );

   EXPECT_TRUE( mockEngineUds_p->isServer() );

   m_pTestObj->addEngine( *mockEngineUds_p );

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->queryEngineUdsServer( mockEngineUds_p->getUID(), &mockEngineUds_p ) );

   UTreleaseInstanceOfEngineUDS();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, queryEngineUdsServer_InvalidServer )
{
   EngineUds* mockEngineUds_p { static_cast<dia_MockEngineUds*>( UTgetInstanceOfEngineUDS() ) };

   ASSERT_NE( nullptr, mockEngineUds_p );

   EXPECT_TRUE( mockEngineUds_p->isServer() );

   m_pTestObj->addEngine( *mockEngineUds_p );

   ASSERT_EQ( DIA_FAILED, m_pTestObj->queryEngineUdsServer( mockEngineUds_p->getUID(), nullptr ) );

   UTreleaseInstanceOfEngineUDS();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, queryEngineServer_ValidServer )
{
   MockEngineServerConfiguration serverConfig;

   std::string serverName { "MyServerName" };
   auto        engineServer_p { new dia_MockEngineServer( serverName.c_str(), serverConfig ) };

   EXPECT_TRUE( engineServer_p->isServer() );

   m_pTestObj->addEngine( *engineServer_p );
   EngineServer* engineServer1_p { engineServer_p };

   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->queryEngineServer( engineServer_p->getUID(), &engineServer1_p ) );

   delete engineServer_p;
   engineServer_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, queryEngineServer_InvalidServer )
{
   EngineUds* mockEngineUds_p { static_cast<dia_MockEngineUds*>( UTgetInstanceOfEngineUDS() ) };

   ASSERT_NE( nullptr, mockEngineUds_p );

   EXPECT_TRUE( mockEngineUds_p->isServer() );

   m_pTestObj->addEngine( *mockEngineUds_p );

   ASSERT_EQ( DIA_FAILED, m_pTestObj->queryEngineServer( mockEngineUds_p->getUID(), nullptr ) );

   UTreleaseInstanceOfEngineUDS();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, initiateThreadShutdown_DIA_E_INVALID_POINTER )
{
   MockEngineManager::s_settings.m_useMockSingleton = true;
   MockEngineManager* pTestObj { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_EQ( DIA_E_INVALID_POINTER, pTestObj->initiateThreadShutdown() );

   releaseInstanceOfEngineManager();
   MockEngineManager::s_settings.m_useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, initiateThreadShutdown_PostMessageFailed_temporary )
{
   MockEngineManager::s_settings.m_useMockSingleton = true;
   MockEngineManager* pTestObj { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, pTestObj );

   pTestObj->mock_createMessageQueue();

   EXPECT_CALL( *pTestObj, postEvent( An<std::shared_ptr<ukernel::Event>>() ) )
   .WillOnce( Return( DIA_FAILED ) )
   .WillOnce( Return( DIA_FAILED ) )
   .WillOnce( Return( DIA_FAILED ) )
   .WillOnce( Return( DIA_FAILED ) )
   .WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_EQ( DIA_SUCCESS, pTestObj->initiateThreadShutdown() );

   releaseInstanceOfEngineManager();
   MockEngineManager::s_settings.m_useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, shutdown_initiateThreadShutdown_PostMessageFailed_completely )
{
   MockEngineManager::s_settings.m_useMockSingleton = true;
   MockEngineManager* pTestObj { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, pTestObj );

   pTestObj->mock_createMessageQueue();

   EXPECT_CALL( *pTestObj, postEvent( An<std::shared_ptr<ukernel::Event>>() ) )
   .WillRepeatedly( Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_FAILED, pTestObj->EngineManager::shutdown() );

   releaseInstanceOfEngineManager();
   MockEngineManager::s_settings.m_useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, postEvent_MessageQueueNearlyFull )
{
   MockEngineManager::s_settings.m_useMockSingleton = false;
   MockEngineManager* pTestObj { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, pTestObj );

   pTestObj->mock_createMessageQueue();

   // calculate 90% from max size ( postEvent() will give out an error message if the queue size exceeds 80%)
   uint32_t const maxSize = ( pTestObj->getMessageQueueMaxSize() * 90U ) / 100U;

   for( uint32_t cnt { 0U }; cnt < maxSize; ++cnt )
   {
      auto event { std::make_shared<ukernel::Event>( std::string( "EV_TEST_EVENT" ) ) };
      pTestObj->EngineManager::postEvent( event );
   }

   releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, setup_Error_MessageQueueAlreadyExist )
{
   MockEngineManager::s_settings.m_useMockSingleton = true;
   MockEngineManager* pTestObj { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, pTestObj );

   pTestObj->mock_createMessageQueue();
   EXPECT_EQ( DIA_FAILED, pTestObj->EngineManager::setup() );

   releaseInstanceOfEngineManager();
   MockEngineManager::s_settings.m_useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, vThreadEntrypointObject_Error_mpMsgQueue_is_nullptr )
{
   MockEngineManager::s_settings.m_useMockSingleton = true;
   MockEngineManager* pTestObj { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, pTestObj );

   pTestObj->EngineManager::vThreadEntrypointObject();

   releaseInstanceOfEngineManager();
   MockEngineManager::s_settings.m_useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, vThreadEntrypointObject_Error_Event_is_nullptr )
{
   MockEngineManager::s_settings.m_useMockSingleton = true;
   MockEngineManager* pTestObj { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, pTestObj );

   pTestObj->mock_createMessageQueue();
   pTestObj->mock_postNullptrEvent();
   pTestObj->EngineManager::vThreadEntrypointObject();

   releaseInstanceOfEngineManager();
   MockEngineManager::s_settings.m_useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEngineManager, postEvent_Event_is_nullptr )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_pTestObj->postEvent( 0U, nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
