/*!
 * \file       dia_ResponseOnEventDIDScheduler.h
 *
 * \brief      DID Scheduler class
 *
 * \details    DID Scheduler class
 *
 * \invariant  ROE_Invariant_1 - the service used in the STRT(serviceToRespondTo)
 *                must be ReadDataByIdentifier(0x22).
 *             Due to ROE_Invariant_1, postponing of STRTs is not implemented through a
 *                queue mechanism but events that need to be triggered and not
 *                possible(eg due to no DoIp channel) are "marked" as postponed and so
 *                eaven if the same event must be triggered multiple times while it is postponed,
 *                it will only be triggered once as ReadDataByIdentifier will result in reading
 *                the latest data of the DID
 *             This grately reduces the complexity and the memory footprint
 *                of the postponing mechanism
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_RESPONSE_ON_EVENT_DID_SCHEDULER_H_INCLUDED
#define DIA_COREPLUGIN_RESPONSE_ON_EVENT_DID_SCHEDULER_H_INCLUDED

#include <dia_core.h>
#include <dia_Timer.h>
#include <dia_ISessionListener.h>
#include <dia_ITimerListener.h>

#include <atomic>
#include <map>

#include "dia_ResponseOnEventScheduler.h"
#include "dia_ROECollectionStrategyDID.h"
#include "dia_ROEChangeOfDataIdentifierEvent.h"

namespace dia {

namespace roe {

/* RULECHECKER_comment(2, 1, check_multiple_non_interface_bases, "Base classes are interfaces \
   with one or more pure virtual function, see PWI#35001", false); */
class ResponseOnEventDIDScheduler
   : public ResponseOnEventScheduler,
     public persistence::IPersistentObject
{
public:
   using PostponedEventsRepository = std::vector<PostponedOnChangeDIDEvent>;

   ResponseOnEventDIDScheduler( ResponseOnEventTimer& f_timer, ResponseOnEventConfiguration f_config, ROECollectionStrategyDID* f_strategy_p )
      : Object(),
        ukernel::Listener(),
        ResponseOnEventScheduler( f_timer, f_config, ESchedulerType::DIDScheduler ),
        persistence::IPersistentObject(),
        m_readDIDStrategy_p{ f_strategy_p }
   {
      DIA_TR_SCOPE();
   }

   ~ResponseOnEventDIDScheduler() override
   {
   }

   //! copy constructor no implementation
   ResponseOnEventDIDScheduler( const ResponseOnEventDIDScheduler& ) = delete;

   //! assignment operator no implementation
   ResponseOnEventDIDScheduler& operator=( const ResponseOnEventDIDScheduler& ) = delete;

   //! move constructor no implementation
   ResponseOnEventDIDScheduler( ResponseOnEventDIDScheduler&& ) = delete;

   //! move assignment operator no implementation
   ResponseOnEventDIDScheduler& operator=( ResponseOnEventDIDScheduler&& ) = delete;

   //! setup the scheduler
   tDiaResult setup() override;

   //! tear down the scheduler
   tDiaResult tearDown() override;

   //! [thread safe] get the number of events configured
   uint32_t getNumberOfConfiguredEvents() override;

   //! [thread safe] does this scheduler have an event configured for the given DID
   bool hasEventConfiguredForDID( uint16_t f_did );

   //! post onChangeOfDataIdentifier event to be proceessed async
   tDiaResult postOnChangeOfDataIdentifierEvent( OnChangeOfDataIdentifierEventParams&& f_params );

   //! called by the read did strategy
   void onDIDsRead( std::vector<ROECollectionStrategyDID::ROECollectionStrategyDIDItem>& f_items );

   // Deserialize the persistent data
   std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it ) override;

   // Serialize the persistent data
   void save( std::vector<uint8_t>& f_db ) override;

