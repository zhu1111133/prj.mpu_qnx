//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <memory>
#include <limits.h>
#include <iostream>

#include "dia_dyn_VRTEPluginDcm.h"

#include <dia_PluginManager.h>

using ::testing::_;

namespace dia {

using namespace ukernel;

/// This class is used to wrap the the C-Style functions and call them within a class for Gtest TEST Macro
class dia_dyn_VRTEPluginDcmClass
{
public:

   std::shared_ptr<dia::ukernel::PluginEntryObject> Calldia_customplugin_VRTEPluginDCM_makeEntryObject()
   {
      return dia_customplugin_VRTEPluginDCM_makeEntryObject();
   }

   std::shared_ptr<dia::ukernel::PluginManifest> Calldia_customplugin_VRTEPluginDCM_makeManifest()
   {
      return dia_customplugin_VRTEPluginDCM_makeManifest();
   }
};

TEST( dia_dyn_VRTEPluginDcmClass, Calldia_customplugin_VRTEPluginDCM_makeEntryObject )
{
   dia_dyn_VRTEPluginDcmClass                       vrtePlugin {};
   std::shared_ptr<dia::ukernel::PluginEntryObject> ptrEntryObject1 = vrtePlugin.Calldia_customplugin_VRTEPluginDCM_makeEntryObject();

   EXPECT_TRUE( nullptr != ptrEntryObject1 );
   std::shared_ptr<dia::ukernel::PluginEntryObject> ptrEntryObject2 = vrtePlugin.Calldia_customplugin_VRTEPluginDCM_makeEntryObject();

   EXPECT_TRUE( &*ptrEntryObject1 == &*ptrEntryObject2 ); // two pointers point to same address -> same object PluginEntryObject has no == operator defined
}

TEST( dia_dyn_VRTEPluginDcmClass, Calldia_customplugin_VRTEPluginDCM_makeManifest )
{
   dia_dyn_VRTEPluginDcmClass                    vrtePlugin {};
   std::shared_ptr<dia::ukernel::PluginManifest> ptrManifest1 = vrtePlugin.Calldia_customplugin_VRTEPluginDCM_makeManifest();

   EXPECT_TRUE( nullptr != ptrManifest1 );
   std::shared_ptr<dia::ukernel::PluginManifest> ptrManifest2 = vrtePlugin.Calldia_customplugin_VRTEPluginDCM_makeManifest();

   EXPECT_TRUE( &*ptrManifest1 == &*ptrManifest2 ); // two pointers point to same address -> same object PluginManifest has no == operator defined
}

TEST( Dyn_Plugin_VRTEPluginDCM, Instantiation )
{
   PluginManager* pM = getInstanceOfPluginManager();

   EXPECT_CALL( *pM, registerPlugin( _, _, _ ) ).Times( 1 );

   Dyn_Plugin_VRTEPluginDCM dynPlugin {};

   releaseInstanceOfPluginManager();
}

TEST( Dyn_Plugin_VRTEPluginDCM, Instantiation_Failure )
{
   PluginManager* pM = getInstanceOfPluginManager();

   PluginManager::isReturnNullPtrForGetInstanceOfPluginManager = true;
   EXPECT_CALL( *pM, registerPlugin( _, _, _ ) ).Times( 0 );
   Dyn_Plugin_VRTEPluginDCM dynPlugin {};

   releaseInstanceOfPluginManager();
   PluginManager::isReturnNullPtrForGetInstanceOfPluginManager = false;
}

}
