/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_defsUds.h>
#include <dia_defsProps.h>
#include <dia_PropertyManager.h>
#include <dia_InterfaceManager.h>
#include <dia_Routine.h>
#include <dia_RoutineCtrlManager.h>
#include <dia_RoutineCtrlTimer.h>
#include <dia_EngineServer.h>
#include <dia_EngineManager.h>
#include <dia_EngineServerConfiguration.h>
#include <dia_ServiceAccessInfo.h>
#include <dia_TimerFactory.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace routines {

t_RoutineCtrlManagerFP g_getInstanceOfRoutineCtrlManagerFP     = RoutineCtrlManager::getInstance;
t_voidFP               g_releaseInstanceOfRoutineCtrlManagerFP = RoutineCtrlManager::deleteInstance;

void setRoutineCtrlManagerFunctionPointers
(
   t_RoutineCtrlManagerFP getInstanceOfRoutineCtrlManager,
   t_voidFP               releaseInstanceOfRoutineCtrlManager
)
{
   g_getInstanceOfRoutineCtrlManagerFP     = getInstanceOfRoutineCtrlManager;
   g_releaseInstanceOfRoutineCtrlManagerFP = releaseInstanceOfRoutineCtrlManager;
}

// ------------------------------------------------------------------------------------------------

RoutineCtrlManager* getInstanceOfRoutineControlManager()
{
   return g_getInstanceOfRoutineCtrlManagerFP();
}

// ------------------------------------------------------------------------------------------------

void releaseInstanceOfRoutineControlManager()
{
   g_releaseInstanceOfRoutineCtrlManagerFP();
}

// implementation of the singleton methods
DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( RoutineCtrlManager )

// ------------------------------------------------------------------------------------------------

RoutineCtrlManager::RoutineCtrlManager()
   : ukernel::Object(),
     ukernel::Listener(),
     Manager<Routine, UID>( "dia::RoutineCtrlManager" ),
     dia_RoutineCtrlManagerFSM::FsmBehaviour(),
     engine::ISessionListenerImpl(),
     IRoutineControl(),
     m_timer_p( getInstanceOfRoutineCtrlTimer() ),
     m_timerRepository( std::make_shared<ukernel::TimerFactory>() )
{
   DIA_TR_SCOPE();
   m_activeStoppableRoutineIter = m_activeStoppableRoutines.end();
   RoutineCtrlManager::initialize();
}

// ------------------------------------------------------------------------------------------------

