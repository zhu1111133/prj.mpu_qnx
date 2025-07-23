/*!
 * \file
 *
 * \brief   This file contains the definition of the DemEngineManager class
 *          that is responsible for managing the number of existing engines
 *          in the diagnosis application
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2022-2023 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DEM_DEM_ENGINE_MANAGER_H_INCLUDED
#define DIA_PLUGIN_DEM_DEM_ENGINE_MANAGER_H_INCLUDED

// project headers
#include <dia_CondVar.h>
#include <dia_core.h>
#include <dia_ActiveObject.h>
#include <dia_Event.h>
#include <dia_Lock.h>
#include <dia_Queue.h>
#include <dia_EventHandler.h>

#include <dia_DemEngine.h>

// 3rd library headers

// C++ standard library headers
#include <future>
#include <string.h>
#include <map>


namespace dia {

namespace dem {

class DemEngine;

class DemEngineManager
   : public ukernel::ActiveObject,
     public ukernel::EventHandler
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( DemEngineManager );

public:
   //! setup method for the application
   virtual tDiaResult setup();

   //! shutdown method for the application
   virtual tDiaResult shutdown();

   virtual tDiaResult stopControl();

   //! add a new test to the test controller object
   virtual tDiaResult addDemEngine( UID f_id, DemEngine& f_demEngine );

   //! remove the DemEngine from DemEngine repo
   virtual tDiaResult removeDemEngine( UID f_id, DemEngine& f_demEngine );

   //! query for the DemEngine with the given ID
   virtual tDiaResult queryDemEngine( const char*, DemEngine** f_engine_pp );

   //! query for the DemEngine with the given ID
   virtual tDiaResult queryDemEngine( UID, DemEngine** f_engine_pp );

   std::map<UID, DemEngine*> const& getDemEngines() const;

   //! Add an Event (generic Event from uCore) to m_eventQueue_up. Will be executed by vThreadEntrypointObject().
   //!
   //! \param[in] f_event_sp -- Event that shall be added to Queue
   //! \param[in] f_atBegin  -- true add element at front, otherwise at the end of the queue
   //!
   //! \retval DIA_SUCCESS
   //! \retval DIA_E_INVALID_POINTER -- If queue is not available
   //! \retval DIA_E_INVALID_POINTER -- if f_event_sp is a nullptr
   virtual tDiaResult postEvent( std::shared_ptr<ukernel::Event> f_event_sp, bool f_atBegin = false );

   //! Add an Event (generic Event from uCore) to m_eventQueue_up. Will be executed by vThreadEntrypointObject().
   //!
   //! \param[in] f_eventRepo -- Group of events that shall be added to Queue
   //! \param[in] f_atBegin   -- true add element at front, otherwise at the end of the queue
   //!
   //! \retval DIA_SUCCESS
   //! \retval DIA_E_INVALID_POINTER -- If queue is not available
   //! \retval DIA_E_NOT_FOUND -- if f_eventRepo is empty
   virtual tDiaResult postEvent( std::vector<std::shared_ptr<ukernel::Event>> f_eventRepo, bool f_atBegin = false );

   //! Thread entry method inherited from dia_ActiveObject
   //! Handle in a while loop all msg stored inside m_eventQueue_up.
   //!
   //! EVENTS
   //!     -- EV_DEM_SHUTDOWN --> end thread
   //!     -- <i>all other</i> --> execute method connected to this event/msg in the queue
   //!
   //! \todo: during processing a TestReport we can force this thread to stop processing the queue
   //!        until the SnapshotData/ExtendedData is collected. This is not done per Memory or interrupted
   //!        in case one of the next events is clear all or similar. Thus a lot of improvement is possible.
   void vThreadEntrypointObject() override;

protected:

   //! This method will post an event m_shutdownEventName to the own queue to end the main loop
   //! which is processed in vThreadEntrypointObject()
   //!
   //! \retval DIA_SUCCESS             -- If pushing a last event to shutdown into the queue and we could close the queue
   //! \retval DIA_E_INVALID_POINTER   -- If we have no queue
   //! \retval DIA_FAILED              -- If queue is already closed
   virtual tDiaResult initiateThreadShutdown();

   //! default class constructor
   DemEngineManager();

   //! class destructor
   ~DemEngineManager() override;

   //! Event queue used for communication with the server DemEngine
   //! \todo: I would expect a queue of unique pointer, since the event is handed over to the
   //!        queue and the queue handler is responsible
   std::unique_ptr<ukernel::Queue<std::shared_ptr<ukernel::Event>>> m_eventQueue_up { nullptr };
   //! Name of the queue which is used to schedule events
   std::string               m_eventQueueName { "DIA_DEMQ" };
   static constexpr uint32_t s_eventQueueSize { 200U };                                        // \todo maybe has to be increased in case of multi client application (max size of list in queue)

   //! flag used to indicate that the run-in is running
   bool m_isRunning { false };
   //! synchronization object used to synchronize concurrent access from multiple threads
   mutable ukernel::Lock m_syncObj;
   //! repository of engines managed by this controller
   std::map<UID, DemEngine*> m_demEngineRep;
   //! synchronization promise
   std::promise<void> m_waitForTerminationPromise;
   //! String identifier for the shutdown event
   const char* m_shutdownEventName { "EV_ENGINEMGR_SHUTDOWN" };
};

DemEngineManager* getInstanceOfDemEngineManager();
void releaseInstanceOfDemEngineManager();

typedef DemEngineManager*(* t_DemEngineManagerFP)();
using t_voidFP = void ( * ) ();

extern t_DemEngineManagerFP g_getInstanceOfDemEngineManagerFP;
extern t_voidFP             g_releaseInstanceOfDemEngineManagerFP;

void setEngineManagerFunctionPointers
(
   t_DemEngineManagerFP getInstanceOfDemEngineManager,
   t_voidFP             releaseInstanceOfDemEngineManager
);

void getEngineManagerFunctionPointers
(
   t_DemEngineManagerFP& f_getInstanceOfDemEngineManager_fp,
   t_voidFP&             f_releaseInstanceOfDemEngineManager_fp
);

} // namespace dem

} // namespace dia
#endif // DIA_PLUGIN_DEM_DEM_ENGINE_MANAGER_H_INCLUDED
