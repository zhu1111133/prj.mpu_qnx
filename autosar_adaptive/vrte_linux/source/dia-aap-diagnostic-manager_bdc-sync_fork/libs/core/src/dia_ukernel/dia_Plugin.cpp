/*!
 * \file
 *
 * \brief      Plugin, can be handled by PluginManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_Plugin.h>
#include "dia_version_git.h"
#include <dia_Profiler.h>
#include <dia_ContextManager.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------


//! Life-Cycle of the Plugin with different States currently supported and the way to switch between.
//! We can only switch between connected States.
//!
//! STATE: Activated             O         STATE: Activated
//! CALL:  activate            /   \       CALL:  deactivate
//! STATE: Installed          O ... O      STATE: Deactivated
//! CALL:  install           /       \     CALL:  deinstall
//! STATE: Setup            O ....... O    STATE: Deinstalled
//! CALL:  setup           /           \   CALL:  shutdown
//! STATE: Uninitialized  O ........... O  STATE: Uninitialized
//!
Plugin::Plugin( std::string const& f_name )
   : Object(),
     ObjectWithUID( f_name )
{
   // Create the context ID on setting up of the plugin
   Logger::createLoggerContext( f_name );

   // check if we have a GIT Repo
   if( ( std::string( "true" ).compare( GIT_RETRIEVED_STATE ) ) == 0 )
   {
      DIA_TR_INF( "                  %s", f_name );

      // is this Repo modified?
      if( ( std::string( "true" ).compare( GIT_IS_DIRTY ) ) == 0 )
      {
         DIA_TR_INF( "                  WARN: You have uncommitted changes." );
      }

      // Print information about the commit.
      // The format imitates the output from "git log" more details are available
      DIA_TR_INF( "- Commit Version: %s  (HEAD)", std::string( GIT_HEAD_SHA1 ) );
      DIA_TR_INF( "- Commit Date:    %s", std::string( GIT_COMMIT_DATE_ISO8601 ) );
   }
   else
   {
      DIA_TR_INF( "WARN: failed to get the current git state. You are not on a git repo." );
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::setupCheckBefore()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   // check if we are in the state before setup should be called
   if( PluginState::Uninitialized == m_currentState )
   {
      retCode = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_WRN( "The Plugin %s is not in state Uninitialized -- it is in STATE: %u", getName(), m_currentState );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

void Plugin::setupSetStateAfter()
{
   DIA_TR_SCOPE();

   // set Plugin to state
   m_currentState = PluginState::Setup;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::setup()
{
   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::setupPlugin()
{
   DIA_METERING_POINT( METERPT_PLUGIN_SETUP_ENTER, getName() );
   tDiaResult const ret { setup() };

   DIA_METERING_POINT( METERPT_PLUGIN_SETUP_EXIT, getName() );

   return ret;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::shutdownCheckBefore()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   // check if we are in the state before shutdown should be called
   if( ( PluginState::Deinstalled == m_currentState ) || ( PluginState::Setup == m_currentState ) )
   {
      retCode = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_WRN( "The Plugin %s is not in state Deinstalled or Setup -- it is in STATE: %u", getName(), m_currentState );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

void Plugin::shutdownSetStateAfter()
{
   DIA_TR_SCOPE();

   // set Plugin to state
   m_currentState = PluginState::Uninitialized;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::shutdown()
{
   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::shutdownPlugin()
{
   DIA_METERING_POINT( METERPT_PLUGIN_SHUTDOWN_ENTER, getName() );
   tDiaResult const ret { shutdown() };
   DIA_METERING_POINT( METERPT_PLUGIN_SHUTDOWN_EXIT, getName() );

   return ret;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::installCheckBefore()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   // check if we are in the state before install should be called
   if( ( PluginState::Setup == m_currentState ) || ( PluginState::Deinstalled == m_currentState ) )
   {
      retCode = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_WRN( "The Plugin %s is not in state Setup or Deinstalled -- it is in STATE: %u", getName(), m_currentState );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

void Plugin::installSetStateAfter()
{
   DIA_TR_SCOPE();

   // set Plugin to state
   m_currentState = PluginState::Installed;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::installRegisterFactoryMethods()
{
   DIA_TR_SCOPE();

   tDiaResult retVal { DIA_SUCCESS };

   ukernel::ContextManager* contextManager_p { ukernel::getInstanceOfContextManager() };

   if( nullptr != contextManager_p )
   {
      auto factoryMethod = [this]( UID f_uid ) -> tDiaResult
                           {
                              return this->factoryMethodInstall( f_uid );
                           };

      retVal = contextManager_p->registerFactoryMethodInstall( getName(), factoryMethod );

      if( DIA_SUCCESS != retVal )
      {
         DIA_TR_ERR( "registerFactoryMethodInstall() failed" );
      }
      else
      {
         DIA_DBG_TR_INF( "Register registerFactoryMethodInstall for name == %s", getName() );

         // In case of successful install, the deinstall method is already registered
         // Note that the deinstall methods are then executed in reverse order later because of dependencies
         auto factoryMethodDeinstall = [this](UID f_uid) -> tDiaResult
                                       {
                                          DIA_TR_LAMBDA_INF( "factoryMethodDeinstall for UID == %u", f_uid );
                                          return this->factoryMethodDeinstall( f_uid );
                                       };

         retVal = contextManager_p->registerFactoryMethodDeinstall( getName(), factoryMethodDeinstall );

         if( DIA_SUCCESS != retVal )
         {
            DIA_TR_ERR( "registerFactoryMethodDeinstall() failed" );
         }
         else
         {
            DIA_DBG_TR_INF( "Register registerFactoryMethodDeinstall for name == %s (%u)", getName(), getUID() );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "contextManager_p is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::install()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::factoryMethodInstall( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with uid %u", getName(), f_uid );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::installPlugin()
{
   DIA_METERING_POINT( METERPT_PLUGIN_INSTALL_ENTER, getName() );

   tDiaResult ret { installRegisterFactoryMethods() };

   if( DIA_SUCCESS == ret )
   {
      ret = install();
   }

   DIA_METERING_POINT( METERPT_PLUGIN_INSTALL_EXIT, getName() );

   return ret;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::deinstallCheckBefore()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   // check if we are in the state before deinstall can be called
   if( ( PluginState::Deactivated == m_currentState ) || ( PluginState::Installed == m_currentState ) )
   {
      retCode = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_WRN( "The Plugin %s is not in state Deactivated or Installed -- it is in STATE: %u", getName(), m_currentState );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

void Plugin::deinstallSetStateAfter()
{
   DIA_TR_SCOPE();

   // set Plugin to state
   m_currentState = PluginState::Deinstalled;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::deinstall()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::deinstallPlugin()
{
   DIA_METERING_POINT( METERPT_PLUGIN_DEINSTALL_ENTER, getName() );
   tDiaResult const ret { deinstall() };

   DIA_METERING_POINT( METERPT_PLUGIN_DEINSTALL_EXIT, getName() );

   return ret;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::activateCheckBefore()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   // check if we are in the state before activate should be called
   if( ( PluginState::Installed == m_currentState ) || ( PluginState::Deactivated == m_currentState ) )
   {
      retCode = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_WRN( "The Plugin %s is not in state Installed or Deactivated -- it is in STATE: %u", getName(), m_currentState );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

void Plugin::activateSetStateAfter()
{
   DIA_TR_SCOPE();

   // set Plugin to state
   m_currentState = PluginState::Activated;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::activateRegisterFactoryMethods()
{
   DIA_TR_SCOPE();

   tDiaResult retVal { DIA_SUCCESS };

   ukernel::ContextManager* contextManager_p { ukernel::getInstanceOfContextManager() };

   if( nullptr != contextManager_p )
   {
      auto factoryMethod = [this]( UID f_uid ) -> tDiaResult
                           {
                              return this->factoryMethodActivate( f_uid );
                           };

      retVal = contextManager_p->registerFactoryMethodActivate( getName(), factoryMethod );

      if( DIA_SUCCESS != retVal )
      {
         DIA_TR_ERR( "registerFactoryMethodActivate() failed" );
      }
      else
      {
         // In case of successful activate, the deactivate method is already registered.
         // Note that the deactivate methods are then executed in reverse order later because of dependencies
         auto factoryMethodDeactivate = [this](UID f_uid) -> tDiaResult
                                        {
                                           return this->factoryMethodDeactivate( f_uid );
                                        };

         retVal = contextManager_p->registerFactoryMethodDeactivate( getName(), factoryMethodDeactivate );

         if( DIA_SUCCESS != retVal )
         {
            DIA_TR_ERR( "registerFactoryMethodDeactivate() failed" );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "contextManager_p is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::activate()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::factoryMethodActivate( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (activate) with uid %u", getName(), f_uid );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::factoryMethodDeactivate( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deactivate) with uid %u", getName(), f_uid );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::factoryMethodDeinstall( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deinstall) with uid %u", getName(), f_uid );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::activatePlugin()
{
   DIA_METERING_POINT( METERPT_PLUGIN_ACTIVATE_ENTER, getName() );

   // register factories for activate and deactivate
   tDiaResult ret { activateRegisterFactoryMethods() };

   if( DIA_SUCCESS == ret )
   {
      ret = activate();
   }

   DIA_METERING_POINT( METERPT_PLUGIN_ACTIVATE_EXIT, getName() );

   return ret;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::deactivateCheckBefore()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   // check if we are in the state before deactivate should be called
   if( PluginState::Activated == m_currentState )
   {
      retCode = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_WRN( "The Plugin %s is not in state Activated -- it is in STATE: %u", getName(), m_currentState );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

void Plugin::deactivateSetStateAfter()
{
   DIA_TR_SCOPE();

   // set Plugin to state
   m_currentState = PluginState::Deactivated;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Plugin::deactivate()
{
   DIA_TR_SCOPE();

   // since factoryMethodDeactivate is registered in activate function, there is nothing to be done here
   return DIA_SUCCESS;
}

tDiaResult Plugin::deactivatePlugin()
{
   DIA_METERING_POINT( METERPT_PLUGIN_DEACTIVATE_ENTER, getName() );
   tDiaResult const ret { deactivate() };

   DIA_METERING_POINT( METERPT_PLUGIN_DEACTIVATE_EXIT, getName() );

   return ret;
}

// ------------------------------------------------------------------------------------------------

void Plugin::addDependency( std::string const& f_Dependency )
{
   m_dependencies.push_back( f_Dependency );
}

// ------------------------------------------------------------------------------------------------

void Plugin::addDependency( std::vector<std::string> const& f_Dependency )
{
   // appending elements of vector f_Dependency to vector m_Dependencies
   m_dependencies.insert( m_dependencies.end(), f_Dependency.begin(), f_Dependency.end() );
}

// ------------------------------------------------------------------------------------------------

std::list<std::string> const& Plugin::getDependencies() const
{
   return m_dependencies;
}

// ------------------------------------------------------------------------------------------------

bool Plugin::hasDependencies() const
{
   return !m_dependencies.empty();
}

// ------------------------------------------------------------------------------------------------

void Plugin::setDependenciesToResolved()
{
   m_depsResolved = true;
}

// ------------------------------------------------------------------------------------------------

bool Plugin::areDependenciesResolved() const
{
   return m_depsResolved;
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
