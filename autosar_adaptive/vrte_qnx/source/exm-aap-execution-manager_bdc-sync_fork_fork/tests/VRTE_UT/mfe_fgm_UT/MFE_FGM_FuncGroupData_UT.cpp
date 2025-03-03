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
/// @file      MFE_FGM_FuncGroupData_UT.cpp
/// @brief     Declaration/Definition of MFE_FGM_FuncGroupData_UT
/// @author    baetz
//====================================================================================

#include "fgm/FuncGroupManagerConfig.hpp"
#include "mfe/FuncGroupData.hpp"
#include "mfe/ManifestFrontEndConfig.hpp"
#include "gtest/gtest.h"
namespace exm
{
namespace testing
{

/// @class    MFE_FGM_FuncGroupData_UT
/// @brief    Component testing of FuncGroupData class.
///
/// @page MFE_FGM_FuncGroupData_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MFE_FGM_FuncGroupData_UT
///      :id: TS_UT_MFE_FGM_FuncGroupData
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
///         This unit test case is to verify the functionalities of MFE_FGM_FuncGroupData_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for MFE_FGM_FuncGroupData_UT class.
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
///      .. doxygenpage:: MFE_FGM_FuncGroupData_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class MFE_FGM_FuncGroupData_UT : public ::testing::Test
{
protected:
    // @brief Constructor for test.
    MFE_FGM_FuncGroupData_UT()
    {
        memset(fgNames, 0, sizeof(fgNames));
        memset(fgStateNames, 0, sizeof(fgStateNames));
    }

    /// @brief SetUp Test Fixture
    /// This is called for every test fixture (TEST_F) before test body execution.
    virtual void SetUp() {}
    /// @brief TearDown Test Fixture
    /// This is called for every test fixture (TEST_F) after the test body execution
    virtual void TearDown() {}

    /// @brief Create a list of FunctionGroup names for tests.
    void CreateListOfGroups()
    {
        int rv = -1;
        for (uint32_t i = 0; i < maxNrOfGroups; i++)
        {
            rv = sprintf(fgNames[i], "FuncGroup_%d\n", i);
            ASSERT_GT(rv, 0);
        }
    }

    /// @brief Create a list of FunctionGroupState names for tests.
    void CreateListOfStates()
    {
        int rv = -1;
        for (uint32_t i = 0; i < maxNrOfStates; i++)
        {
            rv = sprintf(fgStateNames[i], "FuncGroupState_%d\n", i);
            ASSERT_GT(rv, 0);
        }
    }

    void FillGroupsAndStates()
    {
        CreateListOfGroups();
        CreateListOfStates();
        // Set an array of names and create these groups.
        for (uint32_t i = 0; i < maxNrOfGroups; i++)
        {
            fgIds[i] = fgData.FuncGroup_GetOrCreate(fgNames[i]);
            ASSERT_NE(fgIds[i], FuncGroupId::INVALID);
            for (uint32_t j = 0; j < maxNrOfStates; j++)
            {
                fgStateIds[j] = fgData.FuncGroupState_GetOrCreate(fgStateNames[j], fgIds[i]);
                ASSERT_NE(fgStateIds[j], FuncGroupStateId::INVALID);
                // Check that each ID is different from existing ones
                for (uint32_t k = 0; k < j; k++)
                {
                    ASSERT_NE(fgStateIds[k], fgStateIds[j]);
                }
            }
        }
    }

    mfe::FuncGroupData fgData; ///< Component under test.
    static constexpr uint32_t maxNrOfGroups = fgm::config::noOfSupportedFunctionGroups;
    static constexpr uint32_t maxNrOfStates = mfe::MAX_STATES_PER_FG;
    static constexpr uint32_t maxNrOfAppInstances = mfe::MAX_APPLICATIONS_PER_FG_STATE;
    char fgNames[maxNrOfGroups][32];
    char fgStateNames[maxNrOfStates][32];
    FuncGroupId fgIds[maxNrOfGroups];
    FuncGroupStateId fgStateIds[maxNrOfStates];
};

/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Empty test fixture to check for construction destruction of class.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, DoNothing)
{
    // Check size of FuncGroupData instances
    std::cout << "Size of FuncGroupData instance is: " << sizeof(fgData) << std::endl;
}

/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Create FuncGroups and FuncGroupState: Invalid input.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, InvalidInput)
{
    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};
    EXPECT_EQ(machineFgDataMap.create(0640U), pipc_sa::ReturnCode::kOk);
    strcpy(machineFgDataMap->MachineFG, "/FunctionGroups/MachineFG");
    strcpy(machineFgDataMap->StartupState, "/FunctionGroups/MachineFG/Startup");

    const char* validFgName = "FuncGroup1";
    FuncGroupId fgId = fgData.FuncGroup_GetOrCreate(nullptr);
    ASSERT_EQ(fgId, FuncGroupId::INVALID);
    fgId = fgData.FuncGroup_GetOrCreate("");
    ASSERT_EQ(fgId, FuncGroupId::INVALID);
    FuncGroupStateId fgStateId = fgData.FuncGroupState_GetOrCreate(nullptr, FuncGroupId::INVALID);
    ASSERT_EQ(fgStateId, FuncGroupStateId::INVALID);
    fgStateId = fgData.FuncGroupState_GetOrCreate("", FuncGroupId::INVALID);
    ASSERT_EQ(fgStateId, FuncGroupStateId::INVALID);
    fgStateId = fgData.FuncGroupState_GetOrCreate("Some_state", FuncGroupId::INVALID);
    ASSERT_EQ(fgStateId, FuncGroupStateId::INVALID);
    fgStateId = fgData.FuncGroupState_GetOrCreate(nullptr, FuncGroupId::INVALID);
    ASSERT_EQ(fgStateId, FuncGroupStateId::INVALID);
    // Actually create a certain FG and check if we can add nullptr state:
    fgId = fgData.FuncGroup_GetOrCreate(validFgName);
    ASSERT_NE(fgId, FuncGroupId::INVALID);
    fgStateId = fgData.FuncGroupState_GetOrCreate(nullptr, fgId);
    ASSERT_EQ(fgStateId, FuncGroupStateId::INVALID);
    fgStateId = fgData.FuncGroupState_GetOrCreate("", fgId);
    ASSERT_EQ(fgStateId, FuncGroupStateId::INVALID);
    // Test handling of too long names
    // Not a very creative, but a name
    char tooLongFGName[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH + 2] = {0};
    memset(tooLongFGName, 'a', sizeof(tooLongFGName) - 1);
    char tooLongFGStateName[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH + 2] = {0};
    memset(tooLongFGStateName, 'b', sizeof(tooLongFGStateName) - 1);
    size_t rv = strlen(tooLongFGName);
    ASSERT_EQ(rv, utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH + 1);
    rv = strlen(tooLongFGStateName);
    ASSERT_EQ(rv, utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH + 1);

    fgStateId = fgData.FuncGroupState_GetOrCreate(tooLongFGStateName, fgId);
    ASSERT_EQ(fgStateId, FuncGroupStateId::INVALID);
    fgId = fgData.FuncGroup_GetOrCreate(tooLongFGName);
    ASSERT_EQ(fgId, FuncGroupId::INVALID);
    fgStateId = fgData.FuncGroupState_GetOrCreate(tooLongFGStateName, fgId);
    ASSERT_EQ(fgStateId, FuncGroupStateId::INVALID);
}

