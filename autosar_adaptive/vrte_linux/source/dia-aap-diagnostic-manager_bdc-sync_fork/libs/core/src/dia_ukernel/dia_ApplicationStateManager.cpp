/*!
 * \file
 *
 * \brief      Application State Manager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers

// 3rd library headers

// project headers
#include <dia_ApplicationStateManager.h>
#include <dia_ApplicationStateManagementAdapter.h>
#include <dia_HashCalculator.h>
#include <dia_MicroCore.h>

namespace dia {

namespace ukernel {

std::unique_ptr<ApplicationStateManagementAdapter> ApplicationStateManager::s_appManagementAdapter_up = nullptr;

DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( ApplicationStateManager )

t_GetInstanceOfApplicationStateManagerFP g_getInstanceOfApplicationStateManagerFP { ApplicationStateManager::getInstance };
t_ReleaseInstanceOfApplicationStateManagerFP g_releaseInstanceOfApplicationStateManagerFP { ApplicationStateManager::deleteInstance };

//-----------------------------------------------------------------------------


void setApplicationStateManagerFunctionPointers(
   t_GetInstanceOfApplicationStateManagerFP     getInstanceOfApplicationStateManager,
   t_ReleaseInstanceOfApplicationStateManagerFP releaseInstanceOfApplicationStateManager
   )
{
   g_getInstanceOfApplicationStateManagerFP     = getInstanceOfApplicationStateManager;
   g_releaseInstanceOfApplicationStateManagerFP = releaseInstanceOfApplicationStateManager;
}

//-----------------------------------------------------------------------------

ApplicationStateManager* getInstanceOfApplicationStateManager()
{
   return g_getInstanceOfApplicationStateManagerFP();
}

//-----------------------------------------------------------------------------

void releaseInstanceOfApplicationStateManager()
{
   g_releaseInstanceOfApplicationStateManagerFP();
}

//-----------------------------------------------------------------------------

ApplicationStateManager::ApplicationStateManager()
   : Object(),
     Listener(),
     IApplicationStateListener()
{
}

//-----------------------------------------------------------------------------

ApplicationStateManager::~ApplicationStateManager() noexcept
{
}

//-----------------------------------------------------------------------------

tDiaResult ApplicationStateManager::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult ApplicationStateManager::tearDown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult ApplicationStateManager::setAdapter( std::unique_ptr<ApplicationStateManagementAdapter> f_adapter_up )
{
   if( nullptr == f_adapter_up )
   {
      return DIA_FAILED;
   }

   s_appManagementAdapter_up = std::move( f_adapter_up );

   DIA_TR_INF( "BEFORE: makeApplicationStates()" );
   m_appStateRepo_up = s_appManagementAdapter_up->makeApplicationStates();
   DIA_TR_INF( "AFTER : makeApplicationStates()" );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

void ApplicationStateManager::start()
{
   if( this->s_appManagementAdapter_up != nullptr )
   {
      this->s_appManagementAdapter_up->start();
   }
}

//-----------------------------------------------------------------------------

void ApplicationStateManager::stop()
{
   if( this->s_appManagementAdapter_up != nullptr )
   {
      this->s_appManagementAdapter_up->stop();
   }
}

//-----------------------------------------------------------------------------

void ApplicationStateManager::onApplicationStateEntered( UID /*f_stateUID*/ )
{
   if( m_requestedState_sp != nullptr )
   {
      m_currentState_sp   = m_requestedState_sp;
      m_requestedState_sp = nullptr;
      //      m_currentState_sp->onStateEntered();

      auto pKernel = ukernel::getInstanceOfMicroCore();

      auto pFunctor = std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<ukernel::MicroCore, dia_uCoreFSM::FsmEvent, void*>>(
         pKernel, &ukernel::MicroCore::acceptEvent, dia_uCoreFSM::evRequestedStateEntered, nullptr );

      auto pEvent = std::make_shared<ukernel::Event>( std::string( "EV_UCORE_FSM_EVENT" ), pFunctor );

      (void) pKernel->postEvent( pEvent );
   }
}

//-----------------------------------------------------------------------------

void ApplicationStateManager::onApplicationStateEnteringFailed( UID /*f_stateUID*/, tDiaResult /*errCode*/ )
{
   DIA_TR_SCOPE();

   if( m_requestedState_sp != nullptr )
   {
      auto /*ukernel::MicroCore**/ pKernel { ukernel::getInstanceOfMicroCore() };

      auto pFunctor = std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<ukernel::MicroCore, dia_uCoreFSM::FsmEvent, void*>>(
         pKernel, &ukernel::MicroCore::acceptEvent, dia_uCoreFSM::evStateEnteringError, nullptr );

      auto pEvent = std::make_shared<ukernel::Event>( std::string( "EV_UCORE_FSM_EVENT" ), pFunctor );

      (void) pKernel->postEvent( pEvent );
   }
   else
   {
      DIA_TR_INF( "m_requestedState_sp is nullptr." );
   }
}

