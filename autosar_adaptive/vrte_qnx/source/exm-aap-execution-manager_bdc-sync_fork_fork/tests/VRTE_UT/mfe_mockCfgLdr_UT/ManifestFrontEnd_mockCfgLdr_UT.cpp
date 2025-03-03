//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      ManifestFrontEnd_mockCfgLdr_UT.cpp
/// @brief     Unit tests for the ManifestFrontEnd class
/// @author    Shota Inoue
//====================================================================================

#include "TestMacros.hpp"
#include "gtest/gtest.h"

#define private public

#include "mfe/ManifestFrontEnd.hpp"
#include "mocks/Mock_InstanceIf.hpp"
#include "utils/Mutex.hpp"

extern int g_mockConfigGetterRetPattern;

namespace exm
{

namespace testing
{

/// @class    ManifestFrontEnd_mockCfgLdr_UT
/// @brief   Fixture for testing the mfe_unit - StateMachine
///
/// @page ManifestFrontEnd_mockCfgLdr_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ManifestFrontEnd_mockCfgLdr_UT
///      :id: TS_UT_ManifestFrontEnd_mockCfgLdr
///      :status: accepted
///      :tests: SC_EXM_MFE
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of ManifestFrontEnd class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ManifestFrontEnd_mockCfgLdr_UT class. <BR>
///         This implementation (the "original" one) creates a new instance of the MFE for each test. <BR>
///         In ManifestFrontEnd_UT, the configLoader does not return an OK response, so a stub that returns an OK response is used. <BR>
///         It also makes use of global variables (g_mockConfigGetterRetPattern) to change the behavior of stubs depending on the test.
///         <BR>
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ManifestFrontEnd_mockCfgLdr_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class ManifestFrontEnd_mockCfgLdr_UT : public ::testing::Test
{
public:
    ManifestFrontEnd_mockCfgLdr_UT() {}
    virtual ~ManifestFrontEnd_mockCfgLdr_UT() {}

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        mfe = new mfe::ManifestFrontEnd(lock);
        g_mockConfigGetterRetPattern = 0;
    }
    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
        delete mfe;
    }

    utils::Mutex lock;
    mfe::ManifestFrontEnd* mfe;
};

/// @page ManifestFrontEnd_mockCfgLdr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call ManifestFrontEnd::GetAppDependencies. cfgldr::configGetter is mocked and return varid dependencies.**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_mockCfgLdr_UT, GetAppDependencies)
{
    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);
    ASSERT_EQ(instance->init("process_A", "/path"), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    DependenciesWithAppId dependencies;
    ASSERT_EQ(mfe->GetAppDependencies(static_cast<AppInstId>(0), dependencies), StdReturnType::OK);
}

/// @page ManifestFrontEnd_mockCfgLdr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call ManifestFrontEnd::GetAppDependencies. cfgldr::configGetter is mocked and ManifestFrontEnd::GetAppDependencies fails**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_mockCfgLdr_UT, GetAppDependenciesFails)
{
    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);
    ASSERT_EQ(instance->init("process_A", "/path"), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    DependenciesWithAppId dependencies;

    // cfgldr returns unregistered process dependencies.
    g_mockConfigGetterRetPattern = 1;
    ASSERT_NE(mfe->GetAppDependencies(static_cast<AppInstId>(0), dependencies), StdReturnType::OK);
    g_mockConfigGetterRetPattern = 0;

    // dependencies already fulled
    utils::Dependency<AppInstId> AplDependency(AppInstId::INVALID, utils::DependencyType::RUNNING);
    for (uint32_t i = 0; i < dependencies.max_size(); i++)
    {
        ASSERT_EQ(dependencies.try_push_back(AplDependency), StdReturnType::OK);
    }

    ASSERT_NE(mfe->GetAppDependencies(static_cast<AppInstId>(0), dependencies), StdReturnType::OK);
}

/// @page ManifestFrontEnd_mockCfgLdr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call ManifestFrontEnd::GetAppResolvers. cfgldr::configGetter is mocked and return varid resolvers.**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_mockCfgLdr_UT, GetAppResolvers)
{
    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);
    ASSERT_EQ(instance->init("process_A", "/path"), 0);
    auto funcGroupId = mfe->FuncGroup_GetOrCreate("MachineFG");
    auto funcGroupStateId = mfe->FuncGroupState_GetOrCreate("Startup", funcGroupId);
    ASSERT_EQ(instance->AddToFunctionGroupState(funcGroupId, funcGroupStateId), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);
    ASSERT_EQ(mfe->SetAppCurrentState(static_cast<AppInstId>(0), funcGroupStateId), StdReturnType::OK);

    ResolversWithAppId resolvers;
    ASSERT_EQ(mfe->GetAppResolvers(static_cast<AppInstId>(0), resolvers), StdReturnType::OK);
}

/// @page ManifestFrontEnd_mockCfgLdr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call ManifestFrontEnd::GetAppResolvers. cfgldr::configGetter is mocked and ManifestFrontEnd::GetAppResolvers fails.**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_mockCfgLdr_UT, GetAppResolversFails)
{
    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);
    ASSERT_EQ(instance->init("process_A", "/path"), 0);
    auto funcGroupId = mfe->FuncGroup_GetOrCreate("MachineFG");
    auto funcGroupStateId = mfe->FuncGroupState_GetOrCreate("Startup", funcGroupId);
    ASSERT_EQ(instance->AddToFunctionGroupState(funcGroupId, funcGroupStateId), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);
    ASSERT_EQ(mfe->SetAppCurrentState(static_cast<AppInstId>(0), funcGroupStateId), StdReturnType::OK);

    ResolversWithAppId resolvers;

    // cfgldr returns unregistered process resolvers.
    g_mockConfigGetterRetPattern = 2;
    ASSERT_NE(mfe->GetAppResolvers(static_cast<AppInstId>(0), resolvers), StdReturnType::OK);
    g_mockConfigGetterRetPattern = 0;

    // resolvers already fulled
    utils::Dependency<AppInstId> AplDependency(AppInstId::INVALID, utils::DependencyType::RUNNING);
    for (uint32_t i = 0; i < resolvers.max_size(); i++)
    {
        ASSERT_EQ(resolvers.try_push_back(AplDependency), StdReturnType::OK);
    }
    ASSERT_NE(mfe->GetAppResolvers(static_cast<AppInstId>(0), resolvers), StdReturnType::OK);
}

/// @page ManifestFrontEnd_mockCfgLdr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call ManifestFrontEnd::GetAppInfo. cfgldr::configGetter is mocked and return OK.**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_mockCfgLdr_UT, GetAppInfo)
{
    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);
    ASSERT_EQ(instance->init("process_A", "/path"), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    utils::ApplicationInfo appInfo;
    ASSERT_EQ(mfe->GetAppInfo(static_cast<AppInstId>(0), appInfo), StdReturnType::OK);
}

/// @page ManifestFrontEnd_mockCfgLdr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call ManifestFrontEnd::GetProcessStaticAttributes. cfgldr::configGetter is mocked and return OK.**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_mockCfgLdr_UT, GetProcessStaticAttributes)
{
    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);
    ASSERT_EQ(instance->init("process_A", "/path"), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    utils::ProcessStaticAttributes attr;
    prd::ListEnvVariablesAndArguments listEnvAndArg;

    ASSERT_EQ(mfe->GetProcessStaticAttributes(static_cast<AppInstId>(0), attr, listEnvAndArg), StdReturnType::OK);
}

} // namespace testing
} // namespace exm