RoutineCtrlManager::~RoutineCtrlManager()
{
   releaseInstanceOfRoutineCtrlTimer();
   m_timer_p = nullptr;
   m_activeStoppableRoutines.clear();
   m_activeStoppableRoutineIter = m_activeStoppableRoutines.end();
   delete m_fsm_p;
   m_fsm_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

void RoutineCtrlManager::initialize()
{
   DIA_TR_SCOPE();

   if( nullptr != m_fsm_p )
   {
      // we initialize the state machine exactly once after creation
      return;
   }

   // create the state machine object
   if( !( dia_RoutineCtrlManagerFSM::Fsm::createFSM( &m_fsm_p, this ) ) )
   {
      DIA_TR_INF( "FSM could not be created" );

      return;
   }

   ukernel::setInterfaceListener<ISessionListener>( this );

   // install trace callbacks
   m_fsm_p->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "RoutineCtrlManager-FSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   // Defer is currently not used in the fsm, therefore this part can not be covered with a UT.
   // You could activate the code when defer would be used in the future.
   //m_fsm_p->setOnDeferEventCallback(
   //   []( const std::string& evName, const std::string& stateName )
   //      {
   //         DIA_TR_LAMBDA_INF( "RoutineCtrlManager-FSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
   //      }
   //   );
   m_fsm_p->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "RoutineCtrlManager-FSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
}

// ------------------------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::tearDown()
{
   delete m_fsm_p;
   m_fsm_p = nullptr;

   m_timerRepository.tearDown();

   return ukernel::unsetInterfaceListener<ISessionListener>( this );
}

// ------------------------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::addRoutine( std::shared_ptr<Routine> f_routine_sp )
{
   DIA_TR_SCOPE();

   return this->addPlugin( f_routine_sp );
}

// ------------------------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::removeRoutine( UID f_uid )
{
   DIA_TR_SCOPE();

   return this->removePlugin( f_uid );
}

// ------------------------------------------------------------------------------------------------

uint16_t RoutineCtrlManager::numberOfRoutines() const
{
   return static_cast<uint16_t>( m_pluginRep.size() );
}

// ------------------------------------------------------------------------------------------------

RoutineStatus RoutineCtrlManager::getRoutineControlStatus()
{
   DIA_TR_SCOPE();

   // update the current status
   vUpdateRoutineCtrlStatus();

   // return the current status
   return m_routineCtrlStatus;
}

// ------------------------------------------------------------------------------------------------

//! update the RoutineCtrl status
void RoutineCtrlManager::vUpdateRoutineCtrlStatus()
{
   DIA_TR_SCOPE();

   uint8_t routinesActive { 0U };
   uint8_t routinesTimedOut { 0U };
   uint8_t routinesAborted { 0U };

   for( auto& iter: m_pluginRep )
   {
      std::shared_ptr<Routine> routine_sp { iter.second };

      if( routine_sp )
      {
         switch( routine_sp->getStatus() )
         {
            case RoutineStatus::ABORTED:
               ++routinesAborted;
               break;

            case RoutineStatus::TIMED_OUT:
               ++routinesTimedOut;
               break;

            case RoutineStatus::IN_PROGRESS:
               ++routinesActive;
               break;

            default:
               break;
         }
      }
      else
      {
         DIA_TR_ERR( "routine_sp is nullptr" );
      }
   }

   if( 0U != routinesActive )
   {
      m_routineCtrlStatus = RoutineStatus::IN_PROGRESS;
   }
   else if( 0U != routinesTimedOut )
   {
      m_routineCtrlStatus = RoutineStatus::TIMED_OUT;
   }
   else if( 0U != routinesAborted )
   {
      m_routineCtrlStatus = RoutineStatus::ABORTED;
   }
   else
   {
      m_routineCtrlStatus = RoutineStatus::IDLE;
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::startRoutine( UID f_uid, std::vector<uint8_t>& f_params, uint8_t f_timerValue, const std::shared_ptr<ukernel::Message>& f_message_sp )
{
   DIA_TR_SCOPE();

   auto iter { m_pluginRep.find( f_uid ) };

   if( m_pluginRep.end() != iter )
   {
      auto routine_sp { iter->second };

      if( !routine_sp )
      {
         DIA_TR_FAT( "routine_sp is nullptr" );

         return DIA_E_INVALID_POINTER;
      }

      DIA_TR_INF( "routineId = 0x%04X", routine_sp->getRoutineID() );

      if( m_currentToBeStartedRoutineContainer_sp )
      {
         DIA_TR_FAT( "m_currentToBeStartedRoutineContainer_sp is not nullptr" );

         return DIA_E_INVALID_POINTER;
      }

      m_currentToBeStartedRoutineContainer_sp = std::make_shared<StartRoutineContainer>( routine_sp, f_params, f_message_sp, f_timerValue );

      if( getInternalStopOperationIsRunning() )
      {
         m_currentToBeStartedRoutineDelayed = true;
         DIA_TR_INF( "Routine stop is pending. Delaying start." );
      }
      else
      {
         auto event_sp {
            std::make_shared<ukernel::Event>(
               std::string( "EV_ROUTINE_CONTROL_MANAGER_FSM_EVENT_START_ROUTINE" ),
               [this]()
                  {
                     if( nullptr != this->m_fsm_p )
                     {
                        this->m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evStartRoutine, nullptr );
                     }
                  }
               )
         };

         (void) postEvent( event_sp );
      }
   }
   else
   {
      DIA_TR_ERR( "Routine not found." );

      return DIA_E_NOT_FOUND;
   }

   return DIA_SUCCESS;
}

tDiaResult RoutineCtrlManager::stopRoutine( UID f_uid, std::vector<uint8_t>& f_params )
{
   DIA_TR_SCOPE();

   auto iter { m_pluginRep.find( f_uid ) };

   if( m_pluginRep.end() != iter )
   {
      auto routine_sp { iter->second };

      if( !routine_sp )
      {
         DIA_TR_FAT( "routine_sp is nullptr" );

         return DIA_E_INVALID_POINTER;
      }

      StopRoutineContainer* args_p { new StopRoutineContainer { routine_sp, f_params } };

      (void) postEvent(
         std::make_shared<ukernel::Event>(
            std::string( "EV_ROUTINE_CONTROL_MANAGER_FSM_EVENT_STOP_ROUTINE" ),
            [this, args_p]()
            {
               if( nullptr != this->m_fsm_p )
               {
                  this->m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evStopRoutine, static_cast<void*>( args_p ) );
               }
            }
            )
         );
   }
   else
   {
      DIA_TR_ERR( "Routine not found." );

      return DIA_E_NOT_FOUND;
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::requestRoutineResult( UID f_uid, std::vector<uint8_t>& f_results )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_NOT_FOUND };

   auto rIter { m_pluginRep.find( f_uid ) };

   if( rIter != m_pluginRep.end() )
   {
      if( rIter->second )
      {
         DIA_TR_INF( "Requesting Results from Routine %s", rIter->second->getName() );
         retCode = m_pluginRep[f_uid]->requestResult( f_results );
      }
      else
      {
         DIA_TR_ERR( "rIter->second is nullptr" );
         retCode = DIA_E_INVALID_POINTER;
      }
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::onRoutineTimeout( UID f_uid )
{
   DIA_TR_SCOPE();

   if( ( nullptr == m_fsm_p ) || ( nullptr == m_timer_p ) )
   {
      DIA_TR_ERR( "m_fsm_p or m_timer_p is nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retCode { DIA_E_NOT_FOUND };

   auto rIter { m_pluginRep.find( f_uid ) };

   if( rIter != m_pluginRep.end() )
   {
      std::shared_ptr<Routine> routine_sp { m_pluginRep[f_uid] };

      if( nullptr != routine_sp )
      {
         // if the timer is currently active we have to stop it
         m_timer_p->removeTimerClient( routine_sp );

         routine_sp->vOnServiceTimeout();
         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_ERR( "routine_sp is a nullptr." );
         retCode = DIA_E_INVALID_POINTER;
      }
   }

   m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evTimeout, nullptr );

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::onRoutineCancel( UID f_uid )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_NOT_FOUND };

   auto rIter { m_pluginRep.find( f_uid ) };

   if( rIter != m_pluginRep.end() )
   {
      std::shared_ptr<Routine> routine_sp { m_pluginRep[f_uid] };

      if( nullptr != routine_sp )
      {
         DIA_TR_INF( "RoutineID = 0x%04X", routine_sp->getRoutineID() );

         if( nullptr != m_timer_p )
         {
            // if the timer is currently active we have to stop it
            m_timer_p->removeTimerClient( routine_sp );
         }
         else
         {
            DIA_TR_WRN( "m_timer_p is a nullptr." );
         }

         routine_sp->vOnServiceCancel();
         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_WRN( "routine_sp is a nullptr." );
      }
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

bool RoutineCtrlManager::isResultReady( UID f_uid )
{
   bool retCode { false };

   auto rIter { m_pluginRep.find( f_uid ) };

   if( rIter != m_pluginRep.end() )
   {
      retCode = m_pluginRep[f_uid]->isResultReady();
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::queryRoutine( UID uid, std::shared_ptr<Routine>& f_routine_sp )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_NOT_FOUND };

   f_routine_sp = nullptr;

   auto const rIter { m_pluginRep.find( uid ) };

   if( rIter != m_pluginRep.end() )
   {
      std::shared_ptr<Routine> routine_sp { m_pluginRep[uid] };

      if( nullptr != routine_sp )
      {
         f_routine_sp = routine_sp;
         retCode      = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_ERR( "routine_sp is nullptr" );
         retCode = DIA_E_INVALID_POINTER;
      }
   }
   else
   {
      DIA_TR_ERR( "Routine not found in m_pluginRep" );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::queryRoutineByUdsRoutineID( uint16_t f_udsRoutineID, std::shared_ptr<Routine>& f_routine_sp )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_NOT_FOUND };

   f_routine_sp = nullptr;

   for( auto& iter : m_pluginRep )
   {
      std::shared_ptr<Routine> routine_sp { iter.second };

      if( !routine_sp )
      {
         DIA_TR_ERR( "routine_sp is nullptr" );
         continue;
      }

      DIA_TR_INF( "queryRoutineByRoutineID: uid=0x%08x, rid=0x%04x", routine_sp->getUid(), routine_sp->getRoutineID() );

      if( routine_sp->getRoutineID() == f_udsRoutineID )
      {
         DIA_TR_INF( "queryRoutineByDID: routine found !" );
         f_routine_sp = routine_sp;
         retCode      = DIA_SUCCESS;
         break;
      }
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

void RoutineCtrlManager::vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t f_oldSessionId )
{
   DIA_TR_SCOPE();

   m_newSessionId = f_newSessionId;

   DIA_TR_INF( "f_newSessionId = %u, f_oldSessionId = %u", f_newSessionId, f_oldSessionId );

   // routine controls are not allowed in default session. if we are currently in the default session we are done
   if( getDefaultSessionId() == f_oldSessionId )
   {
      return;
   }
   postEvent(
      std::make_shared<ukernel::Event>(
         std::string( "EV_ROUTINE_CONTROL_MANAGER_FSM_EVENT_TERMINATE_ALL_ROUTINES" ),
         [this]()
         {
            if( nullptr != this->m_fsm_p )
            {
               this->m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evTerminateAllRoutines, nullptr );
            }
         }
         )
      );
}

// ------------------------------------------------------------------------------------------------

const std::map<UID, std::shared_ptr<Routine>>& RoutineCtrlManager::getRoutines() const
{
   return m_pluginRep;
}

// ------------------------------------------------------------------------------------------------

void RoutineCtrlManager::vOnRoutineUpdate( Routine& f_routine )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Name      = %s", f_routine.getName().c_str() );
   DIA_TR_INF( "Uid       = 0x%08X", f_routine.getUid() );
   DIA_TR_INF( "RoutineId = 0x%04X", f_routine.getRoutineID() );
   DIA_TR_INF( "Type      = %d", f_routine.getType() );
   DIA_TR_INF( "Status    = %d", f_routine.getStatus() );
   DIA_TR_INF( "ErrorCode = %d", f_routine.getErrorCode() );

   UID* routineUID_p { new UID( f_routine.getUid() ) };

   auto event_sp =
      std::make_shared<ukernel::Event>(
         std::string( "EV_ROUTINE_CONTROL_MANAGER_FSM_EVENT_ROUTINE_UPDATE" ),
         [this, routineUID_p]()
         {
            if( nullptr != this->m_fsm_p )
            {
               this->m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineUpdate, routineUID_p );
            }
         }
         );

   (void) postEvent( event_sp );
}

// ------------------------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::postEvent( std::shared_ptr<ukernel::Event> f_event_sp )
{
   DIA_TR_SCOPE();
   auto engineManager_p { engine::getInstanceOfEngineManager() };

   if( nullptr != engineManager_p )
   {
      return engineManager_p->postEvent( f_event_sp );
   }
   else
   {
      DIA_TR_ERR( "engineManager_p is a nullptr" );

      return DIA_E_ERROR;
   }
}

// ------------------------------------------------------------------------------------------------

void RoutineCtrlManager::vOnRoutineCanceled( Routine& f_routine )
{
   DIA_TR_SCOPE();

   if( !m_currentToBeStartedRoutineDelayed )
   {
      DIA_TR_INF( "inform listener" );
      IRoutineControlListener* listener_p { nullptr };

      ukernel::queryListener<IRoutineControlListener>( &listener_p );

      if( nullptr != listener_p )
      {
         listener_p->vOnRoutineCanceled( f_routine );
      }

      UID* uid_p { new UID( f_routine.getUid() ) };

      (void) postEvent(
         std::make_shared<ukernel::Event>(
            std::string( "EV_ROUTINE_CONTROL_MANAGER_FSM_EVENT_ROUTINE_CANCELED" ),
            [this, uid_p]()
            {
               if( nullptr != this->m_fsm_p )
               {
                  this->m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineCanceled, uid_p );
               }
            }
            ) );
   }
   else
   {
      DIA_TR_INF( "do not inform listener because a routine start is pending" );
   }
   // in case of a delayed start we do not inform the listener about the cancelation because the listener
   // waits for the start of the routine and it does not have started yet.
}

// ------------------------------------------------------------------------------------------------

void RoutineCtrlManager::vOnTimerElapsed( ukernel::TimerID f_id )
{
   DIA_TR_SCOPE();

   auto routine_sp { m_timerRepository.getRoutine( f_id ) };

   if( !routine_sp )
   {
      DIA_TR_ERR( "routine_sp is nullptr" );

      return;
   }

   uint32_t* routineUid_p { new uint32_t( routine_sp->getUid() ) };

   auto event_sp =
      std::make_shared<ukernel::Event>(
         std::string( "EV_ROUTINE_CONTROL_MANAGER_FSM_EVENT_TIMER_EXPIRED" ),
         [this, routineUid_p]()
         {
            if( nullptr != this->m_fsm_p )
            {
               this->m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evTimerExpired, routineUid_p );
            }
            else
            {
               // cleanup in error case
               delete routineUid_p;
            }
         }
         );

   (void) postEvent( event_sp );
}

// ------------------------------------------------------------------------------------------------

void RoutineCtrlManager::vFsmHandleTimeout( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

uint32_t RoutineCtrlManager::getMinBytes( std::shared_ptr<Routine> f_routine_sp, uint8_t f_subId )
{
   uint32_t minBytes { 0U };

   if( nullptr == f_routine_sp )
   {
      DIA_TR_ERR( "routine_sp is nullptr" );

      return minBytes;
   }

   engine::EngineServer* engineServer_p { nullptr };

   if( ( DIA_SUCCESS != engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineServer_p ) ) ||
       ( nullptr == engineServer_p ) )
   {
      DIA_TR_ERR( "engineServer_p is nullptr" );

      return minBytes;
   }

   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>> serviceInfoAccess { engineServer_p->getServerConfiguration().getSubFunctionConfiguration() };

   // first key of serviceInfoAccess is based on SID and routineID
   uint32_t const subFuncKey { generateSubFunctionKey( engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, f_routine_sp->getRoutineID() ) };

   DIA_TR_INF( "Searching for Key 0x%08x in serviceInfoAccess map", subFuncKey );

   auto mapIter { serviceInfoAccess.find( subFuncKey ) };

   if( mapIter != serviceInfoAccess.end() )
   {
      DIA_TR_INF( "Found AccessInfo for Key 0x%08x", subFuncKey );

      auto& accessInfoRep { mapIter->second };
      auto  sessionIter { accessInfoRep.find( m_newSessionId ) };

      if( sessionIter != accessInfoRep.end() )
      {
         if( sessionIter->second )
         {
            minBytes = sessionIter->second->getMinBytes( f_subId );
         }
      }
   }

   return minBytes;
}

// ------------------------------------------------------------------------------------------------

void RoutineCtrlManager::vFsmCollectRoutines( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   // set flag to indicate that an internal stop operation is running
   setInternalStopOperationIsRunning( true );

   // collect the uids of all active ioctrl signals
   m_activeStoppableRoutines.clear();
   DIA_TR_INF( "m_activeStoppableRoutines cleared" );

   engine::EngineServer* engineServer_p { nullptr };

   if( ( DIA_SUCCESS != engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineServer_p ) ) ||
       ( nullptr == engineServer_p ) )
   {
      DIA_TR_ERR( "engineServer_p is nullptr" );

      return;
   }

   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>> serviceInfoAccess { engineServer_p->getServerConfiguration().getSubFunctionConfiguration() };

   // collect the uids of all active ioctrl signals and stop them
   for( auto& rIter : m_pluginRep )
   {
      std::shared_ptr<Routine> routine_sp { rIter.second };

      if( !routine_sp )
      {
         DIA_TR_ERR( "routine_sp is nullptr" );
      }
      else if( ( RoutineStatus::IN_PROGRESS == routine_sp->getStatus() )
               ||
               ( routine_sp->getStartIsPending() ) )
      {
         bool newSessionIsSupportingStop { false };
         bool isSecurityAccessConfigured { false };

         // first key of serviceInfoAccess is based on SID and routineID
         uint32_t const subFuncKey { generateSubFunctionKey( engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, routine_sp->getRoutineID() ) };

         DIA_TR_INF( "Searching for Key 0x%08x in serviceInfoAccess map", subFuncKey );

         auto mapIter { serviceInfoAccess.find( subFuncKey ) };

         if( mapIter != serviceInfoAccess.end() )
         {
            DIA_TR_INF( "Found AccessInfo for Key 0x%08x", subFuncKey );

            auto& accessInfoRep = mapIter->second;
            DIA_DBG_TR_INF( "Looping over pair<sessionID,AccessInfo*> elements (%d elements found)", accessInfoRep.size() );

            auto sessionIter { accessInfoRep.find( m_newSessionId ) };

            if( ( sessionIter != accessInfoRep.end() ) && sessionIter->second )
            {
               sessionIter->second->getSubFunctionID();

               if( routine_sp->isSubfunctionStopSupported() )
               {
                  DIA_TR_INF( "Subfunction Stop is supported for routine 0x%04X", routine_sp->getRoutineID() );
                  // If an entry for the session has been found, it is supported
                  newSessionIsSupportingStop = true;
                  isSecurityAccessConfigured = sessionIter->second->getSecurityAccessConfigured();
                  DIA_TR_INF( "isSecurityAccessConfigured: %u", isSecurityAccessConfigured );
                  DIA_TR_INF( "new Session is supporting Stop" );
               }
               else
               {
                  DIA_TR_INF( "Subfunction Stop is NOT supported for routine 0x%04X", routine_sp->getRoutineID() );
               }
            }
            else
            {
               DIA_TR_INF( "new Session is not supporting Stop" );
            }
         }
         else
         {
            DIA_TR_INF( "subFuncKey not found in serviceAccess repo => new Session is not supporting Stop" );
         }

         DIA_TR_INF( "isSubfunctionStopSupported is %u  newSessionId: %u", routine_sp->isSubfunctionStopSupported(), m_newSessionId );

         if( routine_sp->isSubfunctionStopSupported() &&
             ( ( getDefaultSessionId() == m_newSessionId ) || !newSessionIsSupportingStop || isSecurityAccessConfigured )
             )
         {
            m_activeStoppableRoutines[routine_sp->getUid()] = routine_sp;
         }
         else
         {
            DIA_TR_INF( "Do not stop routine with Id 0x%04X", routine_sp->getRoutineID() );
         }
      }
      else
      {
         DIA_TR_INF( "routine_sp->getStatus() is %u and routine_sp->getStartIsPending() is %u",
                     routine_sp->getStatus(), routine_sp->getStartIsPending() );
      }
   }

   // initialize the iterator we are using to traverse the list of active signals
   m_activeStoppableRoutineIter = m_activeStoppableRoutines.begin();

   if( m_activeStoppableRoutines.empty() )
   {
      DIA_TR_INF( "No active routines found." );
   }
}

