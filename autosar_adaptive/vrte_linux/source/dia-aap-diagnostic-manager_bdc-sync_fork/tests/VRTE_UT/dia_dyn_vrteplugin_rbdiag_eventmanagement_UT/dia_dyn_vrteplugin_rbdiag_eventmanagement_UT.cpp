//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================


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
#include "dia_PluginManager.h"
#include "dia_dyn_vrteplugin_rbdiag_eventmanagement.h"
#include <dia/vrteplugin/rbdiag/eventmanagement/CVrtePluginRbDiagEventManagement.h>

using ::testing::_;

namespace dia {
namespace vrteplugin {
namespace rbdiag {
namespace eventmanagement {

using namespace ukernel;

/*
*   This class is used to wrap the the C-Style functions and call them within a class for Gtest TEST Macro
*/
class dia_dyn_vrteplugin_rbdiag_eventmanagementClass
{
    public:
    std::shared_ptr<dia::ukernel::PluginEntryObject> Calldia_vrteplugin_rbdiag_eventmanagement_makeEntryObject( ){
        return dia_vrteplugin_rbdiag_eventmanagement_makeEntryObject();
    }
    std::shared_ptr<dia::ukernel::PluginManifest> Calldia_vrteplugin_rbdiag_eventmanagement_makeManifest( ){
        return dia_vrteplugin_rbdiag_eventmanagement_makeManifest();
    }
};

///<dt>Description</dt><dd>Creation of Plugin object</dd>
///<dt>Expected result</dt><dd>Check Plugin object are created for VrtePluginRbDiagEventManagement. If called multiple times point to the same plugin obj ptr.</dd>
TEST(dia_dyn_vrteplugin_rbdiag_eventmanagementClass, Calldia_customplugin_VRTEPlugin_RbDiag_EventManagement_makeEntryObject)
{
    dia_dyn_vrteplugin_rbdiag_eventmanagementClass vrtePlugin {};
    std::shared_ptr<dia::ukernel::PluginEntryObject> ptrEntryObject1 = vrtePlugin.Calldia_vrteplugin_rbdiag_eventmanagement_makeEntryObject();
    EXPECT_TRUE(nullptr != ptrEntryObject1);
    std::shared_ptr<dia::ukernel::PluginEntryObject> ptrEntryObject2 = vrtePlugin.Calldia_vrteplugin_rbdiag_eventmanagement_makeEntryObject();
    EXPECT_TRUE(&*ptrEntryObject1 == &*ptrEntryObject2); // two pointers point to same address -> same object PluginEntryObject has no == operator defined
}

///<dt>Description</dt><dd>Creation of Plugin Manifest.</dd>
///<dt>Expected result</dt><dd>Check Plugin manifest object are created.If called multiple times point to the same plugin manifest obj ptr.</dd>
TEST(dia_dyn_vrteplugin_rbdiag_eventmanagementClass, Calldia_customplugin_VRTEPlugin_RbDiag_EventManagement_makeManifest)
{
    dia_dyn_vrteplugin_rbdiag_eventmanagementClass vrtePlugin {};
    std::shared_ptr<dia::ukernel::PluginManifest> ptrManifest1 = vrtePlugin.Calldia_vrteplugin_rbdiag_eventmanagement_makeManifest();
    EXPECT_TRUE(nullptr != ptrManifest1);
    std::shared_ptr<dia::ukernel::PluginManifest> ptrManifest2 = vrtePlugin.Calldia_vrteplugin_rbdiag_eventmanagement_makeManifest();
    EXPECT_TRUE(&*ptrManifest1 == &*ptrManifest2); // two pointers point to same address -> same object PluginManifest has no == operator defined
}

///<dt>Description</dt><dd>Successful registration of Plugin. </dd>
///<dt>Expected result</dt><dd>Verify that registration is successful since PluginManager provides a valid ptr. </dd>
TEST(Dyn_Plugin, Instantiation_Success)
{
    PluginManager *pM = getInstanceOfPluginManager();
    EXPECT_CALL(*pM, registerPlugin(_,_,_)).Times(1);
    Dyn_Plugin p_PluginMgr {};
    releaseInstanceOfPluginManager();
}

///<dt>Description</dt><dd>Registration of Plugin fails. </dd>
///<dt>Expected result</dt><dd>Verify that registration does not happen since PluginManager provides a null ptr. </dd>
TEST(Dyn_Plugin, Instantiation_Failure)
{
    PluginManager *pM = getInstanceOfPluginManager();
    PluginManager::isReturnNullPtrForGetInstanceOfPluginManager = true;
    EXPECT_CALL(*pM, registerPlugin(_,_,_)).Times(0);
    Dyn_Plugin p_PluginMgr {};
    releaseInstanceOfPluginManager();
    PluginManager::isReturnNullPtrForGetInstanceOfPluginManager = false;
}

} // namespace eventmanagement
} // namespace rbdiag
} // namespace vrteplugin
} // namespace dia