/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Create max Nr of Function Groups. Then create one more.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, CreateFunctionGroups)
{
    CreateListOfGroups();
    // Set an array of names and create these groups.
    for (uint32_t i = 0; i < maxNrOfGroups; i++)
    {
        fgIds[i] = fgData.FuncGroup_GetOrCreate(fgNames[i]);
        ASSERT_NE(fgIds[i], FuncGroupId::INVALID);
        // Check that each ID is different from existing ones
        for (uint32_t j = 0; j < i; j++)
        {
            ASSERT_NE(fgIds[j], fgIds[i]);
        }
    }
    FuncGroupId tooMuch = fgData.FuncGroup_GetOrCreate("TooMuch!");
    ASSERT_EQ(tooMuch, FuncGroupId::INVALID);
}

/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Create max Nr of Function Groups. Then create max Nr of States for these Groups. And one more.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, CreateFunctionGroupStates)
{
    FillGroupsAndStates();
    FuncGroupStateId stateTooMuch = FuncGroupStateId::FIRST_VALID_ID;

    for (uint32_t i = 0; i < maxNrOfGroups; i++)
    {
        fgIds[i] = fgData.FuncGroup_GetOrCreate(fgNames[i]);
        stateTooMuch = fgData.FuncGroupState_GetOrCreate("One too much", fgIds[i]);
        ASSERT_EQ(stateTooMuch, FuncGroupStateId::INVALID);
    }
}