// ------------------------------------------------------------------------------------------------

void RoutineCtrlManager::vFsmAddRoutine( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   auto currentActivatedRoutine_sp { popCurrentActivatedRoutines() };

   if( nullptr != currentActivatedRoutine_sp )
   {
      if( currentActivatedRoutine_sp->isSubfunctionStopSupported() )
      {
         m_activeStoppableRoutines[currentActivatedRoutine_sp->getUid()] = currentActivatedRoutine_sp;
         DIA_TR_INF( "Routine 0x%04X added to m_activeStoppableRoutines", currentActivatedRoutine_sp->getRoutineID() );
      }
      else
      {
         DIA_TR_INF( "Routine 0x%04X not added to m_activeStoppableRoutines because it has no stop subfunction.", currentActivatedRoutine_sp->getRoutineID() );
         // Set the status to COMPLETED_AND_OK because it is a synchron routine which cannot be stopped. Therefore at this point it is completed and ok.
         currentActivatedRoutine_sp->setStatus( RoutineStatus::COMPLETED_AND_OK );
      }
   }

   #ifdef ENABLE_DEBUG_TRACES_FOR_ROUTINECTRLMANAGER
   // enable for debugging
   traceRoutines();
   #endif
}

// ------------------------------------------------------------------------------------------------