//-----------------------------------------------------------------------------

void ApplicationStateManager::onApplicationStateExited( UID /*f_stateUID*/ )
{
   if( m_currentState_sp != nullptr )
   {
      auto /*ukernel::MicroCore**/ pKernel { ukernel::getInstanceOfMicroCore() };

      auto pFunctor = std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<ukernel::MicroCore, dia_uCoreFSM::FsmEvent, void*>>(
         pKernel, &ukernel::MicroCore::acceptEvent, dia_uCoreFSM::evStateLeft, nullptr );

      auto pEvent = std::make_shared<ukernel::Event>( std::string( "EV_UCORE_FSM_EVENT" ), pFunctor );

      (void) pKernel->postEvent( pEvent );
   }
}

//-----------------------------------------------------------------------------

void ApplicationStateManager::onApplicationStateExitingFailed( UID /*f_stateUID*/, tDiaResult /*errCode*/ )
{
   if( m_currentState_sp != nullptr )
   {
      auto /*ukernel::MicroCore**/ pKernel = ukernel::getInstanceOfMicroCore();

      auto pFunctor = std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<ukernel::MicroCore, dia_uCoreFSM::FsmEvent, void*>>(
         pKernel, &ukernel::MicroCore::acceptEvent, dia_uCoreFSM::evStateLeavingError, nullptr );

      auto pEvent = std::make_shared<ukernel::Event>( std::string( "EV_UCORE_FSM_EVENT" ), pFunctor );

      (void) pKernel->postEvent( pEvent );
   }
}

//-----------------------------------------------------------------------------

void ApplicationStateManager::onApplicationStateChanged( UID /*f_stateUID*/, UID /*f_oldStateUID*/ )
{
}

//-----------------------------------------------------------------------------

void ApplicationStateManager::onApplicationStateChangeFailure( UID /*f_stateUID*/, tDiaResult /*errCode*/ )
{
}

//-----------------------------------------------------------------------------

tDiaResult ApplicationStateManager::requestApplicationStateChange( const std::string& f_reqStateName )
{
   auto uid = getHashCodeFromString( f_reqStateName );

   std::shared_ptr<ApplicationState> pAppState { nullptr };
   tDiaResult                        retCode { queryApplicationState( uid, pAppState ) };

   if( DIA_SUCCESS == retCode )
   {
      DIA_TR_INF( "#############################################################################" );
      DIA_TR_INF( "##### Requesting Application State Change to State \"%s\"", f_reqStateName.c_str() );
      DIA_TR_INF( "#############################################################################" );

      m_requestedState_sp = pAppState;

      auto pKernel = ukernel::getInstanceOfMicroCore();

      if( nullptr != pKernel )
      {
         auto pFunctor = std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<ukernel::MicroCore, dia_uCoreFSM::FsmEvent, void*>>(
            pKernel, &ukernel::MicroCore::acceptEvent, dia_uCoreFSM::evRequestStateChange, nullptr );

         auto pEvent = std::make_shared<ukernel::Event>( std::string( "EV_UCORE_FSM_EVENT" ), pFunctor );

         (void) pKernel->postEvent( pEvent );
      }
      else
      {
         DIA_TR_ERR( "pKernel is nullptr." );
         retCode = DIA_FAILED;
      }
   }
   else
   {
      DIA_TR_INF( "#############################################################################" );
      DIA_TR_INF( "##### Unable to Request Application State Change to State \"%s\"", f_reqStateName.c_str() );
      DIA_TR_INF( "#############################################################################" );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult ApplicationStateManager::queryApplicationState( UID f_stateUID, std::shared_ptr<ApplicationState>& f_appState_sp )
{
   tDiaResult retCode { DIA_FAILED };

   DIA_TR_INF( "#############################################################################" );
   DIA_TR_INF( "##### Query for Application State (UID=0x%08x)", f_stateUID );
   DIA_TR_INF( "#############################################################################" );

   auto const count = m_appStateRepo_up->size();

   DIA_TR_INF( "##### AppStateRepo size = %d", count );
   auto const iter = m_appStateRepo_up->find( f_stateUID );

   if( iter != m_appStateRepo_up->end() )
   {
      f_appState_sp = iter->second;
      retCode       = DIA_SUCCESS;

      DIA_TR_INF( "##### AppState will be returned via Parameter" );
   }
   else
   {
      DIA_TR_WRN( "##### AppState defined by UID = 0x%08x is unknown!!", f_stateUID );
   }

   DIA_TR_INF( "##### Query for Application State (UID=0x%08x) Done !!!!!", f_stateUID );

   return retCode;
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