/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Try to create existing groups and states. Not an error.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, CreateFunctionGroupStatesTwice)
{
    FillGroupsAndStates();
    FillGroupsAndStates();
}

/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Test Translation of FuncGroup names and ids: Bad inputs.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, TranslateFGBadInputs)
{
    fga::FuncGroupArPath testName;

    // 1. Test Name to ID.
    // Try nullptr
    FuncGroupId testId = fgData.GetFuncGroupId(nullptr);
    ASSERT_EQ(testId, FuncGroupId::INVALID);
    // Try some random string
    testId = fgData.GetFuncGroupId("some random string");
    ASSERT_EQ(testId, FuncGroupId::INVALID);

    // 2. Test ID to name.
    StdReturnType result = fgData.GetFuncGroup(FuncGroupId::INVALID, testName);
    ASSERT_NE(result, StdReturnType::OK);

    // Add one FG, but use invalid inputs to get it.
    const char* fgTestName = "FG_Name_which_is_rather_long";
    testId = fgData.FuncGroup_GetOrCreate(fgTestName);
    // Check if reading actually works:
    result = fgData.GetFuncGroup(testId, testName);
    ASSERT_EQ(result, StdReturnType::OK);
    ASSERT_NE(testId, FuncGroupId::INVALID);
}

/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Test Translation: FuncGroupName from ID and the other way round.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, TranslateNameToFuncGroupIdAndBack)
{
    FuncGroupId testId;
    fga::FuncGroupArPath testName;
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    FillGroupsAndStates();

    for (uint32_t i = 0; i < maxNrOfGroups; i++)
    {
        testId = fgData.GetFuncGroupId(fgNames[i]);
        ASSERT_EQ(testId, fgIds[i]);
        result = fgData.GetFuncGroup(fgIds[i], testName);
        ASSERT_EQ(result, StdReturnType::OK);
        ASSERT_STREQ(testName.AsStr(), fgNames[i]);
    }
}

/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Test Translation of FuncGroupState names and ids: Bad inputs.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, TranslateFGStateBadInputs)
{
    // Add one FG, but use invalid inputs to get it.
    const char* fgTestName = "FG_Name_which_is_rather_long";
    const char* fgStateTestName = "FG_State_Name_which_is_rather_long";
    FuncGroupId testId = fgData.FuncGroup_GetOrCreate(fgTestName);
    // Check if reading actually works:
    fga::FuncGroupArPath someFgName;
    fga::FuncGroupStateArPath someFgStateName;
    StdReturnType result = fgData.GetFuncGroup(testId, someFgName);
    ASSERT_EQ(result, StdReturnType::OK);
    // 1. Test Name to ID.
    // Try nullptr
    FuncGroupStateId testStateId = fgData.GetFuncGroupStateId(testId, nullptr);
    ASSERT_EQ(testStateId, FuncGroupStateId::INVALID);
    // Try some random string
    testStateId = fgData.GetFuncGroupStateId(testId, "some random state string.");
    ASSERT_EQ(testStateId, FuncGroupStateId::INVALID);

    // First, try invalid FG:
    result = fgData.GetFuncGroupState(FuncGroupId::INVALID, FuncGroupStateId::INVALID, someFgStateName);
    ASSERT_NE(result, StdReturnType::OK);

    // Try invalid state ID:
    result = fgData.GetFuncGroupState(testId, FuncGroupStateId::INVALID, someFgStateName);
    ASSERT_NE(result, StdReturnType::OK);
    ASSERT_STREQ(someFgStateName.AsStr(), "");

    // Add a state, try to get it with invalid inputs
    testStateId = fgData.FuncGroupState_GetOrCreate(fgStateTestName, testId);
    ASSERT_NE(testStateId, FuncGroupStateId::INVALID);
    // Try to read it to ensure insertion worked
    result = fgData.GetFuncGroupState(testId, testStateId, someFgStateName);
    // Check if reading actually works:
    ASSERT_EQ(result, StdReturnType::OK);
    ASSERT_STREQ(someFgStateName.AsStr(), fgStateTestName);
}

