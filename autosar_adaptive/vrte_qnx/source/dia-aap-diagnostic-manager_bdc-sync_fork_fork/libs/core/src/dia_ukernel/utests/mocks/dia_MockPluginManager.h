/*!
 * \file
 *
 * \brief      Mock for PluginManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_PLUGIN_MANAGER_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_PLUGIN_MANAGER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_PluginManager.h>

namespace dia {

namespace ukernel {

class MockPluginManager
   : public PluginManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockPluginManager );

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;

   MOCK_METHOD1( addPlugins, tDiaResult( std::list<std::shared_ptr<Plugin>> const& ) );

   MOCK_METHOD3( registerPlugin, tDiaResult( std::string const& f_PluginName, tPluginManifestMethod f_PluginManifestMethod,
                                             tPluginEntryMethod f_PluginEntryMethod ) );
   MOCK_METHOD0( addNewRegisteredPlugins, tDiaResult() );

   MOCK_METHOD0( setupPlugins, tDiaResult() );
   MOCK_METHOD0( shutdownPlugins, tDiaResult() );
   MOCK_METHOD0( installPlugins, tDiaResult() );
   MOCK_METHOD0( deinstallPlugins, tDiaResult() );
   MOCK_METHOD0( activatePlugins, tDiaResult() );
   MOCK_METHOD0( deactivatePlugins, tDiaResult() );

protected:
   //! this is the only class constructor subclasses can use
   MockPluginManager()
   {
   }

   //! class destructor
   virtual ~MockPluginManager()
   {
   }
};

PluginManager* UTgetInstanceOfPluginManager();
void UTreleaseInstanceOfPluginManager();

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_DIA_MOCK_PLUGIN_MANAGER_H_INCLUDED
