/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_MockDemEngineManager.h"
#include "dia_MockDemEngine.h"
#include "dia_MockThreadMonitor.h"
#include "dia_EngineDefs.h" // to get access to DIA_UID_ENGINE_CUSTOMER_UDS

// 3rd library headers
#include <gtest/gtest.h>

// C++ standard library headers
#include <memory>


using namespace ::testing;

namespace dia {

namespace dem {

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

class UTDemEngineManager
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

   DemEngineManager*           m_demEngineManager_p { nullptr };
   ukernel::MockThreadMonitor* m_threadMonitor_p { nullptr };

private:
   bool m_acceptEventWasCalled { false };
   bool m_handleFunctorWasCalled { false };
};

class DemEngineManagerWrapper
   : public DemEngineManager
{
public:
   DemEngineManagerWrapper()
   {
   }

   ~DemEngineManagerWrapper()
   {
   }

   tDiaResult addDemEngine( UID f_id, DemEngine* engine_p )
   {
      auto it = m_demEngineRep.find( f_id );

      if( it == m_demEngineRep.end() )
      {
         DIA_TR_INF( "### ADDING DemEngine For Testing Through Wrapper Class" );
         m_demEngineRep[f_id] = engine_p;

         return DIA_SUCCESS;
      }
      else
      {
         return DIA_E_UID_COLLISION;
      }
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemEngineManager::SetUp()
{
   ukernel::MockThreadMonitor::useMockSingleton = true;
   MockDemEngineManager::useMockSingleton       = false;    // use the real DemEngineManager for this test

   const std::string           name( "EngineManager_Thread" );
   ukernel::MockThreadMonitor* m_threadMonitor_p { ukernel::MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, m_threadMonitor_p );
   EXPECT_CALL( *m_threadMonitor_p, registerThread( name ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   m_demEngineManager_p = UTgetInstanceOfDemEngineManager();

   ASSERT_NE( nullptr, m_demEngineManager_p );

   m_threadMonitor_p->deleteInstance();
   m_threadMonitor_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemEngineManager::TearDown()
{
   m_demEngineManager_p = nullptr;
   UTreleaseInstanceOfDemEngineManager();

   ukernel::MockThreadMonitor::useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call setup and shutdown on DemEngine Manager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngineManager, setup_shutdown )
{
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->setup() );
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->shutdown() );
}

// ----------------------------------------------------------------------------

/// Description:
///    post event with only a name
///
/// Expected result:
///    post event returns DIA_SUCCESS
TEST_F( UTDemEngineManager, postEvent_string )
{
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->setup() );
   // send event to DemEngineManager
   auto myEvent = std::make_shared<ukernel::Event>( "EV_TEST" );

   EXPECT_EQ( DIA_SUCCESS, m_demEngineManager_p->postEvent( myEvent ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    post event with callback lambda function
///
/// Expected result:
///    lambda function was called (acceptEvent())
TEST_F( UTDemEngineManager, postEvent_CbFuncEvent )
{
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->setup() );
   // send event to DemEngineManager
   auto myEvent = std::make_shared<ukernel::Event>(
      std::string( "EV_CBFUNC_TEST" ),
      [this]()
         {
            this->acceptEvent( "Callback_Test" );
         }
      );

   EXPECT_EQ( DIA_SUCCESS, m_demEngineManager_p->postEvent( myEvent ) );

   uint32_t counter { 500U }; // polling for call of acceptEvent for max 5s

   while( ( counter > 0U ) && !get_acceptEventWasCalled() )
   {
      usleep( 10 * 1000 );
      --counter;
   }
   EXPECT_TRUE( get_acceptEventWasCalled() );

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    post event with callback functor
///
/// Expected result:
///    functor function was called
TEST_F( UTDemEngineManager, postEvent_Functor )
{
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->setup() );

   std::shared_ptr<ukernel::Functor> functor_sp { std::make_shared<ukernel::FunctorNoArgsNoReturnValue<UTDemEngineManager>>( this, &UTDemEngineManager::handleFunctor ) };
   auto                              myEvent = std::make_shared<ukernel::Event>( "EV_TEST", functor_sp );

   EXPECT_EQ( DIA_SUCCESS, m_demEngineManager_p->postEvent( myEvent ) );

   uint32_t counter { 500U }; // polling for call of acceptEvent for max 5s

   while( ( counter > 0U ) && !get_handleFunctorWasCalled() )
   {
      usleep( 10 * 1000 );
      --counter;
   }
   EXPECT_TRUE( get_handleFunctorWasCalled() );

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    post event with EventHandler
///
/// Expected result:
///    handleEvent of EventHandler was called
TEST_F( UTDemEngineManager, postEvent_EventHandler )
{
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->setup() );

   testEventHandler* handler_p { new testEventHandler( "testEventHandler" ) };

   ASSERT_NE( nullptr, handler_p );
   auto myEvent = std::make_shared<ukernel::Event>( "EV_TEST", handler_p );

   EXPECT_EQ( DIA_SUCCESS, m_demEngineManager_p->postEvent( myEvent ) );

   uint32_t counter { 500U }; // polling for call of acceptEvent for max 5s

   while( ( counter > 0U ) && !handler_p->get_handleEventWasCalled() )
   {
      usleep( 10 * 1000 );
      --counter;
   }
   EXPECT_TRUE( handler_p->get_handleEventWasCalled() );

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->shutdown() );

   // cleanup
   delete handler_p;
   handler_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEngineManager, postEvent_tclEvent_enEvIdUnknown )
{
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->setup() );

   auto myEvent = std::make_shared<dia::ukernel::Event>();

   EXPECT_EQ( DIA_SUCCESS, m_demEngineManager_p->postEvent( myEvent ) );
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEngineManager, postEvent_tclEventIntMsgRxGeneric_Functor )
{
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->setup() );

   // create functor as raw pointer
   auto functor_p = std::make_shared<ukernel::FunctorNoArgsNoReturnValue<UTDemEngineManager>>( this, &UTDemEngineManager::handleFunctor );

   // test functor
   auto myEvent = std::make_shared<ukernel::EventIntMsgRxGeneric>( functor_p );

   // post event
   EXPECT_EQ( DIA_SUCCESS, m_demEngineManager_p->postEvent( myEvent ) );

   // check if functor was called
   uint32_t counter { 500U }; // polling for call of acceptEvent for max 5s

   while( ( counter > 0U ) && !get_handleFunctorWasCalled() )
   {
      usleep( 10 * 1000 );
      --counter;
   }
   EXPECT_TRUE( get_handleFunctorWasCalled() );

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEngineManager, postEvent_tclEventIntMsgRxGeneric_CbFuncEvent )
{
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->setup() );


   // send event to DemEngineManager with CallbackFunction
   auto myEvent = std::make_shared<ukernel::EventIntMsgRxGeneric>(
      [this]()
         {
            this->acceptEvent( "Callback_Test" );
         }
      );

   // post event
   EXPECT_EQ( DIA_SUCCESS, m_demEngineManager_p->postEvent( myEvent ) );

   // check if CallbackFunction was called
   uint32_t counter { 500U }; // polling for call of acceptEvent for max 5s

   while( ( counter > 0U ) && !get_acceptEventWasCalled() )
   {
      usleep( 10 * 1000 );
      --counter;
   }
   EXPECT_TRUE( get_acceptEventWasCalled() );

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call adding DemEngine on DemEngine Manager twice.
///
/// Expected result:
///    DIA_SUCCESS and DIA_FAILED
TEST_F( UTDemEngineManager, addEngine_twice )
{
   MockDemEngine demEngine( "MockDemEngine", nullptr );
   UID           uid{ 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->addDemEngine( uid, demEngine ) );
   ASSERT_EQ( DIA_FAILED, m_demEngineManager_p->addDemEngine( uid, demEngine ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call adding DemEngine on DemEngine Manager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngineManager, addDemEngine )
{
   MockDemEngine demEngine( "MockDemEngine", nullptr );
   UID           uid { 0U };

   EXPECT_CALL( demEngine, setup() ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->addDemEngine( uid, demEngine ) );
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->setup() );

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call adding DemEngine (will fail on setup) on DemEngine Manager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngineManager, addEngine_failOnSetup )
{
   MockDemEngine demEngine( "MockDemEngine", nullptr );
   UID           uid { 0U };

   EXPECT_CALL( demEngine, setup() ).WillOnce( Return( DIA_FAILED ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->addDemEngine( uid, demEngine ) );
   ASSERT_EQ( DIA_FAILED, m_demEngineManager_p->setup() );

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test addDemEngine and removeDemEngine
///
/// Expected result:
///    DIA_SUCCESS and DIA_SUCCESS
TEST_F( UTDemEngineManager, addAndRemoveEngine )
{
   MockDemEngine demEngine( "MockDemEngine", nullptr );
   UID           uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->addDemEngine( uid, demEngine ) );
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->removeDemEngine( uid, demEngine ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call query DemEngine on DemEngine Manager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngineManager, queryDemEngine )
{
   MockDemEngine demEngine( "MockDemEngine", nullptr );
   UID           uid { 0U };

   DemEngine* demEngineQuery { nullptr };

   ASSERT_EQ( nullptr, demEngineQuery );

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->addDemEngine( uid, demEngine ) );
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->queryDemEngine( uid, &demEngineQuery ) );

   ASSERT_NE( nullptr, demEngineQuery );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that addDemEngine fails when two engines with same uid are added.
///
/// Expected result:
///    Return DIA_E_UID_COLLISION
TEST_F( UTDemEngineManager, addEngineSameUid )
{
   MockDemEngine demEngine( "MockDemEngine1", nullptr );
   MockDemEngine demEngine2( "MockDemEngine2", nullptr );

   UID uid { 0U };

   DIA_TR_INF( "first uid : %d", uid );
   DIA_TR_INF( "first DemEngine : %s", demEngine.getName() );

   DIA_TR_INF( "second uid : %d", uid );
   DIA_TR_INF( "second DemEngine : %s", demEngine2.getName() );

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->addDemEngine( uid, demEngine ) );
   ASSERT_EQ( DIA_E_UID_COLLISION, m_demEngineManager_p->addDemEngine( uid, demEngine2 ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that removeDemEngine fails when DemEngine wasn't added before.
///
/// Expected result:
///    Return DIA_E_NOT_FOUND
TEST_F( UTDemEngineManager, removeEngineFail )
{
   MockDemEngine demEngine( "MockDemEngine", nullptr );
   UID           uid { 0U };

   ASSERT_EQ( DIA_E_NOT_FOUND, m_demEngineManager_p->removeDemEngine( uid, demEngine ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that qureyEngine fails when ppEngine is a nullptr.
///
/// Expected result:
///    Return DIA_E_INVALID_POINTER
TEST_F( UTDemEngineManager, queryEngineNullptr )
{
   DemEngine** engineQuery_pp { nullptr };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_demEngineManager_p->queryDemEngine( 0x00U, engineQuery_pp ) );
}


// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEngineManager, initiateThreadShutdown_DIA_E_INVALID_POINTER )
{
   MockDemEngineManager::useMockSingleton = true;
   MockDemEngineManager* mockdemEngineManager_p { (MockDemEngineManager*) UTgetInstanceOfDemEngineManager() };

   ASSERT_NE( nullptr, mockdemEngineManager_p );

   EXPECT_EQ( DIA_E_INVALID_POINTER, mockdemEngineManager_p->initiateThreadShutdown() );

   UTreleaseInstanceOfDemEngineManager();
   MockDemEngineManager::useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEngineManager, initiateThreadShutdown_PostMessageFailed_temporary )
{
   MockDemEngineManager::useMockSingleton = true;
   MockDemEngineManager* mockdemEngineManager_p { (MockDemEngineManager*) UTgetInstanceOfDemEngineManager() };

   ASSERT_NE( nullptr, mockdemEngineManager_p );

   mockdemEngineManager_p->mock_createMessageQueue();

   EXPECT_CALL( *mockdemEngineManager_p, postEvent( An<std::shared_ptr<ukernel::Event>>() ) )
   .WillOnce( Return( DIA_FAILED ) )
   .WillOnce( Return( DIA_FAILED ) )
   .WillOnce( Return( DIA_FAILED ) )
   .WillOnce( Return( DIA_FAILED ) )
   .WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_EQ( DIA_SUCCESS, mockdemEngineManager_p->initiateThreadShutdown() );

   UTreleaseInstanceOfDemEngineManager();
   MockDemEngineManager::useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEngineManager, shutdown_initiateThreadShutdown_PostMessageFailed_completely )
{
   MockDemEngineManager::useMockSingleton = true;
   MockDemEngineManager* mockdemEngineManager_p { (MockDemEngineManager*) UTgetInstanceOfDemEngineManager() };

   ASSERT_NE( nullptr, mockdemEngineManager_p );

   mockdemEngineManager_p->mock_createMessageQueue();

   EXPECT_CALL( *mockdemEngineManager_p, postEvent( An<std::shared_ptr<ukernel::Event>>() ) )
   .WillRepeatedly( Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_FAILED, mockdemEngineManager_p->DemEngineManager::shutdown() );

   UTreleaseInstanceOfDemEngineManager();
   MockDemEngineManager::useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEngineManager, postEvent_MessageQueueNearlyFull )
{
   MockDemEngineManager::useMockSingleton = true;
   MockDemEngineManager* mockdemEngineManager_p { (MockDemEngineManager*) UTgetInstanceOfDemEngineManager() };

   ASSERT_NE( nullptr, mockdemEngineManager_p );

   mockdemEngineManager_p->mock_createMessageQueue();

   // calculate 90% from max size ( postEvent() will give out an error message if the queue size exceeds 80%)
   uint32_t const maxSize { ( mockdemEngineManager_p->getMessageQueueMaxSize() * 90U ) / 100U };

   for( uint32_t cnt { 0U }; cnt < maxSize; ++cnt )
   {
      auto event_sp = std::make_shared<ukernel::Event>( std::string( "EV_TEST_EVENT" ) );
      mockdemEngineManager_p->DemEngineManager::postEvent( event_sp );
   }

   UTreleaseInstanceOfDemEngineManager();
   MockDemEngineManager::useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEngineManager, setup_Error_MessageQueueAlreadyExist )
{
   MockDemEngineManager::useMockSingleton = true;
   MockDemEngineManager* mockdemEngineManager_p { (MockDemEngineManager*) UTgetInstanceOfDemEngineManager() };

   ASSERT_NE( nullptr, mockdemEngineManager_p );

   mockdemEngineManager_p->mock_createMessageQueue();
   EXPECT_EQ( DIA_FAILED, mockdemEngineManager_p->DemEngineManager::setup() );

   UTreleaseInstanceOfDemEngineManager();
   MockDemEngineManager::useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEngineManager, vThreadEntrypointObject_Error_mpMsgQueue_is_nullptr )
{
   MockDemEngineManager::useMockSingleton = true;
   MockDemEngineManager* mockdemEngineManager_p { (MockDemEngineManager*) UTgetInstanceOfDemEngineManager() };

   ASSERT_NE( nullptr, mockdemEngineManager_p );

   mockdemEngineManager_p->DemEngineManager::vThreadEntrypointObject();

   UTreleaseInstanceOfDemEngineManager();
   MockDemEngineManager::useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEngineManager, vThreadEntrypointObject_Error_Event_is_nullptr )
{
   MockDemEngineManager::useMockSingleton = true;
   MockDemEngineManager* mockdemEngineManager_p { (MockDemEngineManager*) UTgetInstanceOfDemEngineManager() };

   ASSERT_NE( nullptr, mockdemEngineManager_p );

   mockdemEngineManager_p->mock_createMessageQueue();
   mockdemEngineManager_p->mock_postNullptrEvent();
   mockdemEngineManager_p->DemEngineManager::vThreadEntrypointObject();

   UTreleaseInstanceOfDemEngineManager();
   MockDemEngineManager::useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test stop control for DIA_SUCCESS.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngineManager, stopControl_success )
{
   MockDemEngine demEngine( "MockDemEngine", nullptr );

   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->addDemEngine( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, demEngine ) );
   ASSERT_EQ( DIA_SUCCESS, m_demEngineManager_p->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test stop control for DIA_FAILED.
///
/// Expected result:
///    DIA_FAILED
TEST_F( UTDemEngineManager, stopControl_failcase1 )
{
   ASSERT_EQ( DIA_FAILED, m_demEngineManager_p->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test stop control for DIA_E_INVALID_POINTER.
///
/// Expected result:
///    DIA_E_INVALID_POINTER
TEST_F( UTDemEngineManager, stopControl_failcase2 )
{
   DemEngineManagerWrapper engineManager;

   ASSERT_EQ( DIA_SUCCESS, engineManager.addDemEngine( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, nullptr ) );
   ASSERT_EQ( DIA_E_INVALID_POINTER, engineManager.stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem

} // namespace dia
