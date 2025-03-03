/*!
 * \file
 *
 * \brief      Plugin Manager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 */

// C++ standard library headers
#include <algorithm>
#include <iterator>

// project headers
#include "dia_PluginManager.h"
#include "dia_MicroCore.h"


namespace dia {

namespace ukernel {

// ----------------------------------------------------------------------------------------------------------------- //

DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( PluginManager )

t_GetInstanceOfPluginManagerFP g_getInstanceOfPluginManagerFP { PluginManager::getInstance };
t_ReleaseInstanceOfPluginManagerFP g_releaseInstanceOfPluginManagerFP { PluginManager::deleteInstance };

void setPluginManagerFunctionPointers(
   t_GetInstanceOfPluginManagerFP     getInstanceOfPluginManager,
   t_ReleaseInstanceOfPluginManagerFP releaseInstanceOfPluginManager
   )
{
   g_getInstanceOfPluginManagerFP     = getInstanceOfPluginManager;
   g_releaseInstanceOfPluginManagerFP = releaseInstanceOfPluginManager;
}

// ----------------------------------------------------------------------------------------------------------------- //

PluginManager* getInstanceOfPluginManager()
{
   return g_getInstanceOfPluginManagerFP();
}

// ----------------------------------------------------------------------------------------------------------------- //

void releaseInstanceOfPluginManager()
{
   return g_releaseInstanceOfPluginManagerFP();
}

// ----------------------------------------------------------------------------------------------------------------- //

PluginManager::PluginManager()
   : Object(),
     Manager<Plugin, UID>( "PluginManager" )
{
   DIA_TR_SCOPE();

   if( !m_pluginManager_manifestMethod.empty() )
   {
      DIA_TR_INF( "We have %u Plugin(s) in our configuration array list. You should load them.", m_pluginManager_manifestMethod.size() );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

PluginManager::~PluginManager() noexcept
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "m_PluginRepo.size() = %u", m_PluginRepo.size() );
   DIA_TR_INF( "m_PluginRepoPendingForInstallation.size() = %u", m_PluginRepoPendingForInstallation.size() );
   DIA_TR_INF( "m_PluginRepoPendingForActivation.size() = %u", m_PluginRepoPendingForActivation.size() );
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult PluginManager::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult PluginManager::tearDown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult PluginManager::registerPlugin( std::string const&    f_PluginName,
                                          tPluginManifestMethod f_PluginManifestMethod,
                                          tPluginEntryMethod    f_PluginEntryObject )
{
   DIA_TR_SCOPE();
   m_pluginManager_manifestMethod[f_PluginName] = std::bind( f_PluginManifestMethod );
   m_pluginManager_entryMethod[f_PluginName]    = std::bind( f_PluginEntryObject );

   DIA_TR_INF( "Plugin: %s has been added to PluginManager repo.", f_PluginName );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult PluginManager::registerPlugin( std::string const&                                            f_PluginName,
                                          std::function<std::shared_ptr<ukernel::PluginManifest>( )>    f_PluginManifestMethod,
                                          std::function<std::shared_ptr<ukernel::PluginEntryObject>( )> f_PluginEntryObject )
{
   DIA_TR_SCOPE();
   m_pluginManager_manifestMethod[f_PluginName] = f_PluginManifestMethod;
   m_pluginManager_entryMethod[f_PluginName]    = f_PluginEntryObject;

   DIA_TR_INF( "Plugin: %s has been added to PluginManager repo.", f_PluginName );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool PluginManager::isPluginInList( std::list<std::shared_ptr<Plugin>> const& f_PluginList, UID const f_UID ) const
{
   DIA_TR_SCOPE();
   bool retCode { false };

   for( auto const& plugin : f_PluginList )
   {
      if( nullptr != plugin )
      {
         if( f_UID == plugin->getUID() )
         {
            DIA_TR_INF( "Plugin %s found in list.", plugin->getName() );
            retCode = true;
            break;
         }
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool PluginManager::isPluginInList( std::list<std::shared_ptr<Plugin>> const& f_PluginList, std::string const& f_Name ) const
{
   DIA_TR_SCOPE();
   bool retCode { false };

   for( auto const& plugin : f_PluginList )
   {
      if( nullptr != plugin )
      {
         if( f_Name == plugin->getName() )
         {
            DIA_TR_INF( "Plugin %s found in list.", plugin->getName() );
            retCode = true;
            break;
         }
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult PluginManager::addPlugins( std::list<std::shared_ptr<Plugin>> const& f_Plugins )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   // Check if any of the plugins is already in our repo
   for( auto const& plugin : f_Plugins )
   {
      if( nullptr != plugin )
      {
         // search for plugin via UID
         auto const isPluginInRepo = m_PluginRepo.find( plugin->getUID() );

         // If Plugin is not in our repo, we will add them, otherwise we will do nothing
         if( ( isPluginInRepo == m_PluginRepo.end() ) &&
             !isPluginInList( m_PluginRepoPendingForDepResolve, plugin->getUID() ) &&
             !isPluginInList( m_PluginRepoPendingForSetup, plugin->getUID() ) &&
             !isPluginInList( m_PluginRepoPendingForInstallation, plugin->getUID() ) &&
             !isPluginInList( m_PluginRepoPendingForActivation, plugin->getUID() )
              )
         {
            DIA_TR_INF( "   ##### Adding Plugin %s for stage -- resolve dependencies #####", plugin->getName() );
            m_PluginRepoPendingForDepResolve.push_back( plugin );
         }
         else
         {
            DIA_TR_WRN( "You are trying to add the plugin \"%s\" twice", plugin->getName() );
         }
      }
      else
      {
         retCode = DIA_E_INVALID_POINTER;
      }
   }

   DIA_TR_INF( "NUM OF PLUGINS (provided to fct) = %d", f_Plugins.size() );
   DIA_TR_INF( "NUM OF PLUGINS (can be added)   = %d", m_PluginRepoPendingForDepResolve.size() );

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult PluginManager::setupPlugins()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   // we shall never have a nullptr in this repo
   for( auto listIter = m_PluginRepoPendingForSetup.begin(); listIter != m_PluginRepoPendingForSetup.end(); )
   {
      DIA_TR_INF( "   ##### Setup Plugin %s #####", ( *listIter )->getName() );
      tDiaResult tmp_retCode { DIA_E_NOT_AVAILABLE };

      // check if Plugin is in the correct state to perform a State change
      if( DIA_SUCCESS == ( *listIter )->setupCheckBefore() )
      {
         // call overriden function from the Plugin
         tmp_retCode = ( *listIter )->setupPlugin();
      }

      if( DIA_SUCCESS == tmp_retCode )
      {
         // set new state of Plugin
         ( *listIter )->setupSetStateAfter();

         DIA_TR_INF( "   ##### Adding Plugin %s for stage -- installation #####", ( *listIter )->getName() );
         m_PluginRepoPendingForInstallation.push_back( ( *listIter ) );

         // restart loop with new iterator
         listIter = m_PluginRepoPendingForSetup.erase( listIter );
      }
      else
      {
         DIA_TR_WRN( "Setup for Plugin %s returned error-code %u", ( *listIter )->getName(), tmp_retCode );
         retCode = tmp_retCode;

         // this element will stay in the list ... increase iterator
         ++listIter;
      }
   }

   if( DIA_SUCCESS != retCode )
   {
      DIA_TR_WRN( "Setup failed for %d Plugins.", m_PluginRepoPendingForSetup.size() );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

//! We only need to shutdown plugins which are pending for installation
tDiaResult PluginManager::shutdownPlugins()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   // AFTER shutdown: move plugin by plugin from m_PluginRepoPendingForInstallation to the front of m_PluginRepoPendingForSetup
   // Plugin m_PluginRepoPendingForInstallation:   A, B, C (at the beginning of loop)
   // Plugin m_PluginRepoPendingForSetup:          A, B, C, X, Y, Z (at the end of loop) // Plugins X,Y,Z are stuck in the list
   // we shall never have a nullptr in this repo
   for( auto listIter = m_PluginRepoPendingForInstallation.rbegin(); listIter != m_PluginRepoPendingForInstallation.rend(); )
   {
      DIA_TR_INF( "   ##### Shutdown Plugin %s #####", ( *listIter )->getName() );

      tDiaResult tmp_retCode { DIA_E_NOT_AVAILABLE };

      // check if Plugin is in the correct state to perform a State change
      if( DIA_SUCCESS == ( *listIter )->shutdownCheckBefore() )
      {
         // call overriden function from the Plugin
         tmp_retCode = ( *listIter )->shutdownPlugin();
      }

      if( DIA_SUCCESS == tmp_retCode )
      {
         // set new state of Plugin
         ( *listIter )->shutdownSetStateAfter();

         DIA_TR_INF( "   ##### Shutdown of plugin SUCCESSFUL !!!#####" );
         m_PluginRepoPendingForSetup.push_front( *listIter );

         m_PluginRepoPendingForInstallation.erase( std::next( listIter ).base() );
      }
      else
      {
         DIA_TR_WRN( "   ##### Shutdown of plugin %s FAILED with %x !!!#####", ( *listIter )->getName(), tmp_retCode );
         // this element will stay in the list ... increase iterator
         ++listIter;
         retCode = tmp_retCode;
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult PluginManager::resolveDependenciesForPlugins()
{
   tDiaResult retCode { DIA_SUCCESS };
   bool       pluginListChanged { false };

   do
   {
      pluginListChanged = false;

      // The iterator of this loop will be increased if we cannot resolve the dependencies of the Plugin, otherwise we will
      // remove the Plugin for which we resolved the dependencies and use the return iterator for next loop iteration
      // we shall never have a nullptr in this repo
      for( auto listIter = m_PluginRepoPendingForDepResolve.begin(); listIter != m_PluginRepoPendingForDepResolve.end(); )
      {
         // if this Plugin does not has any dependencies, we can move it to next step
         if( ( !( *listIter )->hasDependencies() ) ||
             ( ( *listIter )->areDependenciesResolved() ) ||
             ( DIA_SUCCESS == resolveDependencies( ( *listIter ) ) )
              )
         {
            DIA_TR_INF( "   ##### Adding Plugin %s for stage -- setup #####", ( *listIter )->getName() );
            m_PluginRepoPendingForSetup.push_back( ( *listIter ) );
            pluginListChanged = true;

            listIter = m_PluginRepoPendingForDepResolve.erase( listIter );
         }
         else
         {
            DIA_TR_INF( "   ##### Dependencies of Plugin %s not yet resolved #####", ( *listIter )->getName() );
            ++listIter;
         }
      }
   } while( pluginListChanged );

   if( !m_PluginRepoPendingForDepResolve.empty() )
   {
      //TODO: Should this return a failure?
      DIA_TR_WRN( "We could not resolve all dependencies for %u Plugin(s)", m_PluginRepoPendingForDepResolve.size() );

      for( auto curPlugin : m_PluginRepoPendingForDepResolve )
      {
         if( nullptr != curPlugin )
         {
            auto                     pluginDepList = curPlugin->getDependencies();
            std::vector<std::string> missingDeps;

            for( auto const& curPluginDep : pluginDepList )
            {
               // check if a dependency is in any pipeline (if not this dependency is missing)
               if( !isPluginInList( m_PluginRepoPendingForSetup, curPluginDep ) &&
                   !isPluginInList( m_PluginRepoPendingForInstallation, curPluginDep ) &&
                   !isPluginInList( m_PluginRepoPendingForActivation, curPluginDep )
                   )
               {
                  // plugin could not be found in ANY stage
                  if( !isPluginInList( m_PluginRepoPendingForDepResolve, curPluginDep ) )
                  {
                     missingDeps.push_back( curPluginDep );
                  }
                  // A -> B -> ...
                  // curPlugin plugin (A) depends on curPluginDep[] (B) which itself cannot be resolved
                  else
                  {
                     DIA_TR_WRN( "curPlugin plugin (%s) depends on curPluginDep[] (%s) which itself cannot be resolved",
                                 curPlugin->getName(), curPluginDep
                                 );
                  }
               }
            }

            if( !missingDeps.empty() )
            {
               DIA_TR_WRN( "   Plugin %s has missing Dependencies:", curPlugin->getName() );

               for(auto missingDep : missingDeps)
               {
                  DIA_TR_WRN( "     %s ", missingDep );
               }
            }
         }
      }
   }

   // call setup for Plugins
   DIA_TR_INF( "Call Setup for each Plugin in m_PluginRepoPendingForSetup" );
   tDiaResult const tmp_retCode { setupPlugins() };

   // TODO: we should seperate setup and adding/resolve dep
   if( DIA_SUCCESS != tmp_retCode )
   {
      DIA_TR_WRN( "Setup for at least one Plugin failed." );
      retCode = tmp_retCode;
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

//! Check for a given Plugin if we have any depending Plugin already installed or
//! it is in the installation pipeline and will be installed/activated before the given
//! Plugin
//!
tDiaResult PluginManager::resolveDependencies( std::shared_ptr<Plugin> f_spPlugin )
{
   DIA_TR_SCOPE();

   if( nullptr == f_spPlugin )
   {
      return DIA_E_INVALID_POINTER;
   }
   // Check if Plugin is not yet in our active Plugin repo
   else if( m_PluginRepo.find( f_spPlugin->getUID() ) == m_PluginRepo.end() )
   {
      if( !( f_spPlugin->hasDependencies() ) )
      {
         // plugin has no dependencies so we can directly mark dependencies as
         // resolved
         f_spPlugin->setDependenciesToResolved();

         return DIA_SUCCESS;
      }
      else
      {
         // plugin has dependencies so we need to check that all dependencies will
         // be resolved (either because they are already installed or because they
         // will be installed prior to this plugin
         bool everythingResolved { true };

         // get all dependencies for the given plugin
         std::list<std::string> depsToResolve { f_spPlugin->getDependencies() };

         // Iterate over all dependencies
         for( std::list<std::string>::const_iterator depsIter { depsToResolve.begin() }; ( depsIter != depsToResolve.end() ) && everythingResolved;
              ++depsIter )
         {
            // we have a dependency and this one is not yet resolved
            everythingResolved = false;
            // name of the dependency Plugin
            std::string depName { *depsIter };

            // is depending Plugin in active Plugin list
            if( ( m_PluginRepo.find( getHashCodeFromString( depName ) ) != m_PluginRepo.end() ) ||
                // check if the depending Plugin is in the stage: pending for setup
                ( isPluginInList( m_PluginRepoPendingForSetup, depName ) ) ||
                // check if the depending Plugin is in the stage: pending for installation
                ( isPluginInList( m_PluginRepoPendingForInstallation, depName ) ) ||
                // check if the depending Plugin is in the stage: pending for activation
                ( isPluginInList( m_PluginRepoPendingForActivation, depName ) ) )
            {
               everythingResolved = true;
            }
         }

         if( everythingResolved )
         {
            // plugin has no dependencies so we can directly add the plugin to the
            // installation list
            //            DIA_TR_INF("   ##### Adding Plugin %s for installation
            //            #####", f_spPlugin->getName().c_str());
            f_spPlugin->setDependenciesToResolved();

            return DIA_SUCCESS;
            //            m_PluginRepoPendingForInstallation.push_back(f_spPlugin); //
            //            std::shared_ptr<Plugin> pEvent =
            //            std::make_shared<Plugin>(std::string("EV_LOAD_INT_SERVERS"),std::shared_ptr<EventHandler>(this));
         }
      }
   }
   else
   {
      return DIA_SUCCESS;
   }

   return DIA_FAILED;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult PluginManager::installPlugins()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   for( auto listIter = m_PluginRepoPendingForInstallation.begin(); listIter != m_PluginRepoPendingForInstallation.end(); )
   {
      DIA_TR_INF( "   ##### Installing Plugin %s #####", ( *listIter )->getName() );
      tDiaResult tmp_retCode { DIA_E_NOT_AVAILABLE };

      // check if Plugin is in the correct state to perform a State change
      if( DIA_SUCCESS == ( *listIter )->installCheckBefore() )
      {
         // call overriden function from the Plugin
         tmp_retCode = ( *listIter )->installPlugin();
      }

      if( DIA_SUCCESS == tmp_retCode )
      {
         ( *listIter )->installSetStateAfter();
         DIA_TR_INF( "   ##### Adding Plugin %s for stage -- activation #####", ( *listIter )->getName() );
         m_PluginRepoPendingForActivation.push_back( ( *listIter ) );

         // restart loop with new iterator
         listIter = m_PluginRepoPendingForInstallation.erase( listIter );
      }
      else
      {
         DIA_TR_WRN( "Installation for Plugin %s returned error-code %u", ( *listIter )->getName(), tmp_retCode );
         retCode = tmp_retCode;

         // this element will stay in the list ... increase iterator
         ++listIter;
      }
   }

   if( DIA_SUCCESS != retCode )
   {
      DIA_TR_WRN( "Installation failed for %d Plugins.", m_PluginRepoPendingForInstallation.size() );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

//! We only need to deinstall plugins which are in pending for activation
tDiaResult PluginManager::deinstallPlugins()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   // AFTER deinstall: move plugin from m_PluginRepoPendingForActivation to m_PluginRepoPendingForInstallation
   // Plugin m_PluginRepoPendingForActivation:   A, B, C (at the beginning of loop)
   // Plugin m_PluginRepoPendingForInstallation: A, B, C, X, Y, Z (at the end of loop) // Plugins X,Y,Z are stuck in the list
   for( auto listIter = m_PluginRepoPendingForActivation.rbegin(); listIter != m_PluginRepoPendingForActivation.rend(); )
   {
      DIA_TR_INF( "   ##### Deinstallation Plugin %s #####", ( *listIter )->getName() );
      tDiaResult tmp_retCode { DIA_E_NOT_AVAILABLE };

      // check if Plugin is in the correct state to perform a State change
      if( DIA_SUCCESS == ( *listIter )->deinstallCheckBefore() )
      {
         // call overriden function from the Plugin
         tmp_retCode = ( *listIter )->deinstallPlugin();
      }

      if( DIA_SUCCESS == tmp_retCode )
      {
         // set new state of Plugin
         ( *listIter )->deinstallSetStateAfter();

         DIA_TR_INF( "   ##### Deinstallation of plugin SUCCESSFUL !!!#####" );
         m_PluginRepoPendingForInstallation.push_front( *listIter );

         m_PluginRepoPendingForActivation.erase( std::next( listIter ).base() );
      }
      else
      {
         DIA_TR_WRN( "   ##### Deinstallation of plugin %s FAILED with %x !!!#####", ( *listIter )->getName(), tmp_retCode );
         // this element will stay in the list ... increase iterator
         ++listIter;
         retCode = tmp_retCode;
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult PluginManager::activatePlugins()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   for( auto listIter = m_PluginRepoPendingForActivation.begin(); listIter != m_PluginRepoPendingForActivation.end(); )
   {
      DIA_TR_INF( "   ##### Activating Plugin %s #####", ( *listIter )->getName() );
      tDiaResult tmp_retCode { DIA_E_NOT_AVAILABLE };

      // check if Plugin is in the correct state to perform a State change
      if( DIA_SUCCESS == ( *listIter )->activateCheckBefore() )
      {
         // call overriden function from the Plugin
         tmp_retCode = ( *listIter )->activatePlugin();
      }

      if( DIA_SUCCESS == tmp_retCode )
      {
         // set new state of Plugin
         ( *listIter )->activateSetStateAfter();

         DIA_TR_INF( "   ##### Activation of plugin %s SUCCESSFUL !!!#####", ( *listIter )->getName() );
         m_PluginRepo[( *listIter )->getUID()] = ( *listIter );
         m_PluginRepoList.push_back( *listIter );

         // restart loop with new iterator
         listIter = m_PluginRepoPendingForActivation.erase( listIter );
      }
      else
      {
         DIA_TR_WRN( "Activation for Plugin %s returned error-code %u", ( *listIter )->getName(), tmp_retCode );
         retCode = tmp_retCode;

         // this element will stay in the list ... increase iterator
         ++listIter;
      }
   }

   DIA_TR_INF( "   #############################################" );
   DIA_TR_INF( "   ##### %d Plugins active                 #####", m_PluginRepo.size() );
   DIA_TR_INF( "   #############################################" );

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

//! We only need to deactivate plugins which are activated
tDiaResult PluginManager::deactivatePlugins()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   // AFTER deactivate: move plugin from m_PluginRepo to m_PluginRepoPendingForActivation
   // Plugin m_PluginRepo:                      A, B, C (at the beginning of loop)
   // Plugin m_PluginRepoPendingForActivation:  A, B, C, X, Y, Z (at the end of loop) // Plugins X,Y,Z are stuck in the list
   for( auto listIter = m_PluginRepoList.rbegin(); listIter != m_PluginRepoList.rend(); )
   {
      DIA_TR_INF( "   ##### Deactivating Plugin %s #####", ( *listIter )->getName() );
      tDiaResult tmp_retCode { DIA_E_NOT_AVAILABLE };

      // check if Plugin is in the correct state to perform a State change
      if( DIA_SUCCESS == ( *listIter )->deactivateCheckBefore() )
      {
         // call overriden function from the Plugin
         tmp_retCode = ( *listIter )->deactivatePlugin();
      }

      if( DIA_SUCCESS == tmp_retCode )
      {
         DIA_TR_INF( "   ##### Deactivation of plugin SUCCESSFUL !!!#####" );
         // set new state of Plugin
         ( *listIter )->deactivateSetStateAfter();

         m_PluginRepoPendingForActivation.push_front( *listIter );
         m_PluginRepo.erase( ( *listIter )->getUID() );

         m_PluginRepoList.erase( std::next( listIter ).base() );
      }
      else
      {
         DIA_TR_WRN( "   ##### Deactivation of plugin %s FAILED with %x !!!#####", ( *listIter )->getName(), tmp_retCode );
         // this element will stay in the list ... increase iterator
         ++listIter;
         retCode = tmp_retCode;
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

// Check global std::map m_pluginManager_manifestMethod and m_pluginManager_entryMethod
tDiaResult PluginManager::addNewRegisteredPlugins()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   // Check if we have new configuration entries in our plugin array
   if( !m_pluginManager_manifestMethod.empty() )
   {
      std::list<std::shared_ptr<Plugin>> pluginsToAdd;

      DIA_TR_INF( "We have %u Plugin(s) in our configuration list. ", m_pluginManager_manifestMethod.size() );

      // this list will be used to identify a plugin which can be removed from global array (after installation)
      std::list<std::string> l_remove_factoryLoaderConf;

      // walk through all of our registered manifest and load/access the corresponding plugin
      for( std::map<std::string, std::function<std::shared_ptr<ukernel::PluginManifest>( )>>::const_iterator it_pluginManifest { m_pluginManager_manifestMethod.begin() };
           it_pluginManifest != m_pluginManager_manifestMethod.end(); ++it_pluginManifest )
      {
         std::shared_ptr<PluginManifest> spConfiguration { it_pluginManifest->second() };
         DIA_DBG_TR_VRB( "Map ID      : %s", it_pluginManifest->first );

         // check we have a valid configuration
         if( nullptr != spConfiguration )
         {
            DIA_TR_INF( "  Name       : %s", spConfiguration->getName() );
            std::string tmp_libName { "" };

            for( auto it_libName : spConfiguration->getLibNames() )
            {
               tmp_libName = tmp_libName + it_libName + " ";
            }

            DIA_TR_INF( "  Libraries  : %s", tmp_libName );
            DIA_TR_INF( "  Version    : %s", spConfiguration->getVersion() );
            DIA_TR_INF( "  Dependency : %d", spConfiguration->getDependency().size() );

            auto it_factoryLoaderManifest = m_pluginManager_entryMethod.find( it_pluginManifest->first );

            if( it_factoryLoaderManifest != m_pluginManager_entryMethod.end() )
            {
               std::shared_ptr<PluginEntryObject> spManifest { it_factoryLoaderManifest->second() };

               if( nullptr != spManifest )
               {
                  // get the Plugin behind this configuration and factory method
                  std::unique_ptr<Plugin> t_spPlugin { spManifest->getPlugin() };

                  if( nullptr == t_spPlugin )
                  {
                     DIA_TR_ERR( "plugin is nullptr" );
                  }
                  else
                  {
                     // add Dependencies
                     t_spPlugin->addDependency( spConfiguration->getDependency() );

                     // add plugin to plugin vector handled by this Manager
                     pluginsToAdd.push_back( std::move( t_spPlugin ) );
                  }
                  // mark this plugin for removing from registered plugin array
                  l_remove_factoryLoaderConf.push_back( it_pluginManifest->first );
               }
            }
            else
            {
               retCode = DIA_E_INVALID_KEY;
               DIA_TR_WRN( "No factory method exists for %s", it_pluginManifest->first );
            }
         }
         else
         {
            retCode = DIA_E_INVALID_KEY;
            DIA_TR_WRN( "spConfiguration is a nullptr. Please check your configuration for this plugin." );
         }
      }

      // remove loaded plugins from global registration array
      DIA_TR_INF( "We will remove %u Plugins from global registration map.", l_remove_factoryLoaderConf.size() );

      for( std::list<std::string>::iterator it_factoryLoaderConf { l_remove_factoryLoaderConf.begin() };
           it_factoryLoaderConf != l_remove_factoryLoaderConf.end(); ++it_factoryLoaderConf )
      {
         DIA_TR_INF( "Map ID     : %s", it_factoryLoaderConf->c_str() );

         auto loaderConfig             = m_pluginManager_manifestMethod.find( it_factoryLoaderConf->c_str() );
         auto it_factoryLoaderManifest = m_pluginManager_entryMethod.find( loaderConfig->first );

         if( it_factoryLoaderManifest != m_pluginManager_entryMethod.end() )
         {
            // delete from global array
            m_pluginManager_entryMethod.erase( it_factoryLoaderManifest );
         }

         // delete from global array
         m_pluginManager_manifestMethod.erase( it_factoryLoaderConf->c_str() );
      }

      DIA_TR_INF( "We have %u Plugin(s) in our configuration list. ", m_pluginManager_entryMethod.size() );
      DIA_TR_INF( "We have %u Plugin(s) in our manifest list. ", m_pluginManager_manifestMethod.size() );

      // add the plugin vector to PluginManager
      tDiaResult const retCodeAdd { this->addPlugins( pluginsToAdd ) };

      if( DIA_SUCCESS != retCodeAdd )
      {
         DIA_TR_ERR( "Adding Plugins failed with Error-Code: %u", retCodeAdd );
         retCode = retCodeAdd;
      }
   }
   else
   {
      DIA_TR_INF( "The std::map m_pluginManager_manifestMethod is empty. Nothing to add." );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

} // end namespace ukernel

} // end namespace dia
