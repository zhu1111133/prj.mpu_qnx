/*!
 * \file
 *
 * \brief      Application State
 *
 * \details    Application State
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include "dia_ApplicationState.h"
#include <dia_ApplicationStateManager.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

ApplicationState::ApplicationState( std::string const f_appStateName )
   : Object(),
     ObjectWithUID( std::move( f_appStateName ) )
{
}

// ------------------------------------------------------------------------------------------------

tDiaResult ApplicationState::addEntryEvent( std::string const& f_evName )
{
   m_entryEventRepo.push_back( f_evName );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult ApplicationState::addExitEvent( std::string const& f_evName )
{
   m_exitEventRepo.push_back( f_evName );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult ApplicationState::addEntryAction( std::function<void()> const f_action )
{
   m_entryActionRepo.push_back( f_action );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult ApplicationState::addExitAction( std::function<void()> const f_action )
{
   m_exitActionRepo.push_back( f_action );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

void ApplicationState::enter()
{
   if( !m_entryActionRepo.empty() )
   {
      for( auto action : m_entryActionRepo )
      {
         action();
      }
   }
   else
   {
      auto applStateMgr { getInstanceOfApplicationStateManager() };

      if( nullptr != applStateMgr )
      {
         applStateMgr->onApplicationStateEntered( getUID() );
      }
   }
}

// ------------------------------------------------------------------------------------------------

void ApplicationState::leave()
{
   if( !m_exitActionRepo.empty() )
   {
      for( auto action : m_exitActionRepo )
      {
         action();
      }
   }
   else
   {
      auto applStateMgr { getInstanceOfApplicationStateManager() };

      if( nullptr != applStateMgr )
      {
         applStateMgr->onApplicationStateExited( getUID() );
      }
   }
}

// ------------------------------------------------------------------------------------------------

void ApplicationState::onStateEntered()
{
   if( m_stateReachedAction )
   {
      //      getInstanceOfApplicationStateManager()->onApplicationStateEntered(getUID());
      m_stateReachedAction();
   }
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