#ifdef ENABLE_DEBUG_TRACES_FOR_ROUTINECTRLMANAGER
// enable for debugging
void RoutineCtrlManager::traceRoutines()
{
   DIA_TR_FAT( "Overview of m_pluginRep (size = %u):", m_pluginRep.size() );

   for( auto& iter : m_pluginRep )
   {
      if( iter.second )
      {
         DIA_TR_FAT( "Routine: 0x%04X, Status: %d, Name: '%s'", iter.second->getRoutineID(), iter.second->getStatus(), iter.second->getName().c_str() );
      }
   }
}
#endif

// -----------------------------------------------------------------------------

void RoutineCtrlManager::setupTimer( std::shared_ptr<Routine> f_routine_sp )
{
   DIA_TR_SCOPE();

   m_timerRepository.addTimer( f_routine_sp );
   m_timerRepository.addTimerListener( f_routine_sp, this );
   m_timerRepository.startTimer( f_routine_sp, m_timerValue_ms );
}

// ------------------------------------------------------------------------------------------------

void RoutineCtrlManager::vFsmRemoveRoutine( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( !m_currentToBeRemovedRoutines.empty() )
   {
      auto currentToBeRemovedRoutine_sp { popCurrentToBeRemovedRoutines() };

      if( nullptr != currentToBeRemovedRoutine_sp )
      {
         auto iter { m_activeStoppableRoutines.find( currentToBeRemovedRoutine_sp->getUid() ) };

         if( iter != m_activeStoppableRoutines.end() )
         {
            currentToBeRemovedRoutine_sp->setStatus( RoutineStatus::ABORTED );
            (void) m_activeStoppableRoutines.erase( currentToBeRemovedRoutine_sp->getUid() );
            DIA_TR_INF( "Routine '%s' / 0x%04X removed from m_activeRoutines", currentToBeRemovedRoutine_sp->getName(), currentToBeRemovedRoutine_sp->getRoutineID() );
         }

         if( !m_activeStoppableRoutines.empty() )
         {
            m_activeStoppableRoutineIter = m_activeStoppableRoutines.begin();
         }

         vUpdateRoutineCtrlStatus();
      }
   }

   #ifdef ENABLE_DEBUG_TRACES_FOR_ROUTINECTRLMANAGER
   // enable for debugging
   traceRoutines();
   #endif
}

