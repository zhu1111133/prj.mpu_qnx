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
/// @file      MFE_FGM_UT.cpp
/// @brief     Unit test for the ManifestFrontEnd class
/// @author    Denis Gurita
//====================================================================================

#include "MFE_FGM_UT.hpp"

#include "exm_config/src/ExMConfig.hpp"
#include "mfe/Getter.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#include "utils/Mutex.hpp"
#include "gtest/gtest.h"
#include "TestMacros.hpp"

exm::testing::Config MfeConfig;

namespace exm
{
namespace testing
{

/// @class MFE_FGM_UT
/// @brief Testing of FunctionGroup related functionality of the Manifest Frontend
///
/// @page MFE_FGM_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MFE_FGM_UT
///      :id: TS_UT_MFE_FGM
///      :status: accepted
///      :tests:
///         SC_EXM_MFE,
///         SC_EXM_FGM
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
///         This test is focusing on Manifest Frontend and Functional Group Manager.
///
///      **Test Design**
///
///         Google test with mocked interfaces for MFE_FGM_UT class.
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
///      .. doxygenpage:: MFE_FGM_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class MFE_FGM_UT : public ::testing::Test
{
public:
    MFE_FGM_UT() : mfe(lock) {}

    /// @brief Set up test cases.
    virtual void SetUp() {}

    /// @brief Tear down test cases.
    virtual void TearDown() {}

    utils::Mutex lock;
    mfe::ManifestFrontEnd mfe; ///< Component under test.

    /// @brief Check for MFE configuration.
    ///
    /// Checks if FuncGroup with name was registered.
    /// @param[in] fgName
    /// @return A valid ID on success INVALID else.
    FuncGroupId CheckIfFuncGroupExists(const char* fgName)
    {
        fga::FuncGroupArPath testName;

        FuncGroupId testId = mfe.GetFuncGroupId(fgName);
        if (FuncGroupId::INVALID == testId)
        {
            return testId;
        }
        StdReturnType result = mfe.GetFuncGroup(testId, testName);
        if (result != StdReturnType::OK)
        {
            return FuncGroupId::INVALID;
        }
        int rv = strcmp(testName.AsStr(), fgName);
        if (rv != 0)
        {
            return FuncGroupId::INVALID;
        }
        return testId;
    }

    /// @brief Check for MFE configuration.
    ///
    /// Checks if FuncGroup State with name was registered at a certain FG.
    /// @param[in] testId       Id of the FunctionGroup in which to look.
    /// @param[in] stateName    Name of the FG State to check.
    /// @return A valid ID on success INVALID else.

    FuncGroupStateId CheckIfStateExistsInThisGroup(FuncGroupId testId, const char* stateName)
    {
        fga::FuncGroupStateArPath fgStateName;

        FuncGroupStateId testStateId = mfe.GetFuncGroupStateId(testId, stateName);
        if (FuncGroupStateId::INVALID == testStateId)
        {
            return FuncGroupStateId::INVALID;
        }
        StdReturnType result = mfe.GetFuncGroupState(testId, testStateId, fgStateName);
        if (result != StdReturnType::OK)
        {
            return FuncGroupStateId::INVALID;
        }
        int rv = strcmp(fgStateName.AsStr(), stateName);
        if (rv != 0)
        {
            return FuncGroupStateId::INVALID;
        }
        return testStateId;
    }

    /// @brief Check for MFE configuration.
    ///
    /// @param[in] functionGroup    Id of the FunctionGroup in which to look.
    /// @param[in] state            Id of the FunctionGroup State in which to look.
    /// @param[in] appName          Name of the App to check.
    /// @return A valid ID on success INVALID else.
    AppInstId CheckIfAppIsRegisteredForState(FuncGroupId functionGroup, FuncGroupStateId state, const char* appName)
    {
        // This works only under the assumption that INVALID from id_t and AppInstId::INVALID actually have the same value (-1).
        AppInstId appId = static_cast<AppInstId>(mfe.getDb().instance_getter.id_by_name(appName));
        if (AppInstId::INVALID == appId)
        {
            return AppInstId::INVALID;
        }
        // Check if app is part of FG.
        AppInstId appIdList[mfe::MAX_APPLICATIONS_PER_FG_STATE];
        uint32_t nrOfElements = 0;
        StdReturnType result =
                mfe.GetListOfAppInstanceIDs(functionGroup, state, appIdList, &nrOfElements, mfe::MAX_APPLICATIONS_PER_FG_STATE);
        if (result != StdReturnType::OK || nrOfElements <= 0)
        {
            return AppInstId::INVALID;
        }
        bool found = false;
        for (uint32_t i = 0; i < nrOfElements; i++)
        {
            if (appIdList[i] == appId)
            {
                found = true;
            }
        }
        if (!found)
        {
            return AppInstId::INVALID;
        }

        // Check if App registration contains FG. Currently, only one FG is supported
        FuncGroupIds funcGroupIds;
        result = mfe.GetListOfFuncGroupIdsByAppId(appId, funcGroupIds);
        if (result != StdReturnType::OK || funcGroupIds.size() <= 0)
        {
            return AppInstId::INVALID;
        }
        found = false;
        for (uint32_t i = 0; i < funcGroupIds.size(); i++)
        {
            if (funcGroupIds[i] == functionGroup)
            {
                found = true;
            }
        }
        if (!found)
        {
            return AppInstId::INVALID;
        }
        return appId;
    }
};

/// @page MFE_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Simple construction test.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_UT, DoNothing)
{
    // Do Nothing
}

/// @page MFE_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Use EmptyInstall configuration. Check if nothing is configured.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_UT, EmptyInstall)
{
    MfeConfig = exm::testing::Config::EmptyInstall;
    ldr::ExMConfig myloader;
    fga::FuncGroupArPath testName;

    StdReturnType rv = myloader.start(mfe);
    ASSERT_EQ(rv, StdReturnType::OK);
    // Check that no data is available.
    FuncGroupId testId = mfe.GetFuncGroupId("/FunctionGroups/MachineFG");
    ASSERT_EQ(testId, FuncGroupId::INVALID);
    rv = mfe.GetFuncGroup(FuncGroupId::FIRST_VALID_ID, testName);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page MFE_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Use BasicInstall configuration. Check that basic setup is there and nothing else.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_UT, BasicInstall)
{
    MfeConfig = exm::testing::Config::BasicInstall;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    ASSERT_EQ(mfe.InitMachineFG(), StdReturnType::OK);
    ASSERT_EQ(myloader.start(mfe), StdReturnType::OK);

    // Check if configured data is available
    FuncGroupId testId = CheckIfFuncGroupExists("/FunctionGroups/MachineFG");
    ASSERT_NE(testId, FuncGroupId::INVALID);

    FuncGroupStateId stateId = CheckIfStateExistsInThisGroup(testId, "/FunctionGroups/MachineFG/Startup");
    ASSERT_NE(stateId, FuncGroupStateId::INVALID);
    AppInstId appId = CheckIfAppIsRegisteredForState(testId, stateId, "HelloInitInstance");
    ASSERT_NE(appId, AppInstId::INVALID);

    stateId = mfe.GetFuncGroupStateId(testId, "/FunctionGroups/MachineFG/Shutdown");
    ASSERT_EQ(stateId, FuncGroupStateId::INVALID);

    testId = mfe.GetFuncGroupId("SomeGroup");
    ASSERT_EQ(testId, FuncGroupId::INVALID);
}

/// @page MFE_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Use MachineFG configuration. Check that setup is as expected.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_UT, MachineFG)
{
    MfeConfig = exm::testing::Config::MachineFG;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    ASSERT_EQ(mfe.InitMachineFG(), StdReturnType::OK);
    ASSERT_EQ(myloader.start(mfe), StdReturnType::OK);

    // Check if configured data is available
    FuncGroupId testId = CheckIfFuncGroupExists("/FunctionGroups/MachineFG");
    ASSERT_NE(testId, FuncGroupId::INVALID);
    FuncGroupStateId stateId = CheckIfStateExistsInThisGroup(testId, "/FunctionGroups/MachineFG/Startup");
    ASSERT_NE(stateId, FuncGroupStateId::INVALID);
    AppInstId appId = CheckIfAppIsRegisteredForState(testId, stateId, "StateManager");
    ASSERT_NE(appId, AppInstId::INVALID);

    stateId = CheckIfStateExistsInThisGroup(testId, "/FunctionGroups/MachineFG/Shutdown");
    ASSERT_NE(stateId, FuncGroupStateId::INVALID);
    appId = CheckIfAppIsRegisteredForState(testId, stateId, "StateManager");
    ASSERT_NE(appId, AppInstId::INVALID);
    appId = CheckIfAppIsRegisteredForState(testId, stateId, "ShutDownManager");
    ASSERT_NE(appId, AppInstId::INVALID);

    stateId = CheckIfStateExistsInThisGroup(testId, "/FunctionGroups/MachineFG/Restart");
    ASSERT_NE(stateId, FuncGroupStateId::INVALID);
    appId = CheckIfAppIsRegisteredForState(testId, stateId, "StateManager");
    ASSERT_NE(appId, AppInstId::INVALID);
    appId = CheckIfAppIsRegisteredForState(testId, stateId, "RestartManager");
    ASSERT_NE(appId, AppInstId::INVALID);

    stateId = CheckIfStateExistsInThisGroup(testId, "Running");
    ASSERT_NE(stateId, FuncGroupStateId::INVALID);
    appId = CheckIfAppIsRegisteredForState(testId, stateId, "StateManager");
    ASSERT_NE(appId, AppInstId::INVALID);
    appId = CheckIfAppIsRegisteredForState(testId, stateId, "RandomApp");
    ASSERT_NE(appId, AppInstId::INVALID);

    appId = CheckIfAppIsRegisteredForState(testId, stateId, "NonExistingApp");
    ASSERT_EQ(appId, AppInstId::INVALID);

    stateId = mfe.GetFuncGroupStateId(testId, "Highway");
    ASSERT_EQ(stateId, FuncGroupStateId::INVALID);

    testId = mfe.GetFuncGroupId("SomeGroup");
    ASSERT_EQ(testId, FuncGroupId::INVALID);
}

/// @page MFE_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Use ExtraFGs configuration. Check that setup is as expected.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_UT, ExtraFGs)
{
    MfeConfig = exm::testing::Config::ExtraFGs;

    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    ASSERT_EQ(mfe.InitMachineFG(), StdReturnType::OK);
    ASSERT_EQ(myloader.start(mfe), StdReturnType::OK);

    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};
    EXPECT_EQ(machineFgDataMap.open(), pipc_sa::ReturnCode::kOk);
    strcpy(machineFgDataMap->MachineFG, "/FunctionGroups/MachineFG");
    strcpy(machineFgDataMap->StartupState, "/FunctionGroups/MachineFG/Startup");

