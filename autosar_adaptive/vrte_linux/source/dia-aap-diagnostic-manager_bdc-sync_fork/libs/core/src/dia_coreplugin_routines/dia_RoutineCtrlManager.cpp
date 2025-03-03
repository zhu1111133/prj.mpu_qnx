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
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_defsUds.h>
#include <dia_defsProps.h>
#include <dia_PropertyManager.h>
#include <dia_InterfaceManager.h>
#include <dia_core.h>
#include <dia_routines.h>
#include <dia_Routine.h>
#include <dia_RoutineCtrlManager.h>
#include <dia_RoutineCtrlTimer.h>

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

RoutineCtrlManager* getInstanceOfRoutineControlManager()
{
   return g_getInstanceOfRoutineCtrlManagerFP();
}

void releaseInstanceOfRoutineControlManager()
{
   g_releaseInstanceOfRoutineCtrlManagerFP();
}

// implementation of the singleton methods
DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( RoutineCtrlManager )

//------------------------------------------------------------------------------

RoutineCtrlManager::RoutineCtrlManager()
   : ukernel::Object(),
     ukernel::Listener(),
     Manager<Routine, UID>( "dia::RoutineCtrlManager" ),
     dia_RoutineCtrlManagerFSM::FsmBehaviour(),
     engine::ISessionListenerImpl(),
     IRoutineControl(),
     mpTimer( getInstanceOfRoutineCtrlTimer() )
{
   DIA_TR_SCOPE();
   mActiveRoutineIter = mActiveRoutines.end();
}

//------------------------------------------------------------------------------

RoutineCtrlManager::~RoutineCtrlManager()
{
//   _BP_TRY_BEGIN
//   {
   releaseInstanceOfRoutineCtrlTimer();
   mpTimer = nullptr;
   mActiveRoutines.clear();
   mActiveRoutineIter = mActiveRoutines.end();
//      mRoutineRep.clear();

   delete mpFSM;
   mpFSM = nullptr;

//   }
//   _BP_CATCH_ALL
//   {
//      DIA_TR_ERR("EXCEPTION CAUGHT: dia::RoutineCtrlManager::~RoutineCtrlManager !!!");
//      DIA_ASSERT_ALWAYS();
//   }
//   _BP_CATCH_END
}