/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Test Translation: FuncGroupStateName from ID and the other way round.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, TranslateNameToFuncGroupStateIdAndBack)
{
    FuncGroupStateId testId;
    fga::FuncGroupStateArPath fgStateName;
    int rv = -1;
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    FillGroupsAndStates();
    // Translation for one group should be sufficient
    for (uint32_t i = 0; i < maxNrOfStates; i++)
    {
        testId = fgData.GetFuncGroupStateId(fgIds[0], fgStateNames[i]);
        ASSERT_EQ(testId, fgStateIds[i]);
        result = fgData.GetFuncGroupState(fgIds[0], fgStateIds[i], fgStateName);
        ASSERT_EQ(result, StdReturnType::OK);
        rv = strcmp(fgStateName.AsStr(), fgStateNames[i]);
        ASSERT_EQ(rv, 0);
    }
}

/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Test handling of OFF state.**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, OffState)
{
    // Set up: Add one Function Group
    fga::FuncGroupArPath testName;
    const char* fgTestName = "/FunctionGroups/MachineFG";
    EXPECT_EQ(fgData.InitMachineFGData(), StdReturnType::OK);
    FuncGroupId testId = fgData.FuncGroup_GetOrCreate(fgTestName);
    StdReturnType result = fgData.GetFuncGroup(testId, testName);
    ASSERT_EQ(result, StdReturnType::OK);
    // Get Off state from that group:
    FuncGroupStateId testStateId = fgData.FuncGroupState_GetOrCreate("/FunctionGroups/MachineFG/Off", testId);
    ASSERT_EQ(testStateId, FuncGroupStateId::OFF);

    // Try to get OFF state from non-existing group:
    testStateId = fgData.FuncGroupState_GetOrCreate("/FunctionGroups/MachineFG/Off", FuncGroupId::INVALID);
    ASSERT_EQ(testStateId, FuncGroupStateId::INVALID);

    // Try translation Name to ID:
    testStateId = fgData.GetFuncGroupStateId(testId, "/FunctionGroups/MachineFG/Off");
    ASSERT_EQ(testStateId, FuncGroupStateId::OFF);
    // Should not work for non-existing group
    testStateId = fgData.GetFuncGroupStateId(FuncGroupId::INVALID, "/FunctionGroups/MachineFG/Off");
    ASSERT_EQ(testStateId, FuncGroupStateId::INVALID);

    // Try translation ID to Name:
    fga::FuncGroupStateArPath fgTestStateName;
    result = fgData.GetFuncGroupState(testId, FuncGroupStateId::OFF, fgTestStateName);
    ASSERT_EQ(result, StdReturnType::OK);
    int rv = strcmp(fgTestStateName.AsStr(), "/FunctionGroups/MachineFG/Off");
    ASSERT_EQ(rv, 0);

    // Should not work for non-existing group
    result = fgData.GetFuncGroupState(FuncGroupId::INVALID, FuncGroupStateId::OFF, fgTestStateName);
    ASSERT_NE(result, StdReturnType::OK);
}

/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Test adding of Application Instances**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, AddAppInstIds)
{
    // 0. Test setup
    AppInstId testAppIds[maxNrOfAppInstances];
    uint32_t nrOfFirstValidId = static_cast<uint32_t>(AppInstId::FIRST_VALID_ID);
    AppInstId oneTooMuch = static_cast<AppInstId>(maxNrOfAppInstances + nrOfFirstValidId);
    // Fill array with IDs

    for (uint32_t i = nrOfFirstValidId; i < maxNrOfAppInstances + nrOfFirstValidId; i++)
    {
        testAppIds[i] = static_cast<AppInstId>(i);
    }
    FillGroupsAndStates();

    StdReturnType result = StdReturnType::GENERAL_ERROR;
    // Add maximum amount of AppIds to all FG and States
    for (uint32_t i = 0; i < maxNrOfGroups; i++)
    {
        for (uint32_t j = 0; j < maxNrOfStates; j++)
        {
            for (uint32_t k = 0; k < maxNrOfAppInstances; k++)
            {
                result = fgData.AddApplicationToState(fgIds[i], fgStateIds[j], testAppIds[k]);
                ASSERT_EQ(result, StdReturnType::OK);
            }
            // Try to add one more
            result = fgData.AddApplicationToState(fgIds[i], fgStateIds[j], oneTooMuch);
            ASSERT_NE(result, StdReturnType::OK);
        }
    }
}

