//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::Matcher;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Eq;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::An;
using ::testing::Test;

#include <map>
#include <memory>
#include <dia_PluginManager.h>
#include "dia_dyn_vrteplugin_rbdiag_udsservices.h"
#include <dia/vrteplugin/rbdiag/udsservices/VrtePluginRbDiagUdsServices.h>

using ::testing::_;

namespace dia {

namespace vrteplugin {

extern dia::ukernel::LogContextID getTraceContext();

namespace rbdiag {

extern dia::ukernel::LogContextID getTraceContext();

namespace udsservices {

extern dia::ukernel::LogContextID getTraceContext();

namespace authentication {

extern dia::ukernel::LogContextID getTraceContext();

} // namespace authentication

using namespace ukernel;

/// This class is used to wrap the the C-Style functions and call them within a class for Gtest TEST Macro
class dia_dyn_vrteplugin_rbdiag_udsservicesClass
{
public:
   std::shared_ptr<dia::ukernel::PluginEntryObject> Calldia_vrteplugin_rbdiag_udsservices_makeEntryObject()
   {
      return dia_vrteplugin_rbdiag_udsservices_makeEntryObject();
   }

   std::shared_ptr<dia::ukernel::PluginManifest> Calldia_vrteplugin_rbdiag_udsservices_makeManifest()
   {
      return dia_vrteplugin_rbdiag_udsservices_makeManifest();
   }
};

/// Creation of Plugin object
/// Check Plugin object are created for VrtePluginRbDiagUdsServices. If called multiple times point to the same plugin obj ptr.
TEST( dia_dyn_vrteplugin_rbdiag_udsservicesClass, Calldia_customplugin_VRTEPluginDCM_makeEntryObject )
{
   dia_dyn_vrteplugin_rbdiag_udsservicesClass       vrtePlugin {};
   std::shared_ptr<dia::ukernel::PluginEntryObject> ptrEntryObject1 = vrtePlugin.Calldia_vrteplugin_rbdiag_udsservices_makeEntryObject();

   EXPECT_TRUE( nullptr != ptrEntryObject1 );
   std::shared_ptr<dia::ukernel::PluginEntryObject> ptrEntryObject2 = vrtePlugin.Calldia_vrteplugin_rbdiag_udsservices_makeEntryObject();

   EXPECT_TRUE( &*ptrEntryObject1 == &*ptrEntryObject2 ); // two pointers point to same address -> same object PluginEntryObject has no == operator defined
}

/// Creation of Plugin Manifest.
/// Check Plugin manifest object are created.If called multiple times point to the same plugin manifest obj ptr.
TEST( dia_dyn_vrteplugin_rbdiag_udsservicesClass, Calldia_customplugin_VRTEPluginDCM_makeManifest )
{
   dia_dyn_vrteplugin_rbdiag_udsservicesClass    vrtePlugin {};
   std::shared_ptr<dia::ukernel::PluginManifest> ptrManifest1 = vrtePlugin.Calldia_vrteplugin_rbdiag_udsservices_makeManifest();

   EXPECT_TRUE( nullptr != ptrManifest1 );
   std::shared_ptr<dia::ukernel::PluginManifest> ptrManifest2 = vrtePlugin.Calldia_vrteplugin_rbdiag_udsservices_makeManifest();

   EXPECT_TRUE( &*ptrManifest1 == &*ptrManifest2 ); // two pointers point to same address -> same object PluginManifest has no == operator defined
}

/// Successful registration of Plugin.
/// Verify that registration is successful since PluginManager provides a valid ptr.
TEST( Dyn_Plugin, Instantiation_Success )
{
   PluginManager* pM = getInstanceOfPluginManager();

   EXPECT_CALL( *pM, registerPlugin( _, _, _ ) ).Times( 1 );
   Dyn_Plugin p_PluginMgr {};

   releaseInstanceOfPluginManager();
}

/// Registration of Plugin fails.
/// Verify that registration does not happen since PluginManager provides a null ptr.
TEST( Dyn_Plugin, Instantiation_Failure )
{
   PluginManager* pM = getInstanceOfPluginManager();

   PluginManager::isReturnNullPtrForGetInstanceOfPluginManager = true;
   EXPECT_CALL( *pM, registerPlugin( _, _, _ ) ).Times( 0 );
   Dyn_Plugin p_PluginMgr {};

   releaseInstanceOfPluginManager();
   PluginManager::isReturnNullPtrForGetInstanceOfPluginManager = false;
}

/// Trace Context
TEST( Dyn_Plugin, getTraceContext )
{
   ASSERT_EQ( 0, dia::vrteplugin::getTraceContext() );
   ASSERT_EQ( 0, dia::vrteplugin::rbdiag::getTraceContext() );
   ASSERT_EQ( 0, dia::vrteplugin::rbdiag::udsservices::getTraceContext() );
   ASSERT_EQ( 0, dia::vrteplugin::rbdiag::udsservices::authentication::getTraceContext() );
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