    FuncGroupId testId1 = CheckIfFuncGroupExists(machineFgDataMap->MachineFG);
    ASSERT_NE(testId1, FuncGroupId::INVALID);
    FuncGroupStateId stateId = CheckIfStateExistsInThisGroup(testId1, "Running");
    ASSERT_NE(stateId, FuncGroupStateId::INVALID);
    stateId = CheckIfStateExistsInThisGroup(testId1, machineFgDataMap->StartupState);
    ASSERT_NE(stateId, FuncGroupStateId::INVALID);

    FuncGroupId testId2 = CheckIfFuncGroupExists("CruiseControl");
    ASSERT_NE(testId2, FuncGroupId::INVALID);
    stateId = CheckIfStateExistsInThisGroup(testId2, "Parking");
    ASSERT_NE(stateId, FuncGroupStateId::INVALID);
    AppInstId appId = CheckIfAppIsRegisteredForState(testId2, stateId, "NearFieldNavigation");
    ASSERT_NE(appId, AppInstId::INVALID);

    stateId = CheckIfStateExistsInThisGroup(testId2, "City");
    ASSERT_NE(stateId, FuncGroupStateId::INVALID);
    appId = CheckIfAppIsRegisteredForState(testId2, stateId, "Perception");
    ASSERT_NE(appId, AppInstId::INVALID);