protected:
   //! add new event to the scheduler and increment the count of events
   //! \returns DIA_E_OUT_OF_RANGE if it reached the limit of active events
   //! \returns DIA_E_ALREADY_EXISTS if an event was already configured for the given DID
   //! \remarks this method is ment to be used in the load( ... ) method
   tDiaResult addNewEventFromPersistency( ChangeOfDataIdentifierEvent&& f_newEvent );

   //! add new event to the scheduler
   //! \returns DIA_E_ALREADY_EXISTS if an event was already confgured for the given DID
   //! \remarks the count incremental for the added event is performed in postOnChangeOfDataIdentifierEvent
   //!          because this method is called async
   tDiaResult addNewEvent( ChangeOfDataIdentifierEvent&& f_newEvent );

   // FSM actions
   void vFsmStartScheduler( void* pArg ) override;
   void vFsmStopScheduler( void* pArg ) override;
   void vFsmOnChangeOfDataIdentifier( void* pArg ) override;
   void vFsmOnClear( void* pArg ) override;

   //! called each time the timer elapses, on a dedicated thread
   void vOnTimerElapsed( ukernel::TimerID f_id ) override;

   //! called by the onMultipleDidResponseMethod callback when a DID change was detected
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void onDIDChanged( uint16_t f_did, ResponseOnEventServiceToRespondToRecord f_strt );

   //! begin the reading process of the active event's DIDs
   tDiaResult startReadingDIDs();

   //! collect all the DIDs from the active events for the process of reading DIDs latest data
   std::vector<uint16_t> collectAllActiveDIDsForQuery();

   //! clear the configured events and any related data
   void clear();

   //! clear the cached data for all DIDs (events)
   void clearCachedDataForAllDIDs();

   //! is the event identified by the given did postponed to be triggered
   bool isEventPostponed( uint16_t f_did ) const;

   //! postpone an event to be triggered in the next cycle
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void postponeEvent( uint16_t f_did, ResponseOnEventServiceToRespondToRecord f_strt );

   //! trigger one of the postponed events(if any)
   tDiaResult handlePostponedEvents();

   //! handle not-postponed events
   void handleNotPostponedEvents();

   //! compares and then updates the cached data with the given data inside the given event object
   //! \returns true if any changes are detected
   static bool event_compareDIDDataAndUpdate( ChangeOfDataIdentifierEvent& f_event, std::vector<uint8_t>&& f_data );

   //! update the DID cached data inside the given event object
   static void event_update( ChangeOfDataIdentifierEvent& f_event, std::vector<uint8_t>&& f_data );

   //! search for a configured event
   ChangeOfDataIdentifierEvent* findConfiguredEvent( uint16_t f_did )
   {
      auto it = m_changeOfDataIdentifierEventLookup.find( f_did );

      if( it != m_changeOfDataIdentifierEventLookup.end() )
      {
         return &m_changeOfDataIdentifierEventsRepo[it->second];
      }

      return nullptr;
   }

private:
   //! trigger onChangeOfDataIdentifier event to be proceessed async
   tDiaResult triggerPostOnChangeOfDataIdentifierEvent( OnChangeOfDataIdentifierEventParams&& f_params ) const;

private:
   ROECollectionStrategyDID*             m_readDIDStrategy_p;                       //!< read multiple did strategy
   std::atomic<uint32_t>                 m_changeOfDataIdentifierEventsCount { 0 }; //!< total number of changeOfDataIdentifier active events
   std::shared_mutex                     m_changeOfDataIdentifierEventsMutex {};    //!< mutex used to guard the active events repository
   ChangeOfDataIdentifierEventRepository m_changeOfDataIdentifierEventsRepo {};     //!< changeOfDataIdentifierEvent events repository
   ChangeOfDataIdentifierEventLookup     m_changeOfDataIdentifierEventLookup {};    //!< map used to speedup lookups for events
   PostponedEventsRepository             m_postponedEventsRepository {};            //!< map of did-STRT as posponed events

};

} //roe

} //dia

#endif
