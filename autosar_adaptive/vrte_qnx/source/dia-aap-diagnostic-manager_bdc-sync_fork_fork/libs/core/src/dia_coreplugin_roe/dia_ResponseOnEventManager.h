/*!
 * \file       dia_ResponseOnEventManager.h
 *
 * \brief      ROE Manager class
 *
 * \details    ROE Manager class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_RESPONSE_ON_EVENT_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_RESPONSE_ON_EVENT_MANAGER_H_INCLUDED

#include <dia_core.h>
#include <dia_Timer.h>
#include <dia_ISessionListener.h>
#include <dia_GetterDefaultSession.h>

#include <array>
#include <type_traits>
#include <map>

#include "dia_ResponseOnEventConfiguration.h"
#include "dia_ResponseOnEventTypes.h"
#include "dia_ResponseOnEventScheduler.h"
#include "dia_ResponseOnEventTimer.h"
#include "dia_ROECollectionStrategyDID.h"
#include "dia_ResponseOnEventDIDScheduler.h"

namespace dia {

namespace roe {

class ROECollectionStrategyDID;
class ResponseOnEventEventRequest;

class ResponseOnEventManager
   : public engine::ISessionListener,
     public engine::GetterDefaultSession
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_NEW( ResponseOnEventManager )

public:
   ResponseOnEventManager()
      : Object(),
        ukernel::Listener(),
        ISessionListener()
   {
      DIA_TR_SCOPE();
   }

   ~ResponseOnEventManager() override
   {
   }

   //! copy constructor no implementation
   ResponseOnEventManager( const ResponseOnEventManager& ) = delete;

   //! assignment operator no implementation
   ResponseOnEventManager& operator=( const ResponseOnEventManager& ) = delete;

   //! move constructor no implementation
   ResponseOnEventManager( ResponseOnEventManager&& ) = delete;

   //! move assignment operator no implementation
   ResponseOnEventManager& operator=( ResponseOnEventManager&& ) = delete;

   //! set the functor used to create the DID scheduler
   template<typename TFunctor>
   void setCreateDIDCollectionStrategyFunction( TFunctor&& f_functor )
   {
      m_createDIDReadStrategy_fn = std::forward<TFunctor>( f_functor );
   }

   //! process ROE request
   virtual tDiaResult processRequest( ResponseOnEventEventRequest&& f_request );

   //! get the DID scheduler instance
   ResponseOnEventDIDScheduler* getDIDScheduler() const
   {
      return m_schedulerDID_sp.get();
   }

   //! udpate the configuration data
   bool setResponseOnEventConfiguration( ResponseOnEventConfiguration f_configuration )
   {
      DIA_TR_SCOPE();

      if( true == m_isSetup )
      {
         DIA_TR_ERR( "Cannot update the configuration after a successfull call to finalizeSetup()" );

         return false;
      }

      m_configuration = f_configuration;

      DIA_TR_INF( "ROEConfig:\n\t\t-m_msResponseOnEventSchedulerRate:%u"
                  "\n\t\t-m_maxNumChangeOfDataIdentifierEvents:%u"
                  "\n\t\t-m_maxSupportedDIDLength:%u"
                  "\n\t\t-m_isEventWindowTimeConfigured:%u"
                  "\n\t\t-m_eventWindowTime:%u"
                  , m_configuration.m_msResponseOnEventSchedulerRate
                  , m_configuration.m_maxNumChangeOfDataIdentifierEvents
                  , m_configuration.m_maxSupportedDIDLength
                  , m_configuration.m_isEventWindowTimeConfigured
                  , static_cast<uint8_t>( m_configuration.m_eventWindowTime ) );

      return true;
   }

   //! set the tester source address of the tester that last issued the start request
   void setLastStartedByTesterSA( const TesterSA f_testerAddress )
   {
      ( void ) m_startedByTesterSA.exchange( f_testerAddress );
   }

   //! get the tester source address of the tester that last issued the start request
   TesterSA getLastStartedByTesterSA() const
   {
      return m_startedByTesterSA.load( std::memory_order_acquire );
   }

   //! set the priority of the tester that last issued the start request
   void setLastStartedByTesterPriority( const TesterPriority f_testerPriority )
   {
      ( void ) m_startedByTesterPriority.exchange( f_testerPriority );
   }

   //! get the priority of the tester that last issued the start request
   TesterPriority getLastStartedByTesterPriority() const
   {
      return m_startedByTesterPriority.load( std::memory_order_acquire );
   }

   //! get the session ID in which the last start request was issued
   //! returns -1 if the startResponseOnEvent request was not issued
   //! returns the session id that was active when the startResponseOnEvent request was issued
   int16_t getLastStartedInSessionID() const
   {
      return m_startedInSessionID.load( std::memory_order_acquire );
   }

   //! get the current storage state of the ROE manager
   bool getStorageState() const
   {
      return m_isStoreRequired.load( std::memory_order_acquire );
   }

   //! get the current eventWindowTime of the ROE manager
   EventWindowType getWindowTime() const
   {
      return m_windowTime.load( std::memory_order_acquire );
   }

   //! get the configuration of this manager
   const ResponseOnEventConfiguration& getConfiguration() const
   {
      return m_configuration;
   }

   //! get the maximum length for a DID
   //! returns Value > 0 if DID is configured
   //! returns 0 if DID is not configured(supported)
   uint32_t getDIDMaximumLength( uint16_t f_did ) const
   {
      const auto iterator = m_didLength.find( f_did );

      if( iterator != m_didLength.end() )
      {
         return iterator->second.second;
      }

      return 0U;
   }

   //! activate the manager setup
   virtual tDiaResult activate();

   //! deactivate the manager setup
   virtual tDiaResult deactivate();

   //! process the request for startResponseOnEvent
   virtual tDiaResult process_startResponseOnEvent( ResponseOnEventEventRequest&& f_request );

   //! process the request for stopResponseOnEvent
   virtual tDiaResult process_stopResponseOnEvent( ResponseOnEventEventRequest&& f_request );

   //! process the request for clearResponseOnEvent
   virtual tDiaResult process_clearResponseOnEvent( ResponseOnEventEventRequest&& f_request );

   //! process the request for onChangeOfDataIdentifier
   virtual tDiaResult process_onChangeOfDataIdentifier( ResponseOnEventEventRequest&& f_request );

   //! [callback] when session changes
   void vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t f_oldSessionId ) override;

   //! internally used to start all schedulers
   virtual tDiaResult startAllSchedulers() const;

   //! internally used to stop all schedulers
   virtual tDiaResult stopAllSchedulers() const;

   //! register the manager to listen for session changes
   bool startListeningToSessionChanges();

   //! unregister the manager to listen for session changes
   bool stopListeningToSessionChanges();

   //! save the current session id
   bool saveCurrentSessionID();

   //! build the DID -> DIDLength map from the configuration
   tDiaResult loadDIDLengths();

private:
   //! load the stored events from the persistency file
   tDiaResult loadPersistedEvents();

   //! resume the ROE processing by starting all schedulers if there are any persisted events
   tDiaResult resumeProcessingAtStartup();

   //! create and setup the ROE collection strategy
   tDiaResult setupCollectionStrategy();

   // create and setup the ROE schedulers
   tDiaResult setupSchedulers();

   //! method responsible of doing collectionStratedy specific work/cleanup at plugin deactivation time
   tDiaResult tearDownCollectionStrategy() const;

   //! method responsible of doing schedulers specific work/cleanup at plugin deactivation time
   tDiaResult tearDownSchedulers() const;

   //! start all ROE schedulers when the default session becomes active
   void handleDefaultSessionActive() const;

   //! stop all ROE schedulers when the default session becomes inactive
   void handleDefaultSessionInactive() const;

private:
   const std::string                                                m_defaultRoeFileName { "ResponseOnEvent" };          //!< the name used for the ROE persistency file path
   std::atomic<bool>                                                m_isSetup { false };                                 //!< was the manager successfully setup
   std::atomic<bool>                                                m_isStoreRequired { false };                         //!< was there a request to store all configured events at shutdown
   std::atomic<int16_t>                                             m_startedInSessionID { -1 };                         //!< the session Id in which the scheduler was started/last started (default = -1)
   std::atomic<TesterPriority>                                      m_startedByTesterPriority { 0U };                    //!< pirority of the client that started this scheduler
   std::atomic<TesterSA>                                            m_startedByTesterSA { 0U };                          //!< SA of the client that started this scheduler
   std::atomic<EventWindowType>                                     m_windowTime { EventWindowType::unknownWindowTime }; //!< the eventWindowTime that was successfully configured
   ResponseOnEventConfiguration                                     m_configuration {};                                  //!< configuration data
   std::shared_mutex                                                m_schedulersRepositoryLock {};                       //!< lock used to guard access to the schedulers repository
   std::shared_ptr<ResponseOnEventDIDScheduler>                     m_schedulerDID_sp { nullptr };                       //!< did scheduler
   std::shared_ptr<ROECollectionStrategyDID>                        m_roeCollectionStrategyDID_sp { nullptr };           //!< roe Collection Strategy DID
   ResponseOnEventTimer                                             m_schedulersTimer {};                                //!< timer instance shared by all schedulers
   std::function<std::shared_ptr<ROECollectionStrategyDID>( void )> m_createDIDReadStrategy_fn {};                       //!< function used to create the DID collection strategy
   std::map<uint16_t, std::pair<uint32_t, uint32_t>>                m_didLength {};                                      //!< did to did data minimum and maximum length map
};

std::shared_ptr<ResponseOnEventManager> getInstanceOfResponseOnEventManager( void );
void releaseInstanceOfResponseOnEventManager( void );

using t_ResponseOnEventManagerFP = std::shared_ptr<ResponseOnEventManager> ( * ) ();
using t_voidFP                   = void ( * ) ();

extern t_ResponseOnEventManagerFP g_getInstanceOfResponseOnEventManager_fp;
extern t_voidFP                   g_releaseInstanceOfResponseOnEventManager_fp;

void setResponseOnEventManagerFunctionPointers
(
   t_ResponseOnEventManagerFP f_getInstanceOfEventManager_fp,
   t_voidFP                   f_releaseInstanceOfEventManager_fp
);

} //roe

} //dia

#endif
