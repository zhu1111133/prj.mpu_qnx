/*!
 * \file
 *
 * \brief   This file contains the definition of the EngineManager class
 *          that is responsible for managing the number of existing engines
 *          in the diagnosis application
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_ENGINE_MANAGER__
#define __INCLUDED_DIA_ENGINE_MANAGER__

#include <future>

#include <dia_core.h>
#include <dia_ActiveObject.h>
#include "dia_EngineDefs.h"
#include "dia_Engine.h"
#include "dia_EngineUds.h"
#include <dia_Event.h>
#include <dia_EventHandler.h>
#include <dia_Lock.h>
#include <dia_Queue.h>
#include <map>

namespace dia {

namespace engine {

class Engine;
class EngineServer;
class EngineClient;

class EngineManager
   : public ukernel::ActiveObject,
     public ukernel::EventHandler
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( EngineManager );

public:
   //! setup method for the application
   virtual tDiaResult setup( void );

   //! shutdown method for the application
   virtual tDiaResult shutdown( void );

   //! add a new test to the test controller object
   virtual tDiaResult addEngine( Engine& engine );

   //! remove the engine from engine repo
   virtual tDiaResult removeEngine( Engine& engine );

   //! query for the engine with the given ID
   virtual tDiaResult queryEngine( const char*, Engine** engine_pp );

   //! query for the engine with the given ID
   virtual tDiaResult queryEngine( UID, Engine** engine_pp );

   //! query for the service provider engine with the given ID
   virtual tDiaResult queryEngineServer( UID, EngineServer** engineServer_pp );

   //! query for the service provider engine with the given ID
   virtual tDiaResult queryEngineUdsServer( UID, EngineUds** engineUds_pp );

   //! query for the service provider engine with the given ID
   virtual tDiaResult queryEngineClient( UID id, EngineClient** engineController_pp );

   std::map<UID, Engine*> const& getEngines() const
   {
      return mEngineRep;
   }

   //! Add an Event (generic Event from uCore) to m_msgQueue_up. Will be executed by vThreadEntrypointObject().
   //!
   //! \param[in] f_event_sp -- Event that shall be added to Queue
   //!
   virtual tDiaResult postEvent( std::shared_ptr<ukernel::Event> f_event_sp );

   //! Add a pair <TesterAddress, Event> (generic Event from uCore) to m_msgQueue_up. Will be executed by vThreadEntrypointObject().
   //!
   //! \param[in] f_testerAddress -- Associated tester address of the event
   //! \param[in] f_event_sp      -- Event that shall be added to Queue
   //!
   virtual tDiaResult postEvent( uint16_t f_testerAddress, std::shared_ptr<ukernel::Event> f_event_sp );

   //! Remove an element from queue identified by tester address.
   //!
   //! \param[in] f_testerAddress -- Identifier (Tester address) of elements which shall be removed from queue.
   //!
   //! \return Status code if an element could be removed or not.
   //! \retval DIA_E_NOT_FOUND -- no element was removed
   //! \retval DIA_SUCCESS     -- at least one element was removed
   tDiaResult removeAllEventsFromQueue( uint16_t const f_testerAddress );

   //! object specific thread function
   void vThreadEntrypointObject() override;

protected:

   virtual tDiaResult initiateThreadShutdown();

   //! message queue used for communication with the server engine
   std::unique_ptr<ukernel::Queue<std::pair<uint16_t, std::shared_ptr<ukernel::Event>>>> m_msgQueue_up { nullptr };

   //! default class constructor
   EngineManager();

   //! class destructor
   ~EngineManager() override;

   static std::string mQueueName;

   //! synchronization object used to synchronize concurrent access from multiple threads
   mutable ukernel::Lock mSyncObj;
   //! repository of engines managed by this controller
   std::map<UID, Engine*> mEngineRep;

   // synchronization promise
   std::promise<void> mWaitForTerminationPromise;

   static constexpr uint32_t mQUEUE_SIZE { 200U }; // \todo maybe has to be increased in case of multi client application (max size of list in queue)
   const char*               mShutdownEventName { "EV_ENGINEMGR_SHUTDOWN" };
};

EngineManager* getInstanceOfEngineManager();
void releaseInstanceOfEngineManager();

using t_EngineManagerFP = EngineManager * ( * ) ();
using t_voidFP          = void ( * ) ();

extern t_EngineManagerFP g_getInstanceOfEngineManagerFP;
extern t_voidFP          g_releaseInstanceOfEngineManagerFP;

void setEngineManagerFunctionPointers
(
   t_EngineManagerFP getInstanceOfEngineManager,
   t_voidFP          releaseInstanceOfEngineManager
);

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_ENGINE_MANAGER__ */
