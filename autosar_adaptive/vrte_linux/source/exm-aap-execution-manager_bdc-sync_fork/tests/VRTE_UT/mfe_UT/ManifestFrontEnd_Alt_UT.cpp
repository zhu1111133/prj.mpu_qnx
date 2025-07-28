//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//!  \file        ManifestFrontEnd_Alt_UT.cpp
//!  \brief       test for ManifestFrontEnd class
//!  \copyright   Robert Bosch GmbH 2018
//!  \author      Arnaud Riess

#include "ManifestFrontEnd_Alt_UT.hpp"
#include "TestMacros.hpp"
#include "gtest/gtest.h"
#include <sched.h>

#define private public

#include "exm_config/src/ExMConfig.hpp"
#include "mfe/Getter.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#include "mfe/DependencyVerifier.hpp"
#include "utils/Mutex.hpp"

#include "mocks/Mock_IMutex.hpp"
#include "mocks/Mock_IAppInstanceFuncGroupRegistration.hpp"

namespace exm
{
namespace testing
{

/// @class ManifestFrontEnd_Alt_UT
/// @brief Fixture for testing the ManifestFrontEnd
///
/// @page ManifestFrontEnd_Alt_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ManifestFrontEnd_Alt_UT
///      :id: TS_UT_ManifestFrontEnd_Alt
///      :status: accepted
///      :tests: SC_EXM_APW
///
///      **Test Scope**
///
///           This unit test case is to verify process request.
///
///      **Test Design**
///
///          Google test with mocked interfaces for ManifestFrontEnd class.
///          This implementation (the "alternative" one) re-uses the same instance
///          of the MFE for each test.
///
///      **Test cases**
///
///      .. doxygenpage:: ManifestFrontEnd_Alt_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class ManifestFrontEnd_Alt_UT : public ::testing::Test
{
public:
    ManifestFrontEnd_Alt_UT()
        : mfe(lock)
    {
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        MfeConfig = exm::testing::Config::EmptyInstall;
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown() {}

    Mock_IMutex lock;
    // component under test
    mfe::ManifestFrontEnd mfe;

private:
    /// @brief A wrapper function for testing the GetProcessStaticAttributes method.
    /// @param[in] testDescription An indication of the test being performed.
    /// @param[in] pName The process name.
    /// @param[in] pPath The path to the file.
    /// @param[in] appInstID The application instance ID to pass to the function.
    /// @param[in] pathBufferLen The path buffer length to pass to the function.
    /// @param[in] numArgs The number of arguments to pass to the function.
    /// @param[in] numEnvVars The number of environment variables to pass to the function.
    /// @param[in] initRC The expected return code of the instance initialisation call.
    /// @param[in] getAttRC The expected return code of the GetProcessStaticAttributes call.
    void HelperWrapperForGetProcessStaticAttributes(
        const char* const testDescription, const char* pName, const char* pPath,
        AppInstId appInstID, size_t pathBufferLen, uint8_t numArgs, uint8_t numEnvVars,
        int32_t initRC, exm::StdReturnType getAttRC);
};

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Do nothing**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, DoNothing)
{
    // Do Nothing
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for empty instance installation**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, EmptyInstall)
{
    MfeConfig = exm::testing::Config::EmptyInstall;
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for basic app install**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, BasicInstall)
{
    MfeConfig = exm::testing::Config::BasicInstall;
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for MachineFG configutaion*
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, MachineFG)
{
    MfeConfig = exm::testing::Config::MachineFG;
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // todo: check that the config is accessible with our "accessor" interfaces.
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for override instance**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_OverrideInstance)
{
    MfeConfig = exm::testing::Config::AppInstall_OverrideInstance;
    id_t insId = 0;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    insId = ins_getter.id_by_name("HelloInitInstance1");
    ASSERT_EQ(0, insId);

    insId = ins_getter.id_by_name("HelloInitInstance2");
    ASSERT_EQ(1, insId);

    insId = ins_getter.id_by_name("HelloInitInstance3");
    ASSERT_EQ(2, insId);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for duplicate instance name**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_DuplicateInstanceName)
{
    MfeConfig = exm::testing::Config::AppInstall_DuplicateInstanceName;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for default app info**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_Default_AppInfo)
{
    MfeConfig = exm::testing::Config::AppInstall_Default_AppInfo;
    utils::ApplicationInfo appInfo;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("HelloInitInstance");

    // Check the ApplicationInfo config is accessible with GetAppInfo accessor interface
    rv = mfe.GetAppInfo(static_cast<AppInstId>(insId), appInfo);
    ASSERT_EQ(rv, StdReturnType::OK);

    // appInfo.isOneShot is set to false by default
    ASSERT_EQ(appInfo.isOneShot, false);

    // appInfo.isReporting is set to true by default
    ASSERT_EQ(appInfo.isReporting, true);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for app install as one shot**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_SetOneShot)
{
    MfeConfig = exm::testing::Config::AppInstall_SetOneShot;
    utils::ApplicationInfo appInfo;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("HelloInitInstance");

    // Check the ApplicationInfo config is accessible with GetAppInfo accessor interface
    rv = mfe.GetAppInfo(static_cast<AppInstId>(insId), appInfo);
    ASSERT_EQ(rv, StdReturnType::OK);

    // appInfo.isOneShot is set to true in Earlyapp configuration
    ASSERT_EQ(appInfo.isOneShot, true);

    // appInfo.isReporting is set to true by default
    ASSERT_EQ(appInfo.isReporting, true);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for app install as non reporting**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_SetNotReporting)
{
    MfeConfig = exm::testing::Config::AppInstall_SetNotReporting;
    utils::ApplicationInfo appInfo;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("HelloInitInstance");

    // Check the ApplicationInfo config is accessible with GetAppInfo accessor interface
    rv = mfe.GetAppInfo(static_cast<AppInstId>(insId), appInfo);
    ASSERT_EQ(rv, StdReturnType::OK);

    // appInfo.isReporting is set to flase in Earlyapp configuration
    ASSERT_EQ(appInfo.isReporting, false);

    // appInfo.isOneShot is set to false by default
    ASSERT_EQ(appInfo.isOneShot, false);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for app install**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall)
{
    MfeConfig = exm::testing::Config::AppInstall;
    utils::ApplicationInfo appInfo;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("HelloInitInstance");

    // Check the ApplicationInfo config is accessible with GetAppInfo accessor interface
    rv = mfe.GetAppInfo(static_cast<AppInstId>(insId), appInfo);
    ASSERT_EQ(rv, StdReturnType::OK);

    // appInfo.isOneShot is set to true in Earlyapp configuration
    ASSERT_EQ(appInfo.isOneShot, true);

    // appInfo.isReporting is set to flase in Earlyapp configuration
    ASSERT_EQ(appInfo.isReporting, false);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for invalid instance ID**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_InvalidInsId)
{
    MfeConfig = exm::testing::Config::AppInstall;
    utils::ApplicationInfo appInfo;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // setting insId to invalid id
    id_t insId = -1;

    // Check the ApplicationInfo config is accessible with GetAppInfo accessor interface
    rv = mfe.GetAppInfo(static_cast<AppInstId>(insId), appInfo);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppInstall_SetAppRoleEarlyProcess configuration**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_SetAppRoleEarlyProcess)
{
    MfeConfig = exm::testing::Config::AppInstall_SetAppRoleEarlyProcess;
    AppInstIds appInstIds;
    mfe::InstancePriv* ins;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Check the instance set as appRole-EarlyProcess (configured as EarlyProcess in
    // configuration)
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::EarlyProcess), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(1u, appInstIds.size());

    // Fetching instance name using appId
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    ins = ins_getter.obj_by_id(static_cast<id_t>(appInstIds[0]));
    ASSERT_STREQ("pipe", ins->staticData.get_instance_name());

    appInstIds.clear();

    // Check the instances set as utils::AppRole SM
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::SM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(0u, appInstIds.size());

    appInstIds.clear();

    // Check the instances set as appRole PHM
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::PHM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(0u, appInstIds.size());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for set app role as PHM**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_SetAppRolePHM)
{
    MfeConfig = exm::testing::Config::AppInstall_SetAppRolePHM;
    AppInstIds appInstIds;
    mfe::InstancePriv* ins;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Check the instance set as appRole-PHM (configured as PHM in configuration)
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::PHM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(1u, appInstIds.size());

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    ins = ins_getter.obj_by_id(static_cast<id_t>(appInstIds[0]));
    ASSERT_STREQ("InstancePHM", ins->staticData.get_instance_name());

    appInstIds.clear();

    // Check the instances set as appRole SM
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::SM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(0u, appInstIds.size());

    appInstIds.clear();

    // Check the instances set as appRole EarlyProcess
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::EarlyProcess), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(0u, appInstIds.size());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppInstall_SetAppRoleSM configuration**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_SetAppRoleSM)
{
    MfeConfig = exm::testing::Config::AppInstall_SetAppRoleSM;
    AppInstIds appInstIds;
    mfe::InstancePriv* ins;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Check the instance set as appRole-SM (configured as SM in configuration)
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::SM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(1u, appInstIds.size());
    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    ins = ins_getter.obj_by_id(static_cast<id_t>(appInstIds[0]));
    ASSERT_STREQ("InstanceSM", ins->staticData.get_instance_name());

    appInstIds.clear();

    // Check the instances set as appRole EarlyProcess
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::EarlyProcess), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(0u, appInstIds.size());