    stateId = CheckIfStateExistsInThisGroup(testId2, "Highway");
    ASSERT_NE(stateId, FuncGroupStateId::INVALID);
    appId = CheckIfAppIsRegisteredForState(testId2, stateId, "Perception");
    ASSERT_NE(appId, AppInstId::INVALID);
    appId = CheckIfAppIsRegisteredForState(testId2, stateId, "HighwayControl");
    ASSERT_NE(appId, AppInstId::INVALID);

    stateId = CheckIfStateExistsInThisGroup(testId2, machineFgDataMap->StartupState);
    ASSERT_EQ(stateId, FuncGroupStateId::INVALID);
    appId = CheckIfAppIsRegisteredForState(testId2, stateId, "Perception");
    ASSERT_EQ(appId, AppInstId::INVALID);

    FuncGroupId testId3 = CheckIfFuncGroupExists("Diagnostics");
    ASSERT_NE(testId3, FuncGroupId::INVALID);
    stateId = CheckIfStateExistsInThisGroup(testId3, "Workshop");
    ASSERT_NE(stateId, FuncGroupStateId::INVALID);
    stateId = CheckIfStateExistsInThisGroup(testId3, "Idle");
    ASSERT_NE(stateId, FuncGroupStateId::INVALID);
    stateId = CheckIfStateExistsInThisGroup(testId3, "Recording");
    ASSERT_NE(stateId, FuncGroupStateId::INVALID);
    stateId = CheckIfStateExistsInThisGroup(testId3, machineFgDataMap->StartupState);
    ASSERT_EQ(stateId, FuncGroupStateId::INVALID);

