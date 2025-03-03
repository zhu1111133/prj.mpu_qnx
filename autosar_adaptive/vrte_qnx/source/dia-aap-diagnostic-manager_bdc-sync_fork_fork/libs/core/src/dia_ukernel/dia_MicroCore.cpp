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
// project headers
#include "dia_core.h"
#include "dia_Factory.h"
#include "dia_InterfaceManager.h"
#include "dia_PluginManager.h"
#include "dia_AdapterManager.h"
#include "dia_ThreadMonitor.h"
#include "dia_Event.h"
#include "dia_EventHandler.h"
#include "dia_MicroCore.h"
#include "dia_Queue.h"
#include "dia_Engineering.h"
#include <dia_ApplicationStateManager.h>
#include <dia_ApplicationStateManagementAdapter.h>
#include <dia_ApplicationStateManagementAdapterDefault.h>
#include <dia_ConfigurationManager.h>
#include <dia_ContextManager.h>
#include <dia_Profiler.h>

// version tracking from GIT
#include "dia_version_git.h"

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace ukernel {

// static const attributes

std::unique_ptr<ApplicationStateManagementAdapter> MicroCore::m_pAppStateAdapter { nullptr };

MicroCore*    MicroCore::mpInstance { nullptr };
std::string   MicroCore::mQueueName { "DIA_UDS_Session_Queue" };
EventHandler* MicroCore::mpExtEvHandler { nullptr };

std::string              MicroCore::mConfigFilePath { "" };
bool                     MicroCore::mConfigFilePathAvailable { false };
std::vector<std::string> MicroCore::mArgv;

t_CreateInstanceOfMicroCoreFP  g_createInstanceOfMicroCoreFP { MicroCore::createInstance };
t_GetInstanceOfMicroCoreFP     g_getInstanceOfMicroCoreFP { MicroCore::getInstance };
t_ReleaseInstanceOfMicroCoreFP g_releaseInstanceOfMicroCoreFP { MicroCore::deleteInstance };

// ----------------------------------------------------------------------------------------------------------------- //


void setMicroCoreFunctionPointers
(
   t_CreateInstanceOfMicroCoreFP  createInstanceOfMicroCore_fp,
   t_GetInstanceOfMicroCoreFP     getInstanceOfMicroCore_fp,
   t_ReleaseInstanceOfMicroCoreFP releaseInstanceOfMicroCore_fp
)
{
   g_createInstanceOfMicroCoreFP  = createInstanceOfMicroCore_fp;
   g_getInstanceOfMicroCoreFP     = getInstanceOfMicroCore_fp;
   g_releaseInstanceOfMicroCoreFP = releaseInstanceOfMicroCore_fp;
}

void getMicroCoreFunctionPointers
(
   t_CreateInstanceOfMicroCoreFP&  f_createInstanceOfMicroCore_fp,
   t_GetInstanceOfMicroCoreFP&     f_getInstanceOfMicroCore_fp,
   t_ReleaseInstanceOfMicroCoreFP& f_releaseInstanceOfMicroCore_fp
)
{
   f_createInstanceOfMicroCore_fp  = g_createInstanceOfMicroCoreFP;
   f_getInstanceOfMicroCore_fp     = g_getInstanceOfMicroCoreFP;
   f_releaseInstanceOfMicroCore_fp = g_releaseInstanceOfMicroCoreFP;
}

// ----------------------------------------------------------------------------------------------------------------- //

MicroCore* getInstanceOfMicroCore()
{
   return g_getInstanceOfMicroCoreFP();
}

// ----------------------------------------------------------------------------------------------------------------- //

MicroCore* createInstanceOfMicroCore( Factory& f_Factory )
{
   return g_createInstanceOfMicroCoreFP( f_Factory );
}

// ----------------------------------------------------------------------------------------------------------------- //

void releaseInstanceOfMicroCore()
{
   g_releaseInstanceOfMicroCoreFP();
}

// ----------------------------------------------------------------------------------------------------------------- //

/*
 * Command line argument parser.
 *
 * Input (optional):
 *    -c <config-filepath>
 *    -logmode <on|off>
 *    -loglevel <fatal|error|warning|minimal|info|debug>
 *    -log2stdout
 *    -log2file <filepath>
 *       Hint: path must be existing
 *
 * The command line arguments are not case sensitive.
 *
 *
 */
bool MicroCore::evaluateCommandLineArguments( int argc, char* argv[] )
{
   DIA_TR_SCOPE();
   bool returnValue { true };

   // reset the static member variables
   mConfigFilePath          = "";
   mConfigFilePathAvailable = false;

   mArgv.clear();

   for( int i = 0; i < argc; ++i )
   {
      if( nullptr != argv[i] )
      {
         mArgv.push_back( argv[i] );
      }
   }

   for( size_t curArgIndex { 0U }; curArgIndex < mArgv.size(); ++curArgIndex )
   {
      std::string curArg { mArgv[curArgIndex] };
      std::transform( curArg.begin(), curArg.end(), curArg.begin(), ::tolower );

      bool const nextArgumentExists { ( ( curArgIndex + 1U ) < mArgv.size() ) };

      //! parse ConfigFilePath
      if( "-c" == curArg )
      {
         if( nextArgumentExists )
         {
            mConfigFilePath          = argv[curArgIndex + 1U];
            mConfigFilePathAvailable = true;
            ++curArgIndex;
         }
         else
         {
            (void) fprintf( stderr, "ERROR: commandline argument -c without parameter." );
            returnValue = false;
         }
      }
   } // for

   tDiaResult retCodeProfilerCmdArgsEval { Profiler::evaluateCommandLineArguments( getCmdLineArguments() ) };
   tDiaResult retCodeLoggerCmdArgsEval { Logger::evaluateCommandLineArguments( getCmdLineArguments() ) };

   return( returnValue && ( DIA_SUCCESS == retCodeProfilerCmdArgsEval ) && ( DIA_SUCCESS == retCodeLoggerCmdArgsEval ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

MicroCore* MicroCore::getInstance()
{
   return mpInstance;
}

// ----------------------------------------------------------------------------------------------------------------- //

MicroCore* MicroCore::createInstance( Factory& f_Factory )
{
   if( nullptr == mpInstance )
   {
      mpInstance = new MicroCore( f_Factory );

      if( DIA_SUCCESS != mpInstance->setup() )
      {
         delete mpInstance;
         mpInstance = nullptr;
      }
   }

   return mpInstance;
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::deleteInstance()
{
   if( nullptr != mpInstance )
   {
      (void) mpInstance->tearDown();
      delete mpInstance;
      mpInstance = nullptr;
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

MicroCore::MicroCore( Factory& f_Factory )
   : Object(),
     ActiveObject( "UCORE@MAIN" ),
     EventHandler( "MainEventHandler" ),
     dia_uCoreFSM::FsmBehaviour(),
     m_factoryRef( f_Factory ),
     mpInterfaceManager( nullptr ),
     mpMsgQueue( nullptr ),
     mSyncObj( "MainLK" ),
     mIsDone{ false }
{
   DIA_TR_SCOPE();

   // check if we have a GIT Repo
   if( ( std::string( "true" ).compare( GIT_RETRIEVED_STATE ) ) == 0 )
   {
      // is this Repo modified?
      if( ( std::string( "true" ).compare( GIT_IS_DIRTY ) ) == 0 )
      {
         DIA_TR_INF( "WARN: You have uncommitted changes." );
      }

      // Print information about the commit.
      // The format imitates the output from "git log" more details are available
      DIA_TR_INF( "Plugin - Commit Version: %s  (HEAD)", std::string( GIT_HEAD_SHA1 ) );
      DIA_TR_INF( "Plugin - Commit Date:    %s", std::string( GIT_COMMIT_DATE_ISO8601 ) );
   }
   else
   {
      DIA_TR_INF( "WARN: failed to get the current git state. You are not on a git repo." );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

MicroCore::~MicroCore() noexcept
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

Factory* MicroCore::getFactory()
{
   return &m_factoryRef;
}

// ----------------------------------------------------------------------------------------------------------------- //

Factory& MicroCore::getFactoryRef()
{
   return m_factoryRef;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult MicroCore::setAppStateAdapter( std::unique_ptr<ApplicationStateManagementAdapter> f_pAdapter )
{
   if( nullptr == f_pAdapter )
   {
      DIA_TR_WRN( "MicroCore::setAppStateAdapter: f_pAdapter is nullptr" );

      return DIA_FAILED;
   }

   if( nullptr != m_pAppStateAdapter )
   {
      DIA_TR_WRN( "MicroCore::setAppStateAdapter: m_pAppStateAdapter already set" );

      return DIA_FAILED;
   }
   m_pAppStateAdapter = std::move( f_pAdapter );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult MicroCore::setup()
{
   DIA_TR_SCOPE();

   if( m_factoryRef.setup() != DIA_SUCCESS )
   {
      DIA_TR_WRN( "factory setup returned DIA_FAILED" );

      return DIA_FAILED;
   }

   // create the state machine object
   if( !( dia_uCoreFSM::Fsm::createFSM( &m_pFSM, this ) ) )
   {
      DIA_TR_ERR( "-- STATE MACHINE INITIALIZATION FAILED ###" );

      return DIA_FAILED;
   }

   // install trace callbacks
   m_pFSM->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF1( "uCore-FSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_pFSM->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF1( "uCore-FSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_pFSM->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF1( "uCore-FSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );

   // We have to read Configurations before we start singletons
   // \TODO: How to handle Configuration with TAGS ... --> parse Configurations on command
   //        --> move parsing to better place
   DIA_TR_INF( "call makeConfigurations ... " );

   if( DIA_SUCCESS != m_factoryRef.makeConfigurations() )
   {
      DIA_TR_WRN( "Making Configurations failed." );
   }

   // initialize ContextManager
   ContextManager* contextManager_p { getInstanceOfContextManager() };

   if( nullptr != contextManager_p )
   {
      contextManager_p->setup();

      UID ctxtId { 0U };

      auto contributionLoad_fp   = m_factoryRef.getFactoryMethodGeneric<loadFunctionReturnType_t>( loadFunctionName );
      auto contributionRemove_fp = m_factoryRef.getFactoryMethodGeneric<removeFunctionReturnType_t>( removeFunctionName );

      if( ( nullptr != contributionLoad_fp ) && ( nullptr != contributionRemove_fp ) )
      {
         if( DIA_SUCCESS != contextManager_p->createContext( "VRTE_DEXT", contributionLoad_fp, contributionRemove_fp, ctxtId ) )
         {
            DIA_TR_ERR( "create context failed" );

            return DIA_FAILED;
         }
         DIA_TR_INF( "Context with ctxtId 0x%08x created", ctxtId );
      }
      else
      {
         DIA_TR_ERR( "failure while determination of context functions" );
      }
   }
   else
   {
      DIA_TR_ERR( "setup of ContextManager failed" );

      return DIA_FAILED;
   }

   // initialize all singletons
   mpInterfaceManager = getInstanceOfInterfaceManager();
   // for Plugin handling
   mpPluginManager = getInstanceOfPluginManager();
   // for Adapter handling
   mpAdapterManager = getInstanceOfAdapterManager();
   // for uCore internal State handling
   m_pAppStateManager = getInstanceOfApplicationStateManager();

   // if at this point of time no AppStateAdapter was set, we generate our own built in ukernel::ApplicationStateManagementAdapterDefault here
   if( nullptr == m_pAppStateAdapter )
   {
      m_pAppStateAdapter = std::make_unique<ukernel::ApplicationStateManagementAdapterDefault>();
      DIA_TR_MIN( "ukernel::ApplicationStateManagementAdapterDefault generated" );
   }

   m_pAppStateManager->setAdapter( std::move( m_pAppStateAdapter ) );

   // for Configuration handling
   m_pConfigurationManager = getInstanceOfConfigurationManager();

   if( nullptr == mpMsgQueue )
   {
      DIA_TR_INF( "CREATING MESSAGE QUEUE this=0x%08X", this );
      mpMsgQueue = new Queue<std::shared_ptr<Event>>( mQueueName, mUDS_REQUEST_QUEUE_SIZE );

      if( mpMsgQueue->open() != DIA_SUCCESS )
      {
         DIA_TR_WRN( "message queue could not be opened. Return DIA_FAILED" );

         return DIA_FAILED;
      }

      auto pEvent = std::make_shared<ukernel::Event>(
         std::string( "EV_UCORE_FSM_EVENT_PLUGINS_START_INITIALIZATION" ),
         [this]()
            {
               this->acceptEvent( dia_uCoreFSM::evStartInitialization, nullptr );
            }
         );
      (void) postEvent( pEvent );
   }
   else
   {
      DIA_TR_ERR( "MESSAGE QUEUE already exist. this=0x%08X", this );
   }

   DIA_TR_INF( "Now starting EventLoop of dia::MicroCore..." );

   //
   startThread();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult MicroCore::tearDown()
{
   DIA_TR_SCOPE();

   //   LockScope lock(mSyncObj);
   //
   //   mInterfaceRep.clear();
   //   mListenerRep.clear();
   //   DIA_IMPL_MAP_REPOSITORY_TEAR_DOWN(IID,NotifierBase,mNotifierRep);
   tDiaResult retVal { DIA_SUCCESS };

   if( m_factoryRef.tearDown() != DIA_SUCCESS )
   {
      retVal = DIA_FAILED;
   }

   DIA_TR_INF( "releaseInstanceOfPluginManager" );
   releaseInstanceOfPluginManager();
   DIA_TR_INF( "releaseInstanceOfAdapterManager" );
   releaseInstanceOfAdapterManager();
   DIA_TR_INF( "releaseInstanceOfInterfaceManager" );
   releaseInstanceOfInterfaceManager();
   DIA_TR_INF( "releaseInstanceOfConfigurationManager" );
   releaseInstanceOfConfigurationManager();
   DIA_TR_INF( "releaseInstanceOfApplicationStateManager" );
   releaseInstanceOfApplicationStateManager();

   return retVal;
}

// ----------------------------------------------------------------------------------------------------------------- //

//! object specific thread function
void MicroCore::vThreadEntrypointObject()
{
   DIA_TR_SCOPE();

   mIsDone = false;

   if( nullptr == mpMsgQueue )
   {
      DIA_TR_ERR( "MSGQ NOT AVAILABLE !" );

      return;
   }

   // \TODO check with gib2hi if this is just a test or really needed!
   std::shared_ptr<Event> pEvent { std::make_shared<Event>( std::string( "EV_DUMMY" ), /*std::shared_ptr<EventHandler>(*/ this /*)*/ ) };

   do
   {
      pEvent.reset();

      if( ( nullptr != mpMsgQueue ) && ( mpMsgQueue->getElement( pEvent ) == DIA_SUCCESS ) )
      {
         if( nullptr == pEvent )
         {
            DIA_TR_INF( "pEvent is nullptr" );
            mIsDone = true;
         }
         else
         {
            DIA_TR_INF( "MICROCORE_WORKER: PROCESS EVENT" );
            //            DIA_TR_INF("Accept Event Id=%d, size=%d", pEvent->getEventID(), sizeof(Event*));
            //            DIA_TR_INF("Accept Event UID=%d d", pEvent->getEventID(), sizeof(Event*));
            DIA_TR_INF( "Accept Event \"%s\" UID=0x%0x", pEvent->getName().c_str(), pEvent->getUID() );

            bool const needToDestroy { nullptr == pEvent->getHandler() };
            //            if ( (pEvent->getEventID() == DiagSession::enEvIdReqRx) || (pEvent->getEventID() ==
            //            DiagSession::enEvIdIntMsgRx) )
            //            {
            //               needToDestroy = false;
            //            }

            /*std::shared_ptr<*/ EventHandler* /*>*/ pEventHandler { pEvent->getHandler() };
            DIA_TR_INF( "Event Handler = %p", pEvent->getHandler() );

            // TODO: pEventHandler is not used. Can it be removed or does the code need to be changed?
            if( nullptr != pEventHandler )
            {
               DIA_TR_INF( "Forwarding Event %s to Event Handler ...", pEvent->getName().c_str() );
               // pEventHandler->handleEvent(pEvent);
               // this->
               handleEvent( pEvent );
               DIA_TR_INF( "Done" );
            }
            else
            {
               pEvent->process();
            }

            if( needToDestroy )
            {
               // enEvIdReqRx and enEvIdIntMsgRx events are handled separately, because they might get deferred
               //               delete pEvent->;
               pEvent.reset();
            }
         }
      }
      else
      {
         // retrieving the message has failed some reason
         DIA_TR_ERR( "MSGQ not properly created or unable to retrieve element !" );
         mIsDone = true;
      }
   }
   // we keep the thread running until we have received the stop message (pEvent is null pointer) or message reception has failed
   while( !mIsDone );

   DIA_TR_MIN( "# MAIN THREAD IS GETTING TERMINATED" );

   mWaitForTerminationPromise.set_value();
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::join()
{
   DIA_TR_SCOPE();

   // wait until vThreadEntrypointObject() was left.
   auto waitForTerminationFuture = mWaitForTerminationPromise.get_future();

   waitForTerminationFuture.get();
}

// ----------------------------------------------------------------------------------------------------------------- //

// looks like this method is not needed anymore
tDiaResult MicroCore::handleEvent( std::shared_ptr<Event> f_pEvent )
{
   if( nullptr == f_pEvent )
   {
      return DIA_E_INVALID_POINTER;
   }

   DIA_TR_INF( "Handling Event \"%s\"", f_pEvent->getName().c_str() );

#ifdef __SIMULATION_MODE__
   const EventHandler* pExtEventHandler = MicroCore::mpExtEvHandler;

   if( isEngineeringEvent( f_pEvent ) && ( nullptr != MicroCore::mpExtEvHandler ) )
   {
      MicroCore::mpExtEvHandler->handleEvent( f_pEvent );
   }
#endif

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult MicroCore::postEvent( std::shared_ptr<Event>& f_pEvent )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( nullptr != mpMsgQueue )
   {
      // \TODO: Do we need to check nullptr != pEvent, i.e. is it allowed to add nullptr?
      mpMsgQueue->addElement( f_pEvent );
   }
   else
   {
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmActivatePlugins( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   tDiaResult resultValue { DIA_SUCCESS };

   // \todo Check if loadingFirstTime needs to be partly moved if the other 3 TODOs are worked on
   static bool loadingFirstTime { true };

   if( loadingFirstTime )
   {
      //Read DEM related config before Plugin activation
      DIA_TR_INF( "Make DEM Events" );
      // \todo The content of makeEvents needs to be moved to the factoryMethod of DemBasePlugin
      resultValue = m_factoryRef.makeEvents();

      if( DIA_SUCCESS != resultValue )
      {
         DIA_TR_FAT( "m_factoryRef.makeEvents() failed" );
      }
      else
      {
         DIA_TR_INF( "  +--> Events created" );
      }
   }

   if( DIA_SUCCESS != resultValue )
   {
      DIA_TR_FAT( "Error occurred." );
   }
   else if( nullptr == mpPluginManager )
   {
      DIA_TR_FAT( "mpPluginManager is nullptr" );
      resultValue = DIA_FAILED;
   }
   else
   {
      resultValue = mpPluginManager->activatePlugins();

      if( DIA_SUCCESS != resultValue )
      {
         DIA_TR_FAT( "mpPluginManager->activatePlugins() failed" );
      }
   }

   if( DIA_SUCCESS != resultValue )
   {
      DIA_TR_FAT( "Error in initialization, initiating shutdown." );
      auto pEvent = std::make_shared<ukernel::Event>(
         std::string( "EV_UCORE_FSM_EVENT" ),
         [this]()
            {
               this->acceptEvent( dia_uCoreFSM::evPluginInstallationError, nullptr );
            }
         );
      (void) postEvent( pEvent );
   }
   else
   {
      auto pEvent = std::make_shared<ukernel::Event>(
         std::string( "EV_UCORE_FSM_EVENT" ),
         [this]()
            {
               this->acceptEvent( dia_uCoreFSM::evPluginsActivated, nullptr );
            }
         );
      (void) postEvent( pEvent );
   }

   loadingFirstTime = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmContextManagerRunActivate( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   tDiaResult  resultValue { DIA_SUCCESS };
   static bool loadingFirstTime { true };

   ukernel::ContextManager* contextManager_p { ukernel::getInstanceOfContextManager() };

   if( nullptr != contextManager_p )
   {
      // perform for each context all factory methods for activate step
      (void) contextManager_p->activate();

      if( DIA_E_NO_ERROR != contextManager_p->getErrorStatus() )
      {
         DIA_TR_ERR( "Error while processing evActivate" );
         resultValue = DIA_FAILED;
      }

      DIA_TR_INF( "Make Service Handlers" );

      resultValue = m_factoryRef.makeServiceHandlers();

      if( DIA_SUCCESS != resultValue )
      {
         DIA_TR_FAT( "m_factoryRef.makeServiceHandlers() failed" );
      }
      else
      {
         DIA_TR_INF( "  +--> Service Handlers created" );
      }
   }
   else
   {
      DIA_TR_ERR( "contextManager is nullptr" );
      resultValue = DIA_E_INVALID_POINTER;
   }

   if( DIA_SUCCESS == resultValue )
   {
      auto pEvent = std::make_shared<ukernel::Event>(
         std::string( "EV_UCORE_FSM_EVENT_CONTEXT_MANAGER_RUN_ACTIVATE_FINISHED" ),
         [this]()
            {
               this->acceptEvent( dia_uCoreFSM::evContextManagerRunActivateFinished, nullptr );
            }
         );
      (void) postEvent( pEvent );

      if( loadingFirstTime )
      {
         auto pEvent = std::make_shared<ukernel::Event>(
            std::string( "EV_UCORE_FSM_EVENT" ),
            [this]()
               {
                  this->acceptEvent( dia_uCoreFSM::evInitialized, nullptr );
               }
            );
         (void) postEvent( pEvent );

         loadingFirstTime = false;
      }
   }
   else
   {
      auto pEvent = std::make_shared<ukernel::Event>(
         std::string( "EV_UCORE_FSM_EVENT" ),
         [this]()
            {
               this->acceptEvent( dia_uCoreFSM::evPluginInstallationError, nullptr );
            }
         );
      (void) postEvent( pEvent );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmEnterRequestedState( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   auto applicationStateManager_p = getInstanceOfApplicationStateManager();

   if( nullptr != applicationStateManager_p )
   {
      std::shared_ptr<ApplicationState> pRequestedState = applicationStateManager_p->getRequestedApplicationState();

      if( pRequestedState == nullptr )
      {
         auto pEvent = std::make_shared<ukernel::Event>(
            std::string( "EV_UCORE_FSM_EVENT" ),
            [this]()
               {
                  this->acceptEvent( dia_uCoreFSM::evStateEnteringError, nullptr );
               }
            );
         (void) postEvent( pEvent );
      }
      else
      {
         DIA_TR_INF( "Enter State %s", pRequestedState->getName() );
         pRequestedState->enter();
      }
   }
   else
   {
      DIA_TR_ERR( "applicationStateManager_p is nullptr" );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmHandleError( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmHandleEvent( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmInitialized( void* /*pArg*/ )
{
   auto applicationStateManager_p = getInstanceOfApplicationStateManager();

   if( nullptr != applicationStateManager_p )
   {
      applicationStateManager_p->start();
   }
   else
   {
      DIA_TR_ERR( "getInstanceOfApplicationStateManager returned nullptr" );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmInstallPlugins( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "vFsmInstallPlugins" );

   if( nullptr == mpPluginManager )
   {
      DIA_TR_ERR( "mpPluginManager is nullptr" );

      return;
   }

   mpPluginManager->installPlugins();

   auto pEvent = std::make_shared<ukernel::Event>(
      std::string( "EV_UCORE_FSM_EVENT_PLUGINS_INSTALLED" ),
      [this]()
         {
            this->acceptEvent( dia_uCoreFSM::evPluginsInstalled, nullptr );
         }
      );

   (void) postEvent( pEvent );
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmContextManagerRunInstall( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   tDiaResult               resultValue { DIA_SUCCESS };
   ukernel::ContextManager* contextManager_p { ukernel::getInstanceOfContextManager() };

   if( nullptr != contextManager_p )
   {
      // perform for each context all factory methods for install step
      (void) contextManager_p->install();

      if( DIA_E_NO_ERROR != contextManager_p->getErrorStatus() )
      {
         resultValue = DIA_FAILED;
         DIA_TR_ERR( "Error while processing evInstall" );
      }
   }
   else
   {
      DIA_TR_ERR( "contextManager is nullptr" );
      resultValue = DIA_E_INVALID_POINTER;
   }

   if( DIA_SUCCESS == resultValue )
   {
      auto pEvent = std::make_shared<ukernel::Event>(
         std::string( "EV_UCORE_FSM_EVENT_CONTEXT_MANAGER_RUN_INSTALL_FINISHED" ),
         [this]()
            {
               this->acceptEvent( dia_uCoreFSM::evContextManagerRunInstallFinished, nullptr );
            }
         );
      (void) postEvent( pEvent );
   }
   else
   {
      auto pEvent = std::make_shared<ukernel::Event>(
         std::string( "EV_UCORE_FSM_EVENT" ),
         [this]()
            {
               this->acceptEvent( dia_uCoreFSM::evPluginInstallationError, nullptr );
            }
         );
      (void) postEvent( pEvent );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmLeaveActiveState( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   auto applicationStateManager_p = getInstanceOfApplicationStateManager();

   if( nullptr == applicationStateManager_p )
   {
      DIA_TR_ERR( "applicationStateManager_p is nullptr" );

      return;
   }

   std::shared_ptr<ApplicationState> pCurrentState { applicationStateManager_p->getCurrentApplicationState() };

   if( pCurrentState == nullptr )
   {
      auto pEvent = std::make_shared<ukernel::Event>(
         std::string( "EV_UCORE_FSM_EVENT_STATE_LEFT" ),
         [this]()
            {
               this->acceptEvent( dia_uCoreFSM::evStateLeft, nullptr );
            }
         );
      (void) postEvent( pEvent );
   }
   else
   {
      pCurrentState->leave();
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmLoadPlugins( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == mpPluginManager )
   {
      DIA_TR_ERR( "mpPluginManager is nullptr" );

      return;
   }

   // TODO: This call will also setup the Plugins and tries to resolve dependencies --> mark as ready for installation
   // TODO: This should be separated, since our uCore now supports resolve dependency  via vFsmResolvePluginDependencies
   mpPluginManager->addNewRegisteredPlugins();

   auto pEvent = std::make_shared<ukernel::Event>(
      std::string( "EV_UCORE_FSM_EVENT_PLUGINS_LOADED" ),
      [this]()
         {
            this->acceptEvent( dia_uCoreFSM::evPluginsLoaded, nullptr );
         }
      );

   (void) postEvent( pEvent );
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmResolvePluginDependencies( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr != mpPluginManager )
   {
      mpPluginManager->resolveDependenciesForPlugins();

      auto pEvent = std::make_shared<ukernel::Event>(
         std::string( "EV_UCORE_FSM_EVENT_PLUGIN_DEPS_OK" ),
         [this]()
            {
               this->acceptEvent( dia_uCoreFSM::evPluginsDependenciesOk, nullptr );
            }
         );

      (void) postEvent( pEvent );
   }
   else
   {
      DIA_TR_ERR( "mpPluginManager is nullptr" );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmRequestedStateEntered( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   auto applicationStateManager_p = getInstanceOfApplicationStateManager();

   if( nullptr != applicationStateManager_p )
   {
      auto appState_p = applicationStateManager_p->getCurrentApplicationState();

      if( nullptr != appState_p )
      {
         appState_p->onStateEntered();
      }
      else
      {
         DIA_TR_ERR( "getCurrentApplicationState returned nullptr" );
      }
   }
   else
   {
      DIA_TR_ERR( "getInstanceOfApplicationStateManager returned nullptr" );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmStopApplicationStateManager( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   auto applicationStateManager_p = getInstanceOfApplicationStateManager();

   if( nullptr != applicationStateManager_p )
   {
      applicationStateManager_p->stop();
   }
   else
   {
      DIA_TR_ERR( "getInstanceOfApplicationStateManager returns nullptr" );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmDeactivateContextManager( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   ContextManager* contextManager_p { getInstanceOfContextManager() };

   if( nullptr != contextManager_p )
   {
      // perform for each context all factory methods for deactivate step
      (void) contextManager_p->deactivate();

      if( DIA_E_NO_ERROR != contextManager_p->getErrorStatus() )
      {
         DIA_TR_ERR( "dia_ContextManagerFSM::evDeactivate failed" );
      }
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmDeactivatePlugins( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr != mpPluginManager )
   {
      mpPluginManager->deactivatePlugins();
   }
   else
   {
      DIA_TR_ERR( "mpPluginManager is nullptr" );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmDeinstallContextManager( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   ContextManager* contextManager_p { getInstanceOfContextManager() };

   if( nullptr != contextManager_p )
   {
      // perform for each context all factory methods for deinstall step
      (void) contextManager_p->deinstall();

      if( DIA_E_NO_ERROR != contextManager_p->getErrorStatus() )
      {
         DIA_TR_ERR( "dia_ContextManagerFSM::evDeinstall failed" );
      }
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmDeinstallPlugins( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr != mpPluginManager )
   {
      mpPluginManager->deinstallPlugins();
   }
   else
   {
      DIA_TR_ERR( "mpPluginManager is nullptr" );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmShutdown( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   // \TODO: Should we send an Event after each change or a single signal like in startup?
   // we should create a separate state for shutdown plugins/adapters
   DIA_TR_INF( "shutdownPlugins" );

   if( nullptr != mpPluginManager )
   {
      mpPluginManager->shutdownPlugins();
   }
   //   DIA_TR_INF("releaseInstanceOfPluginManager");
   //   releaseInstanceOfPluginManager();

   if( nullptr != mpAdapterManager )
   {
      DIA_TR_INF( "deactivateAdapters" );
      mpAdapterManager->deactivateAdapters();

      DIA_TR_INF( "deinstallAdapters" );
      mpAdapterManager->deinstallAdapters();
   }
   //   DIA_TR_INF("releaseInstanceOfAdapterManager");
   //   releaseInstanceOfAdapterManager();

   auto pEvent = std::make_shared<ukernel::Event>(
      std::string( "EV_UCORE_FSM_EVENT_TERMINATE" ),
      [this]()
         {
            this->acceptEvent( dia_uCoreFSM::evTerminate, nullptr );
         }
      );

   (void) postEvent( pEvent );
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmStartInitializing( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   // we want the adapters to be loaded before plugins
   DIA_TR_INF( "uCore: Start initialization" );

   // for Configuration handling
   auto pConfigurationManager = getInstanceOfConfigurationManager();

   if( nullptr != pConfigurationManager )
   {
      pConfigurationManager->loadConfigurations();
   }

   DIA_TR_INF( "call makeAdapters ... " );

   if( m_factoryRef.makeAdapters() == DIA_SUCCESS )
   {
      mpAdapterManager->addAdapters( m_factoryRef.getAdapters() );
      mpAdapterManager->installAdapters();
      mpAdapterManager->activateAdapters();
   }

   // \TODO: document differences between this call and vFsmLoadPlugins
   DIA_TR_INF( "call makePlugins ... " );

   if( m_factoryRef.makePlugins() == DIA_SUCCESS )
   {
      mpPluginManager->addPlugins( m_factoryRef.getPlugins() );
      //      mpPluginManager->addNewRegisteredPlugins( );
   }

   DIA_TR_INF( "Generating event dia_uCoreFSM::evLoadPlugins" );
   auto pEvent = std::make_shared<ukernel::Event>(
      std::string( "EV_UCORE_FSM_EVENT_LOAD_PLUGINS" ),
      [this]()
         {
            this->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
         }
      );

   (void) postEvent( pEvent );
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmTerminate( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "vFsmTerminate done." );
   mIsDone = true;
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmValidatePlugins( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   auto pEvent = std::make_shared<ukernel::Event>(
      std::string( "EV_UCORE_FSM_EVENT_PLUGINS_VALIDATED" ),
      [this]()
         {
            this->acceptEvent( dia_uCoreFSM::evPluginsValidated, nullptr );
         }
      );

   (void) postEvent( pEvent );
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::vFsmValidateRequestedState( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   auto applicationStateManager_p = getInstanceOfApplicationStateManager();

   if( nullptr != applicationStateManager_p )
   {
      std::shared_ptr<ukernel::FunctorTwoArgsNoReturnValue<MicroCore, dia_uCoreFSM::FsmEvent, void*>> pFunctor { nullptr };

      if( applicationStateManager_p->getRequestedApplicationState() != nullptr )
      {
         pFunctor = std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<MicroCore, dia_uCoreFSM::FsmEvent, void*>>(
            this, &MicroCore::acceptEvent, dia_uCoreFSM::evStateValidated, nullptr );
      }
      else
      {
         pFunctor = std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<MicroCore, dia_uCoreFSM::FsmEvent, void*>>(
            this, &MicroCore::acceptEvent, dia_uCoreFSM::evStateValidationError, nullptr );
         DIA_TR_ERR( "StateValidation" );
      }

      auto pEvent = std::make_shared<Event>( std::string( "EV_UCORE_FSM_EVENT" ), pFunctor );

      (void) postEvent( pEvent );
   }
   else
   {
      DIA_TR_ERR( "applicationStateManager_p is nullptr" );
   }
}

void MicroCore::vFsmPrepareRestart( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

void MicroCore::acceptEvent( dia_uCoreFSM::FsmEvent event, void* pArg )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Accept Event Id=%d ('%s')", event, dia_uCoreFSM::getEventName( event ) );

   if( nullptr != m_pFSM )
   {
      DIA_TR_INF( "uCoreFSM: State Before: %s", m_pFSM->getStateName() );
      m_pFSM->acceptEvent( event, pArg );
      DIA_TR_INF( "uCoreFSM: State After : %s", m_pFSM->getStateName() );
   }
   else
   {
      DIA_TR_WRN( "Event Not Accepted By dia::MicroCore. No FSM !" );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace ukernel

} // namespace dia
