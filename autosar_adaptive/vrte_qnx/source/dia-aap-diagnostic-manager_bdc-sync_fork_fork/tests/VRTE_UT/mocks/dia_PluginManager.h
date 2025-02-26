/*!
 * \file       dia_PluginManager.h
 *
 * \brief      Fake implementation of PluginManager
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_PLUGINMANAGER_H_
#define DIA_PLUGINMANAGER_H_

#include <dia_PluginManifest.h>
#include <dia_Plugin.h>
#include <gmock/gmock.h>

namespace dia {

namespace ukernel {

using tPluginEntryMethod    = std::shared_ptr<PluginEntryObject>();
using tPluginManifestMethod = std::shared_ptr<PluginManifest>();

class PluginManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_WITH_SETUP_AND_TEARDOWN( PluginManager );

public:

   virtual ~PluginManager() noexcept
   {
   };

   MOCK_METHOD3( registerPlugin, tDiaResult( std::string const& f_PluginName, tPluginManifestMethod f_PluginManifestMethod, tPluginEntryMethod f_PluginEntryMethod ) );

   tDiaResult addNewRegisteredPlugins()
   {
      return dia::DIA_SUCCESS;
   };

   tDiaResult addPlugins( std::list<std::shared_ptr<Plugin>> const& )
   {
      return dia::DIA_SUCCESS;
   };

   tDiaResult installPlugins()
   {
      return dia::DIA_SUCCESS;
   };
   tDiaResult deinstallPlugins()
   {
      return dia::DIA_SUCCESS;
   };
   tDiaResult activatePlugins()
   {
      return dia::DIA_SUCCESS;
   };
   tDiaResult deactivatePlugins()
   {
      return dia::DIA_SUCCESS;
   };
   static bool isReturnNullPtrForGetInstanceOfPluginManager;
protected:

   PluginManager()
   {
   };

   tDiaResult resolveDependencies( std::shared_ptr<Plugin> )
   {
      return dia::DIA_SUCCESS;
   };

private:
   // our factories for dynamic Plugins
   //! This variable is used by our Plugins to register a creator method. This method can be used to create and initialize a Plugin.
   std::map<std::string, tPluginEntryMethod*> m_pluginManager_entryMethod;

   //! This variable is used by our Plugins to register a configuration method. This method can be used to check requirements provided by a Plugin.
   std::map<std::string, tPluginManifestMethod*> m_pluginManager_manifestMethod;

protected:
   std::map<UID, std::shared_ptr<Plugin>> mPluginRepo;                       //!< map of all ACTIVATED plugins
   std::list<std::shared_ptr<Plugin>>     mPluginRepoPendingForInstallation; //!< list of all plugins which should be installed
   std::list<std::shared_ptr<Plugin>>     mPluginRepoPendingForActivation;   //!< list of all plugins which are installed and can be activated
};

/*std::shared_ptr<PluginManager>*/ PluginManager* getInstanceOfPluginManager();
void releaseInstanceOfPluginManager();

} // namespace ukernel

} // namespace dia

#endif /* DIA_PLUGINMANAGER_H_ */
