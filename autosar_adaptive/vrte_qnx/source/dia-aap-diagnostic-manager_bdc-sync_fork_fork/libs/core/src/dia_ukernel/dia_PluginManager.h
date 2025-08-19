/*!
 * \file
 *
 * \brief      PluginManager -- can handle dia::ukernel::Plugin
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_PLUGIN_MANAGER_H_INCLUDED
#define DIA_UCORE_PLUGIN_MANAGER_H_INCLUDED
// project headers
#include "dia_PluginManifest.h"
#include "dia_Manager.h"
#include "dia_Plugin.h"

// 3rd library headers

// C++ standard library headers
#include <memory> // for shared pointer


namespace dia {

namespace ukernel {

//! typedef to make it easier to set up our PluginEntryMethod
using tPluginEntryMethod = std::shared_ptr<PluginEntryObject>();
//! typedef to make it easier to set up our PluginManifest
using tPluginManifestMethod = std::shared_ptr<PluginManifest>();

//!
//! \startuml
//!   !include dia_ukernel/docs/model/PluginManager/sequence_plugin_manager_startup.plantuml!0
//!   !include dia_ukernel/docs/model/PluginManager/sequence_plugin_manager_shutdown.plantuml!0
//! \enduml
//!
class PluginManager
   : public ukernel::Manager<Plugin, UID>
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_WITH_SETUP_AND_TEARDOWN( PluginManager );

public:
   //! Destroy the Plugin Manager object
   ~PluginManager() noexcept override;

   //! Register new Plugin to the PluginManager (add point of entry for new Plugin). No setup or any other steps are performed.
   //!
   //! \param[in] f_pluginName            -- Name of the new registered Plugin
   //! \param[in] f_pluginManifestMethod  -- raw pointer to Manifest function (needs to be defined extern "C")
   //! \param[in] f_pluginEntryMethod     -- raw pointer to Entry function (needs to be defined extern "C")
   //!
   //! \return DIA_SUCCESS if we could register new Plugin (no setup or any other steps are performed.)
   tDiaResult registerPlugin( std::string const&    f_pluginName,
                              tPluginManifestMethod f_pluginManifestMethod,
                              tPluginEntryMethod    f_pluginEntryMethod );

   //! Register new Plugin to the PluginManager (add point of entry for new Plugin). No setup or any other steps are performed.
   //!
   //! \param[in] f_pluginName            -- Name of the new registered Plugin
   //! \param[in] f_pluginManifestMethod  -- method pointer to Manifest function
   //! \param[in] f_pluginEntryMethod     -- method pointer to Entry function
   //!
   //! \return DIA_SUCCESS if we could register new Plugin (no setup or any other steps are performed.)
   tDiaResult registerPlugin( std::string const&                   f_pluginName,
                              std::function<tPluginManifestMethod> f_pluginManifestMethod,
                              std::function<tPluginEntryMethod>    f_pluginEntryObject );

   //!
   //! \startuml
   //!   !include dia_ukernel/docs/model/PluginManager/sequence_plugin_manager_handle_global_config_and_factory.plantuml!0
   //! \enduml
   //!
   //! \return tDiaResult of the last failed plugin handling. Failure of steps before will be overwritten by the last failed plugin.
   //!
   tDiaResult addNewRegisteredPlugins();

   //! Add a set of plugins to the ukernel approach. After checking dependencies for each plugin, the plugin will be added to
   //! m_PluginRepoPendingForInstallation.
   //!
   //! \param plugins[in] f_plugins -- list of dia::ukernel::Plugin which shall be added to this ukernel.
   //!
   //! \return tDiaResult
   //!
   tDiaResult addPlugins( std::list<std::shared_ptr<Plugin>> const& f_plugins );

   //! This method will try to resolve dependencies within Plugin list.
   tDiaResult resolveDependenciesForPlugins();

   //! Setup all Plugins
   tDiaResult setupPlugins();

   //! Shutdown all pending for installation Plugins (assume deactivate and deinstall steps are performed already. )
   //!
   //! We will check Plugins which are in pendig for installation state to execute shutdown step for.
   tDiaResult shutdownPlugins();

   //! install all Plugins (which are in state setted up)
   tDiaResult installPlugins();

   //! Deinstall all pending for activation Plugins (assume deactivate step is performed already. )
   //!
   //! We will check Plugins which are in pending for activation state to execute deinstall step for.
   tDiaResult deinstallPlugins();

   //! activate all Plugins (which are in state installed)
   tDiaResult activatePlugins();

   //! Deactivate all activated Plugins
   //!
   //! We will check Plugins which are in activated state to execute deactivate step for.
   tDiaResult deactivatePlugins();

   std::size_t getNumberOfPluginRepoPendingForDepResolve() const
   {
      return m_PluginRepoPendingForDepResolve.size();
   }

   std::size_t getNumberOfPluginRepoPendingForSetup() const
   {
      return m_PluginRepoPendingForSetup.size();
   }

   std::size_t getNumberOfPluginRepoPendingForInstallation() const
   {
      return m_PluginRepoPendingForInstallation.size();
   }

   std::size_t getNumberOfPluginRepoPendingForActivation() const
   {
      return m_PluginRepoPendingForActivation.size();
   }

   std::size_t getNumberOfActivatedPlugins() const
   {
      return m_PluginRepo.size();
   }

   //! Get the number of dynamically registered plugins (plugin will register hisself during library loading via Manager)
   std::size_t getNumberOfDynamicRegisteredPlugins() const
   {
      return m_pluginManager_entryMethod.size();
   }

protected:
   //! Constructor. Since we want a Singleton we made this constructor protected.
   PluginManager();

   //! Resolve dependencies for a given Plugin and mark this Plugin as resolved if all dependencies are resolved.
   //!
   //! \param[in] f_plugin_sp - Plugin for which we want to know if all dependencies are fulfilled.
   //!
   //! \return tDiaResult
   //!
   virtual tDiaResult resolveDependencies( std::shared_ptr<Plugin> f_plugin_sp );

   //! Check if a Plugin identified by UID is in the given list.
   //!
   //! \param[in] f_pluginList   -- List with Plugins
   //! \param[in] f_uid          -- UID of Plugin to search in the list
   //!
   //! \return check if a Plugin identified by UID is in the given list
   //! \retval true if we have the Plugin (identified by UID) in the list
   //! \retval false if we do not have the Plugin (identified by UID) in the list
   virtual bool isPluginInList( std::list<std::shared_ptr<Plugin>> const& f_pluginList, UID const f_uid ) const;

   //! Check if a Plugin identified by its Name is in the given list.
   //!
   //! \param[in] f_pluginList   -- List with Plugins
   //! \param[in] f_name         -- Name of Plugin to search in the list
   //!
   //! \return true if we have the Plugin (identified by f_name) in the list, false otherwise.
   virtual bool isPluginInList( std::list<std::shared_ptr<Plugin>> const& f_pluginList, std::string const& f_name ) const;

private:
   // // // // //
   // Members  //
   // // // // //

   // our factories for dynamic Plugins
   //! This variable is used by our Plugins to register a creator method. This method can be used to create and initialize a Plugin.
   std::map<std::string, std::function<std::shared_ptr<ukernel::PluginEntryObject>( )>> m_pluginManager_entryMethod;

   //! This variable is used by our Plugins to register a configuration method. This method can be used to check requirements provided by a Plugin.
   std::map<std::string, std::function<std::shared_ptr<ukernel::PluginManifest>( )>> m_pluginManager_manifestMethod;

protected:
   std::map<UID, std::shared_ptr<Plugin>> m_PluginRepo;                       //!< map of all ACTIVATED plugins (assumed NO nullptr included)
   std::list<std::shared_ptr<Plugin>>     m_PluginRepoList;                   //!< list of all Plugins which are active (to store order) (assumed NO nullptr included)
   std::list<std::shared_ptr<Plugin>>     m_PluginRepoPendingForDepResolve;   //!< list of all Plugins which are ready for resolve dependencies (assumed NO nullptr included)
   std::list<std::shared_ptr<Plugin>>     m_PluginRepoPendingForSetup;        //!< list of all Plugins which are ready for setup (assumed NO nullptr included)
   std::list<std::shared_ptr<Plugin>>     m_PluginRepoPendingForInstallation; //!< list of all plugins which are ready for installation (assumed NO nullptr included)
   std::list<std::shared_ptr<Plugin>>     m_PluginRepoPendingForActivation;   //!< list of all plugins which are installed and can be activated (assumed NO nullptr included)
};

/*std::shared_ptr<PluginManager>*/ PluginManager* getInstanceOfPluginManager();
void releaseInstanceOfPluginManager();

using t_GetInstanceOfPluginManagerFP     = PluginManager * ( * ) ();
using t_ReleaseInstanceOfPluginManagerFP = void ( * ) ();

extern t_GetInstanceOfPluginManagerFP     g_getInstanceOfPluginManagerFP;
extern t_ReleaseInstanceOfPluginManagerFP g_releaseInstanceOfPluginManagerFP;

void setPluginManagerFunctionPointers(
   t_GetInstanceOfPluginManagerFP     getInstanceOfPluginManager,
   t_ReleaseInstanceOfPluginManagerFP releaseInstanceOfPluginManager
   );

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_PLUGIN_MANAGER_H_INCLUDED