// ------------------------------------------------------------------------------------------------

void RoutineCtrlManager::vFsmReset( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

void RoutineCtrlManager::vFsmStopNextRoutine( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( ( m_activeStoppableRoutineIter != m_activeStoppableRoutines.end() ) && ( nullptr != m_activeStoppableRoutineIter->second ) )
   {
      std::shared_ptr<Routine> routine_sp { m_activeStoppableRoutineIter->second };
      DIA_TR_INF( "Try to stop routine %u 0x%04x", routine_sp->getRoutineID(), routine_sp->getRoutineID() );

      // we want to stop the identified routine. Fill params with the minimum required number of bytes (zeroes)
      std::vector<uint8_t> params( getMinBytes( routine_sp, DIA_C_U8_UDS_RTCTRL_ROUTINE_STOP ), 0U );

      if( routine_sp->getStartIsPending() )
      {
         DIA_TR_FAT( "routine start is pending, cannot stop next routine!" );
         setInternalStopOperationIsRunning( false );

         return;
      }

      if( routine_sp->getStopIsPending() )
      {
         DIA_TR_FAT( "routine stop is pending, cannot stop next routine!" );
         setInternalStopOperationIsRunning( false );

         return;
      }
      routine_sp->setStopIsPending( true );

      // Setup a timer for monitoring the stop process. The answer on stopping the routine
      // is expected as a call of the callback method vOnRoutineUpdate(). If this call does
      // not come in time, the timer will expire and the callback method vOnTimerElapsed()
      // will be called. This leads to cleanup the routine from activeStoppableRoutines repo and
      // to inform the listener about the timeout if the stop came from external tester.
      setupTimer( routine_sp );

      // stop the routine
      if( DIA_SUCCESS != routine_sp->stop( params ) )
      {
         DIA_TR_WRN( "routine_sp->stop(params) failed" );
      }
   }
   else
   {
      DIA_TR_INF( "No routine to be stopped." );

      // reset flag
      setInternalStopOperationIsRunning( false );
   }
}

// -----------------------------------------------------------------------------

void RoutineCtrlManager::vFsmStartRoutine( void* pArg )
{
   DIA_TR_SCOPE();
   (void) pArg;

   if( !m_currentToBeStartedRoutineContainer_sp )
   {
      DIA_TR_FAT( "m_currentToBeStartedRoutineContainer_sp is nullptr" );

      return;
   }

   // start routine and fill result vector if routine was completed
   if( m_currentToBeStartedRoutineContainer_sp->routine_sp && m_currentToBeStartedRoutineContainer_sp->message_sp )
   {
      m_currentToBeStartedRoutineContainer_sp->routine_sp->setStartIsPending( true );
      m_currentToBeStartedRoutineContainer_sp->routine_sp->setStatus( RoutineStatus::IN_PROGRESS );

      // Future extension
      // now start the timer if required
      // if( RoutineMonitoringMode::NOT_SUPPORTED != m_currentToBeStartedRoutine_sp->getMonitoringMode() )
      // {
      //    uint8_t timerValue { 10U }; // ToDo: get the timer value from the routine

      //    m_currentToBeStartedRoutine_sp->setMonitoringMode( RoutineMonitoringMode::ENABLED, timerValue );

      //    if( ( timerValue > 0U ) && ( DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE != timerValue ) )
      //    {
      //       m_timer_p->addTimerClient( m_currentToBeStartedRoutine_sp );
      //       m_timer_p->start( DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_TIMEOUT, DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_CYCLETIME );
      //       DIA_TR_INF( "Timer started ..." );
      //    }
      // }
      // else
      // {
      //    DIA_TR_INF( "RoutineMonitoringMode::NOT_SUPPORTED" );
      // }

      // start the routine
      tDiaResult retCode { m_currentToBeStartedRoutineContainer_sp->routine_sp->start( m_currentToBeStartedRoutineContainer_sp->params, DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE, m_currentToBeStartedRoutineContainer_sp->message_sp ) };

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_ERR( "Routine could not be started." );
         m_currentToBeStartedRoutineContainer_sp->routine_sp->setStartIsPending( false );
         m_currentToBeStartedRoutineContainer_sp->routine_sp->setStatus( RoutineStatus::ABORTED );
      }
   }
   else
   {
      // ToDo: What now ? We cannnot sent an answer to the tester because the member variables are not usable.
      DIA_TR_FAT( "Logical error" );
   }

   m_currentToBeStartedRoutineContainer_sp.reset();
}