//-----------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::setup()
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   // create the state machine object
   if( dia_RoutineCtrlManagerFSM::Fsm::createFSM( &mpFSM, this ) == true )
   {
      DIA_TR_INF( "### dia::RoutineCtrlManager state machine instantiated and initialized ###" );
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::tearDown()
{
   delete mpFSM;
   mpFSM = nullptr;

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::addRoutine( std::shared_ptr<Routine> pRoutine )
{
   DIA_TR_SCOPE();

   return this->addPlugin( pRoutine );
//
//   if ( !pRoutine ) return DIA_E_INVALID_POINTER;
//
//   tDiaResult retCode = DIA_FAILED;
//
//   mRoutineRepIter = mRoutineRep.find(pRoutine->getUID());
//   if ( mRoutineRepIter == mRoutineRep.end() )
//   {
//      mRoutineRep[pRoutine->getUID()] = pRoutine;
//      retCode = DIA_SUCCESS;
//   }
//
//   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::removeRoutine( UID uid )
{
   DIA_TR_SCOPE();

   return this->removePlugin( uid );

//   tDiaResult retCode = DIA_E_NOT_FOUND;
//
//   mRoutineRepIter = mRoutineRep.find(uid);
//   if ( mRoutineRepIter != mRoutineRep.end() )
//   {
////      dia_Routine* pRoutine = mRoutineRep[routineID];
//      mRoutineRep.erase(uid);
////      OSAL_DELETE pRoutine;
//      retCode = DIA_SUCCESS;
//   }
//
//   return retCode;
}

//------------------------------------------------------------------------------

uint16_t RoutineCtrlManager::numberOfRoutines() const
{
   return static_cast<uint16_t>( mPluginRep.size() ); //(uint16_t) mRoutineRep.size();
}

//------------------------------------------------------------------------------

RoutineStatus RoutineCtrlManager::getRoutineControlStatus()
{
   DIA_TR_SCOPE();

   // update the current status
   vUpdateRoutineCtrlStatus();

   // return the current status
   return mRoutineCtrlStatus;
}

//-----------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::addRoutineControlListener( UID uid, IRoutineControlListener* pListener )
{
   DIA_TR_SCOPE();

   if( !pListener )
   {
      return DIA_E_INVALID_POINTER;
   }

   //Routine* pRoutine = 0;
   std::shared_ptr<Routine> pRoutine = nullptr;

   if( ( queryRoutine( uid, /*&*/ pRoutine ) != DIA_SUCCESS ) || ( !pRoutine ) )
   {
      return DIA_E_NOT_FOUND;
   }

   tDiaResult                                                retCode = DIA_FAILED;
   auto /*std::map<UID,IRoutineControlListener*>::iterator*/ iter    = mListenerRep.find( uid );

   if( iter == mListenerRep.end() )
   {
      DIA_TR_INF( "ADDING ROUTINE CONTROL LISTENER FOR ROUTINE \"%s\"", pRoutine->getName().c_str() );
      mListenerRep[uid] = pListener;
      retCode           = DIA_SUCCESS;
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::removeRoutineControlListener( UID uid, IRoutineControlListener* pListener )
{
   DIA_TR_SCOPE();

   if( nullptr == pListener )
   {
      return DIA_E_INVALID_POINTER;
   }

   std::shared_ptr<Routine> pRoutine = nullptr;

   if( ( queryRoutine( uid, /*&*/ pRoutine ) != DIA_SUCCESS ) || ( nullptr == pRoutine ) )
   {
      return DIA_E_NOT_FOUND;
   }

   tDiaResult retCode = DIA_E_NOT_FOUND;

   auto const iter = mListenerRep.find( uid );

   if( iter != mListenerRep.end() )
   {
      mListenerRep.erase( uid );
      DIA_TR_INF( "REMOVED ROUTINE CONTROL LISTENER FOR ROUTINE \"%s\"", pRoutine->getName().c_str() );
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

//------------------------------------------------------------------------------

//! update the RoutineCtrl status
void RoutineCtrlManager::vUpdateRoutineCtrlStatus()
{
   DIA_TR_SCOPE();

   uint8_t routinesActive   = 0;
   uint8_t routinesTimedOut = 0;
   uint8_t routinesAborted  = 0;

//   auto /*std::map<UID,Routine*>::iterator*/ iter = mPluginRep.begin(); //mRoutineRep.begin();
   // for ( auto iter = mPluginRep.begin(); iter != mPluginRep.end() /*mRoutineRep.end()*/; ++iter )
   for( auto& iter: mPluginRep )
   {
      std::shared_ptr<Routine> pRoutine = iter.second;

      if( nullptr != pRoutine )
      {
         switch( pRoutine->getStatus() )
         {
            case RoutineStatus::ABORTED:
               routinesAborted++;
               break;

            case RoutineStatus::TIMED_OUT:
               routinesTimedOut++;
               break;

            case RoutineStatus::IN_PROGRESS:
               routinesActive++;
               break;

            default:
               break;
         }  //lint !e788: not all items intentionally used within defaulted switch
      }
   }

   if( routinesActive )
   {
      mRoutineCtrlStatus = RoutineStatus::IN_PROGRESS;
   }
   else if( routinesTimedOut )
   {
      mRoutineCtrlStatus = RoutineStatus::TIMED_OUT;
   }
   else if( routinesAborted )
   {
      mRoutineCtrlStatus = RoutineStatus::ABORTED;
   }
   else
   {
      mRoutineCtrlStatus = RoutineStatus::IDLE;
   }
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::startRoutine( UID uid, std::vector<uint8_t>& params, uint8_t timerValue )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_E_NOT_FOUND;

   DIA_TR_INF( "Starting Routine %d", uid );

   auto rIter = mPluginRep.find( uid ); //mRoutineRepIter = mRoutineRep.find(uid);

//   if ( mRoutineRepIter != mRoutineRep.end() )
   if( rIter != mPluginRep.end() )
   {
      std::shared_ptr<Routine> pRoutine = rIter->second;

      retCode = pRoutine->start( params, timerValue );

      // now start the timer if required
      if( pRoutine->getMonitoringMode() != RoutineMonitoringMode::NOT_SUPPORTED )
      {
         pRoutine->setMonitoringMode( RoutineMonitoringMode::ENABLED, timerValue );

         if( mpTimer && ( timerValue > 0 ) && ( timerValue != DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) )
         {
            mpTimer->addTimerClient( pRoutine );
            mpTimer->start( DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_TIMEOUT, DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_CYCLETIME );
            DIA_TR_INF( "Timer started ..." );
         }
      }

      vUpdateRoutineCtrlStatus();

      if( rIter->second->isResultReady() )
      {
         rIter->second->setStatus( RoutineStatus::IN_PROGRESS );

         if( mpFSM )
         {
            mpFSM->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineActivated, (void*) &( rIter->second ) );
         }
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::stopRoutine( UID uid, std::vector<uint8_t>& params )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_E_NOT_FOUND;

   DIA_TR_INF( "Stopping Routine %d", uid );

   auto rIter = mPluginRep.find( uid ); //mRoutineRepIter = mRoutineRep.find(uid);

//   if ( mRoutineRepIter != mRoutineRep.end() )
   if( rIter != mPluginRep.end() )
//   mRoutineRepIter = mRoutineRep.find(uid);
//   if ( mRoutineRepIter != mRoutineRep.end() )
   {
      // if the timer is currently active we have to stop it
      mpTimer->removeTimerClient( rIter->second );

      retCode = rIter->second->stop( params );

      vUpdateRoutineCtrlStatus();

      if( retCode == DIA_SUCCESS && rIter->second->isResultReady() )
      {
         rIter->second->setStatus( RoutineStatus::ABORTED );

         if( mpFSM )
         {
            mpFSM->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineDeactivated, (void*) &( rIter->second ) );
         }
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::requestRoutineResult( UID uid, std::vector<uint8_t>& results )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_E_NOT_FOUND;

   DIA_TR_INF( "Requesting Results from Routine %d", uid );

   auto rIter = mPluginRep.find( uid ); //mRoutineRepIter = mRoutineRep.find(uid);

//   if ( mRoutineRepIter != mRoutineRep.end() )
   if( rIter != mPluginRep.end() )
//   mRoutineRepIter = mRoutineRep.find(uid);
//   if ( mRoutineRepIter != mRoutineRep.end() )
   {
      retCode = mPluginRep[uid]->requestResult( results );
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::onRoutineTimeout( UID uid )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_NOT_FOUND };

   auto rIter = mPluginRep.find( uid ); //mRoutineRepIter = mRoutineRep.find(uid);

//   if ( mRoutineRepIter != mRoutineRep.end() )
   if( rIter != mPluginRep.end() )
//   mRoutineRepIter = mRoutineRep.find(uid);
//   if ( mRoutineRepIter != mRoutineRep.end() )
   {
      std::shared_ptr<Routine> pRoutine = mPluginRep[uid];

      if( nullptr != pRoutine )
      {
         if( nullptr != mpTimer )
         {
            // if the timer is currently active we have to stop it
            mpTimer->removeTimerClient( pRoutine );
         }
         else
         {
            DIA_TR_WRN( "mpTimer is a nullptr." );
         }

         pRoutine->vOnServiceTimeout();
         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_WRN( "pRoutine is a nullptr." );
      }
   }

   if( nullptr != mpFSM )
   {
      mpFSM->acceptEvent( dia_RoutineCtrlManagerFSM::evTimeout, nullptr );
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::onRoutineCancel( UID uid )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_NOT_FOUND };

   auto rIter = mPluginRep.find( uid );

   if( rIter != mPluginRep.end() )
   {
      std::shared_ptr<Routine> pRoutine = mPluginRep[uid];

      if( nullptr != pRoutine )
      {
         if( nullptr != mpTimer )
         {
            // if the timer is currently active we have to stop it
            mpTimer->removeTimerClient( pRoutine );
         }
         else
         {
            DIA_TR_WRN( "mpTimer is a nullptr." );
         }

         pRoutine->vOnServiceCancel();
         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_WRN( "pRoutine is a nullptr." );
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

//bool
//RoutineCtrlManager::bIsResultReady ( UID uid )
//{
//   bool retCode = false;
//
//   mRoutineRepIter = mRoutineRep.find(uid);
//   if ( mRoutineRepIter != mRoutineRep.end() )
//   {
//      retCode = mRoutineRep[uid]->bIsResultReady();
//   }
//
//   return retCode;
//}

//------------------------------------------------------------------------------

bool RoutineCtrlManager::isResultReady( UID uid )
{
   bool retCode = false;

   auto rIter = mPluginRep.find( uid ); //mRoutineRepIter = mRoutineRep.find(uid);

//   if ( mRoutineRepIter != mRoutineRep.end() )
   if( rIter != mPluginRep.end() )
//   mRoutineRepIter = mRoutineRep.find(uid);
//   if ( mRoutineRepIter != mRoutineRep.end() )
   {
      retCode = mPluginRep[uid]->isResultReady();
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::queryRoutine( UID uid, std::shared_ptr<Routine>& ppRoutine )
{
   DIA_TR_SCOPE();

//   if ( !ppRoutine ) return DIA_E_INVALID_POINTER;

   tDiaResult retCode = DIA_E_NOT_FOUND;

//   *ppRoutine = 0;
   ppRoutine = nullptr;
   auto rIter = mPluginRep.find( uid ); //mRoutineRepIter = mRoutineRep.find(uid);

//   if ( mRoutineRepIter != mRoutineRep.end() )
   if( rIter != mPluginRep.end() )
//   mRoutineRepIter = mRoutineRep.find(uid);
//   if ( mRoutineRepIter != mRoutineRep.end() )
   {
      std::shared_ptr<Routine> pRoutine = mPluginRep[uid];

      if( pRoutine )
      {
         //*ppRoutine = pRoutine;
         ppRoutine = pRoutine;
         retCode   = DIA_SUCCESS;
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::queryRoutineByUdsRoutineID( uint16_t udsRoutineID, std::shared_ptr<Routine>& /*dia_Routine***/ ppRoutine )
{
   DIA_TR_SCOPE();

//   if ( !ppRoutine ) return DIA_E_INVALID_POINTER;

   tDiaResult retCode = DIA_E_NOT_FOUND;

   //*ppRoutine = 0;
   ppRoutine = nullptr;

//   std::map<UID,dia_Routine*>::iterator iter = mRoutineRep.begin();
   // for ( auto iter = mPluginRep.begin(); iter != mPluginRep.end(); iter++ )
   for( auto& iter : mPluginRep )
   {
      std::shared_ptr<Routine> /*Routine**/ pActRoutine = iter.second;

      if( pActRoutine )
      {
         DIA_TR_INF( "queryRoutineByRoutineID: uid=0x%08x, rid=0x%04x", pActRoutine->getUID(), pActRoutine->getRoutineID() );
      }

      if( pActRoutine && ( pActRoutine->getRoutineID() == udsRoutineID ) )
      {
         DIA_TR_INF( "queryRoutineByDID: routine found !!!" );
//         *ppRoutine = pActRoutine;
         ppRoutine = pActRoutine;
         retCode   = DIA_SUCCESS;
         break;
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::configureSessionHandling( uint8_t currentSession, uint8_t nextSession, bool stopMode )
{
   uint16_t key = (uint16_t) ( ( ( (uint16_t) currentSession ) << 8 ) + ( (uint16_t) nextSession ) );

   mSessionHandlingRep[key] = stopMode;

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult RoutineCtrlManager::configureSessionHandling( uint8_t currentSession, bool stopMode )
{
   return configureSessionHandling( currentSession, engine::defsUds::DIA_C_U8_UDS_SESSION_INVALID, stopMode );
}

//------------------------------------------------------------------------------

//void
//RoutineCtrlManager::vOnSessionChanged ( const uint8_t /*newSessionId*/, const uint8_t /*oldSessionId*/ )
//{
//    DIA_TR_SCOPE();
//
//   if ( oldSessionId == newSessionId ) {
//      return;
//   }
//
//   if ( oldSessionId == DIA_C_U8_UDS_SESSION_DEFAULT )
//   {
//      // this service is not allowed in the default session, so we have nothing to do
//      return;
//   }
//
//   switch ( newSessionId )
//   {
//   case DIA_C_U8_UDS_SESSION_EXTENDED:
//   case DIA_C_U8_UDS_SESSION_VW_EOL:
//   case DIA_C_U8_UDS_SESSION_DEVELOPMENT:
//      // we have nothing to do
//      break;
//
//   case DIA_C_U8_UDS_SESSION_DEFAULT:
//      // ioctrls and remote control is not allowed in the default session so they have to be stopped
//      {
//          msgBuffer[2] = DIA_C_U16_UDS_SUBID_REMOTE_CONTROL_STOP >> 8;
//          msgBuffer[3] = DIA_C_U16_UDS_SUBID_REMOTE_CONTROL_STOP  & 0xFF;
//
//          // Create an object containing the UDS msg. It is deleted by DiagSessionUds::ReadyForReqRx::OnEnter
//          dia_tclDiagMsgBufferUds* pMsgBuff = OSAL_NEW dia_tclDiagMsgBufferUds (
//              &msgBuffer[0],
//              uint16_t(sizeof msgBuffer),
//              vRemoteControlConfTxOk,
//              dia_tclDiagMsgBuffer::holds_internal_request
//              );
//
//          NORMAL_M_ASSERT(pMsgBuff);
//          if (pMsgBuff)
//          {
//              // Create and send a ReqRx event to the uds session queue
//              DiagSessionUds::getInstance()->vEmit(EventReqRx(pMsgBuff));
//          }
//          else
//          {
//            // tbd
//          }
//      }
//      break;
//
//   default:
//      break;
//   }
//}

void RoutineCtrlManager::vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t f_oldSessionId )
{
   DIA_TR_SCOPE();

   if( f_oldSessionId == f_newSessionId )
   {
      return;
   }

   uint8_t    defaultSession = 0;
   tDiaResult retCode        = props::getProperty( props::DIA_PROP_DEFAULT_SESSION, defaultSession );

   if( retCode != DIA_SUCCESS )
   {
      DIA_TR_INF( "!!! FAILED TO RETRIEVE DEFAULT SESSION VALUE (errCode = 0x%08X", retCode );

      return;
   }

   // routine controls are not allowed in default session. if we are currently in the default session we are done
   if( f_oldSessionId == defaultSession )
   {
      return;
   }

   // per default we don't stop active iocontrols to retain backward compatibility
   bool needToStopActiveRoutines = false;

   uint16_t                                   key  = (uint16_t) ( ( ( (uint16_t) f_oldSessionId ) << 8 ) + ( (uint16_t) f_newSessionId ) );
   auto /*std::map<uint16_t,bool>::iterator*/ iter = mSessionHandlingRep.find( key );

   if( iter != mSessionHandlingRep.end() )
   {
      needToStopActiveRoutines = iter->second;
   }
   else
   {
      // we don't have a specific rule for this particular session change, so we check for a generic rule
      key  = uint16_t( ( f_oldSessionId << 8 ) + engine::defsUds::DIA_C_U8_UDS_SESSION_INVALID );
      iter = mSessionHandlingRep.find( key );

      if( iter != mSessionHandlingRep.end() )
      {
         needToStopActiveRoutines = iter->second;
      }
   }

   if( needToStopActiveRoutines && ( nullptr != mpFSM ) )
   {
      mpFSM->acceptEvent( dia_RoutineCtrlManagerFSM::evTerminateAllRoutines, nullptr );
   }
}

//-----------------------------------------------------------------------------

const std::map<UID, std::shared_ptr<Routine>>& RoutineCtrlManager::getRoutines() const
{
   return mPluginRep;
}

//-----------------------------------------------------------------------------

void RoutineCtrlManager::vOnRoutineUpdate( Routine& routine )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "###########################################" );
   DIA_TR_INF( "#" );
   DIA_TR_INF( "# vOnRoutineUpdate !!" );
   DIA_TR_INF( "#" );
   DIA_TR_INF( "# NAME = %s", routine.getName().c_str() );
   DIA_TR_INF( "# UID  = 0x%08X", routine.getUID() );
   DIA_TR_INF( "# TYPE = %d", routine.getType() );
   DIA_TR_INF( "#" );
   DIA_TR_INF( "###########################################" );

   RoutineStatus routineStatus = routine.getStatus();

   if( routineStatus == RoutineStatus::IN_PROGRESS )
   {
      if( mpFSM )
      {
         mpFSM->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineActivated, &routine );
      }
   }
   else if( routineStatus == RoutineStatus::ABORTED )
   {
      if( mpFSM )
      {
         mpFSM->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineDeactivated, &routine );
      }
   }
   else
   {
      DIA_TR_INF( "routineStatus = %d", routineStatus );
   }

   IRoutineControlListener* pListener = nullptr;

   ukernel::queryListener<IRoutineControlListener>( &pListener );

   if( pListener )
   {
      pListener->vOnRoutineUpdate( routine );
   }
}

//-----------------------------------------------------------------------------

void RoutineCtrlManager::vOnRoutineCanceled( Routine& routine )
{
   DIA_TR_SCOPE();

   IRoutineControlListener* pListener { nullptr };

   ukernel::queryListener<IRoutineControlListener>( &pListener );

   if( pListener )
   {
      pListener->vOnRoutineCanceled( routine );
   }
}

//-----------------------------------------------------------------------------

void RoutineCtrlManager::vFsmHandleTimeout( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

void RoutineCtrlManager::vFsmCollectRoutines( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   // collect the uids of all active ioctrl signals
   mActiveRoutines.clear();

//   mRoutineRepIter = mRoutineRep.begin();
   // for ( auto rIter=mPluginRep.begin(); rIter != mPluginRep.end(); ++rIter )
   for( auto& rIter : mPluginRep )
   {
      std::shared_ptr<Routine> pRoutine = rIter.second;

      if( pRoutine )
      {
         switch( pRoutine->getStatus() )
         {
            case RoutineStatus::IN_PROGRESS:
            case RoutineStatus::ABORTED:
            case RoutineStatus::TIMED_OUT:
               mActiveRoutines[pRoutine->getUID()] = pRoutine;
               break;

            default:
               break;
         }  //lint !e788: not all items intentionally used within defaulted switch
      }
   }

   // initialize the iterator we are using to traverse the list of active signals
   mActiveRoutineIter = mActiveRoutines.begin();
}

// Enum that specifies who controls the signal. Either ECU itself or the tester

//enum dia_eRoutineStatus
//{
//   DIA_EN_RTCTRL_STATUS_UNKNOWN = 0,
//   DIA_EN_RTCTRL_STATUS_IDLE,
//   DIA_EN_RTCTRL_STATUS_IN_PROGRESS,
//   DIA_EN_RTCTRL_STATUS_COMPLETED_AND_OK,
//   DIA_EN_RTCTRL_STATUS_COMPLETED_AND_NOK,
//   DIA_EN_RTCTRL_STATUS_ABORTED,
//   DIA_EN_RTCTRL_STATUS_TIMED_OUT,
//   DIA_EN_RTCTRL_STATUS_COUNT
//};

//-----------------------------------------------------------------------------

void RoutineCtrlManager::vFsmAddRoutine( void* pArg )
{
   DIA_TR_SCOPE();

   if( !pArg )
   {
      return;
   }

   std::shared_ptr<Routine> /*Routine**/ pRoutine = *( ( std::shared_ptr<Routine>*/*Routine**/ ) pArg );

   mActiveRoutines[pRoutine->getUID()] = pRoutine;

//   vUpdateRoutineCtrlStatus();
}

//-----------------------------------------------------------------------------

void RoutineCtrlManager::vFsmRemoveRoutine( void* pArg )
{
   DIA_TR_SCOPE();

   if( !pArg )
   {
      return;
   }

   std::shared_ptr<Routine> pRoutine = *( ( std::shared_ptr<Routine>* /*Routine**/ ) pArg );

   auto /*std::map<UID,Routine*>::iterator*/ iter = mActiveRoutines.find( pRoutine->getUID() );

   if( iter != mActiveRoutines.end() )
   {
      mActiveRoutines.erase( pRoutine->getUID() );
   }

   if( mActiveRoutines.size() )
   {
      mActiveRoutineIter = mActiveRoutines.begin();
   }

   vUpdateRoutineCtrlStatus();
}

//-----------------------------------------------------------------------------

void RoutineCtrlManager::vFsmReset( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

void RoutineCtrlManager::vFsmStopNextRoutine( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( ( mActiveRoutineIter != mActiveRoutines.end() ) && ( nullptr != mActiveRoutineIter->second ) )
   {
      std::shared_ptr<Routine> /*Routine**/ pRoutine = mActiveRoutineIter->second;
      // we want to stop the identified routine
      std::vector<uint8_t> params;

      if( DIA_SUCCESS != pRoutine->stop( params ) )
      {
         DIA_TR_WRN( "pRoutine->stop(params) failed" );
      }

      if( pRoutine->isResultReady() )
      {
         // we don't have to wait. operation is complete. we can directly process the next signal
         pRoutine->setStatus( RoutineStatus::COMPLETED_AND_NOK /*DIA_EN_RTCTRL_STATUS_ABORTED*/ );

         if( nullptr != mpFSM )
         {
            mpFSM->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineDeactivated, (void*) &pRoutine );
         }
      }
   }
}

//-----------------------------------------------------------------------------

bool RoutineCtrlManager::bFsmIsNoRoutineActive( void* /*pArg*/ )
{
   return ( mActiveRoutines.size() > 0 ) ? false : true;
}

} // namespace routines

} // namespace dia