    appInstIds.clear();

    // Check the instances set as appRole PHM
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::PHM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(0u, appInstIds.size());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppInstall_SetAppRoleECUCFG param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_SetAppRoleECUCFG)
{
    MfeConfig = exm::testing::Config::AppInstall_SetAppRoleECUCFG;
    AppInstIds appInstIds;
    mfe::InstancePriv* ins;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Check the instance set as appRole-ECUCFG - nOfCopiedElements should be one
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::EcuCfg), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(1u, appInstIds.size());

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    ins = ins_getter.obj_by_id(static_cast<id_t>(appInstIds[0]));
    ASSERT_STREQ("InstanceECUCFG", ins->staticData.get_instance_name());

    appInstIds.clear();

    // Check the instances set as appRole SM - nOfCopiedElements should be zero
    rv = mfe.GetListOfAppByRole(
        utils::AppRole(utils::AppRole::SM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(0u, appInstIds.size());

    appInstIds.clear();

    // Check the instances set as appRole PHM - nOfCopiedElements should be zero
    rv = mfe.GetListOfAppByRole(
        utils::AppRole(utils::AppRole::PHM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(0u, appInstIds.size());

    appInstIds.clear();

    // Check the instances set as appRole EarlyProcess, nOfCopiedElements should be zero
    rv = mfe.GetListOfAppByRole(
        utils::AppRole(utils::AppRole::EarlyProcess), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(0u, appInstIds.size());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppInstall_SetAppRoleIntegration param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_SetAppRoleIntegrationTest)
{
    MfeConfig = exm::testing::Config::AppInstall_SetAppRoleIntegration;
    AppInstIds appInstIds;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Check the instance set as appRole-SM (configured as SM in configuration)
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::SM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(1u, appInstIds.size());

    appInstIds.clear();

    // Check the instance set as appRole-PHM (configured as PHM in configuration)
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::PHM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(1u, appInstIds.size());

    appInstIds.clear();

    // Check the instance set as appRole-EarlyProcess (configured as EarlyProcess in
    // configuration)
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::SM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(1u, appInstIds.size());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for set app role as SM**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_GetInstanceAppRoleSMTest)
{
    MfeConfig = exm::testing::Config::AppInstall_SetAppRoleSM;
    AppInstIds appInstIds;
    mfe::InstancePriv* ins;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Check the instance set as appRole-SM (configured as SM in configuration)
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::SM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);

    ASSERT_EQ(1u, appInstIds.size());
    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    ins = ins_getter.obj_by_id(static_cast<id_t>(appInstIds[0]));

    ASSERT_STREQ("InstanceSM", ins->staticData.get_instance_name());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppInstall_SetMultipleAppRole param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, APPINSTALL_SetMultipleAppRoleTest)
{
    MfeConfig = exm::testing::Config::AppInstall_SetMultipleAppRole;
    AppInstIds appInstIds;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Check the instance set as appRole-SM (configured as SM in configuration)
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::SM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(1u, appInstIds.size());

    appInstIds.clear();

    // Check the instance set as appRole-PHM (configured as PHM in configuration)
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::PHM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(1u, appInstIds.size());

    appInstIds.clear();

    // Check the instance set as appRole-EarlyProcess (configured as EARLY_PRCOCESS in
    // configuration)
    rv = mfe.GetListOfAppByRole(utils::AppRole(utils::AppRole::EarlyProcess), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(1u, appInstIds.size());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppInstall5_SetAppRoleSM param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_05_SetAppRoleSMTest)
{
    MfeConfig = exm::testing::Config::AppInstall5_SetAppRoleSM;
    AppInstIds appInstIds;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Check the instance set as appRole-SM (configured as SM in configuration)
    rv = mfe.GetListOfAppByRole(
        utils::AppRole(utils::AppRole::SM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(5u, appInstIds.size());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppInstall_06_GetAppRoleSM_05 param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_06_GetAppRoleSM_05_Test)
{
    MfeConfig = exm::testing::Config::AppInstall_06_GetAppRoleSM_05;
    AppInstIds appInstIds;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Check the instance set as appRole-SM (configured as SM in configuration)
    rv = mfe.GetListOfAppByRole(
        utils::AppRole(utils::AppRole::SM), appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(6u, appInstIds.size());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for set timreout param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_01_SetTimeout_Test)
{
    MfeConfig = exm::testing::Config::AppInstall_01_SetTimeout;
    utils::ApplicationInfo appInfo;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("SET_TIMEOUT");

    // Check the ApplicationInfo config is accessible with GetAppInfo accessor interface
    rv = mfe.GetAppInfo(static_cast<AppInstId>(insId), appInfo);
    ASSERT_EQ(rv, StdReturnType::OK);

    // appInfo.start_timeout is set to 100 in config
    ASSERT_EQ(appInfo.start_timeout, 100U);

    // appInfo.stop_timeout is set to 200 in config
    ASSERT_EQ(appInfo.stop_timeout, 200U);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for max timeout value**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_02_SetTimeoutMAX_Test)
{
    MfeConfig = exm::testing::Config::AppInstall_02_SetTimeoutMAX;
    utils::ApplicationInfo appInfo;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("SET_TIMEOUT_MAX");

    // Check the ApplicationInfo config is accessible with GetAppInfo accessor interface
    rv = mfe.GetAppInfo(static_cast<AppInstId>(insId), appInfo);
    ASSERT_EQ(rv, StdReturnType::OK);

    // appInfo.start_timeout is set to UINT32_MAX in config
    ASSERT_EQ(appInfo.start_timeout, UINT32_MAX);

    // appInfo.stop_timeout is set to UINT32_MAX in config
    ASSERT_EQ(appInfo.stop_timeout, UINT32_MAX);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for set zero timeouts**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_03_SetTimeoutDefault_Test)
{
    MfeConfig = exm::testing::Config::AppInstall_03_SetTimeoutDefault;
    utils::ApplicationInfo appInfo;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("SET_TIMEOUT_DEFAULT");

    // Check the ApplicationInfo config is accessible with GetAppInfo accessor interface
    rv = mfe.GetAppInfo(static_cast<AppInstId>(insId), appInfo);
    ASSERT_EQ(rv, StdReturnType::OK);

    ASSERT_EQ(appInfo.start_timeout, 10000U);
    ASSERT_EQ(appInfo.stop_timeout, 10000U);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for set timeout with AppInstall_04_SetTimeoutZero param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_04_SetTimeoutZero_Test)
{
    MfeConfig = exm::testing::Config::AppInstall_04_SetTimeoutZero;
    utils::ApplicationInfo appInfo;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("SET_TIMEOUT_ZERO");

    // Check the ApplicationInfo config is accessible with GetAppInfo accessor interface
    rv = mfe.GetAppInfo(static_cast<AppInstId>(insId), appInfo);
    ASSERT_EQ(rv, StdReturnType::OK);

    // appInfo.start_timeout is set to ZERO by config
    ASSERT_EQ(appInfo.start_timeout, 0U);

    // appInfo.stop_timeout is set to ZERO by config
    ASSERT_EQ(appInfo.stop_timeout, 0U);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for set timeout with AppInstall_04_SetTimeoutEqual param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_04_SetTimeoutEqualTest)
{
    MfeConfig = exm::testing::Config::AppInstall_04_SetTimeoutEqual;
    utils::ApplicationInfo appInfo;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("SET_TIMEOUT_EQUAL");

    // Check the ApplicationInfo config is accessible with GetAppInfo accessor interface
    rv = mfe.GetAppInfo(static_cast<AppInstId>(insId), appInfo);
    ASSERT_EQ(rv, StdReturnType::OK);

    // appInfo.start_timeout is set to 100 by config
    ASSERT_EQ(appInfo.start_timeout, 100U);

    // appInfo.stop_timeout is set to 100 by config
    ASSERT_EQ(appInfo.stop_timeout, 100U);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for valid execution name**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_ValidExecutable_Test)
{
    MfeConfig = exm::testing::Config::Instance_ValidExecutable;
    utils::exeString exename;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestExe01");

    // Check the executable name is accessible with GetExecutableName accessor interface
    rv = mfe.GetExecutableName(static_cast<AppInstId>(insId), exename);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_STREQ("HelloInit", exename.AsStr());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance as a executable name**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_FolderAsExecutableName_Test)
{
    MfeConfig = exm::testing::Config::Instance_FolderAsExecutableName;
    utils::exeString exename;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("HelloInitInstance");

    // We shouldn't be able to query the executable name, as it's a folder path.
    rv = mfe.GetExecutableName(static_cast<AppInstId>(insId), exename);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for no folder in path**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_NoFoldersInPath_Test)
{
    MfeConfig = exm::testing::Config::Instance_NoFoldersInPath;
    utils::exeString exename;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("HelloInitInstance");

    // The executable name should be the original path in that case.
    rv = mfe.GetExecutableName(static_cast<AppInstId>(insId), exename);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_STREQ("no-folder-at-all", exename.AsStr());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for empty exe name**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_EmptyExeName_Test)
{
    MfeConfig = exm::testing::Config::Instance_EmptyExeName;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR); // Instance_init will throw an error for empty path
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for valid instance path**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_ValidPath_Test)
{
    MfeConfig = exm::testing::Config::Instance_ValidPath;
    utils::exeString path;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestPath01");

    // Check the Instance Path is accessible with GetExecInstancePath accessor interface
    rv = mfe.GetExecInstancePath(static_cast<AppInstId>(insId), path);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_STREQ("./HelloInit", path.AsStr());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for empty instance path**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_EmptyPath_Test)
{
    MfeConfig = exm::testing::Config::Instance_EmptyPath;
    utils::exeString path;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR); // Instance_init will throw an error for empty path

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestPath02");

    // Check the Instance Path is accessible with GetExecInstancePath accessor interface
    rv = mfe.GetExecInstancePath(static_cast<AppInstId>(insId), path);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for get current working path**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_GetCurrentWorkingDir_Nullptr)
{
    MfeConfig = exm::testing::Config::Instance_ValidPath;
    size_t appCwd_size = 200;
    utils::wdString cwd;
    cwd.TrySetStr(nullptr);

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestPathCwd");

    // Check the working directory is accessible with GetCurrentWorkingDir accessor interface
    rv = mfe.GetCurrentWorkingDir(static_cast<AppInstId>(insId), cwd, appCwd_size);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for valid instance path**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_ValidWorkingDirectory_Test)
{
    MfeConfig = exm::testing::Config::Instance_ValidPath;
    size_t appCwd_size = 200;
    utils::wdString appcwd;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestPath01");

    // Check the working directory is accessible with GetCurrentWorkingDir accessor interface
    rv = mfe.GetCurrentWorkingDir(static_cast<AppInstId>(insId), appcwd, appCwd_size);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_STREQ(".", appcwd.AsStr());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for instance subfolder with Instance_WdSubfolder_01 params**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_WorkingDirectorySubfolder01_Test)
{
    MfeConfig = exm::testing::Config::Instance_WdSubfolder_01;
    size_t appCwd_size = 200;
    utils::wdString appCwd;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestWd01");

    // Check the working directory is accessible with GetCurrentWorkingDir accessor interface
    rv = mfe.GetCurrentWorkingDir(static_cast<AppInstId>(insId), appCwd, appCwd_size);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_STREQ("subfolder", appCwd.AsStr());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for instance sub folder check**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_WorkingDirectorySubfolder02_Test)
{
    MfeConfig = exm::testing::Config::Instance_WdSubfolder_02;
    size_t appCwd_size = 200;
    utils::wdString appCwd;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestWd02");

    // Check the working directory is accessible with GetCurrentWorkingDir accessor interface
    rv = mfe.GetCurrentWorkingDir(static_cast<AppInstId>(insId), appCwd, appCwd_size);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_STREQ("/subfolder", appCwd.AsStr());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for no slash check**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_WorkingDirectoryNoSlash_Test)
{
    MfeConfig = exm::testing::Config::Instance_WdNoSlash;
    size_t appCwd_size = 200;
    utils::wdString appCwd;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK); // Instance_init will throw an error for empty path

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestWd03");

    // Check the working directory is accessible with GetCurrentWorkingDir accessor interface
    rv = mfe.GetCurrentWorkingDir(static_cast<AppInstId>(insId), appCwd, appCwd_size);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for false slash check**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_WorkingDirectoryFalseSlash_Test)
{
    MfeConfig = exm::testing::Config::Instance_WdFalseSlash;
    size_t appCwd_size = 200;
    utils::wdString appCwd;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK); // Instance_init will throw an error for empty path

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestWd04");

    // Check the working directory is accessible with GetCurrentWorkingDir accessor interface
    rv = mfe.GetCurrentWorkingDir(static_cast<AppInstId>(insId), appCwd, appCwd_size);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GInstance_WdSmallBuffer - small buffer**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_WorkingDirectoryBufferTooSmall_Test)
{
    MfeConfig = exm::testing::Config::Instance_WdSmallBuffer;
    // The size of the array is chosen to be smaller than the buffer
    size_t appCwd_size = 2;
    utils::wdString appCwd;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestWd05");

    // Check the working directory is accessible with GetCurrentWorkingDir accessor interface
    rv = mfe.GetCurrentWorkingDir(static_cast<AppInstId>(insId), appCwd, appCwd_size);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for empty instance path**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_WorkingDirectoryEmptyPath_Test)
{
    MfeConfig = exm::testing::Config::Instance_EmptyPath;
    size_t appCwd_size = 200;
    utils::wdString appCwd;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR); // Instance_init will throw an error for empty path

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestPath02");

    // Check the working directory is accessible with GetCurrentWorkingDir accessor interface
    rv = mfe.GetCurrentWorkingDir(static_cast<AppInstId>(insId), appCwd, appCwd_size);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_NoArg paramsss**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_NoArg_Test)
{
    MfeConfig = exm::testing::Config::Instance_NoArg;
    uint32_t cntElements = 0U;
    uint32_t arrsize = 0U;     // Zero argument
    char** argv = nullptr;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestArg01");

    // Check the Instance arguments is accessible with GetExecInstanceArgv accessor interface
    rv = mfe.GetExecInstanceArgv(static_cast<AppInstId>(insId), argv, arrsize, cntElements);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_ArgEmpty param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_ArgEmpty_Test)
{
    MfeConfig = exm::testing::Config::Instance_ArgEmpty;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe); // add_arg retun -r for strlen 0
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_SingleArg param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_SingleArg_Test)
{
    MfeConfig = exm::testing::Config::Instance_SingleArg;
    uint32_t cntElements = 0U;
    constexpr uint32_t arrsize = 2U; // one argument
    char** argv = nullptr;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestArg03");

    // Check the Instance arguments is accessible with GetExecInstanceArgv accessor interface
    rv = mfe.GetExecInstanceArgv(static_cast<AppInstId>(insId), argv, arrsize, cntElements);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(cntElements, arrsize);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_ArgStrMaX param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_ArgStrMaX_Test)
{
    MfeConfig = exm::testing::Config::Instance_ArgStrMaX;
    uint32_t cntElements = 0U;
    constexpr uint32_t arrsize = ldr::ARG_STR_MAX + 1U; // Max argument = 10
    char** argvec = nullptr;                                                   // First argument will be path

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestArg04");

    // Check the Instance arguments is accessible with GetExecInstanceArgv accessor interface
    rv = mfe.GetExecInstanceArgv(static_cast<AppInstId>(insId), argvec, arrsize, cntElements);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(cntElements, arrsize);
    for (uint32_t i = 1U; i < cntElements; i++)
        ASSERT_STREQ(argvec[i], "somearg");
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_ArgStrMaX_Plus1 param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_ArgStrMaX_Plus1_Test)
{
    MfeConfig = exm::testing::Config::Instance_ArgStrMaX_Plus1;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GInstance_ArgStrMaX_Minus1 param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_ArgStrMaX_Minus1_Test)
{
    MfeConfig = exm::testing::Config::Instance_ArgStrMaX_Minus1;
    uint32_t cntElements = 0U;
    constexpr uint32_t arrsize = ldr::ARG_STR_MAX ; // ARG_STR_MAX = 10
    char** argv = nullptr;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestArg06");

    // Check the Instance arguments is accessible with GetExecInstanceArgv accessor interface
    rv = mfe.GetExecInstanceArgv(static_cast<AppInstId>(insId), argv, arrsize, cntElements);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(cntElements, arrsize);
    for (uint32_t i = 1U; i < cntElements; i++)
        ASSERT_STREQ(argv[i], "somearg");
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for number of instance env**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_NoEnv_Test)
{
    MfeConfig = exm::testing::Config::Instance_NoEnv;
    uint32_t cntElements = 0U;
    constexpr uint32_t arrsize = 0U; // Maximum number of env for an instance
    char** envpBuffer = nullptr;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestEnv01");

    // Check the Instance environment variables is accessible with GetExecInstanceEnvp accessor
    // interface
    rv = mfe.GetExecInstanceEnvp(static_cast<AppInstId>(insId), envpBuffer, arrsize, cntElements);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(cntElements, arrsize);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_EnvStrMaX param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_EnvStrMaX_Test)
{
    MfeConfig = exm::testing::Config::Instance_EnvStrMaX;
    uint32_t cntElements = 0U;
    constexpr uint32_t arrsize = ldr::ENV_STR_MAX;
    char** envpbuffer = nullptr;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestEnv02");

    // Check the Instance environment variables is accessible with GetExecInstanceEnvp accessor
    // interface
    rv = mfe.GetExecInstanceEnvp(static_cast<AppInstId>(insId), envpbuffer, arrsize, cntElements);
    ASSERT_EQ(rv, StdReturnType::OK);

    ASSERT_EQ(cntElements, arrsize);
    for (uint32_t i = 1U; i < cntElements; i++) //First env variable is not considered here as it will always a process identifier
    {
        ASSERT_STREQ(envpbuffer[i], "someenv");
    }
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_EnvStrMaX_Plus1 param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_EnvStrMaX_Plus1_Test)
{
    MfeConfig = exm::testing::Config::Instance_EnvStrMaX_Plus1;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_EnvStrMaX_Minus1 param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_EnvStrMaX_Minus1_Test)
{
    MfeConfig = exm::testing::Config::Instance_EnvStrMaX_Minus1;
    uint32_t cntElements = 0U;
    constexpr uint32_t arrsize = ldr::ENV_STR_MAX + 1U; //+1 added due to process Identifier
    char** envpbuffer = nullptr;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("TestEnv04");

    // Check the Instance environment variables is accessible with GetExecInstanceEnvp accessor
    // interface
    rv = mfe.GetExecInstanceEnvp(static_cast<AppInstId>(insId), envpbuffer, arrsize, cntElements);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(cntElements, arrsize - 1);
    for (uint32_t i = 1U; i < cntElements; i++) //First env variable is not considered here as it will always a process identifier
    {
        ASSERT_STREQ(envpbuffer[i], "someenv");
    }
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for one CPU mask**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_CPUMASK_ONE_Test)
{
    MfeConfig = exm::testing::Config::Instance_CPUMASK_ONE;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("CPUMASK_ONE");

    // Check the cpumask is accessible with GetExecInstanceAttr accessor interface
    rv = mfe.GetExecInstanceAttr(static_cast<AppInstId>(insId), info);
    ASSERT_EQ(rv, StdReturnType::OK);
    const uint32_t cpumask = info.get_cpumask();
    ASSERT_EQ(cpumask, 1u);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Gxero CPU Mask**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_CPUMASK_ZERO_Test)
{
    MfeConfig = exm::testing::Config::Instance_CPUMASK_ZERO;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_NE(rv, StdReturnType::OK);
    // Zero is not a valid CPU Mask.
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_SchedParam_RR_MAX params**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_SchedParam_RR_MIN_Test)
{
    MfeConfig = exm::testing::Config::Instance_SchedParam_RR_MIN;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("RRMIN");

    // Check the sched_param is accessible with GetExecInstanceAttr accessor interface
    rv = mfe.GetExecInstanceAttr(static_cast<AppInstId>(insId), info);
    ASSERT_EQ(rv, StdReturnType::OK);

    utils::SchedulingParameters schedulingParameters;
    info.get_SchedulingParameters(schedulingParameters);
    ASSERT_NE(schedulingParameters.IsSchedulingConfigured(), false);
    const sched_param* param = schedulingParameters.Get_SchedulingPriority();

    ASSERT_EQ(param->sched_priority, sched_get_priority_min(SCHED_RR));
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_SchedParam_RR_MAX param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_SchedParam_RR_MAX_Test)
{
    MfeConfig = exm::testing::Config::Instance_SchedParam_RR_MAX;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("RRMAX");

    // Check the sched_param is accessible with GetExecInstanceAttr accessor interface
    rv = mfe.GetExecInstanceAttr(static_cast<AppInstId>(insId), info);
    ASSERT_EQ(rv, StdReturnType::OK);

    utils::SchedulingParameters schedulingParameters;
    info.get_SchedulingParameters(schedulingParameters);
    ASSERT_NE(schedulingParameters.IsSchedulingConfigured(), false);
    const sched_param* param = schedulingParameters.Get_SchedulingPriority();

    ASSERT_EQ(param->sched_priority, sched_get_priority_max(SCHED_RR));
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_SchedParam_RR_MAX_MINUS1 param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_SchedParam_RR_MAX_MINUS1_Test)
{
    MfeConfig = exm::testing::Config::Instance_SchedParam_RR_MAX_MINUS1;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("RRMAX_MINUS1");

    // Check the sched_param is accessible with GetExecInstanceAttr accessor interface
    rv = mfe.GetExecInstanceAttr(static_cast<AppInstId>(insId), info);
    ASSERT_EQ(rv, StdReturnType::OK);

    utils::SchedulingParameters schedulingParameters;
    info.get_SchedulingParameters(schedulingParameters);
    ASSERT_NE(schedulingParameters.IsSchedulingConfigured(), false);
    const sched_param* param = schedulingParameters.Get_SchedulingPriority();

    ASSERT_EQ(param->sched_priority, sched_get_priority_max(SCHED_RR) - 1);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_SchedParam_RR_MAX_PLUS1 param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_SchedParam_RR_MAX_PLUS1_Test)
{
    MfeConfig = exm::testing::Config::Instance_SchedParam_RR_MAX_PLUS1;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_SchedParam_FIFO_MIN param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_SchedParam_FIFO_MIN_Test)
{
    MfeConfig = exm::testing::Config::Instance_SchedParam_FIFO_MIN;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("FIFOMIN");

    // Check the sched_param is accessible with GetExecInstanceAttr accessor interface
    rv = mfe.GetExecInstanceAttr(static_cast<AppInstId>(insId), info);
    ASSERT_EQ(rv, StdReturnType::OK);

    utils::SchedulingParameters schedulingParameters;
    info.get_SchedulingParameters(schedulingParameters);
    ASSERT_NE(schedulingParameters.IsSchedulingConfigured(), false);
    const sched_param* param = schedulingParameters.Get_SchedulingPriority();

    ASSERT_EQ(param->sched_priority, sched_get_priority_min(SCHED_FIFO));
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_SchedParam_FIFO_MAX param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_SchedParam_FIFO_MAX_Test)
{
    MfeConfig = exm::testing::Config::Instance_SchedParam_FIFO_MAX;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("FIFOMAX");

    // Check the sched_param is accessible with GetExecInstanceAttr accessor interface
    rv = mfe.GetExecInstanceAttr(static_cast<AppInstId>(insId), info);
    ASSERT_EQ(rv, StdReturnType::OK);

    utils::SchedulingParameters schedulingParameters;
    info.get_SchedulingParameters(schedulingParameters);
    ASSERT_NE(schedulingParameters.IsSchedulingConfigured(), false);
    const sched_param* param = schedulingParameters.Get_SchedulingPriority();

    ASSERT_EQ(param->sched_priority, sched_get_priority_max(SCHED_FIFO));
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_SchedParam_FIFO_MAX_MINUS1 param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_SchedParam_FIFO_MAX_MINUS1_Test)
{
    MfeConfig = exm::testing::Config::Instance_SchedParam_FIFO_MAX_MINUS1;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("FIFOMAX_MINUS1");

    // Check the sched_param is accessible with GetExecInstanceAttr accessor interface
    rv = mfe.GetExecInstanceAttr(static_cast<AppInstId>(insId), info);
    ASSERT_EQ(rv, StdReturnType::OK);

    utils::SchedulingParameters schedulingParameters;
    info.get_SchedulingParameters(schedulingParameters);
    ASSERT_NE(schedulingParameters.IsSchedulingConfigured(), false);
    const sched_param* param = schedulingParameters.Get_SchedulingPriority();

    // if MAX+1 is given, its an error
    ASSERT_EQ(param->sched_priority, sched_get_priority_max(SCHED_FIFO) - 1);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_SchedParam_FIFO_MAX_PLUS1 param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_SchedParam_FIFO_MAX_PLUS1_Test)
{
    MfeConfig = exm::testing::Config::Instance_SchedParam_FIFO_MAX_PLUS1;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_SchedParam_OTHER_MIN**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_SchedParam_OTHER_MIN_Test)
{
    MfeConfig = exm::testing::Config::Instance_SchedParam_OTHER_MIN;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("OTHERMIN");

    // Check the sched_param is accessible with GetExecInstanceAttr accessor interface
    rv = mfe.GetExecInstanceAttr(static_cast<AppInstId>(insId), info);
    ASSERT_EQ(rv, StdReturnType::OK);

    utils::SchedulingParameters schedulingParameters;
    info.get_SchedulingParameters(schedulingParameters);
    ASSERT_NE(schedulingParameters.IsSchedulingConfigured(), false);
    const sched_param* param = schedulingParameters.Get_SchedulingPriority();

    ASSERT_EQ(param->sched_priority, sched_get_priority_min(SCHED_OTHER));
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_SchedParam_OTHER_MAX**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_SchedParam_OTHER_MAX_Test)
{
    MfeConfig = exm::testing::Config::Instance_SchedParam_OTHER_MAX;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("OTHERMAX");

    // Check the sched_param is accessible with GetExecInstanceAttr accessor interface
    rv = mfe.GetExecInstanceAttr(static_cast<AppInstId>(insId), info);
    ASSERT_EQ(rv, StdReturnType::OK);

    utils::SchedulingParameters schedulingParameters;
    info.get_SchedulingParameters(schedulingParameters);
    ASSERT_NE(schedulingParameters.IsSchedulingConfigured(), false);
    const sched_param* param = schedulingParameters.Get_SchedulingPriority();

    ASSERT_EQ(param->sched_priority, sched_get_priority_max(SCHED_OTHER));
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance_SchedParam_OTHER_MAX_MINUS1**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_SchedParam_OTHER_MAX_MINUS1_Test)
{
    MfeConfig = exm::testing::Config::Instance_SchedParam_OTHER_MAX_MINUS1;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);

#ifdef __linux__
    ASSERT_EQ(rv, StdReturnType::OK);
#else
#ifdef __QNX__
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("OTHERMAX_MINUS1");

    // Check the sched_param is accessible with GetExecInstanceAttr accessor interface
    rv = mfe.GetExecInstanceAttr(static_cast<AppInstId>(insId), info);
    ASSERT_EQ(rv, StdReturnType::OK);

    utils::SchedulingParameters schedulingParameters;
    info.get_SchedulingParameters(schedulingParameters);
    ASSERT_NE(schedulingParameters.IsSchedulingConfigured(), false);
    const sched_param* param = schedulingParameters.Get_SchedulingPriority();

    ASSERT_EQ(param->sched_priority, sched_get_priority_max(SCHED_OTHER) - 1);
#endif // QNX
#endif // linux
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Instance SchedParam OTHER_MAX_PLUS1**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_SchedParam_OTHER_MAX_PLUS1_Test)
{
    MfeConfig = exm::testing::Config::Instance_SchedParam_OTHER_MAX_PLUS1;
    utils::ExecInstanceAttr info;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for UID and GID check**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, Instance_UIdGIdCheck)
{
    MfeConfig = exm::testing::Config::AppInstall_SetOneShot;
    utils::ApplicationInfo appInfo;
    mfe::InstancePriv* ins;
    utils::ExecInstanceAttr info;

    ASSERT_EQ(info.get_uid(), 0);
    ASSERT_EQ(info.get_gid(), 0);

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Fetching the insId using instance name
    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t insId = ins_getter.id_by_name("HelloInitInstance");

    ins = ins_getter.obj_by_id(insId);

    // Check the ApplicationInfo config is accessible with GetAppInfo accessor interface
    rv = mfe.GetAppInfo(static_cast<AppInstId>(insId), appInfo);
    ASSERT_EQ(rv, StdReturnType::OK);

    ins->staticData.setCredentials(11, 22);

    // appInfo.isOneShot is set to true in Earlyapp configuration
    ASSERT_EQ(appInfo.isOneShot, true);

    // appInfo.isReporting is set to true by default
    ASSERT_EQ(appInfo.isReporting, true);

    // Check the cpumask is accessible with GetExecInstanceAttr accessor interface
    rv = mfe.GetExecInstanceAttr(static_cast<AppInstId>(insId), info);
    ASSERT_EQ(rv, StdReturnType::OK);

    ASSERT_EQ(info.get_uid(), 11);
    ASSERT_EQ(info.get_gid(), 22);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for invalid param dependency**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_SimpleDependencies_InvalidParam)
{
    MfeConfig = exm::testing::Config::AppInstall_SimpleDependencies;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Invalid param
    {
        // Fetching the insId using instance name
        mfe::InstanceGetter& ins_getter = mfe.inst_getter();
        id_t IdA = ins_getter.id_by_name("appA");
        id_t IdB = ins_getter.id_by_name("appB");
        ASSERT_NE(IdA, ldr::INVALID_ID);
        ASSERT_NE(IdB, ldr::INVALID_ID);

        DependenciesWithAppId dependencies;
        ResolversWithAppId resolvers;

        {
            rv = mfe.GetAppDependencies(AppInstId::INVALID, dependencies);
            ASSERT_NE(rv, StdReturnType::OK);
        }

        dependencies.clear();
        resolvers.clear();

        {
            rv = mfe.GetAppResolvers(AppInstId::INVALID, resolvers);
            ASSERT_NE(rv, StdReturnType::OK);
        }
    }
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for A need B running dependency**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_SimpleDependencies_AneedsBRunning)
{
    MfeConfig = exm::testing::Config::AppInstall_SimpleDependencies;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Test1
    {
        // Fetching the insId using instance name
        mfe::InstanceGetter& ins_getter = mfe.inst_getter();
        id_t IdA = ins_getter.id_by_name("appA");
        id_t IdB = ins_getter.id_by_name("appB");
        ASSERT_NE(IdA, ldr::INVALID_ID);
        ASSERT_NE(IdB, ldr::INVALID_ID);

        DependenciesWithAppId dependencies;
        ResolversWithAppId resolvers;

        {
            rv = mfe.GetAppDependencies(static_cast<AppInstId>(IdA), dependencies);
            ASSERT_EQ(rv, StdReturnType::OK);
            ASSERT_EQ(dependencies.size(), 1u);
            ASSERT_EQ(dependencies[0].app, static_cast<AppInstId>(IdB));
            ASSERT_EQ(dependencies[0].type, utils::DependencyType::RUNNING);

            rv = mfe.GetAppResolvers(static_cast<AppInstId>(IdA), resolvers);
            ASSERT_EQ(rv, StdReturnType::OK);
            ASSERT_EQ(resolvers.size(), 0u);
        }

        dependencies.clear();
        resolvers.clear();

        {
            rv = mfe.GetAppDependencies(static_cast<AppInstId>(IdB), dependencies);
            ASSERT_EQ(rv, StdReturnType::OK);
            ASSERT_EQ(dependencies.size(), 0u);

            rv = mfe.GetAppResolvers(static_cast<AppInstId>(IdB), resolvers);
            ASSERT_EQ(rv, StdReturnType::OK);
            ASSERT_EQ(resolvers.size(), 1u);
            ASSERT_EQ(resolvers[0].app, static_cast<AppInstId>(IdA));
            ASSERT_EQ(resolvers[0].type, utils::DependencyType::RUNNING);
        }
    }
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Process C to D terminated dependency**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_SimpleDependencies_CneedsDTerminated)
{
    MfeConfig = exm::testing::Config::AppInstall_SimpleDependencies;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Test2
    {
        // Fetching the insId using instance name
        mfe::InstanceGetter& ins_getter = mfe.inst_getter();
        id_t IdC = ins_getter.id_by_name("appC");
        id_t IdD = ins_getter.id_by_name("appD");
        ASSERT_NE(IdC, ldr::INVALID_ID);
        ASSERT_NE(IdD, ldr::INVALID_ID);

        DependenciesWithAppId dependencies;
        ResolversWithAppId resolvers;

        {
            rv = mfe.GetAppDependencies(static_cast<AppInstId>(IdC), dependencies);
            ASSERT_EQ(rv, StdReturnType::OK);
            ASSERT_EQ(dependencies.size(), 1u);
            ASSERT_EQ(dependencies[0].app, static_cast<AppInstId>(IdD));
            ASSERT_EQ(dependencies[0].type, utils::DependencyType::TERMINATED);

            rv = mfe.GetAppResolvers(static_cast<AppInstId>(IdC), resolvers);
            ASSERT_EQ(rv, StdReturnType::OK);
            ASSERT_EQ(resolvers.size(), 0u);
        }

        dependencies.clear();
        resolvers.clear();

        {
            rv = mfe.GetAppDependencies(static_cast<AppInstId>(IdD), dependencies);
            ASSERT_EQ(rv, StdReturnType::OK);
            ASSERT_EQ(dependencies.size(), 0u);

            rv = mfe.GetAppResolvers(static_cast<AppInstId>(IdD), resolvers);
            ASSERT_EQ(rv, StdReturnType::OK);
            ASSERT_EQ(resolvers.size(), 1u);
            ASSERT_EQ(resolvers[0].app, static_cast<AppInstId>(IdC));
            ASSERT_EQ(resolvers[0].type, utils::DependencyType::TERMINATED);
        }
    }
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for wrong termination**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_SimpleDependencies_EneedsFTerminatedWrong)
{
    MfeConfig = exm::testing::Config::AppInstall_SimpleDependencies;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Test3
    {
        // Fetching the insId using instance name
        mfe::InstanceGetter& ins_getter = mfe.inst_getter();
        id_t IdE = ins_getter.id_by_name("appE");
        id_t IdF = ins_getter.id_by_name("appF");
        ASSERT_NE(IdE, ldr::INVALID_ID);
        ASSERT_NE(IdF, ldr::INVALID_ID);

        DependenciesWithAppId dependencies;
        ResolversWithAppId resolvers;

        {
            rv = mfe.GetAppDependencies(static_cast<AppInstId>(IdE), dependencies);
            ASSERT_EQ(rv, StdReturnType::OK);
            ASSERT_EQ(dependencies.size(), 0u);

            rv = mfe.GetAppResolvers(static_cast<AppInstId>(IdE), resolvers);
            ASSERT_EQ(rv, StdReturnType::OK);
            ASSERT_EQ(resolvers.size(), 0u);
        }

        dependencies.clear();
        resolvers.clear();

        {
            rv = mfe.GetAppDependencies(static_cast<AppInstId>(IdF), dependencies);
            ASSERT_EQ(rv, StdReturnType::OK);
            ASSERT_EQ(dependencies.size(), 0u);

            rv = mfe.GetAppResolvers(static_cast<AppInstId>(IdF), resolvers);
            ASSERT_EQ(rv, StdReturnType::OK);
            ASSERT_EQ(resolvers.size(), 0u);
        }
    }
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for MFE dependency boundary**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, AppInstall_MFEdependenciesBoundary)
{
    MfeConfig = exm::testing::Config::AppInstall_MFEdependenciesBoundary;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    mfe::InstanceGetter& ins_getter = mfe.inst_getter();
    id_t IdA = ins_getter.id_by_name("appA");
    ASSERT_NE(IdA, ldr::INVALID_ID);

    DependenciesWithAppId dependencies;
    ResolversWithAppId resolvers;

    {
        rv = mfe.GetAppDependencies(
            static_cast<AppInstId>(IdA), dependencies);
        ASSERT_EQ(rv, StdReturnType::OK);
        ASSERT_EQ(dependencies.size(), mfe::DEPENDENCY_MAX);
        for (uint32_t i = 0U; i < dependencies.size(); i++)
        {
            ASSERT_NE(dependencies[i].app, AppInstId::INVALID);
            ASSERT_EQ(dependencies[i].type, utils::DependencyType::TERMINATED);
        }

        rv = mfe.GetAppResolvers(
            static_cast<AppInstId>(IdA), resolvers);
        ASSERT_EQ(rv, StdReturnType::OK);
        ASSERT_EQ(resolvers.size(), mfe::RESOLVER_MAX);
        for (uint32_t i = 0U; i < resolvers.size(); i++)
        {
            ASSERT_NE(resolvers[i].app, AppInstId::INVALID);
            ASSERT_EQ(resolvers[i].type, utils::DependencyType::RUNNING);
        }
    }
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for get full list of process**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, GetFullListOfProcesses)
{
    MfeConfig = exm::testing::Config::AppInstall_GetFullListOfProcesses;
    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Get full list.
    AppInstIds appInstIds;
    rv = mfe.GetFullListOfApps(appInstIds);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(appInstIds.size(), mfe::MAX_INSTANCES - 1);
    for (uint32_t i = 0U; i < appInstIds.size(); i++)
    {
        ASSERT_EQ(static_cast<int32_t>(appInstIds[i]), static_cast<int32_t>(i));
    }
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for setting QNX types**
///
/// @endverbatim
/// @}
/// test for setting QNX types
TEST_F(ManifestFrontEnd_Alt_UT, SetQNXType)
{
    utils::ExecInstanceAttr attr;
    StdReturnType retVal;
    // check the type without setting it
    const char* type = attr.get_qnx_secpol_type_name().AsStr();
    ASSERT_STREQ(type, "");

    // try to set a nullptr
    retVal = attr.set_qnx_secpol_type(nullptr);
    ASSERT_NE(retVal, StdReturnType::OK);
    type = attr.get_qnx_secpol_type_name().AsStr();
    ASSERT_STREQ(type, "");

    // try to set an empty string
    retVal = attr.set_qnx_secpol_type("");
    ASSERT_NE(retVal, StdReturnType::OK);
    type = attr.get_qnx_secpol_type_name().AsStr();
    ASSERT_STREQ(type, "");

    // finally a set a valid value
    retVal = attr.set_qnx_secpol_type("superuser");
    ASSERT_EQ(retVal, StdReturnType::OK);
    type = attr.get_qnx_secpol_type_name().AsStr();
    ASSERT_STREQ(type, "superuser");
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetAppInstanceByName - passes**
///
/// @endverbatim
/// @}
/// test for GetAppInstanceByName - passes
TEST_F(ManifestFrontEnd_Alt_UT, GetAppInstanceByName_OK)
{
    MfeConfig = exm::testing::Config::AppInstall_Default_AppInfo;
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    ASSERT_NE(mfe.GetAppInstanceByName("HelloInitInstance"), nullptr);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetAppInstanceByName - fails**
///
/// @endverbatim
/// @}
/// test for GetAppInstanceByName - fails
TEST_F(ManifestFrontEnd_Alt_UT, GetAppInstanceByName_FAILS)
{
    MfeConfig = exm::testing::Config::EmptyInstall;
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    ASSERT_EQ(mfe.GetAppInstanceByName("HelloInitInstance"), nullptr);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetProcessName - fails due to AppInstId**
///
/// @endverbatim
/// @}
/// test for GetProcessName - fails due to AppInstId
TEST_F(ManifestFrontEnd_Alt_UT, GetProcessName_FailsOnAppInstId)
{
    char* processName = const_cast<char*>("");
    ASSERT_EQ(mfe.GetProcessName(AppInstId::INVALID, &processName), StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetProcessName - fails due to process name**
///
/// @endverbatim
/// @}
/// test for GetProcessName - fails due to process name
TEST_F(ManifestFrontEnd_Alt_UT, GetProcessName_FailsOnprocessName)
{
    ASSERT_EQ(mfe.GetProcessName(AppInstId::FIRST_VALID_ID, nullptr), StdReturnType::INVALID_ARGUMENTS);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetProcessName - fails due to instance_getter**
///
/// @endverbatim
/// @}
/// test for GetProcessName - fails due to instance_getter
TEST_F(ManifestFrontEnd_Alt_UT, GetProcessName_FailsOninstancegetter)
{
    char* processName = const_cast<char*>("");
    ASSERT_EQ(mfe.GetProcessName(static_cast<AppInstId>(mfe::MAX_INSTANCES), &processName), StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetProcessName - fails due to empty path**
///
/// @endverbatim
/// @}
/// test for GetProcessName - fails due to empty path
TEST_F(ManifestFrontEnd_Alt_UT, GetProcessName_FailsEmptyPath)
{
    char* processName = const_cast<char*>("");
    ASSERT_EQ(mfe.GetProcessName(AppInstId::FIRST_VALID_ID, &processName), StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetProcessName - passes**
///
/// @endverbatim
/// @}
/// test for GetProcessName - passes
TEST_F(ManifestFrontEnd_Alt_UT, GetProcessName_Passes)
{
    MfeConfig = exm::testing::Config::AppInstall_Default_AppInfo;
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    char* processName = const_cast<char*>("");
    ASSERT_EQ(mfe.GetProcessName(AppInstId::FIRST_VALID_ID, &processName), StdReturnType::OK);
    ASSERT_STREQ(processName, "HelloInitInstance");
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetListOfFuncGroupIds**
///
/// @endverbatim
/// @}
/// test for GetListOfFuncGroupIds
TEST_F(ManifestFrontEnd_Alt_UT, GetListOfFuncGroupIds)
{
    FuncGroupId* const funcGroupIdList = nullptr;
    uint32_t funcGroupIdListSize = 10;
    const uint32_t funcGroupIdListMaxSize = 10;
    ASSERT_EQ(mfe.GetListOfFuncGroupIds(funcGroupIdList, &funcGroupIdListSize, funcGroupIdListMaxSize), StdReturnType::INVALID_ARGUMENTS);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetListOfAppInstanceIDs**
///
/// @endverbatim
/// @}
/// test for GetListOfAppInstanceIDs
TEST_F(ManifestFrontEnd_Alt_UT, GetListOfAppInstanceIDs)
{
    FuncGroupId id = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGroupStateId = FuncGroupStateId::FIRST_VALID_ID;
    AppInstId appInstIdList = AppInstId::FIRST_VALID_ID;
    uint32_t appInstIdListMaxSize = 10;
    ASSERT_NE(mfe.GetListOfAppInstanceIDs(id, funcGroupStateId, &appInstIdList, nullptr, appInstIdListMaxSize), StdReturnType::OK);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetListOfFuncGroupIdsByAppId - passes**
///
/// @endverbatim
/// @}
/// test for GetListOfFuncGroupIdsByAppId - passes
TEST_F(ManifestFrontEnd_Alt_UT, GetListOfFuncGroupIdsByAppId_Passes)
{
    FuncGroupIds funcGroupIds;
    AppInstId id = AppInstId::FIRST_VALID_ID;

    ASSERT_EQ(mfe.GetListOfFuncGroupIdsByAppId(id, funcGroupIds), StdReturnType::OK);
    ASSERT_EQ(funcGroupIds.size(), 1U);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetListOfFuncGroupIdsByAppId - fails because funcgroupid vector has not enough capacity**
///
/// @endverbatim
/// @}
/// test for GetListOfFuncGroupIdsByAppId - fails because funcgroupid vector has not enough capacity
TEST_F(ManifestFrontEnd_Alt_UT, GetListOfFuncGroupIdsByAppId_FailsDuefuncGroupIdCapacity)
{
    FuncGroupIds funcGroupIds;
    AppInstId id = AppInstId::FIRST_VALID_ID;

    for (uint32_t i = 0; i < funcGroupIds.capacity(); i++)
    {
        ASSERT_OK(funcGroupIds.try_push_back(static_cast<FuncGroupId>(i)));
    }
    ASSERT_ERR(mfe.GetListOfFuncGroupIdsByAppId(id, funcGroupIds));
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetListOfFuncGroupIdsByAppId - fails due to AppInstId**
///
/// @endverbatim
/// @}
/// test for GetListOfFuncGroupIdsByAppId - fails due to AppInstId
TEST_F(ManifestFrontEnd_Alt_UT, GetListOfFuncGroupIdsByAppId_FailsDueAppInstId)
{
    AppInstId id = AppInstId::INVALID;
    FuncGroupIds funcGroupIds;
    ASSERT_EQ(mfe.GetListOfFuncGroupIdsByAppId(id, funcGroupIds), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(funcGroupIds.size(), 0U);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetAppCurrentStartupConfigurationName - fails to get current startup configuration name for invalid app id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, GetAppCurrentStartupConfigurationName_FailsInvalidAppId){
    cfgldr::IConfigLoaderDriver::ShortName configurationName;
    ASSERT_NE(mfe.GetAppCurrentStartupConfigurationName(AppInstId::INVALID, configurationName), StdReturnType::OK);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetFuncGroupId fails due to nullptr on functionGroup**
///
/// @endverbatim
/// @}
/// test for GetFuncGroupId fails due to nullptr on functionGroup
TEST_F(ManifestFrontEnd_Alt_UT, GetFuncGroupId)
{
    ASSERT_EQ(mfe.GetFuncGroupId(nullptr), FuncGroupId::INVALID);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for FuncGroupState_GetOrCreate fails due to nullptr on FuncGroupId and invalid FuncGroupId**
///
/// @endverbatim
/// @}
/// test for FuncGroupState_GetOrCreate fails due to nullptr on FuncGroupId and invalid FuncGroupId
TEST_F(ManifestFrontEnd_Alt_UT, FuncGroupState_GetOrCreate)
{
    ASSERT_EQ(mfe.FuncGroupState_GetOrCreate(nullptr, FuncGroupId::INVALID), FuncGroupStateId::INVALID);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetFuncGroupState fails due to invalid FuncGroupId**
///
/// @endverbatim
/// @}
/// test for GetFuncGroupState fails due to invalid FuncGroupId
fga::FuncGroupStateName fgStateName;
TEST_F(ManifestFrontEnd_Alt_UT, GetFuncGroupState)
{
    ASSERT_EQ(mfe.GetFuncGroupState(FuncGroupId::INVALID, FuncGroupStateId::INVALID, fgStateName), StdReturnType::INVALID_ARGUMENTS);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetFuncGroupStateId fails due to invalid FuncGroupId and nullptr on funcGroupState**
///
/// @endverbatim
/// @}
/// test for GetFuncGroupStateId fails due to invalid FuncGroupId and nullptr on funcGroupState
TEST_F(ManifestFrontEnd_Alt_UT, GetFuncGroupStateId)
{
    ASSERT_EQ(mfe.GetFuncGroupStateId(FuncGroupId::INVALID, nullptr), FuncGroupStateId::INVALID);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: est for GetListOfFuncGroupStateIds invalid params**
///
/// @endverbatim
/// @}
/// Test for GetListOfFuncGroupStateIds invalid params
TEST_F(ManifestFrontEnd_Alt_UT, GetListOfFuncGroupStateIds)
{
    ASSERT_EQ(mfe.GetListOfFuncGroupStateIds(FuncGroupId::INVALID, nullptr, 0,0), StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for resource group get or create**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, ResourceGroup_GetOrCreate)
{
    ResourceGroupId rgId = ResourceGroupId::INVALID;
    rgId = mfe.ResourceGroup_GetOrCreate("Test Resource Group");

    ASSERT_NE(rgId, ResourceGroupId::INVALID);
    ASSERT_EQ(mfe.ResourceGroup_SetBudget(rgId, 10, 100), StdReturnType::OK);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for get number of resource groups**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, GetNumberOfResourceGroups)
{
    ResourceGroupId rgId = ResourceGroupId::INVALID;
    rgId = mfe.ResourceGroup_GetOrCreate("Test Resource Group");

    ASSERT_NE(rgId, ResourceGroupId::INVALID);
    ASSERT_EQ(mfe.ResourceGroup_SetBudget(rgId, 10, 100), StdReturnType::OK);
    // 1 for default MachineResourceGroup
    ASSERT_EQ(mfe.GetNumberOfResourceGroups(), 2);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Get Machine Resource Group Information**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, GetMachineResourceGroupInfo)
{
    uint32_t MachineResourceGroup_index = 0;
    // 1 for default MachineResourceGroup
    ASSERT_EQ(mfe.GetNumberOfResourceGroups(), 1);

    utils::ResourceGroup rgroup;
    ASSERT_EQ(mfe.GetResourceGroup(MachineResourceGroup_index, rgroup), StdReturnType::OK);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Get and Set Window Size**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, ResourceGroup_SetandGetWindowsize)
{
    ASSERT_EQ(mfe.ResourceGroup_SetWindowSize(100), StdReturnType::OK);
    ASSERT_EQ(mfe.GetWindowSize(), 100);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetAppInstanceById - passes**
///
/// @endverbatim
/// @}
/// test for GetAppInstanceById - passes
TEST_F(ManifestFrontEnd_Alt_UT, GetAppInstanceById_OK)
{
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    ASSERT_NE(mfe.GetAppInstanceById(03), nullptr);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetAppInstanceById - fails when id is invalid**
///
/// @endverbatim
/// @}
/// test for GetAppInstanceById - fails when id is invalid
TEST_F(ManifestFrontEnd_Alt_UT, GetAppInstanceById_INVALID_ID)
{
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    ASSERT_EQ(mfe.GetAppInstanceById(ldr::INVALID_ID), nullptr);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetAppInstanceById - fails when id is greater then MAX_INSTANCES**
///
/// @endverbatim
/// @}
/// test for GetAppInstanceById - fails when id is greater then MAX_INSTANCES
TEST_F(ManifestFrontEnd_Alt_UT, GetAppInstanceById_FAILS)
{
    ldr::ExMConfig myloader;
    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);

    ASSERT_EQ(mfe.GetAppInstanceById(mfe::MAX_INSTANCES + 1), nullptr);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test DependencyVerifier for an instance in the uninstalled state**
///
/// @endverbatim
/// @}
/// test DependencyVerifier for an instance in the uninstalled state
TEST_F(ManifestFrontEnd_Alt_UT, ConfigureUninstalledProcessDependencies)
{
    exm::mfe::DependencyVerifier verifier(mfe);

    ldr::InstanceIf* instanceIf = mfe.getNewInstance();
    ASSERT_NE(instanceIf, nullptr);
    instanceIf->init("A", "A");
    ldr::id_t id = mfe.getDb().instance_getter.id_by_name("A");
    ldr::Instance* instance = &mfe.getDb().instance_getter.obj_by_id(id)->staticData;
    ASSERT_NE(instance, nullptr);

    ldr::InstanceIf* other = mfe.getNewInstance("B", "B");
    ASSERT_NE(other, nullptr);

    ASSERT_EQ(instance->add_dependency(other, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(mfe.registerInstance(instance), 0);

    ASSERT_EQ(verifier.Verify(), exm::StdReturnType::FATAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Linear process dependency configuration**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, ConfigureLinearProcessDependencies)
{
    exm::mfe::DependencyVerifier verifier(mfe);

    // We model the following dependency graph.
    //
    // A -> B -> C -> D -> E

    ldr::InstanceIf* A = mfe.getNewInstance("A", "A");
    ASSERT_NE(A, nullptr);

    ldr::InstanceIf* B = mfe.getNewInstance("B", "B");
    ASSERT_NE(B, nullptr);

    ldr::InstanceIf* C = mfe.getNewInstance("C", "C");
    ASSERT_NE(C, nullptr);

    ldr::InstanceIf* D = mfe.getNewInstance("D", "D");
    ASSERT_NE(D, nullptr);

    ldr::InstanceIf* E = mfe.getNewInstance("E", "E");
    ASSERT_NE(E, nullptr);

    ASSERT_EQ(A->add_dependency(B, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(B->add_dependency(C, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(C->add_dependency(D, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(D->add_dependency(E, ldr::Dependency::Type::RUNNING), 0);

    ASSERT_EQ(mfe.registerInstance(A), 0);
    ASSERT_EQ(mfe.registerInstance(B), 0);
    ASSERT_EQ(mfe.registerInstance(C), 0);
    ASSERT_EQ(mfe.registerInstance(D), 0);
    ASSERT_EQ(mfe.registerInstance(E), 0);

    ASSERT_OK(verifier.Verify());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Circular process dependency configuration**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, ConfigureCircularProcessDependencies)
{
    exm::mfe::DependencyVerifier verifier(mfe);

    // We model the following dependency graph.
    // It has a circle in the middle:
    //
    // A -> B -> C -> D -> E
    //      ^         |
    //      '---------'

    ldr::InstanceIf* A = mfe.getNewInstance("A", "A");
    ASSERT_NE(A, nullptr);

    ldr::InstanceIf* B = mfe.getNewInstance("B", "B");
    ASSERT_NE(B, nullptr);

    ldr::InstanceIf* C = mfe.getNewInstance("C", "C");
    ASSERT_NE(C, nullptr);

    ldr::InstanceIf* D = mfe.getNewInstance("D", "D");
    ASSERT_NE(D, nullptr);

    ldr::InstanceIf* E = mfe.getNewInstance("E", "E");
    ASSERT_NE(E, nullptr);

    ASSERT_EQ(A->add_dependency(B, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(B->add_dependency(C, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(C->add_dependency(D, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(D->add_dependency(E, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(D->add_dependency(B, ldr::Dependency::Type::RUNNING), 0);

    ASSERT_EQ(mfe.registerInstance(A), 0);
    ASSERT_EQ(mfe.registerInstance(B), 0);
    ASSERT_EQ(mfe.registerInstance(C), 0);
    ASSERT_EQ(mfe.registerInstance(D), 0);
    ASSERT_EQ(mfe.registerInstance(E), 0);

    ASSERT_ERR(verifier.Verify());
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for diamond process dependency configuration**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_Alt_UT, ConfigureDiamondProcessDependencies)
{
    exm::mfe::DependencyVerifier verifier(mfe);

    // We model the following dependency graph.
    // It has a Diamond in the middle:
    //
    // A -> B -> C -> D -> E
    //      |         ^
    //      '---------'

    ldr::InstanceIf* A = mfe.getNewInstance("A", "A");
    ASSERT_NE(A, nullptr);

    ldr::InstanceIf* B = mfe.getNewInstance("B", "B");
    ASSERT_NE(B, nullptr);

    ldr::InstanceIf* C = mfe.getNewInstance("C", "C");
    ASSERT_NE(C, nullptr);

    ldr::InstanceIf* D = mfe.getNewInstance("D", "D");
    ASSERT_NE(D, nullptr);

    ldr::InstanceIf* E = mfe.getNewInstance("E", "E");
    ASSERT_NE(E, nullptr);

    ASSERT_EQ(A->add_dependency(B, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(B->add_dependency(C, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(B->add_dependency(D, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(C->add_dependency(D, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(D->add_dependency(E, ldr::Dependency::Type::RUNNING), 0);

    ASSERT_EQ(mfe.registerInstance(A), 0);
    ASSERT_EQ(mfe.registerInstance(B), 0);
    ASSERT_EQ(mfe.registerInstance(C), 0);
    ASSERT_EQ(mfe.registerInstance(D), 0);
    ASSERT_EQ(mfe.registerInstance(E), 0);

    ASSERT_OK(verifier.Verify());
}

void ManifestFrontEnd_Alt_UT::HelperWrapperForGetProcessStaticAttributes(const char* const testDescription,
    const char* pName, const char* pPath, AppInstId appInstID,
    size_t pathBufferLen, uint8_t numArgs, uint8_t numEnvVars,
    int32_t initRC, exm::StdReturnType getAttRC)
{
    utils::ProcessStaticAttributes attr;
    Mock_IAppInstanceFuncGroupRegistration appRegistration;
    constexpr exm::ldr::id_t dbAllocRC = 0;
    constexpr exm::StdReturnType dbInitRC = StdReturnType::OK;
    constexpr exm::StdReturnType dbRemoveRC = StdReturnType::OK;

    std::cout << "Expecting call to AddApplicationToState() in '" << testDescription << "'..." << std::endl;
    EXPECT_CALL(appRegistration, AddApplicationToState(::testing::_,::testing::_,::testing::_) ).
                                                    Times(1).WillRepeatedly(::testing::Return(StdReturnType::OK));

    // Manually reset the number of DB instances back to zero every time and force the state to be EMPTY.
    // This code is not unit testing the Database object, so just do what is necessary to reset the state.
    mfe.db.n_of_inst = 0;
    mfe.db.instanceObj[0].staticData.state_machine.state = exm::ldr::InstanceState::EMPTY;

    EXPECT_EQ(mfe.db.instance_alloc(), dbAllocRC) << testDescription << std::endl;
    EXPECT_EQ(mfe.db.instanceObj[0].getInstance().init(pName, pPath), initRC) << testDescription << std::endl;
    EXPECT_EQ(mfe.db.instance_init(0, &appRegistration), dbInitRC) << testDescription << std::endl;
    EXPECT_EQ(appRegistration.AddApplicationToState(
        FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID, AppInstId::FIRST_VALID_ID),
        StdReturnType::OK) << testDescription << std::endl;
    EXPECT_EQ(mfe.GetProcessStaticAttributes(
        appInstID, pathBufferLen, numArgs, numEnvVars, attr), getAttRC)
        << testDescription << std::endl;
    EXPECT_EQ(mfe.db.instance_remove(0, &appRegistration), dbRemoveRC) << testDescription << std::endl;
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for passing valid appID and valid other params to GetProcessStaticAttributes**
///
/// @endverbatim
/// @}
// Test for passing valid appID and valid other params to GetProcessStaticAttributes
TEST_F(ManifestFrontEnd_Alt_UT, GetProcessStaticAttributesValidParam)
{
    HelperWrapperForGetProcessStaticAttributes(
        "Everything valid", "name", "path/to/exe/file", AppInstId::FIRST_VALID_ID, 100, 10, 10,
        0, exm::StdReturnType::OK);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for passing invalid appID to GetProcessStaticAttributes**
///
/// @endverbatim
/// @}
// Test for passing invalid appID to GetProcessStaticAttributes
TEST_F(ManifestFrontEnd_Alt_UT, GetProcessStaticAttributesInvalidAppID)
{
    utils::ProcessStaticAttributes attr;
    ASSERT_EQ(mfe.GetProcessStaticAttributes(AppInstId::INVALID, 0, 0, 0, attr), StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for passing valid appID and invalid other params to GetProcessStaticAttributes**
///
/// @endverbatim
/// @}
// Test for passing valid appID and invalid other params to GetProcessStaticAttributes
TEST_F(ManifestFrontEnd_Alt_UT, GetProcessStaticAttributesInvalidParam)
{
    utils::ProcessStaticAttributes attr;
    // Test when no name has been provided at all
    ASSERT_EQ(mfe.GetProcessStaticAttributes(AppInstId::FIRST_VALID_ID, 0, 0, 0, attr), StdReturnType::GENERAL_ERROR);

    HelperWrapperForGetProcessStaticAttributes(
        "Empty name", "", "path/to/exe/file", AppInstId::FIRST_VALID_ID, 100, 10, 10,
        -1, exm::StdReturnType::GENERAL_ERROR);
    HelperWrapperForGetProcessStaticAttributes(
        "Empty path", "name", "", AppInstId::FIRST_VALID_ID, 100, 10, 10,
        -1, exm::StdReturnType::GENERAL_ERROR);
    HelperWrapperForGetProcessStaticAttributes(
        "Buffer length of 0", "name", "path/to/exe/file", AppInstId::FIRST_VALID_ID, 0, 10, 10,
        0, exm::StdReturnType::GENERAL_ERROR);
    HelperWrapperForGetProcessStaticAttributes(
        "Number of args of 0", "name", "path/to/exe/file", AppInstId::FIRST_VALID_ID, 100, 0, 10,
        0, exm::StdReturnType::GENERAL_ERROR);
    HelperWrapperForGetProcessStaticAttributes(
        "Number of env vars of 0", "name", "path/to/exe/file", AppInstId::FIRST_VALID_ID, 100, 10, 0,
        0, exm::StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_Alt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting details from GetAppIDByName**
///
/// @endverbatim
/// @}
// Test for getting details from GetAppIDByName
TEST_F(ManifestFrontEnd_Alt_UT, GetAppIDByName_Basic)
{
    ASSERT_EQ(mfe.GetAppIDByName(nullptr), AppInstId::INVALID);
    ASSERT_EQ(mfe.GetAppIDByName(""), AppInstId::INVALID);

    // Manually reset the number of DB instances back to zero and force the state to be EMPTY.
    // This code is not unit testing the Database object, so just do what is necessary to reset the state.
    mfe.db.n_of_inst = 0;
    mfe.db.instanceObj[0].staticData.state_machine.state = exm::ldr::InstanceState::EMPTY;
    EXPECT_EQ(mfe.db.instance_alloc(), 0);
    EXPECT_EQ(mfe.db.instanceObj[0].getInstance().init("name", "/path/value"), 0);

    // This test is flawed (and will work by "fluke") because the ID is an integer but the enum is being
    // used to pass integers around (and it only works because there are no other entries).
    // Elsewhere, in the deliverables code, there is a comment saying the original authors tried all
    // sorts of schemes and settled on a method that casts integers to an enum (see [un]install_instance).
    ASSERT_EQ(mfe.GetAppIDByName("name"), AppInstId::FIRST_VALID_ID);
}

}
} /* all namespaces */
