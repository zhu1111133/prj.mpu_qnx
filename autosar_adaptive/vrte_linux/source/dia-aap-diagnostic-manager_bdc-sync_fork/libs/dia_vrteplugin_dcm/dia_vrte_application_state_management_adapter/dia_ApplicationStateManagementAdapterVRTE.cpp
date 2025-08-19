/*!
 * \file
 *
 * \brief      Application State Manager Adapter: Default Implementation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreadapter_app_state_managemenet
 *
 * \copyright  (c) 2021 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include <dia_ApplicationStateManagementAdapterVRTE.h>
#include <dia_ApplicationStateManager.h>
#include <dia_ApplicationState.h>
#include <dia_MicroCore.h>
#include <dia_Functor.h>
#include <dia_uCoreFSM.h>
#include <dia_Event.h>
#include <dia_Tracelogger.h>
#include <dia_Profiler.h>

#include <ara/com/types.h>
#include <ara/exec/execution_client.h>

#if defined (__QNX__)
#include <sys/trace.h> // for usage of TraceEvent
#endif

#include <unistd.h>
#include <csignal>

namespace dia {

namespace ukernel {

void ApplicationStateManagementAdapterVRTE::handleSignal( int signum )
{
   DIA_TR_SCOPE( );
   if ( SIGTERM == signum )
   {
      DIA_METERING_POINT(METERPT_APP_SHUTDOWN,METERPT_APP_NAME_DIAGNOSTIC_MANAGER);

      DIA_TR_INF( "BEFORE: requestApplicationStateChange(\"Shutdown\")" );
      dia::ukernel::ApplicationStateManager* pStateManager = dia::ukernel::getInstanceOfApplicationStateManager( );
      if(nullptr != pStateManager)
      {
         pStateManager->requestApplicationStateChange( "Shutdown" );
      }
      else
      {
         DIA_TR_ERR("pStateManager is nullptr");
      }
      DIA_TR_INF( "AFTER : requestApplicationStateChange(\"Shutdown\")" );
   }
}

ApplicationStateManagementAdapterVRTE::ApplicationStateManagementAdapterVRTE( )
   : ApplicationStateManagementAdapter()
{
   DIA_TR_SCOPE( );
}

// ------------------------------------------------------------------

ApplicationStateManagementAdapterVRTE::~ApplicationStateManagementAdapterVRTE( ) noexcept
{
}

// ------------------------------------------------------------------

void ApplicationStateManagementAdapterVRTE::onRunningStateEntered( )
{
   DIA_TR_SCOPE( );
   ara::exec::ExecutionClient exe_client;
   auto                       exec_status = exe_client.ReportExecutionState( ara::exec::ExecutionState::kRunning );

   if ( !exec_status )
   {
      DIA_TR_ERR( "Could not report DM State as Running to ExM" );
   }
   else
   {
      DIA_TR_MIN( "Reported DM State as Running to ExM" );
      #if defined (__QNX__)
      TraceEvent( _NTO_TRACE_INSERTUSRSTREVENT, DIA_TRC_QNX_EVENT_STARTUP_DM_FINISHED, "VRTE DiagnosticManager startup finished." );
      #endif
   }
   DIA_TR_MIN( "### State \"Running\" Reached !!" );
   DIA_METERING_POINT(METERPT_APP_RUNNING,METERPT_APP_NAME_DIAGNOSTIC_MANAGER);
}

// ------------------------------------------------------------------

void ApplicationStateManagementAdapterVRTE::onShutdownStateEntered( )
{
   DIA_TR_SCOPE( );

   DIA_TR_MIN( "### State \"Shutdown\" Reached !!" );

   dia::ukernel::MicroCore* pCore = dia::ukernel::getInstanceOfMicroCore( );

   if ( nullptr != pCore )
   {
      // create functor dia::ukernel::MicroCore::acceptEvent
      auto pFunctor = std::make_shared<dia::ukernel::FunctorTwoArgsNoReturnValue<dia::ukernel::MicroCore, dia_uCoreFSM::FsmEvent, void*>>(
         pCore, &dia::ukernel::MicroCore::acceptEvent, dia_uCoreFSM::evShutdown, nullptr );

      // create Event EV_UCORE_FSM_EVENT for uCore
      auto pEvent = std::make_shared<dia::ukernel::Event>( std::string( "EV_UCORE_FSM_EVENT" ), pFunctor );

      // post Event
      if ( nullptr != pEvent )
      {
         (void) pCore->postEvent( pEvent );
      }
      else
      {
         DIA_TR_WRN( "Event ptr is a nullptr." );
      }
   }
   else
   {
      DIA_TR_WRN( "pKernel is a nullptr." );
   }
}

// ------------------------------------------------------------------

std::unique_ptr<std::map<UID, std::shared_ptr<ApplicationState>>> ApplicationStateManagementAdapterVRTE::makeApplicationStates( )
{
   DIA_TR_SCOPE( );

   auto appStateRepo = std::make_unique<std::map<UID, std::shared_ptr<ApplicationState>>>( );

   DIA_TR_INF( "##### CREATING STATE \"Running\" #####" );
   auto stateRunning = std::make_shared<ApplicationState>( "Running" );

   ( *appStateRepo )[stateRunning->getUID( )] = /*std::move(*/ stateRunning /*)*/;
   stateRunning->setStateReachedAction( ApplicationStateManagementAdapterVRTE::onRunningStateEntered );

   DIA_TR_INF( "##### CREATING STATE \"Shutdown\" #####" );
   auto stateShutdown = std::make_shared<ApplicationState>( "Shutdown" );

   ( *appStateRepo )[stateShutdown->getUID( )] = /*std::move(*/ stateShutdown /*)*/;
   stateShutdown->setStateReachedAction( ApplicationStateManagementAdapterVRTE::onShutdownStateEntered );

   return( appStateRepo );
}

