/*!
 * \file
 *
 * \brief      uCore Base Class
 *
 * \details    Handle all basic tasks (Plugins, Adapters, ...)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_MICRO_CORE_H_INCLUDED
#define DIA_UCORE_MICRO_CORE_H_INCLUDED

// project headers
#include "dia_core.h"
#include "dia_ActiveObject.h"
#include "dia_Queue.h"
#include "dia_Event.h"
#include "dia_EventHandler.h"
#include "dia_Lock.h"
#include <dia_uCoreFSM.h>

// C++ standard library headers
#include <future>
#include <vector>


namespace dia {

namespace ukernel {

class Factory;
class InterfaceManager;
class PluginManager;
class AdapterManager;
class ConfigurationManager;
class EventHandler;
class ApplicationStateManager;
class ApplicationStateManagementAdapter;

class MicroCore
   : public ActiveObject,
     public EventHandler,
     protected dia_uCoreFSM::FsmBehaviour
{
   //! default constructor is deleted. The allowed constructors need to be called with a Factory reference.
   MicroCore() = delete;

   MicroCore( const MicroCore& /*obj*/ ) = delete;

   MicroCore& operator=( const MicroCore& /*obj*/ ) = delete;

public:
   static MicroCore* getInstance();
   static MicroCore* createInstance( Factory& f_Factory );
   static void deleteInstance();

   //! Send event to the internal Event Message Queue.
   //!
   //! \param[in] f_pEvent -- Event which should be added to the Queue.
   virtual tDiaResult postEvent( std::shared_ptr<Event>& f_pEvent );

public:
   //! parse the arguments passed via the command line
   static bool evaluateCommandLineArguments( int argc, char* argv[] );

   static std::vector<std::string>& getCmdLineArguments()
   {
      return mArgv;
   }

   //! object specific thread function
   void vThreadEntrypointObject() override;
   void join() override;

   tDiaResult handleEvent( std::shared_ptr<Event> f_pEvent ) override;

   virtual Factory* getFactory();
   Factory& getFactoryRef();

   static void setExternalEventHandler( EventHandler* pExtHandler )
   {
      MicroCore::mpExtEvHandler = pExtHandler;
   }

   //! constructor. Note that if adding new constructors, they need to be called with a Factory reference,
   //! because otherwise method getFactoryRef() would provide strange results.
   MicroCore( Factory& f_Factory );

protected:

   //! destructor
   ~MicroCore() noexcept override;

   virtual tDiaResult setup();
   virtual tDiaResult tearDown();

   // FSM
   void vFsmActivatePlugins( void* pArg ) override;
   void vFsmEnterRequestedState( void* pArg ) override;
   void vFsmDeactivateContextManager( void* pArg ) override;
   void vFsmDeactivatePlugins( void* pArg ) override;
   void vFsmDeinstallContextManager( void* pArg ) override;
   void vFsmDeinstallPlugins( void* pArg ) override;
   void vFsmHandleError( void* pArg ) override;
   void vFsmHandleEvent( void* pArg ) override;
   void vFsmInitialized( void* pArg ) override;
   void vFsmInstallPlugins( void* pArg ) override;
   void vFsmLeaveActiveState( void* pArg ) override;
   void vFsmLoadPlugins( void* pArg ) override;
   void vFsmPrepareRestart( void* pArg ) override;
   void vFsmResolvePluginDependencies( void* pArg ) override;
   void vFsmRequestedStateEntered( void* pArg ) override;
   void vFsmShutdown( void* pArg ) override;
   void vFsmStartInitializing( void* pArg ) override;
   void vFsmStopApplicationStateManager( void* pArg ) override;
   void vFsmTerminate( void* pArg ) override;
   void vFsmValidatePlugins( void* pArg ) override;
   void vFsmValidateRequestedState( void* pArg ) override;
   void vFsmContextManagerRunInstall( void* /*pArg*/ ) override;
   void vFsmContextManagerRunActivate( void* /*pArg*/ ) override;

public:
   //   virtual tDiaResult postEvent ( std::shared_ptr<ukernel::Event>& pEvent );
   //! this method is used to stimulate the FSM with events
   virtual void acceptEvent( dia_uCoreFSM::FsmEvent event, void* pArg );

   //!
   static MicroCore* mpInstance;
protected:
   //!
   Factory& m_factoryRef;
   //!
   InterfaceManager* mpInterfaceManager;
   //!
   PluginManager*           mpPluginManager { nullptr };
   AdapterManager*          mpAdapterManager { nullptr };
   ConfigurationManager*    m_pConfigurationManager { nullptr };
   ApplicationStateManager* m_pAppStateManager { nullptr };

   static EventHandler* mpExtEvHandler;

public:
   Queue<std::shared_ptr<Event>>* mpMsgQueue;

   static std::string              mConfigFilePath;
   static bool                     mConfigFilePathAvailable;
   static std::vector<std::string> mArgv;

   static tDiaResult setAppStateAdapter( std::unique_ptr<ApplicationStateManagementAdapter> f_pAdapter );

protected:
   static std::string mQueueName;

   // synchronization lock object.
   Lock mSyncObj;

   // synchronization promise
   std::promise<void> mWaitForTerminationPromise;

   bool mIsDone;

   dia_uCoreFSM::Fsm* m_pFSM { nullptr };

private:
   static std::unique_ptr<ApplicationStateManagementAdapter> m_pAppStateAdapter;
   static constexpr uint32_t                                 mUDS_REQUEST_QUEUE_SIZE { 100U };
};


using t_CreateInstanceOfMicroCoreFP  = MicroCore * ( * ) ( Factory& );
using t_GetInstanceOfMicroCoreFP     = MicroCore * ( * ) ();
using t_ReleaseInstanceOfMicroCoreFP = void ( * ) ();

extern t_CreateInstanceOfMicroCoreFP  g_createInstanceOfMicroCoreFP;
extern t_GetInstanceOfMicroCoreFP     g_getInstanceOfMicroCoreFP;
extern t_ReleaseInstanceOfMicroCoreFP g_releaseInstanceOfMicroCoreFP;

void setMicroCoreFunctionPointers
(
   t_CreateInstanceOfMicroCoreFP  createInstanceOfMicroCore_fp,
   t_GetInstanceOfMicroCoreFP     getInstanceOfMicroCore_fp,
   t_ReleaseInstanceOfMicroCoreFP releaseInstanceOfMicroCore_fp
);

void getMicroCoreFunctionPointers
(
   t_CreateInstanceOfMicroCoreFP&  f_createInstanceOfMicroCore_fp,
   t_GetInstanceOfMicroCoreFP&     f_getInstanceOfMicroCore_fp,
   t_ReleaseInstanceOfMicroCoreFP& f_releaseInstanceOfMicroCore_fp
);

MicroCore* getInstanceOfMicroCore();
MicroCore* createInstanceOfMicroCore( Factory& f_Factory );
void releaseInstanceOfMicroCore();

//----------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_MICRO_CORE_H_INCLUDED
