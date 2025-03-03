/*!
 * \file    VrtePluginRbDiagUdsServices_UT.cpp
 *
 * \class   VrtePluginRbDiagUdsServices_UT
 *
 * \brief   Test cases for VRTEPlugin RbDiag UdsServices class.
 *
 * \ingroup  tests\VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <iostream>
#include <ctime>
#include <string>

using ::testing::Return;
using ::testing::_;
using ::testing::DoAll;
using ::testing::SetArgReferee;
using ::testing::SetArgPointee;
using ::testing::Matcher;
using ::testing::ReturnRef;
using ::testing::Mock;

#include <dia/vrteplugin/rbdiag/udsservices/VrtePluginRbDiagUdsServices.h>
#include "ServiceCreatorMock.h"
#include <dia/vrteplugin/rbdiag/udsservices/AraComUdsServiceFactory.h>

using namespace dia::ukernel;

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

///<dt>Description</dt><dd>Test activate. </dd>
///<dt>Expected result</dt><dd>Verify that DIA_SUCCESS is returned.</dd>
TEST( UT_VrtePluginRbDiagUdsServices, DISABLED_activate )
{
   ServiceCreatorMock          ServiceCreatorMock_obj;
   VrtePluginRbDiagUdsServices PluginObj;

   EXPECT_CALL( ServiceCreatorMock_obj, activateServices() ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   ASSERT_EQ( dia::DIA_SUCCESS, PluginObj.activate() );
}

///<dt>Description</dt><dd>Test deinstall. </dd>
///<dt>Expected result</dt><dd>Verify that DIA_SUCCESS is returned.</dd>
TEST( UT_VrtePluginRbDiagUdsServices, deinstall )
{
   dia::vrteplugin::rbdiag::udsservices::VrtePluginRbDiagUdsServices PluginObj;

   ASSERT_EQ( dia::DIA_SUCCESS, PluginObj.deinstall() );
}

///<dt>Description</dt><dd>Test deactivate. </dd>
///<dt>Expected result</dt><dd>Verify that DIA_SUCCESS is returned.</dd>
TEST( UT_VrtePluginRbDiagUdsServices, DISABLED_deactivate )
{
   ServiceCreatorMock                                                ServiceCreatorMock_obj;
   dia::vrteplugin::rbdiag::udsservices::VrtePluginRbDiagUdsServices PluginObj;

   EXPECT_CALL( ServiceCreatorMock_obj, deactivateServices() ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   ASSERT_EQ( dia::DIA_SUCCESS, PluginObj.deactivate() );
}

///<dt>Description</dt><dd>Test setup for positive scenario. </dd>
///<dt>Expected result</dt><dd>Verify that DIA_SUCCESS is returned.</dd>
TEST( UT_VrtePluginRbDiagUdsServices, setup )
{
   dia::vrteplugin::rbdiag::udsservices::VrtePluginRbDiagUdsServices PluginObj;

   ASSERT_EQ( dia::DIA_SUCCESS, PluginObj.setup() );
}

///<dt>Description</dt><dd>Test shutdown for positive scenario. </dd>
///<dt>Expected result</dt><dd>Verify that DIA_SUCCESS is returned.</dd>
TEST( UT_VrtePluginRbDiagUdsServices, shutdown )
{
   ServiceCreatorMock                                                ServiceCreatorMock_obj;
   dia::vrteplugin::rbdiag::udsservices::VrtePluginRbDiagUdsServices PluginObj;

   ASSERT_EQ( dia::DIA_SUCCESS, PluginObj.shutdown() );
}

///<dt>Description</dt><dd>Test install for positive scenario. </dd>
///<dt>Expected result</dt><dd>Verify that DIA_SUCCESS is returned since config mgr is not null.</dd>
TEST( UT_VrtePluginRbDiagUdsServices, install_Success )
{
   ServiceCreatorMock                                                ServiceCreatorMock_obj;
   dia::vrteplugin::rbdiag::udsservices::VrtePluginRbDiagUdsServices PluginObj;

   // The install method generates now a lambda function for ContextManager
   // \todo: Test the lambda function in a new or modified test
   //EXPECT_CALL( ServiceCreatorMock_obj, createServices( _, _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   ASSERT_EQ( dia::DIA_SUCCESS, PluginObj.install() );
}

///<dt>Description</dt><dd>Test install for negative scenario. </dd>
///<dt>Expected result</dt><dd>Verify that DIA_FAILED is returned since config mgr is nullptr.</dd>
/// disabled because the install method generates now a lambda function for ContextManager
/// \todo: Test the lambda function in a new or modified test
TEST( UT_VrtePluginRbDiagUdsServices, DISABLED_install_Failed )
{
   ServiceCreatorMock                                                ServiceCreatorMock_obj;
   dia::vrteplugin::rbdiag::udsservices::VrtePluginRbDiagUdsServices PluginObj;

   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = true;
   // Validation check to verify that createServices is not called.
   EXPECT_CALL( ServiceCreatorMock_obj, createServices( _, _ ) ).Times( 0 );
   ASSERT_EQ( dia::DIA_FAILED, PluginObj.install() );
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