/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Test adding of Application Instances - bad cases**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, AddAppInstIdsBadCase)
{
    AppInstId testAppIds[maxNrOfAppInstances];
    uint32_t nrOfFirstValidId = static_cast<uint32_t>(AppInstId::FIRST_VALID_ID);

    // Fill array with IDs

    for (uint32_t i = nrOfFirstValidId; i < maxNrOfAppInstances + nrOfFirstValidId; i++)
    {
        testAppIds[i] = static_cast<AppInstId>(i);
    }

    FillGroupsAndStates();

    StdReturnType result = fgData.AddApplicationToState(FuncGroupId::INVALID, fgStateIds[0], testAppIds[0]);
    ASSERT_NE(result, StdReturnType::OK);

    result = fgData.AddApplicationToState(fgIds[0], FuncGroupStateId::INVALID, testAppIds[0]);
    ASSERT_NE(result, StdReturnType::OK);

    result = fgData.AddApplicationToState(fgIds[0], fgStateIds[0], AppInstId::INVALID);
    ASSERT_NE(result, StdReturnType::OK);
}

/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Test reading out of Application Instance Configurations**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, ReadAppInstIds)
{
    // Test setup
    AppInstId testAppIds[maxNrOfAppInstances];
    uint32_t nrOfFirstValidId = static_cast<uint32_t>(AppInstId::FIRST_VALID_ID);
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    // Fill array with IDs

    for (uint32_t i = nrOfFirstValidId; i < maxNrOfAppInstances + nrOfFirstValidId; i++)
    {
        testAppIds[i] = static_cast<AppInstId>(i);
    }
    FillGroupsAndStates();

    // Test start
    AppInstId readOutArray[maxNrOfAppInstances];
    uint32_t readSize = 0;

    // Get list for empty state:
    result = fgData.GetListOfAppInstanceIDs(fgIds[0], fgStateIds[0], readOutArray, &readSize, maxNrOfAppInstances);
    ASSERT_EQ(result, StdReturnType::OK);
    ASSERT_EQ(readSize, 0u);
    for (uint32_t k = 0; k < maxNrOfAppInstances; k++)
    {
        result = fgData.AddApplicationToState(fgIds[0], fgStateIds[0], testAppIds[k]);
        ASSERT_EQ(result, StdReturnType::OK);
        // Read out current setup:
        result = fgData.GetListOfAppInstanceIDs(fgIds[0], fgStateIds[0], readOutArray, &readSize, maxNrOfAppInstances);
        ASSERT_EQ(result, StdReturnType::OK);
        ASSERT_EQ(readSize, k + 1);
        for (uint32_t i = 0; i < readSize; i++)
        {
            ASSERT_EQ(readOutArray[i], testAppIds[i]);
        }
    }
    // Get list for OFF state:
    result = fgData.GetListOfAppInstanceIDs(fgIds[0], FuncGroupStateId::OFF, readOutArray, &readSize, maxNrOfAppInstances);
    ASSERT_EQ(result, StdReturnType::OK);
    ASSERT_EQ(readSize, 0u);

    // Bad cases
    result = fgData.GetListOfAppInstanceIDs(fgIds[0], fgStateIds[0], readOutArray, &readSize, 0);
    ASSERT_NE(result, StdReturnType::OK);
    result = fgData.GetListOfAppInstanceIDs(fgIds[0], fgStateIds[0], readOutArray, &readSize, maxNrOfAppInstances - 1);
    ASSERT_NE(result, StdReturnType::OK);
    result = fgData.GetListOfAppInstanceIDs(FuncGroupId::INVALID, fgStateIds[0], readOutArray, &readSize, maxNrOfAppInstances);
    ASSERT_NE(result, StdReturnType::OK);
    result = fgData.GetListOfAppInstanceIDs(fgIds[0], FuncGroupStateId::INVALID, readOutArray, &readSize, maxNrOfAppInstances);
    ASSERT_NE(result, StdReturnType::OK);
    result = fgData.GetListOfAppInstanceIDs(fgIds[0], fgStateIds[0], nullptr, &readSize, maxNrOfAppInstances);
    ASSERT_NE(result, StdReturnType::OK);
    result = fgData.GetListOfAppInstanceIDs(fgIds[0], fgStateIds[0], readOutArray, nullptr, maxNrOfAppInstances);
    ASSERT_NE(result, StdReturnType::OK);
}
/// @page MFE_FGM_FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupData: Test of getting list of Function Group ID's**
///
/// @endverbatim
/// @}
TEST_F(MFE_FGM_FuncGroupData_UT, GetListOfFuncGroupIds)
{
    FuncGroupId readOutFGIdArray[maxNrOfGroups];
    uint32_t readSize = 0;
    FuncGroupId fgId = FuncGroupId::INVALID;
    FuncGroupStateId fgStId = FuncGroupStateId::INVALID;
    StdReturnType result = StdReturnType::GENERAL_ERROR;

    // Testcase 1 - create 2 FGs and validate GetListOfFuncGroupIds call.
    ASSERT_EQ(fgData.InitMachineFGData(), StdReturnType::OK);

    // Create Function Group  "MachineFG" with STARTUP, Running and Shutdown state
    fgId = fgData.FuncGroup_GetOrCreate("/FunctionGroups/MachineFG");
    ASSERT_NE(fgId, FuncGroupId::INVALID);

    fgStId = fgData.FuncGroupState_GetOrCreate("/FunctionGroups/MachineFG/Startup", fgId);
    ASSERT_NE(fgStId, FuncGroupStateId::INVALID);

    fgStId = fgData.FuncGroupState_GetOrCreate("Running", fgId);
    ASSERT_NE(fgStId, FuncGroupStateId::INVALID);

    fgStId = fgData.FuncGroupState_GetOrCreate("Shutdown", fgId);
    ASSERT_NE(fgStId, FuncGroupStateId::INVALID);

    // Create Function Group  "CruiseControl" with Parking and Highway states
    fgId = fgData.FuncGroup_GetOrCreate("CruiseControl");
    ASSERT_NE(fgId, FuncGroupId::INVALID);

    fgStId = fgData.FuncGroupState_GetOrCreate("Parking", fgId);
    ASSERT_NE(fgStId, FuncGroupStateId::INVALID);

    fgStId = fgData.FuncGroupState_GetOrCreate("Highway", fgId);
    ASSERT_NE(fgStId, FuncGroupStateId::INVALID);

    // Get list of available FG ID's
    result = fgData.GetListOfFuncGroupIds(readOutFGIdArray, &readSize, maxNrOfGroups);
    ASSERT_EQ(result, StdReturnType::OK);
    ASSERT_EQ(readSize, 2u);

    fga::FuncGroupArPath testName;
    int rv = -1;
    result = fgData.GetFuncGroup(readOutFGIdArray[0], testName);
    ASSERT_EQ(result, StdReturnType::OK);
    rv = strcmp(testName.AsStr(), "/FunctionGroups/MachineFG");
    ASSERT_EQ(rv, 0);

    result = fgData.GetFuncGroup(readOutFGIdArray[1], testName);
    ASSERT_EQ(result, StdReturnType::OK);
    rv = strcmp(testName.AsStr(), "CruiseControl");
    ASSERT_EQ(rv, 0);

    // Testcase 2 - passing nullptr to funcGroupIdList
    result = fgData.GetListOfFuncGroupIds(nullptr, &readSize, maxNrOfGroups);
    ASSERT_EQ(result, StdReturnType::INVALID_ARGUMENTS);

    // Testcase 3 - passing zero to funcGroupIdListSize
    result = fgData.GetListOfFuncGroupIds(readOutFGIdArray, nullptr, maxNrOfGroups);
    ASSERT_EQ(result, StdReturnType::INVALID_ARGUMENTS);

    // Testcase 4 - passing zero to maxNrOfGroups
    result = fgData.GetListOfFuncGroupIds(readOutFGIdArray, &readSize, 0);
    ASSERT_EQ(result, StdReturnType::INVALID_ARGUMENTS);

    // Testcase 5 - passing nullptr to funcGroupIdList and funcGroupIdListSize
    result = fgData.GetListOfFuncGroupIds(nullptr, nullptr, maxNrOfGroups);
    ASSERT_EQ(result, StdReturnType::INVALID_ARGUMENTS);

    // Testcase 6 - passing invalid values to all args
    result = fgData.GetListOfFuncGroupIds(nullptr, nullptr, 0);
    ASSERT_EQ(result, StdReturnType::INVALID_ARGUMENTS);
}

} // namespace testing
} // namespace exm
