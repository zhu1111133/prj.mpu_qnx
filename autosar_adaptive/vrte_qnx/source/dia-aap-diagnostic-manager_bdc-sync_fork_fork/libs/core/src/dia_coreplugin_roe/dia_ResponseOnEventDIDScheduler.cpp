/*!
 * \file       dia_ResponseOnEventDIDScheduler.cpp
 *
 * \brief      DID Scheduler class
 *
 * \details    DID Scheduler class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_ResponseOnEventDIDScheduler.h"
#include "dia_ResponseOnEventManager.h"
#include "dia_ResponseOnEventConfiguration.h"
#include <dia_core_macros.h> // for CTC annotation
#include <dia_EngineManager.h>

namespace dia {

namespace roe {

// ------------------------------------------------------------------------------------------------

tDiaResult ResponseOnEventDIDScheduler::setup()
{
   DIA_TR_SCOPE();

   return ResponseOnEventScheduler::setup();
}

// ------------------------------------------------------------------------------------------------

tDiaResult ResponseOnEventDIDScheduler::tearDown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult ResponseOnEventDIDScheduler::addNewEventFromPersistency( ChangeOfDataIdentifierEvent&& f_newEvent )
{
   DIA_TR_SCOPE();

   if( true == hasEventConfiguredForDID( f_newEvent.getDID() ) )
   {
      DIA_TR_WRN( "Event already configured for DID: %hu", f_newEvent.getDID() );

      return DIA_E_ALREADY_EXISTS;
   }

   const uint32_t currentEventsCount { 1U + m_changeOfDataIdentifierEventsCount.fetch_add( 1U ) };

   if( currentEventsCount > getConfiguration().m_maxNumChangeOfDataIdentifierEvents )
   {
      DIA_TR_WRN( "Reached max changeOfDataIdentifier events!" );
      ( void ) m_changeOfDataIdentifierEventsCount.fetch_sub( 1U );

      return DIA_E_OUT_OF_RANGE;
   }

   return addNewEvent( std::move( f_newEvent ) );
}

// ------------------------------------------------------------------------------------------------

tDiaResult ResponseOnEventDIDScheduler::addNewEvent( ChangeOfDataIdentifierEvent&& f_newEvent )
{
   DIA_TR_SCOPE();

   // make sure it starts as an empty event
   f_newEvent.setIsEmpty( true );

   const uint16_t did { f_newEvent.getDID() };

   { // critical section
      std::unique_lock<std::shared_mutex> lock { m_changeOfDataIdentifierEventsMutex };

      if( nullptr != findConfiguredEvent( did ) )
      {
         DIA_TR_WRN( "Event for DID:%hu already configured!", did );

         return DIA_E_ALREADY_EXISTS;
      }

      // add the new event to repo
      ( void ) m_changeOfDataIdentifierEventsRepo.push_back( std::move( f_newEvent ) );

      // add lookup value
      ( void ) m_changeOfDataIdentifierEventLookup.insert( { did, m_changeOfDataIdentifierEventsRepo.size() - 1U } );
   }

   DIA_TR_INF( "Configured new event for DID:%x", static_cast<int32_t>( did ) );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

// RULECHECKER_comment(2, 56, check_max_control_nesting_depth, "legacy code, to be further analyzed, see PWI #38183", true);
// RULECHECKER_comment(1, 56, check_max_cyclomatic_complexity, "legacy code, to be further analyzed, see PWI #38183", true);
void ResponseOnEventDIDScheduler::onDIDsRead( std::vector<ROECollectionStrategyDID::ROECollectionStrategyDIDItem>& f_items )
{
   DIA_TR_SCOPE();

   std::shared_lock<std::shared_mutex> lock { m_changeOfDataIdentifierEventsMutex };

   if( m_changeOfDataIdentifierEventsRepo.size() != f_items.size() )
   {
      // TODO: how to handle?
      DIA_TR_WRN( "MISMATCH: Number of requested DID values %llu -- received number of DID values %llu", m_changeOfDataIdentifierEventsRepo.size(), f_items.size() );
   }

   bool bHasChanged { false };

   // TODO: we need to check if the order of the DIDs is preserved!
   // as ISO specifies that the DID change detection must be performed in the order the events were configured(added)
   for( auto& item : f_items )
   {
      auto* event_p = findConfiguredEvent( item.getDID() );

      if( nullptr == event_p )
      {
         DIA_TR_WRN( "Failed to find event on read DID response processing! DID[%hu]", item.getDID() );
         continue;
      }

      // the configured event
      ChangeOfDataIdentifierEvent& event { *event_p };

      // if a change was detected in the previous loop we dont look for an other
      // at most one UDS response should be triggered each scheduler tick
      // we dont use queue for the rest so we discard them
      if( false == bHasChanged )
      {
         bHasChanged = event_compareDIDDataAndUpdate( event, std::move( item.releaseData() ) );

         if( bHasChanged )
         {
            DIA_TR_INF( "DID [%hu] has changed!", item.getDID() );
            const auto result = postFunctorEventOnConversationManagerThread( [this, key = event.getDID(), strt = event.getSTRT()]() mutable
                  {
                     onDIDChanged( key, std::move( strt ) );
                  } );

            if( DIA_SUCCESS != result )
            {
               DIA_TR_ERR( "Failed to post event on EngineManager!" );
            }
         }
      }
      else
      {
         // we only update the event DID cached data
         event_update( event, std::move( item.releaseData() ) );
      }
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult ResponseOnEventDIDScheduler::postOnChangeOfDataIdentifierEvent( OnChangeOfDataIdentifierEventParams&& f_params )
{
   DIA_TR_SCOPE();

   if( true == hasEventConfiguredForDID( f_params.getDID() ) )
   {
      DIA_TR_WRN( "Event already configured for DID: %hu", f_params.getDID() );

      // @QUESTION: should we return different result in this case??
      return DIA_SUCCESS;
   }

   const uint32_t currentEventsCount { 1U + m_changeOfDataIdentifierEventsCount.fetch_add( 1U ) };

   if( currentEventsCount > getConfiguration().m_maxNumChangeOfDataIdentifierEvents )
   {
      DIA_TR_WRN( "Reached max changeOfDataIdentifier events!" );
      ( void ) m_changeOfDataIdentifierEventsCount.fetch_sub( 1U );

      return DIA_E_OUT_OF_RANGE;
   }

   return triggerPostOnChangeOfDataIdentifierEvent( std::move( f_params ) );
}

// ------------------------------------------------------------------------------------------------

tDiaResult ResponseOnEventDIDScheduler::triggerPostOnChangeOfDataIdentifierEvent( OnChangeOfDataIdentifierEventParams&& f_params ) const
{
   DIA_TR_SCOPE();

   std::unique_ptr<OnChangeOfDataIdentifierEventParams> eventArgs_up { std::make_unique<OnChangeOfDataIdentifierEventParams>( std::move( f_params ) ) };

   OnChangeOfDataIdentifierEventParams* params_p { eventArgs_up.release() };
   const tDiaResult                     result { postEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evOnChangeOfDataIdentifier, params_p ) };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to post the onChangeOfDataIdenitifier event!" );

      delete params_p;
   }

   return result;
}

// ------------------------------------------------------------------------------------------------

// RULECHECKER_comment(1, 46, check_max_control_nesting_depth, "legacy code, to be further analyzed, see PWI #38183", true);
std::vector<uint8_t>::iterator ResponseOnEventDIDScheduler::load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
{
   DIA_TR_SCOPE();

   clear();

   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   if( nullptr != roeManager_sp )
   {
      // deserialize tester address
      TesterSA testerAddress { 0U };

      f_it = persistence::IPersistentObject::deserialise( testerAddress, f_source, f_it );
      roeManager_sp->setLastStartedByTesterSA( testerAddress );

      // deserialize tester priority
      TesterPriority tPriority { 0U };
      f_it = persistence::IPersistentObject::deserialise( tPriority, f_source, f_it );
      roeManager_sp->setLastStartedByTesterPriority( tPriority );

      // deserialize the number of configured DIDs
      uint32_t persistedEventsCount { 0U };
      f_it = persistence::IPersistentObject::deserialise( persistedEventsCount, f_source, f_it );

      // deserialize each configured did
      for(uint32_t i { 0U }; i < persistedEventsCount; ++i)
      {
         ChangeOfDataIdentifierEvent eventData {};
         f_it = eventData.load( f_source, f_it );

         // add the persisted event into the ROE internal cache
         const tDiaResult result { addNewEventFromPersistency( std::move( eventData ) ) };

         if( ( DIA_SUCCESS != result ) && ( DIA_E_ALREADY_EXISTS != result ) )
         {
            DIA_TR_ERR( "Failed to add the ROE event read from persistency" );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "Error when trying to load the peristent data: could not get ROEManager instance" );
   }

   return f_it;
}

// ------------------------------------------------------------------------------------------------

void ResponseOnEventDIDScheduler::save( std::vector<uint8_t>& f_db )
{
   DIA_TR_SCOPE();

   const uint32_t currentNumberOfConfiguredEvent { getNumberOfConfiguredEvents() };

   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   if( nullptr == roeManager_sp )
   {
      DIA_TR_ERR( "Error when trying to save the peristent data: could not get ROEManager instance" );

      return;
   }

   if( ( 0U < currentNumberOfConfiguredEvent ) && ( roeManager_sp->getStorageState() ) &&
       ( EventWindowType::infiniteTimeToResponse == roeManager_sp->getWindowTime() ) )
   {
      // serialize tester address
      persistence::IPersistentObject::serialise<TesterSA>( f_db, roeManager_sp->getLastStartedByTesterSA() );

      // serialize tester priority
      persistence::IPersistentObject::serialise<TesterPriority>( f_db, roeManager_sp->getLastStartedByTesterPriority() );

      // serialize the number of configured DIDs
      persistence::IPersistentObject::serialise<uint32_t>( f_db, currentNumberOfConfiguredEvent );

      std::unique_lock<std::shared_mutex> lock { m_changeOfDataIdentifierEventsMutex };

      // serialize each configured did
      for( auto& it : m_changeOfDataIdentifierEventsRepo )
      {
         it.save( f_db );
      }
   }
   else
   {
      DIA_TR_INF( "Clearing the data from persistency file..." );

      // save zeros for testerAddress, testerPriority and currentNumberOfConfiguredEvent
      persistence::IPersistentObject::serialise<TesterSA>( f_db, 0U );
      persistence::IPersistentObject::serialise<TesterPriority>( f_db, 0U );
      persistence::IPersistentObject::serialise<uint32_t>( f_db, 0U );
   }
}

// ------------------------------------------------------------------------------------------------

void ResponseOnEventDIDScheduler::vFsmStartScheduler( void* f_arg_p )
{
   DIA_TR_SCOPE();

   clearCachedDataForAllDIDs();
   ResponseOnEventScheduler::vFsmStartScheduler( f_arg_p );
}

// ------------------------------------------------------------------------------------------------

void ResponseOnEventDIDScheduler::vFsmStopScheduler( void* f_arg_p )
{
   DIA_TR_SCOPE();

   ResponseOnEventScheduler::vFsmStopScheduler( f_arg_p );

   NONCOVERED_BRANCH( UT cannot cover below method because the returning result is not tested )
      ( void ) postFunctorEventOnConversationManagerThread( [this]()
         {
            DIA_TR_INF( "Clearing %llu postponed events.", m_postponedEventsRepository.size() );
            m_postponedEventsRepository.clear();
         } );
}

// ------------------------------------------------------------------------------------------------

// RULECHECKER_comment(2, 38, check_max_cyclomatic_complexity, "legacy code, to be further analyzed, see PWI #38183", true);
// RULECHECKER_comment(1, 38, check_cast_pointer_void, "legacy code, to be further analyzed for a solution, see PWI #38711", true);
void ResponseOnEventDIDScheduler::vFsmOnChangeOfDataIdentifier( void* f_arg_p )
{
   DIA_TR_SCOPE();

   if( nullptr == f_arg_p )
   {
      DIA_TR_ERR( "Invalid argument!" );

      return;
   }

   std::unique_ptr<OnChangeOfDataIdentifierEventParams> params {};

   NONCOVERED_BRANCH( UT cannot cover true state because we cannot make the below cast to fail )
   params.reset( static_cast<OnChangeOfDataIdentifierEventParams*>( f_arg_p ) );

   if( nullptr == params )
   {
      DIA_TR_ERR( "Invalid arguments for this event!" );

      return;
   }

   // double check
   const uint32_t currentNumberOfConfiguredEvent { getNumberOfConfiguredEvents() };

   if( getConfiguration().m_maxNumChangeOfDataIdentifierEvents < currentNumberOfConfiguredEvent )
   {
      DIA_TR_ERR( "This should've not been issued!" );

      return;
   }

   const tDiaResult result { addNewEvent( { params->getDID(), params->getSTRT_SID(), std::move( params->releaseSTRT_Parameters() ) } ) };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Unexpected! Failed to add new event!" );
   }
}

// ------------------------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "f_arg_p is not used here, see PWI #27098", false);
void ResponseOnEventDIDScheduler::vFsmOnClear( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   clear();
}

// ------------------------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "f_id is not used here, see PWI #27098", false);
void ResponseOnEventDIDScheduler::vOnTimerElapsed( ukernel::TimerID /*f_id*/ )
{
   DIA_TR_SCOPE();

   const auto result = postFunctorEventOnConversationManagerThread( [this]()
         {
            // 1. handle postponed events
            tDiaResult result { handlePostponedEvents() };

            if( DIA_FAILED != result )
            {
               // 2. handle not postponed events
               handleNotPostponedEvents();
            }
            else
            {
               DIA_TR_ERR( "Failed to handle postponed events! remaining: %llu", m_postponedEventsRepository.size() );
            }
         } );

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to post event to ConversationManager!" );
   }
}