void RoutineCtrlManager::vFsmStopRoutine( void* pArg )
{
   DIA_TR_SCOPE();

   StopRoutineContainer* stopRoutineContainer_p { static_cast<StopRoutineContainer*>( pArg ) };

   if( nullptr == stopRoutineContainer_p )
   {
      DIA_TR_ERR( "args_p is nullptr" );

      return;
   }

   // stop routine and fill result vector if routine was completed
   if( stopRoutineContainer_p->routine_sp )
   {
      stopRoutineContainer_p->routine_sp->setStopIsPending( true );
      stopRoutineContainer_p->routine_sp->setStatus( RoutineStatus::IN_PROGRESS );
      tDiaResult retCode { stopRoutineContainer_p->routine_sp->stop( stopRoutineContainer_p->params ) };

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_ERR( "Routine could not be stopped." );
         stopRoutineContainer_p->routine_sp->setStatus( RoutineStatus::ABORTED );
      }
   }
   else
   {
      // ToDo: What now ? We cannnot sent an answer to the tester because the member variables are not usable.
      DIA_TR_FAT( "Logical error" );
   }

   delete stopRoutineContainer_p;
}

void RoutineCtrlManager::vFsmResetCurrentToBeStartedRoutineDelayed( void* pArg )
{
   DIA_TR_SCOPE();
   (void) pArg;
   m_currentToBeStartedRoutineDelayed = false;

   // at this point the internal stop process is finished, therefore the flag must be reset also here
   setInternalStopOperationIsRunning( false );
}

