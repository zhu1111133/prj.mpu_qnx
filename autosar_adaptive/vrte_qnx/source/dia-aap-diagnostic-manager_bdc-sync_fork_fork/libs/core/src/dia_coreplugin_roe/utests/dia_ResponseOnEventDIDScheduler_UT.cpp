/*!
 * \file       dia_ResponseOnEventDIDScheduler_UT.cpp
 *
 * \brief      ResponseOnEventDIDScheduler UTs
 *
 * \details    ResponseOnEventDIDScheduler UTs
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#define private     public
#define protected   public
#include "dia_ResponseOnEventDIDScheduler.h"
#include "dia_ResponseOnEventManager.h"
#undef protected
#undef private

#include "mocks/dia_MockResponseOnEventTimer.h"
#include "mocks/dia_MockROECollectionStrategyDID.h"
#include "mocks/dia_MockResponseOnEventManager.h"
#include <dia_MockConversationManager.h>
#include <dia_Conversation.h>
#include <dia_MockCommChannelDoIP.h>
#include <dia_CommChannelDoIP.h>
#include <dia_MockEngineUds.h>
#include <dia_MockEngineManager.h>
#include <dia_Conversation.h>

#include <memory>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

using namespace testing;
using ::testing::Return;
using ::testing::ReturnRef;

namespace dia {

namespace roe {

class UTResponseOnEventDIDScheduler
   : public ::testing::Test
{
public:
   UTResponseOnEventDIDScheduler()
      : ::testing::Test()
   {
   }

protected:
   std::unique_ptr<ResponseOnEventDIDScheduler>  m_ResponseOnEventDIDScheduler { nullptr };
   std::unique_ptr<MockResponseOnEventTimer>     m_MockROETimer { nullptr };
   std::unique_ptr<MockROECollectionStrategyDID> m_MockROECollectionStrategyDID { nullptr };
   ResponseOnEventConfiguration                  m_ROEConfiguration {};

protected:
   void SetUp() override;
   void TearDown() override;
};

void UTResponseOnEventDIDScheduler::SetUp()
{
   m_ROEConfiguration.m_msResponseOnEventSchedulerRate     = 300U;
   m_ROEConfiguration.m_maxNumChangeOfDataIdentifierEvents = 2U;
   m_ROEConfiguration.m_maxSupportedDIDLength              = 4U;

   // The construction of the ukernel::Timer calls dia::ukernel::queryConfigurationItem( { "uCore", "Thread" } )
   // We dont have to mock the configuration manager as it will return nullptr for this query, which is accepted
   m_MockROETimer = std::make_unique<MockResponseOnEventTimer>();
   ASSERT_NE( nullptr, m_MockROETimer );

   m_MockROECollectionStrategyDID = std::make_unique<MockROECollectionStrategyDID>();
   ASSERT_NE( nullptr, m_MockROECollectionStrategyDID );

   m_ResponseOnEventDIDScheduler = std::make_unique<ResponseOnEventDIDScheduler>( *m_MockROETimer, m_ROEConfiguration, m_MockROECollectionStrategyDID.get() );
   ASSERT_NE( nullptr, m_ResponseOnEventDIDScheduler );
}

void UTResponseOnEventDIDScheduler::TearDown()
{
   m_ResponseOnEventDIDScheduler.reset();
   m_MockROECollectionStrategyDID.reset();
   m_MockROETimer.reset();
}

// Mock for ConversationManager, postEvent is needed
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
///    Calling the setup method must result in a DIA_SUCCESS returned
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTResponseOnEventDIDScheduler, setup_success )
{
   // Test
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->setup() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the tearDown method must result in a DIA_SUCCESS returned
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTResponseOnEventDIDScheduler, tearDown_success )
{
   // Test
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->tearDown() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the getNumberOfConfiguredEvents method with no configured events must return 0
/// Expected result:
///    0U
TEST_F( UTResponseOnEventDIDScheduler, getNumberOfConfiguredEvents_noEvent )
{
   // Sanity check
   EXPECT_EQ( 0U, m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsCount.load() );

   // Test
   EXPECT_EQ( 0U, m_ResponseOnEventDIDScheduler->getNumberOfConfiguredEvents() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the getNumberOfConfiguredEvents method with n configured events must return n
/// Expected result:
///    0U
TEST_F( UTResponseOnEventDIDScheduler, getNumberOfConfiguredEvents_nEvents )
{
   // Manually set the count here to the max
   m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsCount.store( m_ROEConfiguration.m_maxNumChangeOfDataIdentifierEvents );

   // Test
   EXPECT_EQ( m_ROEConfiguration.m_maxNumChangeOfDataIdentifierEvents, m_ResponseOnEventDIDScheduler->getNumberOfConfiguredEvents() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the findConfiguredEvent method with a not configured event(DID) must return nullptr
/// Expected result:
///    nullptr
TEST_F( UTResponseOnEventDIDScheduler, findConfiguredEvent_notConfigured )
{
   // Check that there are no events configured
   EXPECT_EQ( 0U, m_ResponseOnEventDIDScheduler->getNumberOfConfiguredEvents() );

   // Test
   EXPECT_EQ( nullptr, m_ResponseOnEventDIDScheduler->findConfiguredEvent( 1U ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the findConfiguredEvent method with a configured event(DID) must not return nullptr
/// Expected result:
///    (valid ptr)
TEST_F( UTResponseOnEventDIDScheduler, findConfiguredEvent_found )
{
   uint16_t const              eventDID { 1U };
   ChangeOfDataIdentifierEvent event { eventDID, 0U, {} };

   // Configure 1 event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event ) ) );

   // Invariant of addNewEvent, the number of configured event must not change
   EXPECT_EQ( 0U, m_ResponseOnEventDIDScheduler->getNumberOfConfiguredEvents() );

   // Test
   EXPECT_TRUE( nullptr != m_ResponseOnEventDIDScheduler->findConfiguredEvent( eventDID ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the hasEventConfiguredForDID method with a not configured event(DID) must return false
/// Expected result:
///    false
TEST_F( UTResponseOnEventDIDScheduler, hasEventConfiguredForDID_notConfigured )
{
   // Check that there are no events configured
   EXPECT_EQ( 0U, m_ResponseOnEventDIDScheduler->getNumberOfConfiguredEvents() );

   // Test
   EXPECT_EQ( false, m_ResponseOnEventDIDScheduler->hasEventConfiguredForDID( 1U ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the hasEventConfiguredForDID method with a configured event(DID) must return true
/// Expected result:
///    true
TEST_F( UTResponseOnEventDIDScheduler, hasEventConfiguredForDID_configuredEvent )
{
   uint16_t const              eventDID { 1U };
   ChangeOfDataIdentifierEvent event { eventDID, 0U, {} };

   // Configure 1 event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event ) ) );

   // Invariant of addNewEvent, the number of configured event must not change
   EXPECT_EQ( 0U, m_ResponseOnEventDIDScheduler->getNumberOfConfiguredEvents() );

   // Test
   EXPECT_EQ( true, m_ResponseOnEventDIDScheduler->hasEventConfiguredForDID( eventDID ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the addNewEventFromPersistency method must result in a DIA_SUCCESS returned
///    Given that ResponseOnEventConfiguration::m_maxNumChangeOfDataIdentifierEvents >= 1
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTResponseOnEventDIDScheduler, addNewEventFromPersistency_success )
{
   ChangeOfDataIdentifierEvent event { 1U, 0U, {} };

   // Explicit assumption
   ASSERT_TRUE( 1U <= m_ROEConfiguration.m_maxNumChangeOfDataIdentifierEvents );

   // Test
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEventFromPersistency( std::move( event ) ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the addNewEventFromPersistency method twice with the same DID must result in a DIA_E_ALREADY_EXISTS returned
///    Given that ResponseOnEventConfiguration::m_maxNumChangeOfDataIdentifierEvents >= 1
/// Expected result:
///    DIA_E_ALREADY_EXISTS
TEST_F( UTResponseOnEventDIDScheduler, addNewEventFromPersistency_alreadyConfigured )
{
   ChangeOfDataIdentifierEvent event_1 { 1U, 0U, {} };
   ChangeOfDataIdentifierEvent event_2 { 1U, 0U, {} };

   // Explicit assumption
   ASSERT_TRUE( 1U <= m_ROEConfiguration.m_maxNumChangeOfDataIdentifierEvents );

   // First call
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEventFromPersistency( std::move( event_1 ) ) );

   // Test
   EXPECT_EQ( DIA_E_ALREADY_EXISTS, m_ResponseOnEventDIDScheduler->addNewEventFromPersistency( std::move( event_2 ) ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the addNewEventFromPersistency method when reached maximum number of events must result in DIA_E_OUT_OF_RANGE returned
///    Given that ResponseOnEventConfiguration::m_maxNumChangeOfDataIdentifierEvents == 2
/// Expected result:
///    DIA_E_OUT_OF_RANGE
TEST_F( UTResponseOnEventDIDScheduler, addNewEventFromPersistency_maxEventsHandledCorrectly )
{
   ChangeOfDataIdentifierEvent event_1 { 1U, 0U, {} };
   ChangeOfDataIdentifierEvent event_2 { 2U, 0U, {} };
   ChangeOfDataIdentifierEvent event_3 { 3U, 0U, {} };

   // Explicit assumption
   ASSERT_TRUE( 2U == m_ROEConfiguration.m_maxNumChangeOfDataIdentifierEvents );

   // First event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEventFromPersistency( std::move( event_1 ) ) );

   // Second event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEventFromPersistency( std::move( event_2 ) ) );

   // Test
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ResponseOnEventDIDScheduler->addNewEventFromPersistency( std::move( event_3 ) ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the addNewEvent method must result in DIA_SUCCESS returned
///    Given that ResponseOnEventConfiguration::m_maxNumChangeOfDataIdentifierEvents >= 1
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTResponseOnEventDIDScheduler, addNewEvent_success )
{
   ChangeOfDataIdentifierEvent event { 1U, 0U, {} };

   // Explicit assumption
   ASSERT_TRUE( 1U <= m_ROEConfiguration.m_maxNumChangeOfDataIdentifierEvents );

   // Test
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event ) ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the addNewEvent method twice with same DID must result in DIA_E_ALREADY_EXISTS returned
///    Given that ResponseOnEventConfiguration::m_maxNumChangeOfDataIdentifierEvents >= 1
/// Expected result:
///    DIA_E_ALREADY_EXISTS
TEST_F( UTResponseOnEventDIDScheduler, addNewEvent_alreadyConfigured )
{
   ChangeOfDataIdentifierEvent event_1 { 1U, 0U, {} };
   ChangeOfDataIdentifierEvent event_2 { 1U, 0U, {} };

   // Explicit assumption
   ASSERT_TRUE( 1U <= m_ROEConfiguration.m_maxNumChangeOfDataIdentifierEvents );

   // First event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event_1 ) ) );

   // Test
   EXPECT_EQ( DIA_E_ALREADY_EXISTS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event_2 ) ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the event_update method with f_event empty
/// Expected result:
///    (void)
TEST_F( UTResponseOnEventDIDScheduler, event_update_f_event_empty )
{
   ChangeOfDataIdentifierEvent event {};

   event.setIsEmpty( true );

   // Test
   m_ResponseOnEventDIDScheduler->event_update( event, {} );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the startReadingDIDs method with no events configured must result in DIA_SUCCESS returned
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTResponseOnEventDIDScheduler, startReadingDIDs_noEvents )
{
   // Check events count
   EXPECT_EQ( 0U, m_ResponseOnEventDIDScheduler->getNumberOfConfiguredEvents() );

   // collectDIDsAsync must not be called
   EXPECT_CALL( *m_MockROECollectionStrategyDID, collectDIDsAsync( _ ) ).Times( 0U );

   // Test
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->startReadingDIDs() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the startReadingDIDs method with 1 event configured must result in a call to collectDIDsAsync
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTResponseOnEventDIDScheduler, startReadingDIDs_startCollecting )
{
   ChangeOfDataIdentifierEvent event { 1U, 0U, {} };

   // Configure 1 event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event ) ) );

   // collectDIDsAsync must be called
   EXPECT_CALL( *m_MockROECollectionStrategyDID, collectDIDsAsync( _ ) )
   .WillOnce( Return( DIA_SUCCESS ) );

   // Test
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->startReadingDIDs() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the postponeEvent method with the same twice
/// Expected result:
///    (void) - For coverage
TEST_F( UTResponseOnEventDIDScheduler, postponeEvent_alreadyPostponed )
{
   uint16_t const postponedDID { 1U };

   // Postpone event 1
   m_ResponseOnEventDIDScheduler->postponeEvent( postponedDID, {} );

   // Check event 1 is postponed
   EXPECT_EQ( true, m_ResponseOnEventDIDScheduler->isEventPostponed( postponedDID ) );

   // Test (for coverage)
   m_ResponseOnEventDIDScheduler->postponeEvent( postponedDID, {} );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the isEventPostponed method with no events postponed must result false being returned
/// Expected result:
///    false
TEST_F( UTResponseOnEventDIDScheduler, isEventPostponed_eventNotPostponed )
{
   uint16_t const testDID { 1U };

   // Test
   EXPECT_EQ( false, m_ResponseOnEventDIDScheduler->isEventPostponed( testDID ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the isEventPostponed method with a specific not postponed event must result false being returned
/// Expected result:
///    false
TEST_F( UTResponseOnEventDIDScheduler, isEventPostponed_noEvents )
{
   uint16_t const postponedDID { 1U };
   uint16_t const testDID { 2U };

   // Postpone event 1
   m_ResponseOnEventDIDScheduler->postponeEvent( postponedDID, {} );

   // Check event 1 is postponed
   EXPECT_EQ( true, m_ResponseOnEventDIDScheduler->isEventPostponed( postponedDID ) );

   // Test
   EXPECT_EQ( false, m_ResponseOnEventDIDScheduler->isEventPostponed( testDID ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the isEventPostponed method with a specific postponed event must result true being returned
/// Expected result:
///    true
TEST_F( UTResponseOnEventDIDScheduler, isEventPostponed_eventPostponed )
{
   uint16_t const postponedDID { 1U };

   // Postpone event 1
   m_ResponseOnEventDIDScheduler->postponeEvent( postponedDID, {} );

   // Test
   EXPECT_EQ( true, m_ResponseOnEventDIDScheduler->isEventPostponed( postponedDID ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the collectAllActiveDIDsForQuery method with no events configured must result in a empty vector returned
/// Expected result:
///    true
TEST_F( UTResponseOnEventDIDScheduler, collectAllActiveDIDsForQuery_noEvents )
{
   // Check events count
   EXPECT_EQ( 0U, m_ResponseOnEventDIDScheduler->getNumberOfConfiguredEvents() );

   // Test
   EXPECT_EQ( true, m_ResponseOnEventDIDScheduler->collectAllActiveDIDsForQuery().empty() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the collectAllActiveDIDsForQuery method with 1 non postponed event configured must result in a 1 item vector returned
/// Expected result:
///    1
TEST_F( UTResponseOnEventDIDScheduler, collectAllActiveDIDsForQuery_nonePostponedEvent )
{
   ChangeOfDataIdentifierEvent event { 1U, 0U, {} };

   // Configure 1 event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event ) ) );

   // Test
   EXPECT_EQ( 1U, m_ResponseOnEventDIDScheduler->collectAllActiveDIDsForQuery().size() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the collectAllActiveDIDsForQuery method with 1 non postponed event and one postponed event configured must result in a 1 item vector returned
/// Expected result:
///    1
TEST_F( UTResponseOnEventDIDScheduler, collectAllActiveDIDsForQuery_postponedEvents )
{
   uint16_t const              event_1_DID { 1U };
   ChangeOfDataIdentifierEvent event_1 { event_1_DID, 0U, {} };
   ChangeOfDataIdentifierEvent event_2 { 2U, 0U, {} };

   // Configure 1 event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event_1 ) ) );

   // Configure 1 event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event_2 ) ) );

   // Postpone event 1
   m_ResponseOnEventDIDScheduler->postponeEvent( event_1_DID, {} );

   // Check event 1 is postponed
   EXPECT_EQ( true, m_ResponseOnEventDIDScheduler->isEventPostponed( event_1_DID ) );

   // Test
   EXPECT_EQ( 1U, m_ResponseOnEventDIDScheduler->collectAllActiveDIDsForQuery().size() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the clear method must clear specific data
/// Expected result:
///    (void) - Specific containers and values are cleared
TEST_F( UTResponseOnEventDIDScheduler, clear_dataClear )
{
   // Test
   m_ResponseOnEventDIDScheduler->clear();

   // Sanity checks
   ASSERT_TRUE( 0U == m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo.size() );
   ASSERT_TRUE( 0U == m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventLookup.size() );
   ASSERT_TRUE( 0U == m_ResponseOnEventDIDScheduler->getNumberOfConfiguredEvents() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the clearCachedDataForAllDIDs method must mark all configured events empty
/// Expected result:
///    (void) - All configured events are marked as empty
TEST_F( UTResponseOnEventDIDScheduler, clearCachedDataForAllDIDs_eventsAreEmpty )
{
   uint16_t const              event_1_DID { 1U };
   uint16_t const              event_2_DID { 2U };
   ChangeOfDataIdentifierEvent event_1 { event_1_DID, 0U, {} };
   ChangeOfDataIdentifierEvent event_2 { event_2_DID, 0U, {} };

   // Configure event 1
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event_1 ) ) );

   // Configure event 2
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event_2 ) ) );

   // Query the configured event
   ChangeOfDataIdentifierEvent* configuredEvent_1 { m_ResponseOnEventDIDScheduler->findConfiguredEvent( event_1_DID ) };

   ASSERT_TRUE( nullptr != configuredEvent_1 );

   // Mark first event as not empty manually
   configuredEvent_1->setIsEmpty( false );

   // Query the configured event
   ChangeOfDataIdentifierEvent* configuredEvent_2 { m_ResponseOnEventDIDScheduler->findConfiguredEvent( event_2_DID ) };

   ASSERT_TRUE( nullptr != configuredEvent_2 );

   // Mark second event as not empty manually
   configuredEvent_2->setIsEmpty( false );

   // Test
   m_ResponseOnEventDIDScheduler->clearCachedDataForAllDIDs();

   // Check that the first event was marked as empty
   EXPECT_EQ( true, configuredEvent_1->isEmpty() );

   // Check that the second event was marked as empty
   EXPECT_EQ( true, configuredEvent_2->isEmpty() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling onDIDsRead method findConfiguredEvent returns nullptr
/// Expected result:
///    (void) Failed to find event on read DID response processing
TEST_F( UTResponseOnEventDIDScheduler, onDIDsRead_event_nullptr )
{
   // Set Strategy
   ROECollectionStrategyDID::ROECollectionStrategyDIDItem              items1;
   std::vector<ROECollectionStrategyDID::ROECollectionStrategyDIDItem> items;

   items.push_back( items1 );

   // Test
   m_ResponseOnEventDIDScheduler->onDIDsRead( items );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling onDIDsRead method findConfiguredEvent cached not changed
/// Expected result:
///    (void) bHasChanged false, DID cached has not changed
TEST_F( UTResponseOnEventDIDScheduler, onDIDsRead_event_changed_false )
{
   uint16_t const              eventDID { 1U };
   ChangeOfDataIdentifierEvent event { eventDID, 0U, {} };

   // Configure 1 event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event ) ) );

   // Check if event is configured
   ASSERT_EQ( true, m_ResponseOnEventDIDScheduler->hasEventConfiguredForDID( eventDID ) );

   // Set DID items
   ROECollectionStrategyDID::ROECollectionStrategyDIDItem              items1 { eventDID, {} };
   std::vector<ROECollectionStrategyDID::ROECollectionStrategyDIDItem> items;

   items.push_back( items1 );

   // Test
   m_ResponseOnEventDIDScheduler->onDIDsRead( items );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling onDIDsRead method findConfiguredEvent event changed
/// Expected result:
///    (void) bHasChanged true, DID cached has changed
TEST_F( UTResponseOnEventDIDScheduler, onDIDsRead_event_changed_true )
{
   uint16_t const              eventDID { 1U };
   ChangeOfDataIdentifierEvent event { eventDID, 0U, {} };

   // set data manually
   event.setData( { (uint8_t) 0x00U, (uint8_t) 0x01U, (uint8_t) 0x03U } );

   // Configure 1 event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event ) ) );

   // Check if event is configured
   ASSERT_EQ( true, m_ResponseOnEventDIDScheduler->hasEventConfiguredForDID( eventDID ) );

   // Find eventDID
   auto* event_p = m_ResponseOnEventDIDScheduler->findConfiguredEvent( eventDID );

   ASSERT_NE( nullptr, event_p );

   // Mark event as not empty manually
   event_p->setIsEmpty( false );

   // Set DID items
   ROECollectionStrategyDID::ROECollectionStrategyDIDItem              items1 { eventDID, { (uint8_t) 0x00U, (uint8_t) 0x02U, (uint8_t) 0x04U } };
   ROECollectionStrategyDID::ROECollectionStrategyDIDItem              items2 { eventDID, { (uint8_t) 0x01U, (uint8_t) 0x02U, (uint8_t) 0x03U } };
   std::vector<ROECollectionStrategyDID::ROECollectionStrategyDIDItem> items;

   items.push_back( items1 );
   items.push_back( items2 );

   // Force postEventOnConversationManagerThread to return DIA_FAILED, be setting getInstanceOfEngineManager to return nullptr
   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;

   // check EngineManager instance
   ASSERT_EQ( nullptr, engine::getInstanceOfEngineManager() );

   // Test
   m_ResponseOnEventDIDScheduler->onDIDsRead( items );

   // Find eventDID
   event_p = m_ResponseOnEventDIDScheduler->findConfiguredEvent( eventDID );

   // Test did cached data
   auto rData = event_p->getData();

   EXPECT_EQ( 3U, rData.size() );
   EXPECT_EQ( 0x01U, rData[0] );
   EXPECT_EQ( 0x02U, rData[1] );
   EXPECT_EQ( 0x03U, rData[2] );

   engine::MockEngineManager::s_settings.m_useMockSingleton         = false;
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling onDIDsRead method findConfiguredEvent event changed
/// Expected result:
///    (void) bHasChanged true, DID cached has changed
TEST_F( UTResponseOnEventDIDScheduler, onDIDsRead_event_changed_true_postFunctorEventOnConversationManagerThread_success )
{
   uint16_t const              eventDID { 1U };
   ChangeOfDataIdentifierEvent event { eventDID, 0U, {} };

   // set data manually
   event.setData( { (uint8_t) 0x00U, (uint8_t) 0x01U, (uint8_t) 0x03U } );

   // Configure 1 event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event ) ) );

   // Check if event is configured
   ASSERT_EQ( true, m_ResponseOnEventDIDScheduler->hasEventConfiguredForDID( eventDID ) );

   // Find eventDID
   auto* event_p = m_ResponseOnEventDIDScheduler->findConfiguredEvent( eventDID );

   ASSERT_NE( nullptr, event_p );

   // Mark event as not empty manually
   event_p->setIsEmpty( false );

   // Set DID items
   ROECollectionStrategyDID::ROECollectionStrategyDIDItem              items1 { eventDID, { (uint8_t) 0x00U, (uint8_t) 0x02U, (uint8_t) 0x04U } };
   ROECollectionStrategyDID::ROECollectionStrategyDIDItem              items2 { eventDID, { (uint8_t) 0x01U, (uint8_t) 0x02U, (uint8_t) 0x03U } };
   std::vector<ROECollectionStrategyDID::ROECollectionStrategyDIDItem> items;

   items.push_back( items1 );
   items.push_back( items2 );

   engine::dia_MockEngineUds* mock_EngineUds_p { nullptr };

   mock_EngineUds_p = static_cast<engine::dia_MockEngineUds*>( engine::UTgetInstanceOfEngineUDS() );
   ASSERT_NE( nullptr, mock_EngineUds_p );

   engine::MockEngineManager::s_settings.m_useMockSingleton = true;
   engine::MockEngineManager* mock_EngineManager_p { static_cast<engine::MockEngineManager*>( dia::engine::getInstanceOfEngineManager() ) };

   // check mock_EngineManager_p instance
   ASSERT_NE( nullptr, mock_EngineManager_p );

   std::shared_ptr<MyMockConversationManager> mock_ConversationManager_sp { std::make_shared<MyMockConversationManager>() };

   ASSERT_NE( nullptr, mock_ConversationManager_sp );
   EXPECT_CALL( *mock_ConversationManager_sp, postEvent( _, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_NE( nullptr, mock_EngineManager_p );

   mock_EngineUds_p->setConversationManager( mock_ConversationManager_sp );
   ASSERT_NE( nullptr, mock_EngineUds_p->getConversationManager() );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillRepeatedly( [this, mock_EngineUds_p]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mock_EngineUds_p;

            return DIA_SUCCESS;
         } );


   // Test
   m_ResponseOnEventDIDScheduler->onDIDsRead( items );

   // Find eventDID
   event_p = m_ResponseOnEventDIDScheduler->findConfiguredEvent( eventDID );

   // Test did cached data
   auto rData = event_p->getData();

   EXPECT_EQ( 3U, rData.size() );
   EXPECT_EQ( 0x01U, rData[0] );
   EXPECT_EQ( 0x02U, rData[1] );
   EXPECT_EQ( 0x03U, rData[2] );

   engine::MockEngineManager::s_settings.m_useMockSingleton         = false;
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling postOnChangeOfDataIdentifierEvent, has Event Configured For DID
/// Expected result:
/// Return DIA_SUCCESS
TEST_F( UTResponseOnEventDIDScheduler, postOnChangeOfDataIdentifierEvent_event_configured )
{
   uint16_t const              eventDID { 1U };
   ChangeOfDataIdentifierEvent event { eventDID, 0U, {} };

   // Configure 1 event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event ) ) );

   // OnChangeOfDataIdentifierEventParams
   ResponseOnEventScheduler::OnChangeOfDataIdentifierEventParams params { 1U, 0U, {} };

   // Test
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->postOnChangeOfDataIdentifierEvent( std::move( params ) ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling postOnChangeOfDataIdentifierEvent, reached max changeOfDataIdentifier events!
/// Expected result:
/// Return DIA_E_OUT_OF_RANGE
TEST_F( UTResponseOnEventDIDScheduler, postOnChangeOfDataIdentifierEvent_reached_max_events )
{
   // set maxNumChangeOfDataIdentifierEvent to 0
   m_ROEConfiguration.m_maxNumChangeOfDataIdentifierEvents = 0U;

   m_ResponseOnEventDIDScheduler = std::make_unique<ResponseOnEventDIDScheduler>( *m_MockROETimer, m_ROEConfiguration, m_MockROECollectionStrategyDID.get() );

   // OnChangeOfDataIdentifierEventParams
   ResponseOnEventScheduler::OnChangeOfDataIdentifierEventParams params { 1U, 0U, {} };

   // Test
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ResponseOnEventDIDScheduler->postOnChangeOfDataIdentifierEvent( std::move( params ) ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling triggerPostOnChangeOfDataIdentifierEvent success
/// Expected result:
/// Return DIA_SUCCESS
TEST_F( UTResponseOnEventDIDScheduler, triggerPostOnChangeOfDataIdentifierEvent_success )
{
   // use Mock Singleton
   engine::MockEngineManager::s_settings.m_useMockSingleton = true;
   engine::MockEngineManager* mock_engineManager_p = static_cast<engine::MockEngineManager*>( engine::getInstanceOfEngineManager() );

   EXPECT_CALL( *mock_engineManager_p, postEvent( _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );

   // OnChangeOfDataIdentifierEventParams
   ResponseOnEventScheduler::OnChangeOfDataIdentifierEventParams params { 1U, 0U, {} };

   // Test
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->triggerPostOnChangeOfDataIdentifierEvent( std::move( params ) ) );

   engine::releaseInstanceOfEngineManager();
   engine::MockEngineManager::s_settings.m_useMockSingleton = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling triggerPostOnChangeOfDataIdentifierEvent fail
/// Expected result:
/// Return DIA_FAILED
TEST_F( UTResponseOnEventDIDScheduler, triggerPostOnChangeOfDataIdentifierEvent_fail )
{
   // use Mock Singleton
   engine::MockEngineManager::s_settings.m_useMockSingleton = true;
   engine::MockEngineManager* mock_engineManager_p = static_cast<engine::MockEngineManager*>( engine::getInstanceOfEngineManager() );

   EXPECT_CALL( *mock_engineManager_p, postEvent( _ ) ).Times( 1 ).WillOnce( Return( DIA_FAILED ) );

   // OnChangeOfDataIdentifierEventParams
   ResponseOnEventScheduler::OnChangeOfDataIdentifierEventParams params { 1U, 0U, {} };

   // Test
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventDIDScheduler->triggerPostOnChangeOfDataIdentifierEvent( std::move( params ) ) );

   engine::releaseInstanceOfEngineManager();
   engine::MockEngineManager::s_settings.m_useMockSingleton = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling load method, no roeManager
/// Expected result:
/// Return iterator
TEST_F( UTResponseOnEventDIDScheduler, load_roeManager_nullptr )
{
   std::vector<uint8_t> Source { 1U };

   // Use mock singleton
   MockResponseOnEventManager::useMockSingleton         = true;
   MockResponseOnEventManager::preventSingletonCreation = true;

   // Assert behavior
   ASSERT_EQ( nullptr, getInstanceOfResponseOnEventManager() );

   // Test
   auto resultedIt = m_ResponseOnEventDIDScheduler->load( Source, Source.begin() );

   // Result check
   EXPECT_EQ( *Source.begin(), *resultedIt );

   // Reset to default singleton
   MockResponseOnEventManager::useMockSingleton         = false;
   MockResponseOnEventManager::preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling load method, empty Source
/// Expected result:
/// Return iterator
TEST_F( UTResponseOnEventDIDScheduler, load_deserialise_emptySource )
{
   std::vector<uint8_t>           Source {};
   std::vector<uint8_t>::iterator it {};

   // Test
   auto resultedIt = m_ResponseOnEventDIDScheduler->load( Source, it );

   // Result check
   EXPECT_EQ( it, resultedIt );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling load method, deserialise each did
/// Expected result:
/// Return iterator
TEST_F( UTResponseOnEventDIDScheduler, load_deserialise_each_did )
{
   std::vector<uint8_t> Source { 0x01U, 0x01U, 0x01U, 0x01U, 0x00U, 0x00U, 0x00U };

   // Test
   auto resultedIt = m_ResponseOnEventDIDScheduler->load( Source, Source.begin() );

   // Result check
   ASSERT_EQ( 0x00U, *resultedIt );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling load method, failed to add the ROE event
/// Expected result:
/// (void) Failed to add the ROE event read from persistency
TEST_F( UTResponseOnEventDIDScheduler, load_failed_to_add_roe_event )
{
   const size_t         parametersCount { 3U };
   std::vector<uint8_t> eventParameters {};

   for( size_t i = 0U; i < parametersCount; ++i )
   {
      eventParameters.push_back( static_cast<uint8_t>( 0U ) );
   }

   ChangeOfDataIdentifierEvent event { 1U, 0U, std::move( eventParameters ) };

   MockResponseOnEventManager::useMockSingleton = true;
   std::shared_ptr<MockResponseOnEventManager> mock_roeManager_sp { std::dynamic_pointer_cast<MockResponseOnEventManager>( getInstanceOfResponseOnEventManager() ) };

   ASSERT_NE( nullptr, mock_roeManager_sp );

   // Add 1 event
   m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsCount.fetch_add( 4U );
   m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo.push_back( std::move( event ) );
   m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo.push_back( ChangeOfDataIdentifierEvent { 2U, 0U, {} } );
   m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo.push_back( ChangeOfDataIdentifierEvent { 3U, 0U, {} } );
   m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo.push_back( ChangeOfDataIdentifierEvent { 4U, 0U, {} } );

   // Sanity check
   ASSERT_EQ( 4U, m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo.size() );

   // Set required values to enable serialization
   mock_roeManager_sp->m_isStoreRequired.exchange( true );
   mock_roeManager_sp->m_windowTime.exchange( EventWindowType::infiniteTimeToResponse );

   // Output vector
   std::vector<uint8_t> db {};

   // Test
   m_ResponseOnEventDIDScheduler->save( db );

   // Test
   m_ResponseOnEventDIDScheduler->load( db, db.begin() );

   MockResponseOnEventManager::useMockSingleton = false;
}


//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling save method, no roeManager
/// Expected result:
/// (void) could not get ROEManager instance
TEST_F( UTResponseOnEventDIDScheduler, save_roeManager_nullptr )
{
   std::vector<uint8_t> db {};

   // use Mock Singleton, getInstace returns nullptr
   MockResponseOnEventManager::useMockSingleton         = true;
   MockResponseOnEventManager::preventSingletonCreation = true;

   // Assert behavior
   ASSERT_EQ( nullptr, getInstanceOfResponseOnEventManager() );

   // Test
   m_ResponseOnEventDIDScheduler->save( db );

   // Check result
   ASSERT_EQ( 0U, db.size() );

   // Reset to default singleton
   MockResponseOnEventManager::useMockSingleton         = false;
   MockResponseOnEventManager::preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling save method, no currentNumberOfConfiguredEvent
/// Expected result:
/// (void) Clearing the data from persistency file...
TEST_F( UTResponseOnEventDIDScheduler, save_no_event )
{
   std::vector<uint8_t> db {};

   // Test
   m_ResponseOnEventDIDScheduler->save( db );

   // Check result
   ASSERT_EQ( sizeof( TesterSA ) + sizeof( TesterPriority ) + sizeof( uint32_t ), db.size() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling save method, serialize
/// Expected result:
/// (void) serialize tester, priority, num of config events
TEST_F( UTResponseOnEventDIDScheduler, save_serialize )
{
   const size_t         parametersCount { 3U };
   std::vector<uint8_t> eventParameters {};

   for( size_t i = 0; i < parametersCount; ++i )
   {
      eventParameters.push_back( static_cast<uint8_t>( 0U ) );
   }

   ChangeOfDataIdentifierEvent event { 1U, 0U, std::move( eventParameters ) };

   MockResponseOnEventManager::useMockSingleton = true;
   std::shared_ptr<MockResponseOnEventManager> mock_roeManager_sp { std::dynamic_pointer_cast<MockResponseOnEventManager>( getInstanceOfResponseOnEventManager() ) };

   ASSERT_NE( nullptr, mock_roeManager_sp );

   // Add 1 event
   m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsCount.fetch_add( 1U );
   m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo.push_back( std::move( event ) );

   // Sanity check
   ASSERT_EQ( 1U, m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo.size() );

   // Set required values to enable serialization
   mock_roeManager_sp->m_isStoreRequired.exchange( true );
   mock_roeManager_sp->m_windowTime.exchange( EventWindowType::infiniteTimeToResponse );

   // Output vector
   std::vector<uint8_t> db {};

   // Test
   m_ResponseOnEventDIDScheduler->save( db );

   // Calculate expected serialized size(in bytes)
   const size_t expectedSerializationSize {
      // Header size
      sizeof( TesterSA )
      + sizeof( TesterPriority )
      + sizeof( uint32_t )
      // Per serialized event
      + ( sizeof( uint16_t ) + sizeof( uint8_t ) + sizeof( std::size_t ) + ( parametersCount * sizeof( uint8_t ) ) )
   };

   // Check at least the header
   ASSERT_EQ( expectedSerializationSize, db.size() );

   MockResponseOnEventManager::useMockSingleton = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling vFsmStartScheduler method
/// Expected result:
/// (void) clearCachedDataForAllDIDs
TEST_F( UTResponseOnEventDIDScheduler, vFsmStartScheduler )
{
   ChangeOfDataIdentifierEvent event { 1U, 0U, {} };

   // Set cached data
   event.setData( { 1U, 2U } );

   // Configure 1 event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event ) ) );

   // Sanity check
   ASSERT_EQ( 1U, m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo.size() );
   ASSERT_EQ( 2U, m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo[0].getData().size() );
   ASSERT_EQ( static_cast<uint8_t>( 1U ), m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo[0].getData()[0] );
   ASSERT_EQ( static_cast<uint8_t>( 2U ), m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo[0].getData()[1] );

   // Test - should clear all configured
   m_ResponseOnEventDIDScheduler->vFsmStartScheduler( nullptr );

   // Cleard cached data test
   ASSERT_EQ( 1U, m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo.size() );
   ASSERT_EQ( 2U, m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo[0].getData().size() );
   ASSERT_EQ( static_cast<uint8_t>( 1U ), m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo[0].getData()[0] );
   ASSERT_EQ( static_cast<uint8_t>( 2U ), m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo[0].getData()[1] );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling event_compareDIDDataAndUpdate method
/// Expected result:
/// Return false
TEST_F( UTResponseOnEventDIDScheduler, event_compareDIDDataAndUpdate_f_data_is_empty )
{
   ChangeOfDataIdentifierEvent event { 1U, 0U, {} };

   event.setIsEmpty( false );

   ASSERT_EQ( false, event.isEmpty() );

   // test
   EXPECT_EQ( false, m_ResponseOnEventDIDScheduler->event_compareDIDDataAndUpdate( event, std::vector<uint8_t> {} ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling vFsmStopScheduler method
/// Expected result:
/// (void) Clearing postponed events
TEST_F( UTResponseOnEventDIDScheduler, vFsmStopScheduler )
{
   // Test
   m_ResponseOnEventDIDScheduler->vFsmStopScheduler( nullptr );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling vFsmOnChangeOfDataIdentifier method, pArg  is nullptr
/// Expected result:
/// (void) Invalid argument!
TEST_F( UTResponseOnEventDIDScheduler, vFsmOnChangeOfDataIdentifier_pArg_nullptr )
{
   const size_t noOfEventsBeforeTest { m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo.size() };

   // Test
   m_ResponseOnEventDIDScheduler->vFsmOnChangeOfDataIdentifier( nullptr );

   // No side effects check
   ASSERT_EQ( noOfEventsBeforeTest, m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsRepo.size() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling vFsmOnChangeOfDataIdentifier method, eventsCount is set to 10U
/// Expected result:
/// (void) getConfiguration().m_maxNumChangeOfDataIdentifierEvents < currentNumberOfConfiguredEvent true
TEST_F( UTResponseOnEventDIDScheduler, vFsmOnChangeOfDataIdentifier_numOfConfigEvent )
{
   std::vector<uint8_t> serviceParams { 0x00U };
   auto                 params_up = std::make_unique<ResponseOnEventScheduler::OnChangeOfDataIdentifierEventParams>( 1U, 0U, std::move( serviceParams ) );

   // Set manually the EventsCount to 10
   m_ResponseOnEventDIDScheduler->m_changeOfDataIdentifierEventsCount.exchange( 10U );

   // Check number of configured events
   EXPECT_EQ( 10U, m_ResponseOnEventDIDScheduler->getNumberOfConfiguredEvents() );

   // Test
   m_ResponseOnEventDIDScheduler->vFsmOnChangeOfDataIdentifier( params_up.release() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling vFsmOnChangeOfDataIdentifier method, failed to add new event, event already configured
/// Expected result:
/// (void) Unexpected! Failed to add new event!
TEST_F( UTResponseOnEventDIDScheduler, vFsmOnChangeOfDataIdentifier_event_already_configured )
{
   uint16_t                    eventDID { 1U };
   ChangeOfDataIdentifierEvent event { eventDID, 0U, { 0x00U } };

   // Configure 1 event
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->addNewEvent( std::move( event ) ) );

   // Check if event is configured
   ASSERT_EQ( true, m_ResponseOnEventDIDScheduler->hasEventConfiguredForDID( eventDID ) );

   std::vector<uint8_t> serviceParams { 0x00U };
   auto                 params_up = std::make_unique<ResponseOnEventScheduler::OnChangeOfDataIdentifierEventParams>( eventDID, 0U, std::move( serviceParams ) );

   // Test
   m_ResponseOnEventDIDScheduler->vFsmOnChangeOfDataIdentifier( params_up.release() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling vFsmOnChangeOfDataIdentifier method, event configured
/// Expected result:
/// (void) Add new event!
TEST_F( UTResponseOnEventDIDScheduler, vFsmOnChangeOfDataIdentifier_configure_event )
{
   uint16_t             eventDID { 1U };
   std::vector<uint8_t> serviceParams { 0x00U };
   auto                 params_up = std::make_unique<ResponseOnEventScheduler::OnChangeOfDataIdentifierEventParams>( eventDID, 0U, std::move( serviceParams ) );

   // Test
   m_ResponseOnEventDIDScheduler->vFsmOnChangeOfDataIdentifier( params_up.release() );

   // Check if event is correctly configured
   ASSERT_EQ( true, m_ResponseOnEventDIDScheduler->hasEventConfiguredForDID( eventDID ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling vFsmOnClear method
/// Expected result:
/// (void) clear()
TEST_F( UTResponseOnEventDIDScheduler, vFsmOnClear )
{
   // Test
   m_ResponseOnEventDIDScheduler->vFsmOnClear( nullptr );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling vOnTimerElapsed method
/// Expected result:
/// (void) postFunctorEventOnConversationManagerThread
TEST_F( UTResponseOnEventDIDScheduler, vOnTimerElapsed_fail )
{
   // Test
   m_ResponseOnEventDIDScheduler->vOnTimerElapsed( 0U );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling vOnTimerElapsed method
/// Expected result:
/// (void) postFunctorEventOnConversationManagerThread
TEST_F( UTResponseOnEventDIDScheduler, vOnTimerElapsed_success )
{
   engine::dia_MockEngineUds* mock_EngineUds_p { nullptr };

   mock_EngineUds_p = static_cast<engine::dia_MockEngineUds*>( engine::UTgetInstanceOfEngineUDS() );
   ASSERT_NE( nullptr, mock_EngineUds_p );

   engine::MockEngineManager::s_settings.m_useMockSingleton = true;
   engine::MockEngineManager* mock_EngineManager_p { static_cast<engine::MockEngineManager*>( dia::engine::getInstanceOfEngineManager() ) };

   // check mock_EngineManager_p instance
   ASSERT_NE( nullptr, mock_EngineManager_p );

   std::shared_ptr<MyMockConversationManager> mock_ConversationManager_sp { std::make_shared<MyMockConversationManager>() };

   ASSERT_NE( nullptr, mock_ConversationManager_sp );
   EXPECT_CALL( *mock_ConversationManager_sp, postEvent( _, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_NE( nullptr, mock_EngineManager_p );

   mock_EngineUds_p->setConversationManager( mock_ConversationManager_sp );
   ASSERT_NE( nullptr, mock_EngineUds_p->getConversationManager() );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillRepeatedly( [this, mock_EngineUds_p]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mock_EngineUds_p;

            return DIA_SUCCESS;
         } );

   // Test
   m_ResponseOnEventDIDScheduler->vOnTimerElapsed( 0U );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling handleNotPostponedEvents method
/// Expected result:
/// (void) postFunctorEvent
TEST_F( UTResponseOnEventDIDScheduler, handleNotPostponedEvents_success )
{
   // Test
   m_ResponseOnEventDIDScheduler->handleNotPostponedEvents();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling handleNotPostponedEvents method
/// Expected result:
/// (void) postFunctorEvent
TEST_F( UTResponseOnEventDIDScheduler, handleNotPostponedEvents_fail )
{
   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;

   EXPECT_EQ( nullptr, dia::engine::getInstanceOfEngineManager() );

   // Test
   m_ResponseOnEventDIDScheduler->handleNotPostponedEvents();

   engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling onDIDChanged method, Failed to send ServiceToRespondTo UDS request message
/// Expected result:
/// Return DIA_FAILED
TEST_F( UTResponseOnEventDIDScheduler, onDIDChanged_no_roeManager )
{
   MockResponseOnEventManager::useMockSingleton         = true;
   MockResponseOnEventManager::preventSingletonCreation = true;

   // check if getInstanceOfResponseOnEventManager() returns nullptr
   ASSERT_EQ( nullptr, getInstanceOfResponseOnEventManager() );

   ResponseOnEventServiceToRespondToRecord STRT {};

   // Test
   m_ResponseOnEventDIDScheduler->onDIDChanged( 0U, STRT );

   MockResponseOnEventManager::useMockSingleton         = false;
   MockResponseOnEventManager::preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling onDIDChanged method, failed to send ServiceToRespondTo UDS request message
/// Expected result:
/// (void)
TEST_F( UTResponseOnEventDIDScheduler, onDIDChanged_not_available )
{
   MockResponseOnEventManager::useMockSingleton = true;

   std::shared_ptr<MockResponseOnEventManager> mock_roeManager_sp { std::dynamic_pointer_cast<MockResponseOnEventManager>( getInstanceOfResponseOnEventManager() ) };

   ASSERT_NE( nullptr, mock_roeManager_sp );

   mock_roeManager_sp->m_startedByTesterSA = 1U;

   ResponseOnEventServiceToRespondToRecord STRT {};

   // Test
   m_ResponseOnEventDIDScheduler->onDIDChanged( 0U, STRT );

   MockResponseOnEventManager::useMockSingleton = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling onDIDChanged method, Failed to send ServiceToRespondTo UDS request message
/// Expected result:
/// Return DIA_SUCCESS
TEST_F( UTResponseOnEventDIDScheduler, onDIDChanged_success )
{
   engine::dia_MockEngineUds* mock_EngineUds_p { nullptr };

   mock_EngineUds_p = static_cast<engine::dia_MockEngineUds*>( engine::UTgetInstanceOfEngineUDS() );
   ASSERT_NE( nullptr, mock_EngineUds_p );

   MockResponseOnEventManager::useMockSingleton = true;

   std::shared_ptr<MockResponseOnEventManager> mock_roeManager_sp { std::dynamic_pointer_cast<MockResponseOnEventManager>( getInstanceOfResponseOnEventManager() ) };

   ASSERT_NE( nullptr, mock_roeManager_sp );

   mock_roeManager_sp->m_startedByTesterSA = 1U;

   doip::MockCommChannelDoIP::m_preventSingletonCreation = false;
   doip::MockCommChannelDoIP::m_useMockSingleton         = false;

   doip::CommChannelDoIP* commChannel_p { static_cast<doip::CommChannelDoIP*>( doip::getInstanceOfCommChannelDoIP() ) };

   ASSERT_NE( nullptr, commChannel_p );

   // set a sender, so that checkDoIpChannelExists returns DIA_SUCCESS
   std::unique_ptr<doip::MockIDoIPSender> doIpSender { std::make_unique<doip::MockIDoIPSender>() };

   commChannel_p->setSender( doIpSender.release(), 1U );
   ASSERT_EQ( true, commChannel_p->isConnected( 1U ) );

   engine::MockEngineManager::s_settings.m_useMockSingleton = true;
   engine::MockEngineManager* mock_EngineManager_p { static_cast<engine::MockEngineManager*>( dia::engine::getInstanceOfEngineManager() ) };

   // check mock_EngineManager_p instance
   ASSERT_NE( nullptr, mock_EngineManager_p );

   std::shared_ptr<MyMockConversationManager> mock_ConversationManager_sp { std::make_shared<MyMockConversationManager>() };

   ASSERT_NE( nullptr, mock_ConversationManager_sp );

   std::shared_ptr<engine::Conversation> conversation_sp { std::make_shared<engine::Conversation>( std::string { "Conversation" } ) };

   ASSERT_NE( nullptr, conversation_sp );

   conversation_sp->setRequestStatus( false );
   EXPECT_EQ( false, conversation_sp->getRequestStatus() );

   mock_ConversationManager_sp->mock_setConversation( conversation_sp );

   mock_EngineUds_p->setConversationManager( mock_ConversationManager_sp );
   ASSERT_NE( nullptr, mock_EngineUds_p->getConversationManager() );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 2U )
   .WillRepeatedly( [this, mock_EngineUds_p]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mock_EngineUds_p;

            return DIA_SUCCESS;
         } );

   ResponseOnEventServiceToRespondToRecord STRT {};

   // Test
   m_ResponseOnEventDIDScheduler->onDIDChanged( 0U, STRT );

   MockResponseOnEventManager::useMockSingleton = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling handlePostponedEvents method, m_postponedEventsRepository is empty
/// Expected result:
/// Return DIA_E_NOT_FOUND
TEST_F( UTResponseOnEventDIDScheduler, handlePostponedEvents_empty_eventRepo )
{
   // check if m_postponedEventsRepository is empty
   ASSERT_EQ( true, m_ResponseOnEventDIDScheduler->m_postponedEventsRepository.empty() );

   // Test
   EXPECT_EQ( DIA_E_NOT_FOUND, m_ResponseOnEventDIDScheduler->handlePostponedEvents() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling handlePostponedEvents method, failed to processServiceToRespondTo
/// Expected result:
/// Return DIA_FAILED
TEST_F( UTResponseOnEventDIDScheduler, handlePostponedEvents_fail_roeManager_nullptr )
{
   uint16_t                                eventDID { 1U };
   uint8_t                                 eventSID { 0U };
   ResponseOnEventServiceToRespondToRecord STRT { eventSID, { 0x00, 0x01 } };

   // Configure PostponedOnChangeDIDEvent
   PostponedOnChangeDIDEvent postponedEvent { eventDID, std::move( STRT ) };

   m_ResponseOnEventDIDScheduler->m_postponedEventsRepository.push_back( postponedEvent );

   // check if m_postponedEventsRepository is 1U
   ASSERT_EQ( 1U, m_ResponseOnEventDIDScheduler->m_postponedEventsRepository.size() );

   MockResponseOnEventManager::useMockSingleton         = true;
   MockResponseOnEventManager::preventSingletonCreation = true;

   // check if getInstanceOfResponseOnEventManager() return nullptr
   ASSERT_EQ( nullptr, getInstanceOfResponseOnEventManager() );

   // Test
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventDIDScheduler->handlePostponedEvents() );

   MockResponseOnEventManager::useMockSingleton         = false;
   MockResponseOnEventManager::preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling handlePostponedEvents method, onTriggerOfSTRTFailed, remove postponed event
/// Expected result:
/// Return DIA_FAILED
TEST_F( UTResponseOnEventDIDScheduler, handlePostponedEvents_fail_roeManager_nullptr_2 )
{
   uint16_t                                eventDID { 1U };
   uint8_t                                 eventSID { 0U };
   ResponseOnEventServiceToRespondToRecord STRT { eventSID, { 0x00U, 0x01U } };

   // Configure PostponedOnChangeDIDEvent
   PostponedOnChangeDIDEvent postponedEvent { eventDID, std::move( STRT ) };

   m_ResponseOnEventDIDScheduler->m_postponedEventsRepository.push_back( postponedEvent );

   // check if m_postponedEventsRepository is 1U
   ASSERT_EQ( 1U, m_ResponseOnEventDIDScheduler->m_postponedEventsRepository.size() );

   MockResponseOnEventManager::useMockSingleton         = true;
   MockResponseOnEventManager::preventSingletonCreation = true;

   // check if getInstanceOfResponseOnEventManager() return nullptr
   ASSERT_EQ( nullptr, getInstanceOfResponseOnEventManager() );

   // Test, append 3 times to trigger onTriggerOfSTRTFailed with true
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventDIDScheduler->handlePostponedEvents() );
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventDIDScheduler->handlePostponedEvents() );
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventDIDScheduler->handlePostponedEvents() );

   MockResponseOnEventManager::useMockSingleton         = false;
   MockResponseOnEventManager::preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling handlePostponedEvents method, could not trigger postponed event
/// Expected result:
/// Return DIA_E_NOT_AVAILABLE
TEST_F( UTResponseOnEventDIDScheduler, handlePostponedEvents_no_DoIpChannel )
{
   uint16_t const                          eventDID { 1U };
   uint8_t const                           eventSID { 0U };
   ResponseOnEventServiceToRespondToRecord STRT { eventSID, { 0x00U, 0x01U } };
   PostponedOnChangeDIDEvent               postponedEvent { eventDID, std::move( STRT ) };

   // Add new event
   m_ResponseOnEventDIDScheduler->m_postponedEventsRepository.push_back( std::move( postponedEvent ) );

   // check if m_postponedEventsRepository is 1U
   ASSERT_EQ( 1U, m_ResponseOnEventDIDScheduler->m_postponedEventsRepository.size() );

   // Test
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_ResponseOnEventDIDScheduler->handlePostponedEvents() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling handlePostponedEvents method: successfully processed postponed event
/// Expected result:
/// Return DIA_SUCCESS
TEST_F( UTResponseOnEventDIDScheduler, handlePostponedEvents_success )
{
   uint16_t const                          eventDID { 1U };
   uint8_t const                           eventSID { 0U };
   ResponseOnEventServiceToRespondToRecord STRT { eventSID, { 0x00U, 0x01U } };
   PostponedOnChangeDIDEvent               postponedEvent { eventDID, std::move( STRT ) };

   // Add new event
   m_ResponseOnEventDIDScheduler->m_postponedEventsRepository.push_back( std::move( postponedEvent ) );

   // check if m_postponedEventsRepository is 1U
   ASSERT_EQ( 1U, m_ResponseOnEventDIDScheduler->m_postponedEventsRepository.size() );

   // set ROEManager Tester Address
   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   ASSERT_NE( nullptr, roeManager_sp );

   roeManager_sp->setLastStartedByTesterSA( 0x747U );
   ASSERT_EQ( 0x747U, roeManager_sp->getLastStartedByTesterSA() );

   doip::MockCommChannelDoIP::m_preventSingletonCreation = false;
   doip::MockCommChannelDoIP::m_useMockSingleton         = false;

   doip::CommChannelDoIP* commChannel = doip::getInstanceOfCommChannelDoIP();

   ASSERT_NE( nullptr, commChannel );

   // set a sender, so that checkDoIpChannelExists returns DIA_SUCCESS
   std::unique_ptr<doip::MockIDoIPSender> doIpSender { std::make_unique<doip::MockIDoIPSender>() };

   commChannel->setSender( doIpSender.release(), 0x747U );
   ASSERT_EQ( true, commChannel->isConnected( 0x747U ) );

   // set in the checkConversationIsPossible(), getRequestStatus() to return DIA_SUCCESS
   engine::dia_MockEngineUds::useMockSingleton = true;

   std::shared_ptr<engine::Conversation> conversation_sp { std::make_shared<engine::Conversation>( std::string { "Conversation" } ) };

   conversation_sp->setTesterAddress( 0x474U );
   ASSERT_EQ( 0x474U, conversation_sp->getTesterAddress() );

   // false:  Tester has no Conversation
   conversation_sp->setRequestStatus( false );
   ASSERT_EQ( false, conversation_sp->getRequestStatus() );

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

   engine::MockEngineManager::s_settings.m_useMockSingleton = true;
   engine::MockEngineManager* mock_EngineManager_p = static_cast<engine::MockEngineManager*>( dia::engine::getInstanceOfEngineManager() );

   ASSERT_NE( nullptr, mock_EngineManager_p );

   EXPECT_CALL( *mock_EngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 2 )
   .WillRepeatedly( [this, mock_EngineUds_p]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mock_EngineUds_p;

            return DIA_SUCCESS;
         } );

   // Test
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventDIDScheduler->handlePostponedEvents() );

   // check if the event was removed from the repo after successfully processed
   ASSERT_EQ( 0U, m_ResponseOnEventDIDScheduler->m_postponedEventsRepository.size() );

   doip::releaseInstanceOfCommChannelDoIP();
   releaseInstanceOfResponseOnEventManager();
   engine::UTreleaseInstanceOfEngineUDS();
   engine::releaseInstanceOfEngineManager();
   commChannel          = nullptr;
   roeManager_sp        = nullptr;
   mock_EngineUds_p     = nullptr;
   mock_EngineManager_p = nullptr;
}

} // namespace roe

} // namespace dia
