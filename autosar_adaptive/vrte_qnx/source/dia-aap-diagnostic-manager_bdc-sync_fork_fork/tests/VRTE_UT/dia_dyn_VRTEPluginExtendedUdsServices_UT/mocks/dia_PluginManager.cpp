//! @copyright 2024 ETAS GmbH. All rights reserved.

#include <dia_PluginManager.h>

namespace dia {

namespace ukernel {

tDiaResult PluginManager::addNewRegisteredPlugins()
{
   return PluginManagerMock::GetDelegatee().addNewRegisteredPlugins();
}

tDiaResult PluginManager::addPlugins( std::list<std::shared_ptr<Plugin>> const& )
{
   return PluginManagerMock::GetDelegatee().addPlugins();
}

tDiaResult PluginManager::installPlugins()
{
   return PluginManagerMock::GetDelegatee().installPlugins();
}

tDiaResult PluginManager::deinstallPlugins()
{
   return PluginManagerMock::GetDelegatee().deinstallPlugins();
}

tDiaResult PluginManager::activatePlugins()
{
   return PluginManagerMock::GetDelegatee().activatePlugins();
}

tDiaResult PluginManager::deactivatePlugins()
{
   return PluginManagerMock::GetDelegatee().deactivatePlugins();
}

tDiaResult PluginManager::registerPlugin( std::string const& f_PluginName, tPluginManifestMethod f_PluginManifestMethod, tPluginEntryMethod f_PluginEntryMethod )
{
   return PluginManagerMock::GetDelegatee().registerPlugin( f_PluginName, f_PluginManifestMethod, f_PluginEntryMethod );
}

}

}
