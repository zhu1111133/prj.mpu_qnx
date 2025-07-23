/*!
 * \file
 *
 * \brief      Application State Manager Adapter: Default Implementation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_ApplicationStateManagementAdapterDefault.h>
#include <dia_ApplicationStateManager.h>
#include <dia_ApplicationState.h>
#include <dia_MicroCore.h>
#include <dia_Functor.h>
#include <dia_Event.h>
#include <dia_Profiler.h>

// 3rd library headers

// C++ standard library headers
#include <unistd.h>
#include <csignal>


namespace dia {

namespace ukernel {

bool ApplicationStateManagementAdapterDefault::s_bIsRestartRequested { false };

// ------------------------------------------------------------------------------------------------

void ApplicationStateManagementAdapterDefault::handleSignal( int f_signum )
{
   std::string requestedStateName { "Unknown" };

   if( SIGTERM == f_signum )
   {
      requestedStateName = "Shutdown";
   }
   else if( SIGHUP == f_signum )
   {
      DIA_TR_INF( "Requesting restart !!" );
      ApplicationStateManagementAdapterDefault::setRestartMode( true );
      requestedStateName = "Shutdown";
   }

   if( "Unknown" != requestedStateName )
   {
      DIA_TR_INF( "BEFORE: requestApplicationStateChange(\"%s\")", requestedStateName.c_str() );
      auto stateManager_p { dia::ukernel::getInstanceOfApplicationStateManager() };

      if( nullptr != stateManager_p )
      {
         stateManager_p->requestApplicationStateChange( requestedStateName );
      }
      else
      {
         DIA_TR_ERR( "stateManager_p is nullptr !!" );
      }

      DIA_TR_INF( "AFTER : requestApplicationStateChange(\"%s\")", requestedStateName.c_str() );
   }
}

// ------------------------------------------------------------------------------------------------

ApplicationStateManagementAdapterDefault::ApplicationStateManagementAdapterDefault()
   : ApplicationStateManagementAdapter()
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

void ApplicationStateManagementAdapterDefault::onRunningStateEntered()
{
   DIA_TR_SCOPE();
   DIA_TR_MIN( "### State \"Running\" Reached !!" );
   ApplicationStateManagementAdapterDefault::setRestartMode( false );

   //DIA_METERING_POINT(METERPT_APP_STATE_RUNNING_ENTER);
}

// ------------------------------------------------------------------------------------------------

void ApplicationStateManagementAdapterDefault::onShutdownStateEntered()
{
   DIA_TR_SCOPE();
   DIA_TR_MIN( "### State \"Shutdown\" Reached !!" );

   auto core_p { dia::ukernel::getInstanceOfMicroCore() };

   if( nullptr != core_p )
   {
      auto event_p = ApplicationStateManagementAdapterDefault::isRestartRequested()
         ? std::make_shared<ukernel::Event>(
         std::string( "EV_UCORE_FSM_EVENT_RESTART" ),
         [core_p]
            {
               core_p->acceptEvent( dia_uCoreFSM::evRestart, nullptr );
            } )
         : std::make_shared<ukernel::Event>(
         std::string( "EV_UCORE_FSM_EVENT_SHUTDOWN" ),
         [core_p]
            {
               core_p->acceptEvent( dia_uCoreFSM::evShutdown, nullptr );
            } );

      if( nullptr != event_p )
      {
         (void) core_p->postEvent( event_p );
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

// ------------------------------------------------------------------------------------------------

std::unique_ptr<std::map<UID, std::shared_ptr<ukernel::ApplicationState>>> ApplicationStateManagementAdapterDefault::makeApplicationStates()
{
   DIA_TR_SCOPE();

   auto appStateRepo_up { std::make_unique<std::map<UID, std::shared_ptr<ukernel::ApplicationState>>>() };

   DIA_TR_INF( "##### CREATING STATE \"Running\" #####" );
   auto stateRunning_sp { std::make_shared<ukernel::ApplicationState>( "Running" ) };

   ( *appStateRepo_up )[stateRunning_sp->getUID()] = /*std::move(*/ stateRunning_sp /*)*/;
   stateRunning_sp->setStateReachedAction( ApplicationStateManagementAdapterDefault::onRunningStateEntered );

   DIA_TR_INF( "##### CREATING STATE \"Shutdown\" #####" );
   auto stateShutdown_sp { std::make_shared<ukernel::ApplicationState>( "Shutdown" ) };

   ( *appStateRepo_up )[stateShutdown_sp->getUID()] = /*std::move(*/ stateShutdown_sp /*)*/;
   stateShutdown_sp->setStateReachedAction( ApplicationStateManagementAdapterDefault::onShutdownStateEntered );

   return( appStateRepo_up );
}

// ------------------------------------------------------------------------------------------------

tDiaResult ApplicationStateManagementAdapterDefault::start()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   if( SIG_ERR == signal( SIGTERM, ApplicationStateManagementAdapterDefault::handleSignal ) )
   {
      exit( -1 );
   }

   if( SIG_ERR == signal( SIGHUP, ApplicationStateManagementAdapterDefault::handleSignal ) )
   {
      exit( -1 );
   }

   auto core_p { ukernel::getInstanceOfMicroCore() };

   // check if uCore is available
   if( nullptr != core_p )
   {
      auto pFunctor_sp = std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<ukernel::MicroCore, dia_uCoreFSM::FsmEvent, void*>>(
         core_p, &ukernel::MicroCore::acceptEvent, dia_uCoreFSM::evRunning, nullptr );

      auto event_p = std::make_shared<ukernel::Event>( std::string( "EV_UCORE_FSM_EVENT" ), pFunctor_sp );

      if( nullptr != event_p )
      {
         (void) core_p->postEvent( event_p );
      }
      else
      {
         DIA_TR_WRN( "Event ptr is a nullptr." );
      }

      DIA_TR_INF( "BEFORE: requestApplicationStateChange(\"Running\")" );
      auto stateManager_p = ukernel::getInstanceOfApplicationStateManager();

      if( nullptr != stateManager_p )
      {
         retCode = stateManager_p->requestApplicationStateChange( "Running" );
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

// ------------------------------------------------------------------------------------------------

tDiaResult ApplicationStateManagementAdapterDefault::stop()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   // Stop signal handling
   signal( SIGTERM, SIG_DFL );
   signal( SIGHUP, SIG_DFL );

   return retCode;
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