void RoutineCtrlManager::vFsmInformListener( void* pArg )
{
   DIA_TR_SCOPE();

   InformListenerContainer* informListenerContainer_p { static_cast<InformListenerContainer*>( pArg ) };

   if( nullptr == informListenerContainer_p )
   {
      DIA_TR_FAT( "informListenerContainer_p is nullptr" );

      return;
   }

   if( !informListenerContainer_p->routine_sp )
   {
      DIA_TR_FAT( "informListenerContainer_p->routine_sp is nullptr" );
      delete informListenerContainer_p;

      return;
   }

   IRoutineControlListener* listener_p { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryListener<IRoutineControlListener>( &listener_p ) ) && ( nullptr != listener_p ) )
   {
      listener_p->vOnRoutineUpdate( *informListenerContainer_p->routine_sp );
   }

   informListenerContainer_p->routine_sp->setTimeOutOccurred( false );
   delete informListenerContainer_p;
}

// ------------------------------------------------------------------------------------------------

void RoutineCtrlManager::vFsmRoutineUpdate( void* pArg )
{
   DIA_TR_SCOPE();

   UID* routineUid_p { static_cast<UID*>( pArg ) };

   if( nullptr == routineUid_p )
   {
      DIA_TR_ERR( "routineUID_p is nullptr" );

      return;
   }

   bool needToActivate { false };
   bool needToRemove { false };

   std::shared_ptr<Routine> routine_sp { nullptr };

   if( ( queryRoutine( *routineUid_p, /*&*/ routine_sp ) != DIA_SUCCESS ) || ( nullptr == routine_sp ) )
   {
      DIA_TR_ERR( "Routine not found in m_pluginRep" );
      // free memory of pArg (routineUid_p)
      delete routineUid_p;
      routineUid_p = nullptr;

      return;
   }

   // free memory of pArg (routineUid_p)
   delete routineUid_p;
   routineUid_p = nullptr;

   if( routine_sp->isResultReady() )
   {
      RoutineStatus        routineStatus { routine_sp->getStatus() };
      std::vector<uint8_t> routineResults {};
      tDiaResult           routineErrorCode { routine_sp->getErrorCode() };

      if( routine_sp->getStartIsPending() )
      {
         routine_sp->setStartIsPending( false );

         if( DIA_SUCCESS == routineErrorCode )
         {
            needToActivate = true;
         }
         else
         {
            DIA_TR_ERR( "routine with routineId 0x%04X has routineErrorCode: 0x%04X", routine_sp->getRoutineID(), routineErrorCode );
         }
      }

      if( routine_sp->getStopIsPending() )
      {
         // stop the timer
         m_timerRepository.stopTimer( routine_sp );

         routine_sp->setStopIsPending( false );
         needToRemove = true;
      }

      if( needToActivate )
      {
         addCurrentActivatedRoutine( routine_sp );

         auto event_sp =
            std::make_shared<ukernel::Event>(
               std::string( "EV_ROUTINE_CONTROL_MANAGER_FSM_EVENT_ROUTINE_ACTIVATED" ),
               [this]()
               {
                  if( nullptr != this->m_fsm_p )
                  {
                     this->m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineActivated, nullptr );
                  }
               }
               );

         (void) postEvent( event_sp );
      }
      else if( needToRemove )
      {
         addCurrentToBeRemovedRoutine( routine_sp );
         auto event_sp =
            std::make_shared<ukernel::Event>(
               std::string( "EV_ROUTINE_CONTROL_MANAGER_FSM_EVENT_ROUTINE_DEACTIVATED" ),
               [this]()
               {
                  if( nullptr != this->m_fsm_p )
                  {
                     this->m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineDeactivated, nullptr );
                  }
               }
               );

         (void) postEvent( event_sp );
      }
      else
      {
         DIA_TR_INF( "Neither needToActivate nor needToRemove" );
      }
      DIA_TR_INF( "routineStatus = %d", routineStatus );
   }
   else
   {
      DIA_TR_INF( "Result is not ready yet." );
   }

   if( !m_currentToBeStartedRoutineDelayed )
   {
      auto event2_sp =
         std::make_shared<ukernel::Event>(
            std::string( "EV_ROUTINE_CONTROL_MANAGER_FSM_EVENT_INFORM_LISTENER" ),
            [this, routine_sp]()
            {
               if( nullptr != this->m_fsm_p )
               {
                  this->m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evInformListener, new InformListenerContainer { routine_sp } );
               }
            }
            );

      (void) postEvent( event2_sp );
   }
   else
   {
      DIA_TR_INF( "Routine start is delayed." );
   }
}

