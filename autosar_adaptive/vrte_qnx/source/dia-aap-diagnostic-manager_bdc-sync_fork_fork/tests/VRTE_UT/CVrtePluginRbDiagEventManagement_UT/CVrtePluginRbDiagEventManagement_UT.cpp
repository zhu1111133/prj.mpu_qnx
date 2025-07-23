//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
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

#include <dia/vrteplugin/rbdiag/eventmanagement/CVrtePluginRbDiagEventManagement.h>
#include <dia_ConfigurationManagerMock.cpp>
#include <dia_PluginMock.cpp>

using namespace dia::ukernel;

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

bool CRbDiagMonitorManager::is_success        = true;
bool CRbDiagOperationCycleManager::is_success = true;
bool CRbDiagDTCInformationManager::is_success = true;

class CVrtePluginRbDiagEventManagementTest
   : public CVrtePluginRbDiagEventManagement
{
public:
   CVrtePluginRbDiagEventManagementTest()
   {
   };

   virtual ~CVrtePluginRbDiagEventManagementTest()
   {
   };

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return CVrtePluginRbDiagEventManagement::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return CVrtePluginRbDiagEventManagement::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return CVrtePluginRbDiagEventManagement::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return CVrtePluginRbDiagEventManagement::factoryMethodDeinstall( f_ctxtId );
   }
};

class CVrtePluginRbDiagEventManagement_UT
   : public Test
{
public:
   virtual ~CVrtePluginRbDiagEventManagement_UT()
   {
   }

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }

   CVrtePluginRbDiagEventManagementTest pluginObj;
};


///<dt>Description</dt><dd>CVrtePluginRbDiagEventManagement install with configuration_manager nullptr</dd>
///<dt>Expected result</dt><dd>install failed with DIA_FAILED</dd>
TEST_F( CVrtePluginRbDiagEventManagement_UT, install_configuration_manager_nullptr )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = true;

   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.install() );
   UID ctxtId { 0U };

   ASSERT_EQ( dia::DIA_FAILED, pluginObj.factoryMethodInstall( ctxtId ) );
}

///<dt>Description</dt><dd>CVrtePluginRbDiagEventManagement install success</dd>
///<dt>Expected result</dt><dd>install method returns DIA_SUCCESS</dd>
TEST_F( CVrtePluginRbDiagEventManagement_UT, install_success )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;

   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.install() );
   UID ctxtId { 0U };

   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.factoryMethodInstall( ctxtId ) );
}

///<dt>Description</dt><dd>CVrtePluginRbDiagEventManagement activate success</dd>
///<dt>Expected result</dt><dd>activate method returns DIA_SUCCESS</dd>
TEST_F( CVrtePluginRbDiagEventManagement_UT, activate_success )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;

   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.install() );
   CRbDiagMonitorManager::is_success        = true;
   CRbDiagOperationCycleManager::is_success = true;
   CRbDiagDTCInformationManager::is_success = true;
   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.activate() );
   UID ctxtId { 0U };

   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.factoryMethodActivate( ctxtId ) );
}

///<dt>Description</dt><dd>CVrtePluginRbDiagEventManagement activate failed for Monitor</dd>
///<dt>Expected result</dt><dd>activate method returns DIA_FAILED</dd>
TEST_F( CVrtePluginRbDiagEventManagement_UT, activate_failed_for_Monitor )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;

   pluginObj.install();
   CRbDiagMonitorManager::is_success        = false;
   CRbDiagOperationCycleManager::is_success = true;
   CRbDiagDTCInformationManager::is_success = true;
   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.activate() );
   UID ctxtId { 0U };

   ASSERT_EQ( dia::DIA_FAILED, pluginObj.factoryMethodActivate( ctxtId ) );
}

///<dt>Description</dt><dd>CVrtePluginRbDiagEventManagement activate failed for OperationCycle</dd>
///<dt>Expected result</dt><dd>activate method returns DIA_FAILED</dd>
TEST_F( CVrtePluginRbDiagEventManagement_UT, activate_failed_for_OperationCycle )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;

   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.install() );
   CRbDiagMonitorManager::is_success        = true;
   CRbDiagOperationCycleManager::is_success = false;
   CRbDiagDTCInformationManager::is_success = true;
   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.activate() );
   UID ctxtId { 0U };

   ASSERT_EQ( dia::DIA_FAILED, pluginObj.factoryMethodActivate( ctxtId ) );
}