// ------------------------------------------------------------------

tDiaResult ApplicationStateManagementAdapterVRTE::start( )
{
   DIA_TR_SCOPE( );
   tDiaResult retCode { DIA_SUCCESS };

   if ( SIG_ERR == signal( SIGTERM, handleSignal ) )
   {
      exit( -1 );
   }

   auto pCore { ukernel::getInstanceOfMicroCore( ) };

   // check if uCore is available
   if ( nullptr != pCore )
   {
      auto pFunctor = std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<ukernel::MicroCore, dia_uCoreFSM::FsmEvent, void*>>(
         pCore, &ukernel::MicroCore::acceptEvent, dia_uCoreFSM::evRunning, nullptr );

      auto pEvent = std::make_shared<ukernel::Event>( std::string( "EV_UCORE_FSM_EVENT" ), pFunctor );

      if ( nullptr != pEvent )
      {
         (void) pCore->postEvent( pEvent );
      }
      else
      {
         DIA_TR_WRN( "Event ptr is a nullptr." );
         retCode = DIA_FAILED;
      }

      DIA_TR_INF( "BEFORE: requestApplicationStateChange(\"Running\")" );
      ApplicationStateManager* pStateManager = getInstanceOfApplicationStateManager( );

      if ( nullptr != pStateManager )
      {
         retCode = pStateManager->requestApplicationStateChange( "Running" );
         DIA_TR_INF( "AFTER : requestApplicationStateChange(\"Running\")" );
      }
      else
      {
         DIA_TR_WRN( "getInstanceOfApplicationStateManager returned a nullptr." );
         retCode = DIA_FAILED;
      }
   }
   else
   {
      DIA_TR_WRN( "pKernel is a nullptr." );
      retCode = DIA_FAILED;
   }

   return retCode;
}

// ------------------------------------------------------------------

tDiaResult ApplicationStateManagementAdapterVRTE::stop( )
{
   DIA_TR_SCOPE( );

   tDiaResult retCode { DIA_SUCCESS };

   // Stop signal handling
   signal( SIGTERM, SIG_DFL );

   return retCode;
}

// ------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
