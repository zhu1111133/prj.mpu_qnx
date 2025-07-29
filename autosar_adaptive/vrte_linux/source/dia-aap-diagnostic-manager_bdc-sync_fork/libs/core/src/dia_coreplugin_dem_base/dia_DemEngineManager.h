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
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_DEM_ENGINE_MANAGER__
#define __INCLUDED_DIA_DEM_ENGINE_MANAGER__

#include <future>
#include <string.h>

#include <dia_core.h>
#include <dia_ActiveObject.h>
#include <dia_DemEngine.h>
#include <dia_Event.h>
#include <dia_EventHandler.h>
#include <dia_Lock.h>
#include <dia_Queue.h>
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
   virtual tDiaResult setup( void );

   //! shutdown method for the application
   virtual tDiaResult shutdown( void );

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

   //! Add an Event (generic Event from uCore) to m_msgQueue_up. Will be executed by vThreadEntrypointObject().
   //!
   //! \param[in] f_spMsg -- Event that shall be added to Queue
   //!
   virtual tDiaResult postEvent( std::shared_ptr<ukernel::Event> f_event_sp );

   //! Thread entry method inherited from dia_ActiveObject
   //! Handle in a while loop all msg stored inside m_msgQueue_up.
   //!
   //! EVENTS
   //!     -- EV_DEM_SHUTDOWN --> end thread
   //!     -- <i>all other</i> --> execute method connected to this event/msg in the queue
   void vThreadEntrypointObject() override;

protected:

   virtual tDiaResult initiateThreadShutdown();

   //! message queue used for communication with the server DemEngine
   std::unique_ptr<ukernel::Queue<std::shared_ptr<ukernel::Event>>> m_msgQueue_up { nullptr };

   bool m_isRunning { false };      //!< flag used to indicate that the run-in is running

   //! default class constructor
   DemEngineManager();

   //! class destructor
   ~DemEngineManager() override;

   static std::string m_queueName;

   //! synchronization object used to synchronize concurrent access from multiple threads
   mutable ukernel::Lock m_syncObj;
   //! repository of engines managed by this controller
   std::map<UID, DemEngine*> m_demEngineRep;

   // synchronization promise
   std::promise<void> m_waitForTerminationPromise;

   static constexpr uint32_t m_queueSize { 200U }; // \todo maybe has to be increased in case of multi client application (max size of list in queue)
   const char*               m_shutdownEventName { "EV_ENGINEMGR_SHUTDOWN" };
};

DemEngineManager* getInstanceOfDemEngineManager();
void releaseInstanceOfDemEngineManager();

typedef DemEngineManager*(* t_DemEngineManagerFP)();
typedef void (* t_voidFP)();

extern t_DemEngineManagerFP g_getInstanceOfDemEngineManagerFP;
extern t_voidFP             g_releaseInstanceOfDemEngineManagerFP;

void setEngineManagerFunctionPointers
(
   t_DemEngineManagerFP getInstanceOfDemEngineManager,
   t_voidFP             releaseInstanceOfDemEngineManager
);

} // namespace dem

} // namespace dia
#endif /* __INCLUDED_DIA_DEM_ENGINE_MANAGER__ */