    // Make sure there is no crosstalk.
    appId = CheckIfAppIsRegisteredForState(testId1, stateId, "Perception");
    ASSERT_EQ(appId, AppInstId::INVALID);
    stateId = CheckIfStateExistsInThisGroup(testId1, "Highway");
    ASSERT_EQ(stateId, FuncGroupStateId::INVALID);
    stateId = CheckIfStateExistsInThisGroup(testId2, machineFgDataMap->StartupState);
    ASSERT_EQ(stateId, FuncGroupStateId::INVALID);
    stateId = CheckIfStateExistsInThisGroup(testId3, machineFgDataMap->StartupState);
    ASSERT_EQ(stateId, FuncGroupStateId::INVALID);

    testId1 = CheckIfFuncGroupExists("SomeGroup");
    ASSERT_EQ(testId1, FuncGroupId::INVALID);
}

/// @page MFE_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Use ExtraFGs configuration. But do bad requests to MFE.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_UT, BadReadout)
{
    MfeConfig = exm::testing::Config::MachineFG;
    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    ASSERT_EQ(mfe.InitMachineFG(), StdReturnType::OK);
    ASSERT_EQ(myloader.start(mfe), StdReturnType::OK);

    FuncGroupIds funcGroupIds;
    StdReturnType result = mfe.GetListOfFuncGroupIdsByAppId(AppInstId::INVALID, funcGroupIds);
    ASSERT_NE(result, StdReturnType::OK);

    funcGroupIds.clear();

    FuncGroupId machineId = mfe.GetFuncGroupId("/FunctionGroups/MachineFG");
    ASSERT_NE(machineId, FuncGroupId::INVALID);
    FuncGroupStateId runningStateId = mfe.GetFuncGroupStateId(machineId, "Running");
    ASSERT_NE(runningStateId, FuncGroupStateId::INVALID);

    // Get a valid app ID:
    AppInstId appId = CheckIfAppIsRegisteredForState(machineId, runningStateId, "RandomApp");
    // Check if readout is working:
    result = mfe.GetListOfFuncGroupIdsByAppId(appId, funcGroupIds);
    ASSERT_EQ(result, StdReturnType::OK);

    funcGroupIds.clear();

    // Fill FuncGroupId vector
    for (uint32_t i = 0; i < funcGroupIds.capacity(); i++)
    {
        ASSERT_OK(funcGroupIds.try_push_back(static_cast<FuncGroupId>(i)));
    }
    result = mfe.GetListOfFuncGroupIdsByAppId(appId, funcGroupIds);
    ASSERT_NE(result, StdReturnType::OK);
}

/// @page MFE_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Use ErrorCases configuration. Tests are actually in the EarlyApp_Config file**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_UT, ErrorCases)
{
    MfeConfig = exm::testing::Config::ExtraFGs;
    // Install app from LoaderConfig
    ldr::ExMConfig myloader;
    ASSERT_EQ(mfe.InitMachineFG(), StdReturnType::OK);
    ASSERT_EQ(myloader.start(mfe), StdReturnType::OK);
}

} // namespace testing
} // namespace exm
