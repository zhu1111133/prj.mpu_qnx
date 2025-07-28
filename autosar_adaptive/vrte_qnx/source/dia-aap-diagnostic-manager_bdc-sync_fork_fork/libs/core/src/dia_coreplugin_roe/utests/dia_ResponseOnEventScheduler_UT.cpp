/*!
 * \file
 *
 * \brief      ResponseOnEventScheduler UTs
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers

#define RoEScheduler   UTForRoEScheduler
#define protected      public
#define private        public
#include "dia_ResponseOnEventScheduler.h"
#undef protected
#undef private
#undef CorePlugin

#include "mocks/dia_MockResponseOnEventManager.h"
#include "mocks/dia_MockResponseOnEventTimer.h"
#include "mocks/dia_MockResponseOnEventDIDScheduler.h"
#include <dia_MockEngineManager.h>
#include <dia_MockEngineUds.h>
#include <dia_MockConversationManager.h>
#include <dia_MockCommChannelDoIP.h>
#include <dia_CommChannelDoIP.h>
#include <dia_Conversation.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <memory>

using namespace testing;

namespace dia {

namespace roe {

class NewMockConversationManager
   : public engine::ConversationManager
{
public:
   NewMockConversationManager()
      : engine::ConversationManager( 0x123U, "MockConversationManager" )
   {
   }

public:
   MOCK_METHOD( tDiaResult, postEvent, ( uint16_t f_testerAddress, std::shared_ptr<ukernel::Event>& f_event_sp ), ( override ) );
};

class UTResponseOnEventScheduler
   : public ::testing::Test
{
public:
   UTResponseOnEventScheduler()
      : testing::Test()
   {
   }

protected:
   std::shared_ptr<MockResponseOnEventScheduler>                 mock_Scheduler_sp { nullptr };
   ResponseOnEventScheduler::OnChangeOfDataIdentifierEventParams params { 0x11, 0x77, { 0x01, 0x02 } };

   engine::MockEngineManager* mock_EngineManager_p { nullptr };

protected:
   void SetUp() override;
   void TearDown() override;
};

void UTResponseOnEventScheduler::SetUp()
{
   mock_Scheduler_sp = std::make_shared<MockResponseOnEventScheduler>();
   ASSERT_NE( nullptr, mock_Scheduler_sp );

   engine::MockEngineManager::s_settings.storeAndSet( true );

   mock_EngineManager_p = static_cast<engine::MockEngineManager*>( dia::engine::getInstanceOfEngineManager() );
   ASSERT_NE( nullptr, mock_EngineManager_p );
}

void UTResponseOnEventScheduler::TearDown()
{
   mock_Scheduler_sp = nullptr;

   engine::releaseInstanceOfEngineManager();
   mock_EngineManager_p = nullptr;

   engine::MockEngineManager::s_settings.restore();
}

// This Mock is only for 2 tests, postEvent method could not be added on the real path of the mock, that would trigger tests fail on other libs.
class MyMockConversationManager
   : public engine::ConversationManager
{
public:
   MyMockConversationManager()
      : engine::ConversationManager( 0x123U, "MyMockConversationManager" )
   {
   }

   MOCK_METHOD( tDiaResult, postEvent, ( uint16_t f_testerAddress, std::shared_ptr<ukernel::Event>& f_event_sp ), ( override ) );

   void mock_setConversation( std::shared_ptr<engine::Conversation> f_conversation_sp )
   {
      m_conversationsRepo[0] = f_conversation_sp;
   }
};

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, OnChangeOfDataIdentifierEventParams getDID
///
/// Expected result:
///    Return DID

TEST_F( UTResponseOnEventScheduler, getDID )
{
   EXPECT_EQ( 0x11, params.getDID() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, OnChangeOfDataIdentifierEventParams getSTRT_SID
///
/// Expected result:
///    Return sid

TEST_F( UTResponseOnEventScheduler, getSTRT_SID )
{
   EXPECT_EQ( 0x77, params.getSTRT_SID() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, OnChangeOfDataIdentifierEventParams releaseSTRT_Parameters
///
/// Expected result:
///    Return STRT params

TEST_F( UTResponseOnEventScheduler, releaseSTRT_Parameters )
{
   std::vector<uint8_t> released_params = params.releaseSTRT_Parameters();
   std::vector<uint8_t> check_params { 0x01, 0x02 };

   EXPECT_EQ( check_params, released_params );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, getSchedulerType
///
/// Expected result:
///    Return SchedulerType

TEST_F( UTResponseOnEventScheduler, getSchedulerType )
{
   EXPECT_EQ( ESchedulerType::DIDScheduler, mock_Scheduler_sp->getSchedulerType() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, isRunning
///
/// Expected result:
///    Return isRunning

TEST_F( UTResponseOnEventScheduler, isRunning )
{
   EXPECT_EQ( false, mock_Scheduler_sp->isRunning() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, getConfiguration
///
/// Expected result:
///    Return configuration

TEST_F( UTResponseOnEventScheduler, getConfiguration )
{
   ResponseOnEventConfiguration config;

   config.m_maxNumChangeOfDataIdentifierEvents = 4U;
   config.m_maxSupportedDIDLength              = 4U;
   config.m_msResponseOnEventSchedulerRate     = 4U;
   MockResponseOnEventScheduler newScheduler { config };

   EXPECT_EQ( 4U, newScheduler.getConfiguration().m_maxNumChangeOfDataIdentifierEvents );
   EXPECT_EQ( 4U, newScheduler.getConfiguration().m_maxSupportedDIDLength );
   EXPECT_EQ( 4U, newScheduler.getConfiguration().m_msResponseOnEventSchedulerRate );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, tearDown
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTResponseOnEventScheduler, tearDown_success )
{
   EXPECT_EQ( DIA_SUCCESS, mock_Scheduler_sp->tearDown() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postEvent
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, postEvent_engineManager_nullptr )
{
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;

   ASSERT_EQ( nullptr, engine::getInstanceOfEngineManager() );

   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->postEvent( nullptr ) );

   engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postEvent
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTResponseOnEventScheduler, postEvent_success )
{
   EXPECT_CALL( *mock_EngineManager_p, postEvent( _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, mock_Scheduler_sp->postEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evStart, nullptr ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postStartEvent, "Scheduler already started!"
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTResponseOnEventScheduler, postStartEvent_schedulersStarted )
{
   mock_Scheduler_sp->m_isRunning.exchange( true );
   ASSERT_EQ( true, mock_Scheduler_sp->m_isRunning );
   EXPECT_EQ( DIA_SUCCESS, mock_Scheduler_sp->postStartEvent() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postStartEvent, "Scheduler are not started!"
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, postStartEvent_not_started_failed )
{
   mock_Scheduler_sp->m_isRunning.exchange( false );
   ASSERT_EQ( false, mock_Scheduler_sp->m_isRunning );
   EXPECT_CALL( *mock_EngineManager_p, postEvent( _ ) ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->postStartEvent() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postStartEvent, "Scheduler are not started!"
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTResponseOnEventScheduler, postStartEvent_not_started_success )
{
   mock_Scheduler_sp->m_isRunning.exchange( false );
   ASSERT_EQ( false, mock_Scheduler_sp->m_isRunning );
   EXPECT_CALL( *mock_EngineManager_p, postEvent( _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, mock_Scheduler_sp->postStartEvent() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postStopEvent, "Scheduler already stopped!"
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTResponseOnEventScheduler, postStopEvent_started_success )
{
   mock_Scheduler_sp->m_isRunning.exchange( false );
   ASSERT_EQ( false, mock_Scheduler_sp->m_isRunning );
   EXPECT_EQ( DIA_SUCCESS, mock_Scheduler_sp->postStopEvent() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postStopEvent, "Scheduler running!"
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, postStopEvent_not_started_failed )
{
   mock_Scheduler_sp->m_isRunning.exchange( true );
   ASSERT_EQ( true, mock_Scheduler_sp->m_isRunning );
   EXPECT_CALL( *mock_EngineManager_p, postEvent( _ ) ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->postStopEvent() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postStopEvent, "Scheduler running!"
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTResponseOnEventScheduler, postStopEvent_not_started_success )
{
   mock_Scheduler_sp->m_isRunning.exchange( true );
   ASSERT_EQ( true, mock_Scheduler_sp->m_isRunning );
   EXPECT_CALL( *mock_EngineManager_p, postEvent( _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, mock_Scheduler_sp->postStopEvent() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postClearEvent, "Failed to post the clear event!"
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, postClearEvent_fail )
{
   EXPECT_CALL( *mock_EngineManager_p, postEvent( _ ) ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->postClearEvent() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postClearEvent success
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTResponseOnEventScheduler, postClearEvent_success )
{
   EXPECT_CALL( *mock_EngineManager_p, postEvent( _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, mock_Scheduler_sp->postClearEvent() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, getInstanceOfEngineManager is null
///
/// Expected result:
/// Return nullptr

TEST_F( UTResponseOnEventScheduler, queryEngineUds_getInstanceOfEngineManager_null )
{
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;

   ASSERT_EQ( nullptr, engine::getInstanceOfEngineManager() );

   EXPECT_EQ( nullptr, mock_Scheduler_sp->queryEngineUds() );

   engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, queryEngineUds failed to query engineUds
///
/// Expected result:
///    Return nullptr

TEST_F( UTResponseOnEventScheduler, queryEngineUds_failed_toQuery_engineUDS )
{
   ASSERT_NE( nullptr, mock_EngineManager_p );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = nullptr;

            return DIA_FAILED;
         } );

   ASSERT_EQ( nullptr, mock_Scheduler_sp->queryEngineUds() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, queryEngineUds
///
/// Expected result:
/// Return engineUds

TEST_F( UTResponseOnEventScheduler, queryEngineUds_success )
{
   auto mock_EngineUds_p = static_cast<engine::dia_MockEngineUds*>( engine::UTgetInstanceOfEngineUDS() );

   ASSERT_NE( nullptr, mock_EngineUds_p );

   ASSERT_NE( nullptr, engine::getInstanceOfEngineManager() );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [&]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mock_EngineUds_p;

            return DIA_SUCCESS;
         } );

   EXPECT_EQ( mock_EngineUds_p, mock_Scheduler_sp->queryEngineUds() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postEventOnConversationManagerThread failed to query engine uds
///
/// Expected result:
///    fulfill code coverage

TEST_F( UTResponseOnEventScheduler, postEventOnConversationManagerThread_failed_toQuery_engineUDS )
{
   ASSERT_NE( nullptr, mock_EngineManager_p );

   std::shared_ptr<ukernel::Event> event_sp { std::make_shared<ukernel::Event>( "Event" ) };

   ASSERT_NE( nullptr, event_sp );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = nullptr;

            return DIA_FAILED;
         } );

   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->postEventOnConversationManagerThread( event_sp ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postEventOnConversationManagerThread nullptr
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, postEventOnConversationManagerThread_diagSessionUDS_nullptr )
{
   engine::dia_MockEngineUds::useMockSingleton                = true;
   engine::dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;
   ASSERT_EQ( nullptr, engine::UTgetInstanceOfEngineUDS() );

   std::shared_ptr<ukernel::Event> event_sp { std::make_shared<ukernel::Event>( "Event" ) };

   ASSERT_NE( nullptr, event_sp );

   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->postEventOnConversationManagerThread( event_sp ) );

   engine::dia_MockEngineUds::useMockSingleton                = false;
   engine::dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postEventOnConversationManagerThread getConversationManager nullptr
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, postEventOnConversationManagerThread_conversationManager_nullptr )
{
   engine::dia_MockEngineUds::useMockSingleton = true;
   engine::dia_MockEngineUds* mock_EngineUds_p { nullptr };

   mock_EngineUds_p = static_cast<engine::dia_MockEngineUds*>( engine::UTgetInstanceOfEngineUDS() );
   ASSERT_NE( nullptr, mock_EngineUds_p );
   mock_EngineUds_p->setConversationManager( nullptr );
   ASSERT_EQ( nullptr, mock_EngineUds_p->getConversationManager() );

   ASSERT_NE( nullptr, mock_EngineManager_p );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [&]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mock_EngineUds_p;

            return DIA_SUCCESS;
         } );

   std::shared_ptr<ukernel::Event> event_sp { std::make_shared<ukernel::Event>( "Event" ) };

   ASSERT_NE( nullptr, event_sp );

   ASSERT_NE( nullptr, engine::UTgetInstanceOfEngineUDS() );
   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->postEventOnConversationManagerThread( event_sp ) );

   engine::UTreleaseInstanceOfEngineUDS();
   mock_EngineUds_p                            = nullptr;
   engine::dia_MockEngineUds::useMockSingleton = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postEventOnConversationManagerThread getConversationManager postEvent success
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTResponseOnEventScheduler, postEventOnConversationManagerThread_conversationManager_postEvent_success )
{
   engine::dia_MockEngineUds::useMockSingleton = true;
   engine::dia_MockEngineUds* mock_EngineUds_p { nullptr };

   std::shared_ptr<NewMockConversationManager> mock_ConversationManager_sp { std::make_shared<NewMockConversationManager>() };

   ASSERT_NE( nullptr, mock_ConversationManager_sp );

   EXPECT_CALL( *mock_ConversationManager_sp, postEvent( _, _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   mock_EngineUds_p = static_cast<engine::dia_MockEngineUds*>( engine::UTgetInstanceOfEngineUDS() );
   ASSERT_NE( nullptr, mock_EngineUds_p );
   mock_EngineUds_p->setConversationManager( mock_ConversationManager_sp );
   ASSERT_NE( nullptr, mock_EngineUds_p->getConversationManager() );

   ASSERT_NE( nullptr, mock_EngineManager_p );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [&]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mock_EngineUds_p;

            return DIA_SUCCESS;
         } );

   std::shared_ptr<ukernel::Event> event_sp { std::make_shared<ukernel::Event>( "Event" ) };

   ASSERT_NE( nullptr, event_sp );

   ASSERT_NE( nullptr, engine::UTgetInstanceOfEngineUDS() );
   EXPECT_EQ( DIA_SUCCESS, mock_Scheduler_sp->postEventOnConversationManagerThread( event_sp ) );

   engine::UTreleaseInstanceOfEngineUDS();
   mock_EngineUds_p                            = nullptr;
   engine::dia_MockEngineUds::useMockSingleton = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postEventOnConversationManagerThread getConversationManager
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, postEventOnConversationManagerThread_conversationManager_engineUds_null )
{
   engine::dia_MockEngineUds::useMockSingleton = true;

   std::shared_ptr<engine::MockConversationManager> mock_ConversationManager_sp { std::make_shared<engine::MockConversationManager>() };

   std::shared_ptr<ukernel::Event> event_sp { std::make_shared<ukernel::Event>( "Event" ) };

   ASSERT_NE( nullptr, mock_ConversationManager_sp );

   engine::dia_MockEngineUds* mock_EngineUds_p { nullptr };

   mock_EngineUds_p = static_cast<engine::dia_MockEngineUds*>( engine::UTgetInstanceOfEngineUDS() );
   ASSERT_NE( nullptr, mock_EngineUds_p );

   mock_EngineUds_p->setConversationManager( mock_ConversationManager_sp );
   ASSERT_NE( nullptr, mock_EngineUds_p->getConversationManager() );

   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->postEventOnConversationManagerThread( event_sp ) );

   engine::UTreleaseInstanceOfEngineUDS();
   mock_EngineUds_p                            = nullptr;
   engine::dia_MockEngineUds::useMockSingleton = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, vFsmStartScheduler "Failed to start the timer!"
///
/// Expected result:
///    Return

TEST_F( UTResponseOnEventScheduler, vFsmStartScheduler_addTimerListener_fail )
{
   MockResponseOnEventTimer mock_Timer;

   EXPECT_CALL( mock_Timer, addTimerListener( _ ) ).Times( 2U ).WillRepeatedly( Return( DIA_FAILED ) );
   mock_Scheduler_sp = std::make_shared<MockResponseOnEventScheduler>( mock_Timer );
   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->m_timer.addTimerListener( nullptr ) );
   mock_Scheduler_sp->vFsmStartScheduler( nullptr );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, vFsmStartScheduler
///
/// Expected result:
///    Return

TEST_F( UTResponseOnEventScheduler, vFsmStartScheduler_addTimerListener_success )
{
   MockResponseOnEventTimer mock_Timer;

   EXPECT_CALL( mock_Timer, addTimerListener( _ ) ).Times( 2U ).WillRepeatedly( Return( DIA_SUCCESS ) );
   mock_Scheduler_sp = std::make_shared<MockResponseOnEventScheduler>( mock_Timer );
   EXPECT_EQ( DIA_SUCCESS, mock_Scheduler_sp->m_timer.addTimerListener( nullptr ) );
   mock_Scheduler_sp->vFsmStartScheduler( nullptr );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, vFsmStopScheduler
///
/// Expected result:
///    Return

TEST_F( UTResponseOnEventScheduler, vFsmStartScheduler_removeTimerListener_fail )
{
   MockResponseOnEventTimer mock_Timer;

   EXPECT_CALL( mock_Timer, removeTimerListener( _ ) ).Times( 2U ).WillRepeatedly( Return( DIA_FAILED ) );
   mock_Scheduler_sp = std::make_shared<MockResponseOnEventScheduler>( mock_Timer );
   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->m_timer.removeTimerListener( nullptr ) );
   mock_Scheduler_sp->vFsmStopScheduler( nullptr );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, vFsmStopScheduler
///
/// Expected result:
///    Return

TEST_F( UTResponseOnEventScheduler, vFsmStartScheduler_removeTimerListener_success )
{
   MockResponseOnEventTimer mock_Timer;

   EXPECT_CALL( mock_Timer, removeTimerListener( _ ) ).Times( 2U ).WillRepeatedly( Return( DIA_SUCCESS ) );
   mock_Scheduler_sp = std::make_shared<MockResponseOnEventScheduler>( mock_Timer );
   EXPECT_EQ( DIA_SUCCESS, mock_Scheduler_sp->m_timer.removeTimerListener( nullptr ) );
   mock_Scheduler_sp->vFsmStopScheduler( nullptr );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, vFsmMarkAsPendingStart
///
/// Expected result:
///    Return

TEST_F( UTResponseOnEventScheduler, vFsmMarkAsPendingStart_false )
{
   mock_Scheduler_sp->m_isPendingStart.exchange( false );
   ASSERT_EQ( false, mock_Scheduler_sp->m_isPendingStart );
   mock_Scheduler_sp->vFsmMarkAsPendingStart( nullptr );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, vFsmMarkAsPendingStart
///
/// Expected result:
///    Return

TEST_F( UTResponseOnEventScheduler, vFsmMarkAsPendingStart_true )
{
   mock_Scheduler_sp->m_isPendingStart.exchange( true );
   ASSERT_EQ( true, mock_Scheduler_sp->m_isPendingStart );
   mock_Scheduler_sp->vFsmMarkAsPendingStart( nullptr );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, vFsmUnmarkAsPendingStart
///
/// Expected result:
///    Return

TEST_F( UTResponseOnEventScheduler, vFsmUnmarkAsPendingStart_false )
{
   mock_Scheduler_sp->m_isPendingStart.exchange( false );
   ASSERT_EQ( false, mock_Scheduler_sp->m_isPendingStart );
   mock_Scheduler_sp->vFsmUnmarkAsPendingStart( nullptr );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, vFsmUnmarkAsPendingStart
///
/// Expected result:
///    Return

TEST_F( UTResponseOnEventScheduler, vFsmUnmarkAsPendingStart_true )
{
   mock_Scheduler_sp->m_isPendingStart.exchange( true );
   ASSERT_EQ( true, mock_Scheduler_sp->m_isPendingStart );
   mock_Scheduler_sp->vFsmUnmarkAsPendingStart( nullptr );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, bHasAnyEvents
///
/// Expected result:
///    Return false

TEST_F( UTResponseOnEventScheduler, bHasAnyEvents )
{
   EXPECT_EQ( false, mock_Scheduler_sp->bHasAnyEvents( nullptr ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, bIsMarkedAsPendingStart
///
/// Expected result:
///    Return true

TEST_F( UTResponseOnEventScheduler, bIsMarkedAsPendingStart )
{
   mock_Scheduler_sp->m_isPendingStart.exchange( true );
   ASSERT_EQ( true, mock_Scheduler_sp->m_isPendingStart );
   EXPECT_EQ( true, mock_Scheduler_sp->bIsMarkedAsPendingStart( nullptr ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, processServiceToRespondTo RoEManager nullptr
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, processServiceToRespondTo_RoEManager_nullptr )
{
   ResponseOnEventServiceToRespondToRecord serviceToRespondTo;

   MockResponseOnEventManager::preventSingletonCreation = true;
   MockResponseOnEventManager::useMockSingleton         = true;
   ASSERT_EQ( nullptr, getInstanceOfResponseOnEventManager() );

   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->processServiceToRespondTo( serviceToRespondTo ) );

   MockResponseOnEventManager::preventSingletonCreation = false;
   MockResponseOnEventManager::useMockSingleton         = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, processServiceToRespondTo checkDoIpChannelExists
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, processServiceToRespondTo_checkDoIpChannelExists_fail )
{
   ResponseOnEventServiceToRespondToRecord serviceToRespondTo;

   doip::MockCommChannelDoIP::m_preventSingletonCreation = true;
   doip::MockCommChannelDoIP::m_useMockSingleton         = true;
   ASSERT_EQ( nullptr, doip::getInstanceOfCommChannelDoIP() );

   // checkDoIpChannelExists returns DIA_FAILED, forced to return DIA_FAILED as getInstanceOfCommChannelDoIP returns nullptr in the checkDoIp
   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->processServiceToRespondTo( serviceToRespondTo ) );

   doip::MockCommChannelDoIP::m_preventSingletonCreation = false;
   doip::MockCommChannelDoIP::m_useMockSingleton         = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, processServiceToRespondTo checkDoIpChannelExists
///
/// Expected result:
///    Return DIA_E_NOT_AVAILABLE

TEST_F( UTResponseOnEventScheduler, processServiceToRespondTo_checkDoIpChannelExists_not_available )
{
   ResponseOnEventServiceToRespondToRecord serviceToRespondTo;

   ASSERT_NE( nullptr, doip::getInstanceOfCommChannelDoIP() );
   // checkDoIpChannelExists returns DIA_E_NOT_AVAILABLE, no connection channel for our tester address
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, mock_Scheduler_sp->processServiceToRespondTo( serviceToRespondTo ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, processServiceToRespondTo checkDoIpChannelExists success, checkConversationIsPossible fail
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, processServiceToRespondTo_checkConversationIsPossible_fail )
{
   ResponseOnEventServiceToRespondToRecord serviceToRespondTo;

   doip::MockCommChannelDoIP::m_preventSingletonCreation = false;
   doip::MockCommChannelDoIP::m_useMockSingleton         = false;
   doip::CommChannelDoIP* commChannel = doip::getInstanceOfCommChannelDoIP();

   ASSERT_NE( nullptr, commChannel );
   // checkDoIpChannelExists returns DIA_SUCCESS, setSender
   // setSender
   std::unique_ptr<doip::MockIDoIPSender> doIpSender { std::make_unique<doip::MockIDoIPSender>() };

   commChannel->setSender( doIpSender.release(), 0x747 );
   ASSERT_EQ( true, commChannel->isConnected( 0x747 ) );

   //set Tester Address
   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   ASSERT_NE( nullptr, roeManager_sp );
   roeManager_sp->setLastStartedByTesterSA( 0x747 );
   ASSERT_EQ( 0x747, roeManager_sp->getLastStartedByTesterSA() );

   // set in the checkConversationIsPossible(), UTgetInstanceOfEngineUDS() to return nullptr
   engine::dia_MockEngineUds::useMockSingleton                = true;
   engine::dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;
   ASSERT_EQ( nullptr, engine::UTgetInstanceOfEngineUDS() );

   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->processServiceToRespondTo( serviceToRespondTo ) );

   engine::dia_MockEngineUds::useMockSingleton                = false;
   engine::dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;

   doip::releaseInstanceOfCommChannelDoIP();
   releaseInstanceOfResponseOnEventManager();
   commChannel   = nullptr;
   roeManager_sp = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, processServiceToRespondTo checkDoIpChannelExists success, checkConversationIsPossible DIA_E_NOT_AVAILABLE
///
/// Expected result:
///    Return DIA_E_NOT_AVAILABLE

TEST_F( UTResponseOnEventScheduler, processServiceToRespondTo_checkConversationIsPossible_not_available )
{
   ResponseOnEventServiceToRespondToRecord serviceToRespondTo;

   doip::MockCommChannelDoIP::m_preventSingletonCreation = false;
   doip::MockCommChannelDoIP::m_useMockSingleton         = false;
   doip::CommChannelDoIP* commChannel = doip::getInstanceOfCommChannelDoIP();

   ASSERT_NE( nullptr, commChannel );
   // checkDoIpChannelExists returns DIA_SUCCESS, setSender
   // setSender
   std::unique_ptr<doip::MockIDoIPSender> doIpSender { std::make_unique<doip::MockIDoIPSender>() };

   commChannel->setSender( doIpSender.release(), 0x747 );
   ASSERT_EQ( true, commChannel->isConnected( 0x747 ) );

   //set Tester Address
   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   ASSERT_NE( nullptr, roeManager_sp );
   roeManager_sp->setLastStartedByTesterSA( 0x747 );
   ASSERT_EQ( 0x747, roeManager_sp->getLastStartedByTesterSA() );

   // set in the checkConversationIsPossible(), getRequestStatus() to return DIA_E_NOT_AVAILABLE
   engine::dia_MockEngineUds::useMockSingleton = true;

   std::shared_ptr<engine::Conversation> conversation_sp { std::make_shared<engine::Conversation>( std::string { "Conversation" } ) };

   // true:  Tester has Conversation
   conversation_sp->setRequestStatus( true );
   conversation_sp->setTesterAddress( 0x474U );

   ASSERT_EQ( 0x474U, conversation_sp->getTesterAddress() );
   ASSERT_EQ( true, conversation_sp->getRequestStatus() );

   std::shared_ptr<engine::MockConversationManager> mock_ConversationManager_sp = std::make_shared<engine::MockConversationManager>();

   ASSERT_NE( nullptr, mock_ConversationManager_sp );
   mock_ConversationManager_sp->mock_setConversation( conversation_sp );
   ASSERT_EQ( conversation_sp, mock_ConversationManager_sp->getConversation( 0x474U ) );

   engine::dia_MockEngineUds* mock_EngineUds_p { nullptr };

   mock_EngineUds_p = static_cast<engine::dia_MockEngineUds*>( engine::UTgetInstanceOfEngineUDS() );
   ASSERT_NE( nullptr, mock_EngineUds_p );

   mock_EngineUds_p->setConversationManager( mock_ConversationManager_sp );
   ASSERT_NE( nullptr, mock_EngineUds_p->getConversationManager() );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this, mock_EngineUds_p]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mock_EngineUds_p;

            return DIA_SUCCESS;
         } );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, mock_Scheduler_sp->processServiceToRespondTo( serviceToRespondTo ) );

   doip::releaseInstanceOfCommChannelDoIP();
   releaseInstanceOfResponseOnEventManager();
   engine::UTreleaseInstanceOfEngineUDS();
   commChannel      = nullptr;
   roeManager_sp    = nullptr;
   mock_EngineUds_p = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, processServiceToRespondTo checkDoIpChannelExists success, checkConversationIsPossible success
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTResponseOnEventScheduler, processServiceToRespondTo_checkConversationIsPossible_success )
{
   ResponseOnEventServiceToRespondToRecord serviceToRespondTo;

   doip::MockCommChannelDoIP::m_preventSingletonCreation = false;
   doip::MockCommChannelDoIP::m_useMockSingleton         = false;
   doip::CommChannelDoIP* commChannel = doip::getInstanceOfCommChannelDoIP();

   ASSERT_NE( nullptr, commChannel );
   // checkDoIpChannelExists returns DIA_SUCCESS, setSender
   // setSender
   std::unique_ptr<doip::MockIDoIPSender> doIpSender { std::make_unique<doip::MockIDoIPSender>() };

   commChannel->setSender( doIpSender.release(), 0x747 );
   ASSERT_EQ( true, commChannel->isConnected( 0x747 ) );

   //set Tester Address
   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   ASSERT_NE( nullptr, roeManager_sp );
   roeManager_sp->setLastStartedByTesterSA( 0x747 );
   ASSERT_EQ( 0x747, roeManager_sp->getLastStartedByTesterSA() );

   // set in the checkConversationIsPossible(), getRequestStatus() to return DIA_E_NOT_AVAILABLE
   engine::dia_MockEngineUds::useMockSingleton = true;

   std::shared_ptr<engine::Conversation> conversation_sp { std::make_shared<engine::Conversation>( std::string { "Conversation" } ) };

   // false:  Tester has no Conversation
   conversation_sp->setRequestStatus( false );
   conversation_sp->setTesterAddress( 0x474U );

   ASSERT_EQ( false, conversation_sp->getRequestStatus() );
   ASSERT_EQ( 0x474U, conversation_sp->getTesterAddress() );

   std::shared_ptr<MyMockConversationManager> mock_ConversationManager_sp = std::make_shared<MyMockConversationManager>();

   ASSERT_NE( nullptr, mock_ConversationManager_sp );
   EXPECT_CALL( *mock_ConversationManager_sp, postEvent( _, _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );
   mock_ConversationManager_sp->mock_setConversation( conversation_sp );
   ASSERT_EQ( conversation_sp, mock_ConversationManager_sp->getConversation( 0x474U ) );

   engine::dia_MockEngineUds* mock_EngineUds_p { nullptr };

   mock_EngineUds_p = static_cast<engine::dia_MockEngineUds*>( engine::UTgetInstanceOfEngineUDS() );
   ASSERT_NE( nullptr, mock_EngineUds_p );

   mock_EngineUds_p->setConversationManager( mock_ConversationManager_sp );
   ASSERT_NE( nullptr, mock_EngineUds_p->getConversationManager() );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 2U )
   .WillRepeatedly( [this, mock_EngineUds_p]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mock_EngineUds_p;

            return DIA_SUCCESS;
         } );

   EXPECT_EQ( DIA_SUCCESS, mock_Scheduler_sp->processServiceToRespondTo( serviceToRespondTo ) );

   doip::releaseInstanceOfCommChannelDoIP();
   releaseInstanceOfResponseOnEventManager();
   engine::UTreleaseInstanceOfEngineUDS();
   commChannel      = nullptr;
   roeManager_sp    = nullptr;
   mock_EngineUds_p = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, triggerServiceToRespondTo RoEManager nullptr
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, triggerServiceToRespondTo_RoEManager_nullptr )
{
   ResponseOnEventServiceToRespondToRecord serviceToRespondTo {};

   MockResponseOnEventManager::preventSingletonCreation = true;
   MockResponseOnEventManager::useMockSingleton         = true;

   ASSERT_EQ( nullptr, getInstanceOfResponseOnEventManager() );
   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->triggerServiceToRespondTo( serviceToRespondTo ) );

   MockResponseOnEventManager::preventSingletonCreation = false;
   MockResponseOnEventManager::useMockSingleton         = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, triggerServiceToRespondTo, diagSession nullptr
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, triggerServiceToRespondTo_diagSession_nullptr )
{
   ResponseOnEventServiceToRespondToRecord serviceToRespondTo { 0x17, { 0x01, 0x02 } };

   engine::dia_MockEngineUds::useMockSingleton                = true;
   engine::dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   ASSERT_EQ( nullptr, engine::UTgetInstanceOfEngineUDS() );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = nullptr;

            return DIA_SUCCESS;
         } );

   ASSERT_NE( nullptr, getInstanceOfResponseOnEventManager() );
   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->triggerServiceToRespondTo( serviceToRespondTo ) );

   engine::dia_MockEngineUds::useMockSingleton                = false;
   engine::dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, checkConversationIsPossible, engineMgr_p returns null
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, checkConversationIsPossible_engineMgr_p_null )
{
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;

   EXPECT_EQ( nullptr, engine::getInstanceOfEngineManager() );

   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->checkConversationIsPossible() );

   engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, checkConversationIsPossible, getConversation nullptr
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, checkConversationIsPossible_getConversation_nullptr )
{
   engine::dia_MockEngineUds::useMockSingleton = true;
   engine::dia_MockEngineUds* mock_EngineUds_p { nullptr };

   mock_EngineUds_p = static_cast<engine::dia_MockEngineUds*>( engine::UTgetInstanceOfEngineUDS() );
   ASSERT_NE( nullptr, mock_EngineUds_p );

   mock_EngineUds_p->setConversationManager( nullptr );
   ASSERT_EQ( nullptr, mock_EngineUds_p->getConversationManager() );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this, mock_EngineUds_p]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mock_EngineUds_p;

            return DIA_SUCCESS;
         } );

   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->checkConversationIsPossible() );

   engine::UTreleaseInstanceOfEngineUDS();
   mock_EngineUds_p = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, checkConversationIsPossible failed to query engine uds
///
/// Expected result:
///    fulfill code coverage

TEST_F( UTResponseOnEventScheduler, checkConversationIsPossible_failed_toQuery_engineUDS )
{
   ASSERT_NE( nullptr, mock_EngineManager_p );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = nullptr;

            return DIA_FAILED;
         } );

   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->checkConversationIsPossible() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ResponseOnEventScheduler, postFunctorEventOnConversationManagerThread
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventScheduler, postFunctorEventOnConversationManagerThread_fail )
{
   engine::dia_MockEngineUds::useMockSingleton                = true;
   engine::dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   ASSERT_EQ( nullptr, engine::UTgetInstanceOfEngineUDS() );
   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = nullptr;

            return DIA_SUCCESS;
         } );
   EXPECT_EQ( DIA_FAILED, mock_Scheduler_sp->postFunctorEventOnConversationManagerThread( nullptr ) );

   engine::dia_MockEngineUds::useMockSingleton                = false;
   engine::dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

} // namespace roe

} // namespace dia