// -----------------------------------------------------------------------------

void RoutineCtrlManager::vFsmHandleTimerExpired( void* pArg )
{
   DIA_TR_SCOPE();

   UID* routineUid_p { static_cast<UID*>( pArg ) };

   if( nullptr == routineUid_p )
   {
      DIA_TR_ERR( "routineUID_p is nullptr" );

      return;
   }

   std::shared_ptr<Routine> routine_sp { nullptr };
   auto                     iter { m_pluginRep.find( *routineUid_p ) };

   if( ( m_pluginRep.end() != iter ) && iter->second )
   {
      routine_sp = iter->second;
   }
   else
   {
      DIA_TR_ERR( "Routine not found in m_pluginRep" );

      return;
   }

   // free memory of pArg (routineUid_p)
   delete routineUid_p;
   routineUid_p = nullptr;

   // currently there is only a timer foreseen for stoppping the routines
   if( routine_sp->getStopIsPending() )
   {
      // stop the timer
      m_timerRepository.stopTimer( routine_sp );
      routine_sp->setStopIsPending( false );
      routine_sp->vOnServiceCancel();

      addCurrentToBeRemovedRoutine( routine_sp );
      (void) postEvent(
         std::make_shared<ukernel::Event>(
            std::string( "EV_ROUTINE_CONTROL_MANAGER_FSM_EVENT_ROUTINE_DEACTIVATED" ),
            [this]()
            {
               if( nullptr != this->m_fsm_p )
               {
                  this->m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineDeactivated, nullptr );
               }
            }
            ) );

      if( !m_currentToBeStartedRoutineDelayed )
      {
         routine_sp->setTimeOutOccurred( true );

         (void) postEvent(
            std::make_shared<ukernel::Event>(
               std::string( "EV_ROUTINE_CONTROL_MANAGER_FSM_EVENT_INFORM_LISTENER" ),
               [this, routine_sp]()
               {
                  if( nullptr != this->m_fsm_p )
                  {
                     this->m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evInformListener, new InformListenerContainer { routine_sp } );
                  }
               }
               ) );
      }
   }
}

// -----------------------------------------------------------------------------

void RoutineCtrlManager::vFsmInit( void* pArg )
{
   DIA_TR_SCOPE();
   (void) pArg;
   setInternalStopOperationIsRunning( false );
}

// -----------------------------------------------------------------------------

void RoutineCtrlManager::vFsmHandleRoutineCanceled( void* pArg )
{
   DIA_TR_SCOPE();
   UID* routineUid_p { static_cast<UID*>( pArg ) };

   if( nullptr == routineUid_p )
   {
      DIA_TR_ERR( "routineUID_p is nullptr" );

      return;
   }

   auto iter { m_pluginRep.find( *routineUid_p ) };

   if( ( m_pluginRep.end() != iter ) && iter->second )
   {
      std::shared_ptr<Routine> routine_sp { iter->second };

      if( routine_sp->getStartIsPending() )
      {
         routine_sp->setStartIsPending( false );
      }
   }
   else
   {
      DIA_TR_ERR( "Routine not found in m_pluginRep" );
   }

   // free memory of pArg (routineUid_p)
   delete routineUid_p;
   routineUid_p = nullptr;
}

// -----------------------------------------------------------------------------

bool RoutineCtrlManager::bFsmIsNoRoutineActive( void* /*pArg*/ )
{
   return m_activeStoppableRoutines.empty();
}

bool RoutineCtrlManager::bFsmCurrentToBeRemovedRoutinesEmpty( void* pArg )
{
   DIA_TR_SCOPE();
   (void) pArg;

   return m_currentToBeRemovedRoutines.empty();
}

bool RoutineCtrlManager::bFsmCurrentToBeStartedRoutineDelayed( void* pArg )
{
   DIA_TR_SCOPE();
   (void) pArg;

   return m_currentToBeStartedRoutineDelayed;
}

// ------------------------------------------------------------------------------------------------

} // namespace routines

} // namespace dia
