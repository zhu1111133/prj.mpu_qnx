/*!
 * \file
 *
 * \brief      Application State Manager Adapter: Default Implementation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_adapter_app_state_management
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_ApplicationStateManager.h>
#include <dia_ApplicationState.h>
#include <dia_MicroCore.h>
#include <dia_Functor.h>
#include <dia_Event.h>
#include "dia_ApplicationStateManagementAdapterImpl.h"

// 3rd library headers

// C++ standard library headers
#include <unistd.h>
#include <csignal>


namespace dia {

namespace adapter_app_state_management {

bool ApplicationStateManagementAdapterImpl::m_isRestartRequested { false };

//-----------------------------------------------------------------------------

void ApplicationStateManagementAdapterImpl::handleSignal( int f_signum )
{
   std::string requestedStateName { "Unknown" };

   if( SIGTERM == f_signum )
   {
      requestedStateName = "Shutdown";
   }
   else if( SIGHUP == f_signum )
   {
      DIA_TR_INF( "Requesting restart !!" );
      ApplicationStateManagementAdapterImpl::setRestartMode( true );
      requestedStateName = "Shutdown";
   }

   if( "Unknown" != requestedStateName )
   {
      DIA_TR_INF( "BEFORE: requestApplicationStateChange(\"%s\")", requestedStateName.c_str() );
      dia::ukernel::ApplicationStateManager* stateManager_p { dia::ukernel::getInstanceOfApplicationStateManager() };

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

//-----------------------------------------------------------------------------

ApplicationStateManagementAdapterImpl::ApplicationStateManagementAdapterImpl()
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

ApplicationStateManagementAdapterImpl::~ApplicationStateManagementAdapterImpl() noexcept
{
}

//-----------------------------------------------------------------------------

void ApplicationStateManagementAdapterImpl::onRunningStateEntered()
{
   DIA_TR_SCOPE();
   DIA_TR_MIN( "### State \"Running\" Reached !!" );
   ApplicationStateManagementAdapterImpl::setRestartMode( false );
}

//-----------------------------------------------------------------------------

void ApplicationStateManagementAdapterImpl::onShutdownStateEntered()
{
   DIA_TR_SCOPE();
   DIA_TR_MIN( "### State \"Shutdown\" Reached !!" );

   auto core_p = dia::ukernel::getInstanceOfMicroCore();

   if( nullptr != core_p )
   {
      auto event_sp = ApplicationStateManagementAdapterImpl::isRestartRequested()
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

      if( nullptr != event_sp )
      {
         (void) core_p->postEvent( event_sp );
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

//-----------------------------------------------------------------------------

std::unique_ptr<std::map<UID, std::shared_ptr<ukernel::ApplicationState>>> ApplicationStateManagementAdapterImpl::makeApplicationStates()
{
   DIA_TR_SCOPE();

   auto appStateRepo_up = std::make_unique<std::map<UID, std::shared_ptr<ukernel::ApplicationState>>>();

   DIA_TR_INF( "##### CREATING STATE \"Running\" #####" );
   auto stateRunning_sp = std::make_shared<ukernel::ApplicationState>( "Running" );

   if( ( nullptr != stateRunning_sp ) && ( nullptr != appStateRepo_up ) )
   {
      ( *appStateRepo_up )[stateRunning_sp->getUID()] = /*std::move(*/ stateRunning_sp /*)*/;
      stateRunning_sp->setStateReachedAction( ApplicationStateManagementAdapterImpl::onRunningStateEntered );
   }
   else
   {
      DIA_TR_ERR( "##### CREATING STATE \"Running\" failed #####" );
   }

   DIA_TR_INF( "##### CREATING STATE \"Shutdown\" #####" );
   auto stateShutdown_sp = std::make_shared<ukernel::ApplicationState>( "Shutdown" );

   if( ( nullptr != stateShutdown_sp ) && ( nullptr != appStateRepo_up ) )
   {
      ( *appStateRepo_up )[stateShutdown_sp->getUID()] = /*std::move(*/ stateShutdown_sp /*)*/;
      stateShutdown_sp->setStateReachedAction( ApplicationStateManagementAdapterImpl::onShutdownStateEntered );
   }
   else
   {
      DIA_TR_ERR( "##### CREATING STATE \"Shutdown\" failed #####" );
   }

   return( appStateRepo_up );
}

//-----------------------------------------------------------------------------

tDiaResult ApplicationStateManagementAdapterImpl::start()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   if( SIG_ERR == signal( SIGTERM, ApplicationStateManagementAdapterImpl::handleSignal ) )
   {
      exit( -1 );
   }

   if( SIG_ERR == signal( SIGHUP, ApplicationStateManagementAdapterImpl::handleSignal ) )
   {
      exit( -1 );
   }

   auto core_p = ukernel::getInstanceOfMicroCore();

   // check if uCore is available
   if( nullptr != core_p )
   {
      auto functor_sp = std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<ukernel::MicroCore, dia_uCoreFSM::FsmEvent, void*>>(
         core_p, &ukernel::MicroCore::acceptEvent, dia_uCoreFSM::evRunning, nullptr );

      auto event_sp = std::make_shared<ukernel::Event>( std::string( "EV_UCORE_FSM_EVENT" ), functor_sp );

      if( nullptr != event_sp )
      {
         (void) core_p->postEvent( event_sp );
      }
      else
      {
         DIA_TR_WRN( "Event ptr is a nullptr." );
         retCode = DIA_FAILED;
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

//-----------------------------------------------------------------------------

tDiaResult ApplicationStateManagementAdapterImpl::stop()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   // Stop signal handling
   signal( SIGTERM, SIG_DFL );
   signal( SIGHUP, SIG_DFL );

   return retCode;
}

//-----------------------------------------------------------------------------

} // namespace adapter_app_state_management

} // namespace dia