///<dt>Description</dt><dd>CVrtePluginRbDiagEventManagement activate failed for DTCInformation</dd>
///<dt>Expected result</dt><dd>activate method returns DIA_FAILED</dd>
TEST_F( CVrtePluginRbDiagEventManagement_UT, activate_failed_for_DTCInformation )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;

   pluginObj.install();
   CRbDiagMonitorManager::is_success        = true;
   CRbDiagOperationCycleManager::is_success = true;
   CRbDiagDTCInformationManager::is_success = false;
   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.activate() );
   UID ctxtId { 0U };

   ASSERT_EQ( dia::DIA_FAILED, pluginObj.factoryMethodActivate( ctxtId ) );
}

///<dt>Description</dt><dd>CVrtePluginRbDiagEventManagement deactivate success</dd>
///<dt>Expected result</dt><dd>deactivate method returns DIA_SUCCESS</dd>
TEST_F( CVrtePluginRbDiagEventManagement_UT, deactivate_success )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;

   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.install() );
   CRbDiagMonitorManager::is_success        = true;
   CRbDiagOperationCycleManager::is_success = true;
   CRbDiagDTCInformationManager::is_success = true;
   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.activate() );
   UID ctxtId { 0U };

   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.factoryMethodActivate( ctxtId ) );
}

///<dt>Description</dt><dd>CVrtePluginRbDiagEventManagement deactivate failed for Monitor</dd>
///<dt>Expected result</dt><dd>deactivate method returns DIA_FAILED</dd>
TEST_F( CVrtePluginRbDiagEventManagement_UT, deactivate_failure_for_Monitor )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;

   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.install() );
   CRbDiagMonitorManager::is_success        = false;
   CRbDiagOperationCycleManager::is_success = true;
   CRbDiagDTCInformationManager::is_success = true;
   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.deactivate() );
   UID ctxtId { 0U };

   ASSERT_EQ( dia::DIA_FAILED, pluginObj.factoryMethodDeactivate( ctxtId ) );
}

///<dt>Description</dt><dd>CVrtePluginRbDiagEventManagement deactivate failed for OperationCycle</dd>
///<dt>Expected result</dt><dd>deactivate method returns DIA_FAILED</dd>
TEST_F( CVrtePluginRbDiagEventManagement_UT, deactivate_failure_for_OperationCycle )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;

   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.install() );
   CRbDiagMonitorManager::is_success        = true;
   CRbDiagOperationCycleManager::is_success = false;
   CRbDiagDTCInformationManager::is_success = true;
   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.deactivate() );
   UID ctxtId { 0U };

   ASSERT_EQ( dia::DIA_FAILED, pluginObj.factoryMethodDeactivate( ctxtId ) );
}

///<dt>Description</dt><dd>CVrtePluginRbDiagEventManagement deactivate failed for DTCInformation</dd>
///<dt>Expected result</dt><dd>deactivate method returns DIA_FAILED</dd>
TEST_F( CVrtePluginRbDiagEventManagement_UT, deactivate_failure_for_DTCInformation )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;

   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.install() );
   CRbDiagMonitorManager::is_success        = true;
   CRbDiagOperationCycleManager::is_success = true;
   CRbDiagDTCInformationManager::is_success = false;
   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.deactivate() );
   UID ctxtId { 0U };

   ASSERT_EQ( dia::DIA_FAILED, pluginObj.factoryMethodDeactivate( ctxtId ) );
}

///<dt>Description</dt><dd>CVrtePluginRbDiagEventManagement deinstall success</dd>
///<dt>Expected result</dt><dd>deinstall method returns DIA_SUCCESS</dd>
TEST_F( CVrtePluginRbDiagEventManagement_UT, deinstall_success )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;

   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.install() );
   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.deinstall() );
   UID ctxtId { 0U };

   ASSERT_EQ( dia::DIA_SUCCESS, pluginObj.factoryMethodDeinstall( ctxtId ) );
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