// ------------------------------------------------------------------------------------------------

void ResponseOnEventDIDScheduler::handleNotPostponedEvents()
{
   tDiaResult result = postFunctorEvent( [this]()
         {
            // start reading dids for the events not postponed
            const tDiaResult result{ startReadingDIDs() };

            if( DIA_SUCCESS != result )
            {
               DIA_TR_ERR( "Failed to read DIDs for active events!" );
            }
         } );

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to post event to EngineManager!" );
   }
}

// ------------------------------------------------------------------------------------------------

// RULECHECKER_comment(2, 15, check_max_control_nesting_depth, "legacy code, to be further analyzed, see PWI #38183", true);
// RULECHECKER_comment(1, 15, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
void ResponseOnEventDIDScheduler::onDIDChanged( uint16_t f_did, ResponseOnEventServiceToRespondToRecord f_strt )
{
   DIA_TR_SCOPE();

   const tDiaResult result { processServiceToRespondTo( f_strt ) };

   if( DIA_SUCCESS != result )
   {
      if( DIA_FAILED == result )
      {
         DIA_TR_ERR( "Failed to send ServiceToRespondTo UDS request message" );
      }
      else
      {
         postponeEvent( f_did, std::move( f_strt ) );
      }
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult ResponseOnEventDIDScheduler::startReadingDIDs()
{
   DIA_TR_SCOPE();

   std::vector<uint16_t> didsToQuery { collectAllActiveDIDsForQuery() };

   if( true == didsToQuery.empty() )
   {
      DIA_TR_INF( "No events found for DIDs query!" );

      return DIA_SUCCESS;
   }

   return m_readDIDStrategy_p->collectDIDsAsync( std::move( didsToQuery ) );
}

// ------------------------------------------------------------------------------------------------

std::vector<uint16_t> ResponseOnEventDIDScheduler::collectAllActiveDIDsForQuery()
{
   DIA_TR_SCOPE();

   std::vector<uint16_t> result {};

   std::shared_lock<std::shared_mutex> lock { m_changeOfDataIdentifierEventsMutex };

   if( false == m_changeOfDataIdentifierEventsRepo.empty() )
   {
      result.reserve( m_changeOfDataIdentifierEventsRepo.size() );

      for( const auto& item : m_changeOfDataIdentifierEventsRepo )
      {
         if( isEventPostponed( item.getDID() ) )
         {
            // ROE_Invariant_1 -> we can skip reading for
            // dids whome events are postponed

            continue;
         }

         result.push_back( item.getDID() );
      }
   }

   return result; // RVO expected
}

// ------------------------------------------------------------------------------------------------

void ResponseOnEventDIDScheduler::clear()
{
   DIA_TR_SCOPE();
   std::unique_lock<std::shared_mutex> lock { m_changeOfDataIdentifierEventsMutex };

   DIA_TR_INF( "About to clear %llu events!", m_changeOfDataIdentifierEventsRepo.size() );
   m_changeOfDataIdentifierEventsRepo.clear();
   m_changeOfDataIdentifierEventLookup.clear();
   m_changeOfDataIdentifierEventsCount.store( 0U );
}

// ------------------------------------------------------------------------------------------------

void ResponseOnEventDIDScheduler::clearCachedDataForAllDIDs()
{
   DIA_TR_SCOPE();

   std::unique_lock<std::shared_mutex> lock { m_changeOfDataIdentifierEventsMutex };

   for( auto& it : m_changeOfDataIdentifierEventsRepo )
   {
      // enough to set the event as empty
      it.setIsEmpty( true );
   }
}

// ------------------------------------------------------------------------------------------------

// RULECHECKER_comment(1, 37, check_max_control_nesting_depth, "legacy code, to be further analyzed, see PWI #38183", true);
bool ResponseOnEventDIDScheduler::event_compareDIDDataAndUpdate( ChangeOfDataIdentifierEvent& f_event, std::vector<uint8_t>&& f_data )
{
   DIA_TR_SCOPE();

   if( true == f_event.isEmpty() ) // unlikely
   {
      DIA_TR_INF( "Event is empty! DID:%hu", f_event.getDID() );

      // move the data in
      f_event.setData( std::move( f_data ) );
      f_event.setIsEmpty( false );

      // no change detected
      return false;
   }

   // assume that the DID data length will not change during runtime
   DIA_ASSERT( f_data.size() == f_event.getData().size() );

   bool bDifferenceFound { false };

   for( size_t i = 0U; i < f_data.size(); ++i )
   {
      // check for difference
      if( f_event.getData()[i] != f_data[i] )
      {
         DIA_TR_INF( "Difference[old:%d new:%d] found at byte %llu!", static_cast<int32_t>( f_event.getData()[i] ), static_cast<int32_t>( f_data[i] ), i );

         bDifferenceFound = true;
         break;
      }
   }

   // cache the new data
   f_event.setData( std::move( f_data ) );

   return bDifferenceFound;
}

// ------------------------------------------------------------------------------------------------

void ResponseOnEventDIDScheduler::event_update( ChangeOfDataIdentifierEvent& f_event, std::vector<uint8_t>&& f_data )
{
   DIA_TR_SCOPE();

   // move the data in
   f_event.setData( std::move( f_data ) );

   // if its empty mark it as not empty
   if( true == f_event.isEmpty() ) // unlikely
   {
      f_event.setIsEmpty( false );
   }
}

// ------------------------------------------------------------------------------------------------

uint32_t ResponseOnEventDIDScheduler::getNumberOfConfiguredEvents()
{
   return m_changeOfDataIdentifierEventsCount.load();
}

bool ResponseOnEventDIDScheduler::hasEventConfiguredForDID( uint16_t f_did )
{
   std::shared_lock<std::shared_mutex> lock { m_changeOfDataIdentifierEventsMutex };

   return nullptr != findConfiguredEvent( f_did );
}

// ------------------------------------------------------------------------------------------------

// RULECHECKER_comment(1, 15, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
void ResponseOnEventDIDScheduler::postponeEvent( uint16_t f_did, ResponseOnEventServiceToRespondToRecord f_strt )
{
   DIA_TR_SCOPE();

   if( isEventPostponed( f_did ) )
   {
      DIA_TR_INF( "Event already postponed DID:%hu", f_did );

      return;
   }

   m_postponedEventsRepository.push_back( { f_did, std::move( f_strt ) } );

   DIA_TR_INF( "Event postponed DID:%hu", f_did );
}

// ------------------------------------------------------------------------------------------------

bool ResponseOnEventDIDScheduler::isEventPostponed( uint16_t f_did ) const
{
   DIA_TR_SCOPE();

   for( const auto& it: m_postponedEventsRepository )
   {
      if( f_did == it.getDID() )
      {
         return true;
      }
   }

   return false;
}

// ------------------------------------------------------------------------------------------------

// RULECHECKER_comment(2, 43, check_max_control_nesting_depth, "legacy code, to be further analyzed, see PWI #38183", true);
// RULECHECKER_comment(1, 43, check_max_cyclomatic_complexity, "legacy code, to be further analyzed, see PWI #38183", true);
tDiaResult ResponseOnEventDIDScheduler::handlePostponedEvents()
{
   DIA_TR_SCOPE();

   if( m_postponedEventsRepository.empty() )
   {
      return DIA_E_NOT_FOUND;
   }

   // we attempt to trigger one postponed STRT at a time
   // because an std vector is used as the base events repo the order will be preserved
   // into the postponed events repo

   auto it = m_postponedEventsRepository.begin();

   const tDiaResult result { processServiceToRespondTo( it->getSTRT() ) };

   if( DIA_FAILED == result )
   {
      DIA_TR_ERR( "Failed to trigger postponed event %hu", it->getDID() );

      if( it->onTriggerOfSTRTFailed() )
      {
         DIA_TR_WRN( "Postponed event (DID:%hu) trigger failed %hu times! Removing it!", it->getDID(), it->getTriggerFailCount() );
         (void) m_postponedEventsRepository.erase( it );
      }

      return DIA_FAILED;
   }
   else if( DIA_E_NOT_AVAILABLE == result )
   {
      DIA_TR_ERR( "Could not trigger postponed event %hu", it->getDID() );

      return DIA_E_NOT_AVAILABLE;
   }
   else
   {
      DIA_TR_INF( "Postponed event triggered DID:%hu", it->getDID() );

      (void) m_postponedEventsRepository.erase( it );
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

} // namespace roe

} // namespace dia
