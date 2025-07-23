//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <memory>
#include <limits.h>
#include <iostream>

#include <dia_PluginManager.h>
#include "dia_dyn_vrteplugin_extended_udsservices.h"


using ::testing::_;
using ::testing::Return;

static std::unique_ptr<dia::ukernel::PluginManager> pluginManager_up = nullptr;
namespace dia {

namespace ukernel {

PluginManager* getInstanceOfPluginManager()
{
   return pluginManager_up.get();
}

void releaseInstanceOfPluginManager()
{
   pluginManager_up = nullptr;
}

}

}

namespace dia {

namespace vrteplugin {

namespace extended {

namespace udsservices {

using namespace ukernel;

/*
 *   This class is used to wrap the the C-Style functions and call them within a class for Gtest TEST Macro
 */
class dia_dyn_VRTEPluginExtendedUdsServicesClass
{
public:

   std::shared_ptr<dia::ukernel::PluginEntryObject> Calldia_customplugin_VRTEPluginExtendedUdsServices_makeEntryObject()
   {
      return dia_vrteplugin_extended_udsservices_makeEntryObject();
   }

   std::shared_ptr<dia::ukernel::PluginManifest> Calldia_customplugin_VRTEPluginExtendedUdsServices_makeManifest()
   {
      return dia_vrteplugin_extended_udsservices_makeManifest();
   }
};

// Test Method
// test_interface
/// Test dia_vrteplugin_extended_udsservices_makeEntryObject
TEST( dia_dyn_VRTEPluginExtendedUdsServicesClass, Calldia_customplugin_VRTEPluginExtendedUdsServices_makeEntryObject )
{
   dia_dyn_VRTEPluginExtendedUdsServicesClass       vrtePlugin {};
   std::shared_ptr<dia::ukernel::PluginEntryObject> ptrEntryObject1 = vrtePlugin.Calldia_customplugin_VRTEPluginExtendedUdsServices_makeEntryObject();

   EXPECT_TRUE( nullptr != ptrEntryObject1 );
   std::shared_ptr<dia::ukernel::PluginEntryObject> ptrEntryObject2 = vrtePlugin.Calldia_customplugin_VRTEPluginExtendedUdsServices_makeEntryObject();
   EXPECT_TRUE( &*ptrEntryObject1 == &*ptrEntryObject2 ); // two pointers point to same address -> same object PluginEntryObject has no == operator defined
}

// Test Method
// test_interface
/// Test dia_vrteplugin_extended_udsservices_makeManifest
TEST( dia_dyn_VRTEPluginExtendedUdsServicesClass, Calldia_customplugin_VRTEPluginExtendedUdsServices_makeManifest )
{
   dia_dyn_VRTEPluginExtendedUdsServicesClass    vrtePlugin {};
   std::shared_ptr<dia::ukernel::PluginManifest> ptrManifest1 = vrtePlugin.Calldia_customplugin_VRTEPluginExtendedUdsServices_makeManifest();

   EXPECT_TRUE( nullptr != ptrManifest1 );
   std::shared_ptr<dia::ukernel::PluginManifest> ptrManifest2 = vrtePlugin.Calldia_customplugin_VRTEPluginExtendedUdsServices_makeManifest();
   EXPECT_TRUE( &*ptrManifest1 == &*ptrManifest2 ); // two pointers point to same address -> same object PluginManifest has no == operator defined
}

// Test Method
// test_interface
/// Test Dyn_Plugin, check expect call for registerPlugin
TEST( Dyn_Plugin, Instantiation_success )
{
   PluginManagerMock mockPluginManagerobj;

   pluginManager_up = std::make_unique<dia::ukernel::PluginManager>();

   EXPECT_CALL( mockPluginManagerobj, registerPlugin( _, _, _ ) ).Times( 1 );

   Dyn_Plugin dynPlugin {};

   releaseInstanceOfPluginManager();
}

// Test Method
// test_interface
/// Test Dyn_Plugin, check expect call for registerPlugin
TEST( Dyn_Plugin, Instantiation_failure )
{
   PluginManagerMock mockPluginManagerobj;

   EXPECT_CALL( mockPluginManagerobj, registerPlugin( _, _, _ ) ).Times( 0 );

   Dyn_Plugin dynPlugin {};

   releaseInstanceOfPluginManager();
}

} // namespace udsservices

} // namespace extended

} // namespace vrteplugin

} // namespace dia
