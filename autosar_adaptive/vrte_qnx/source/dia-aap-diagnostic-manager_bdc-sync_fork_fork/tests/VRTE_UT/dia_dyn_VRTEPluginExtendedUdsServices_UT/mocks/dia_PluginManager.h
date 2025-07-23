//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef DIA_PLUGINMANAGER_H_
#define DIA_PLUGINMANAGER_H_

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <mock_delegatee.h>
#include <dia_PluginManifest.h>

namespace dia {

namespace ukernel {

using tPluginEntryMethod    = std::shared_ptr<PluginEntryObject>();
using tPluginManifestMethod = std::shared_ptr<PluginManifest>();

typedef uint32_t tDiaResult;

//===================================PluginManager=================================================//

class PluginManager
{
public:
   PluginManager()
   {
   }

   virtual ~PluginManager() noexcept
   {
   }

   tDiaResult addNewRegisteredPlugins();

   tDiaResult addPlugins( std::list<std::shared_ptr<Plugin>> const& );

   tDiaResult installPlugins();

   tDiaResult deinstallPlugins();

   tDiaResult activatePlugins();

   tDiaResult deactivatePlugins();

   tDiaResult registerPlugin( std::string const& f_PluginName, tPluginManifestMethod f_PluginManifestMethod, tPluginEntryMethod f_PluginEntryMethod );
};

PluginManager* getInstanceOfPluginManager();
void releaseInstanceOfPluginManager();

//===================================PluginManager Mock=================================================//

class PluginManagerMock
   : public MockDelegatee<PluginManagerMock>
{
public:
   static inline const char* GetMockName()
   {
      return "PluginManagerMock";
   }

   static PluginManagerMock& GetDelegatee()
   {
      return MockDelegatee<PluginManagerMock>::GetDelegatee();
   }

   MOCK_METHOD( PluginManager*, getInstanceOfPluginManager, ( ) );
   MOCK_METHOD( void, releaseInstanceOfPluginManager, ( ) );
   MOCK_METHOD( tDiaResult, addNewRegisteredPlugins, ( ) );
   MOCK_METHOD( tDiaResult, addPlugins, ( ) );
   MOCK_METHOD( tDiaResult, installPlugins, ( ) );
   MOCK_METHOD( tDiaResult, deinstallPlugins, ( ) );
   MOCK_METHOD( tDiaResult, activatePlugins, ( ) );
   MOCK_METHOD( tDiaResult, deactivatePlugins, ( ) );
   MOCK_METHOD( tDiaResult, registerPlugin, ( std::string const&, tPluginManifestMethod, tPluginEntryMethod ) );
};

} // ukernel

} // dia

#endif /* DIA_PLUGINMANAGER_H_ */
