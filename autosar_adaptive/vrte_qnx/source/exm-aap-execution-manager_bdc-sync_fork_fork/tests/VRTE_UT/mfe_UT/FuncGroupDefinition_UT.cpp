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
/// @file      FuncGroupDefinition_UT.cpp
/// @brief     Unit tests for the FuncGroupDefinition class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"

#define private public

#include "mfe/FuncGroupDefinition.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "utils/MachineFGData.hpp"
namespace exm
{
namespace testing
{

/// @class    FuncGroupDefinition_UT
/// @brief   Fixture for testing the mfe_unit - FuncGroupDefinition
///
/// @page FuncGroupDefinition_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FuncGroupDefinition_UT
///      :id: TS_UT_FuncGroupDefinition
///      :status: accepted
///      :tests: SC_EXM_MFE
///      :tags:
///         test_equi_class,
///         test_boundary,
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
///         This unit test case is to verify the functionalities of FuncGroupDefinition_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FuncGroupDefinition_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase |
///         +=====================+==============+==================================+=================================================================+
///         | state               | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `GetIndexFromStateId_BoundaryCheckMin`_ |
///         |                     |              |                                  | | -1: `GetIndexFromStateId_InvalidId`_ | | | | | |
///         INT16_MAX: `GetIndexFromStateId_BoundaryCheckMax`_            |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | index_value         | Valid        | [0 <= UINT32_MAX]                | | -1: `GetStateIdFromIndex_BoundaryMin`_ | | | | | |
///         0: `GetStateIdFromIndex_Passes`_                              | |                     |              | | | UINT32_MAX:
///         `GetStateIdFromIndex_BoundaryMax`_                |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: FuncGroupDefinition_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FuncGroupDefinition_UT : public ::testing::Test
{
public:
    FuncGroupDefinition_UT() {}
    virtual ~FuncGroupDefinition_UT() {}

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        fgdf = new mfe::FuncGroupDefinition();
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
        delete fgdf;
    }

    mfe::FuncGroupDefinition* fgdf;
};

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AddStateToGroup fails due to nullptr**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, AddStateToGroup_Nullptr)
{
    EXPECT_EQ(fgdf->AddStateToGroup(nullptr), FuncGroupStateId::INVALID);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AddStateToGroup add FG State "OFF"**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, AddStateToGroup_FGSOFF)
{
    EXPECT_EQ(fgdf->SetFuncGroupName("/FunctionGroups/MachineFG"), StdReturnType::OK);
    EXPECT_EQ(fgdf->AddStateToGroup("/FunctionGroups/MachineFG/Off"), FuncGroupStateId::OFF);
}

// /// @page FuncGroupDefinition_TestCases
// /// @{
// /// @verbatim embed:rst:leading-slashes
// /// **Test case: AddStateToGroup and GetFuncGroupStateId while FG State name having prefix "off"**
// ///
// /// @endverbatim
// /// @}
// TEST_F(FuncGroupDefinition_UT, FGStateStartingWithOff)
// {
//     pipc_sa::shmem::MappedPtr<MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};
//     machineFgDataMap.create(0640U);
//     const char* stateName = "/FunctionGroups/MachineFG/Startup";
//     strcpy(machineFgDataMap->StartupState, stateName);

//     FuncGroupStateId id_add, id_get;

//     EXPECT_EQ(fgdf->SetFuncGroupName("/FunctionGroups/MachineFG"), StdReturnType::OK);

//     id_add = fgdf->AddStateToGroup(machineFgDataMap->StartupState);
//     EXPECT_EQ(id_add, FuncGroupStateId::FIRST_VALID_ID);

//     id_add = fgdf->AddStateToGroup("/FunctionGroups/MachineFG/Off");
//     ASSERT_NE(id_add, FuncGroupStateId::INVALID);
//     EXPECT_EQ(id_add, FuncGroupStateId::OFF);

//     id_get = fgdf->GetFuncGroupStateId("/FunctionGroups/MachineFG/Off");
//     ASSERT_NE(id_get, FuncGroupStateId::INVALID);
//     EXPECT_EQ(id_add, FuncGroupStateId::OFF);
//     EXPECT_EQ(id_add, id_get) << "for 'Off' AddStateToGroup and GetFuncGroupStateId ids are same";
// }

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AddStateToGroup fails due to too many states being used**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, AddStateToGroup_EmptyName)
{
    fgdf->usedStates = 0;
    EXPECT_EQ(fgdf->SetFuncGroupName("/FunctionGroups/MachineFG"), StdReturnType::OK);
    EXPECT_EQ(fgdf->AddStateToGroup(""), FuncGroupStateId::INVALID);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AddStateToGroup fails due to too many states being used**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, AddStateToGroup_TooManyStates)
{
    fgdf->usedStates = mfe::MAX_STATES_PER_FG;
    EXPECT_EQ(fgdf->AddStateToGroup("FG_Other"), FuncGroupStateId::INVALID);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AddStateToGroup passes - and trying to add state again, retrieves existing ID**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, AddStateToGroup_Passes)
{
    fgdf->usedStates = 0;
    EXPECT_EQ(fgdf->AddStateToGroup("FG_Other"), FuncGroupStateId::FIRST_VALID_ID);
    EXPECT_EQ(fgdf->usedStates, 1);
    EXPECT_EQ(fgdf->AddStateToGroup("FG_Other"), FuncGroupStateId::FIRST_VALID_ID);
    EXPECT_EQ(fgdf->usedStates, 1);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AddApplicationToState fails - and trying to add state again, retrieves existing ID**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, AddApplicationToState_Fails)
{
    fgdf->usedStates = 0;
    EXPECT_EQ(fgdf->AddApplicationToState(FuncGroupStateId::FIRST_VALID_ID, AppInstId::FIRST_VALID_ID), StdReturnType::INVALID_ARGUMENTS);
    EXPECT_EQ(fgdf->states[0].usedAppInstances, 0);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AddApplicationToState fails - and trying to add state again, retrieves existing ID**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, AddApplicationToState_Passes)
{
    fgdf->usedStates = 1;
    EXPECT_EQ(fgdf->AddApplicationToState(FuncGroupStateId::FIRST_VALID_ID, AppInstId::FIRST_VALID_ID), StdReturnType::OK);
    EXPECT_EQ(fgdf->states[0].usedAppInstances, 1);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AAddApplicationToState fails - and trying to add state again, retrieves existing ID**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetListOfAppInstanceIDs_Nullptr)
{
    FuncGroupStateId funcGroupStateId = FuncGroupStateId::OFF;
    AppInstId appInstIdList = AppInstId::FIRST_VALID_ID;
    uint32_t appInstIdListMaxSize = 10;

    EXPECT_EQ(
            fgdf->GetListOfAppInstanceIDs(funcGroupStateId, &appInstIdList, nullptr, appInstIdListMaxSize),
            StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AddApplicationToState passes - FG State "OFF"**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetListOfAppInstanceIDs_FGOff)
{
    FuncGroupStateId funcGroupStateId = FuncGroupStateId::OFF;
    AppInstId appInstIdList = AppInstId::FIRST_VALID_ID;
    uint32_t appInstIdListSize = 10;
    uint32_t appInstIdListMaxSize = 10;

    EXPECT_EQ(fgdf->GetListOfAppInstanceIDs(funcGroupStateId, &appInstIdList, &appInstIdListSize, appInstIdListMaxSize), StdReturnType::OK);
    EXPECT_EQ(appInstIdListSize, 0);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AddApplicationToState fails - and trying to add state again, retrieves existing ID**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetListOfAppInstanceIDs_NoUsedState)
{
    FuncGroupStateId funcGroupStateId = FuncGroupStateId::FIRST_VALID_ID;
    AppInstId appInstIdList = AppInstId::FIRST_VALID_ID;
    uint32_t appInstIdListSize = 10;
    uint32_t appInstIdListMaxSize = 10;

    fgdf->usedStates = 0;
    EXPECT_EQ(
            fgdf->GetListOfAppInstanceIDs(funcGroupStateId, &appInstIdList, &appInstIdListSize, appInstIdListMaxSize),
            StdReturnType::INVALID_ARGUMENTS);
    EXPECT_EQ(appInstIdListSize, 10);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AddApplicationToState passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetListOfAppInstanceIDs_Passes)
{
    FuncGroupStateId funcGroupStateId = FuncGroupStateId::FIRST_VALID_ID;
    AppInstId appInstIdList = AppInstId::FIRST_VALID_ID;
    uint32_t appInstIdListSize = 10;
    uint32_t appInstIdListMaxSize = 10;

    fgdf->usedStates = 1;
    EXPECT_EQ(fgdf->GetListOfAppInstanceIDs(funcGroupStateId, &appInstIdList, &appInstIdListSize, appInstIdListMaxSize), StdReturnType::OK);
    EXPECT_EQ(appInstIdListSize, fgdf->states[0].usedAppInstances);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetListOfStateIDs fails at nullptr**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetListOfStateIDs_Nullptr)
{
    fgdf->usedStates = 0;
    fgdf->AddStateToGroup("A");

    FuncGroupStateId stateIds[10];
    uint32_t stateIdsMaxSize = 10;

    EXPECT_EQ(fgdf->GetListOfStateIDs(stateIds, nullptr, stateIdsMaxSize), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetListOfStateIDs passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetListOfStateIDs_returnAllState)
{
    fgdf->usedStates = 0;
    fgdf->AddStateToGroup("A");
    fgdf->AddStateToGroup("B");
    fgdf->AddStateToGroup("C");

    FuncGroupStateId stateIds[10];
    uint32_t stateIdsSize;
    uint32_t stateIdsMaxSize = 10;

    fgdf->GetListOfStateIDs(stateIds, &stateIdsSize, stateIdsMaxSize);

    EXPECT_EQ(stateIdsSize, 3) << " wrong returned size";
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: RemoveApplicationFromState fails when state doesn't exist**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, RemoveApplicationFromState_noSuchState)
{
    fgdf->usedStates = 0;
    EXPECT_EQ(
            fgdf->RemoveApplicationFromState(FuncGroupStateId::FIRST_VALID_ID, AppInstId::FIRST_VALID_ID),
            StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: RemoveApplicationFromState actually removes an application**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, RemoveApplicationFromState_removeApp)
{
    fgdf->usedStates = 0;
    AppInstId appInstIdList[10];
    uint32_t appInstIdListSize;
    uint32_t appInstIdListMaxSize = 10;

    FuncGroupStateId state = fgdf->AddStateToGroup("A");
    fgdf->AddApplicationToState(state, AppInstId::FIRST_VALID_ID);

    fgdf->GetListOfAppInstanceIDs(state, appInstIdList, &appInstIdListSize, appInstIdListMaxSize);

    EXPECT_EQ(appInstIdListSize, 1);
    fgdf->RemoveApplicationFromState(state, AppInstId::FIRST_VALID_ID);

    fgdf->GetListOfAppInstanceIDs(state, appInstIdList, &appInstIdListSize, appInstIdListMaxSize);
    EXPECT_EQ(appInstIdListSize, 0) << " number of App inst ids is not 0";
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: RemoveStateFromGroup fails due to nullptr**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, RemoveStateFromGroup_Nullptr)
{
    EXPECT_EQ(fgdf->RemoveStateFromGroup(nullptr), StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: RemoveStateFromGroup remove FG State "OFF" fails, "OFF" can't be removed**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, RemoveStateFromGroup_FGSOFF)
{
    EXPECT_EQ(fgdf->SetFuncGroupName("/FunctionGroups/MachineFG"), StdReturnType::OK);
    EXPECT_EQ(fgdf->RemoveStateFromGroup("/FunctionGroups/MachineFG/Off"), StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: RemoveStateFromGroup actually removes a state**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, RemoveStateFromGroup_remove1State)
{
    fgdf->usedStates = 0;
    FuncGroupStateId AId = fgdf->AddStateToGroup("A");
    FuncGroupStateId BId = fgdf->AddStateToGroup("B");
    FuncGroupStateId CId = fgdf->AddStateToGroup("C");

    FuncGroupStateId BId2 = fgdf->GetFuncGroupStateId("B");
    EXPECT_EQ(BId, BId2) << " state 'B' wasn't added properly";

    fgdf->RemoveStateFromGroup("B");
    BId2 = fgdf->GetFuncGroupStateId("B");

    EXPECT_EQ(BId2, FuncGroupStateId::INVALID) << " state 'B' wasn't removed properly, id is not INVALID";
    EXPECT_EQ(fgdf->GetFuncGroupStateId("A"), AId) << " state id for 'A' no longer valid after 'B' removal";
    EXPECT_EQ(fgdf->GetFuncGroupStateId("C"), CId) << " state id for 'C' no longer valid after 'B' removal";
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupState fails - FG State "OFF"**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetFuncGroupState_FGOff)
{
    FuncGroupStateId funcGroupStateId = FuncGroupStateId::OFF;
    fga::FuncGroupStateArPath funcGroupState;

    EXPECT_EQ(fgdf->SetFuncGroupName("/FunctionGroups/MachineFG"), StdReturnType::OK);
    EXPECT_EQ(fgdf->GetFuncGroupState(funcGroupStateId, funcGroupState), StdReturnType::OK);
    ASSERT_STREQ(funcGroupState.AsStr(), "/FunctionGroups/MachineFG/Off");
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: RemoveStateFromGroup fails when state doesn't exist**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, RemoveStateFromGroup_noSuchState)
{
    fgdf->usedStates = 0;
    FuncGroupStateId AId = fgdf->AddStateToGroup("A");
    FuncGroupStateId BId = fgdf->AddStateToGroup("B");
    FuncGroupStateId CId = fgdf->AddStateToGroup("C");

    EXPECT_EQ(fgdf->RemoveStateFromGroup("D"), StdReturnType::GENERAL_ERROR);
    (void)AId;
    (void)BId;
    (void)CId;
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupState fails - no usedStates**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetFuncGroupState_NoUsedStates)
{
    FuncGroupStateId funcGroupStateId = FuncGroupStateId::FIRST_VALID_ID;
    fga::FuncGroupStateArPath funcGroupState;
    fgdf->usedStates = 0;

    EXPECT_EQ(fgdf->GetFuncGroupState(funcGroupStateId, funcGroupState), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupState passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetFuncGroupState_Passes)
{
    FuncGroupStateId funcGroupStateId = FuncGroupStateId::FIRST_VALID_ID;
    fga::FuncGroupStateArPath funcGroupState;
    fgdf->usedStates = 1;
    const char* test_name = "FG_TEST";
    fgdf->states[0].name.TrySetNonEmptyStr(test_name);

    EXPECT_EQ(fgdf->GetFuncGroupState(funcGroupStateId, funcGroupState), StdReturnType::OK);
    ASSERT_STREQ(funcGroupState.AsStr(), test_name);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupStateId fails due to nullptr**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetFuncGroupStateId)
{
    EXPECT_EQ(fgdf->GetFuncGroupStateId(nullptr), FuncGroupStateId::INVALID);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupStateId - FG State OFF**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetFuncGroupStateId_FGOff)
{
    EXPECT_EQ(fgdf->SetFuncGroupName("/FunctionGroups/MachineFG"), StdReturnType::OK);
    EXPECT_EQ(fgdf->GetFuncGroupStateId("/FunctionGroups/MachineFG/Off"), FuncGroupStateId::OFF);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupStateId fails due to no existing states**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetFuncGroupStateId_NoStates)
{
    fgdf->usedStates = 0;
    const char* test_name = "FG_TEST";

    EXPECT_EQ(fgdf->GetFuncGroupStateId(test_name), FuncGroupStateId::INVALID);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupStateId fails due to name not existing**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetFuncGroupStateId_WrongName)
{
    fgdf->usedStates = 1;
    const char* test_name = "FG_TEST";

    EXPECT_EQ(fgdf->GetFuncGroupStateId(test_name), FuncGroupStateId::INVALID);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupStateId passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetFuncGroupStateId_Passes)
{
    fgdf->usedStates = 1;
    const char* test_name = "FG_TEST";
    fgdf->states[0].name.TrySetNonEmptyStr(test_name);

    EXPECT_EQ(fgdf->GetFuncGroupStateId(test_name), FuncGroupStateId::FIRST_VALID_ID);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupName passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetFuncGroupName_Passes)
{
    fga::FuncGroupArPath funcGroupName;

    const char* test_name = "FG_TEST";
    fgdf->name.TrySetNonEmptyStr(test_name);

    EXPECT_EQ(fgdf->GetFuncGroupName(funcGroupName), StdReturnType::OK);
    ASSERT_STREQ(funcGroupName.AsStr(), test_name);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupName fails due to name is empty**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetFuncGroupName_failsNameEmpty)
{
    fga::FuncGroupArPath funcGroupName;

    EXPECT_EQ(fgdf->GetFuncGroupName(funcGroupName), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: HasName fails due to nullptr**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, HasName_Nullptr)
{
    char* groupNam = nullptr;

    EXPECT_EQ(fgdf->HasName(groupNam), false);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: HasName fails due to name not existing**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, HasName_Fails)
{
    const char* groupNam = "FG_TEST";

    EXPECT_EQ(fgdf->HasName(groupNam), false);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: HasName passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, HasName_Passes)
{
    const char* groupNam = "FG_TEST";
    fgdf->name.TrySetNonEmptyStr(groupNam);

    EXPECT_EQ(fgdf->HasName(groupNam), true);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetIndexFromStateId fails due to invalid ID**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetIndexFromStateId_InvalidID)
{
    EXPECT_EQ(fgdf->GetIndexFromStateId(FuncGroupStateId::INVALID), mfe::MAX_STATES_PER_FG);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetIndexFromStateId passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetIndexFromStateId_Passes)
{
    EXPECT_EQ(fgdf->GetIndexFromStateId(FuncGroupStateId::FIRST_VALID_ID), 0);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the funcGroupStateId parameter of the GetIndexFromStateId method**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetIndexFromStateId_BoundaryCheckMax)
{
    EXPECT_NE(fgdf->GetIndexFromStateId(static_cast<exm::FuncGroupStateId>(INT16_MAX)), 0);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check of the funcGroupStateId parameter of the GetIndexFromStateId method**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetIndexFromStateId_InvalidId)
{
    EXPECT_EQ(fgdf->GetIndexFromStateId(static_cast<exm::FuncGroupStateId>(-1)), mfe::MAX_STATES_PER_FG);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the funcGroupStateId parameter of the GetIndexFromStateId method**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetIndexFromStateId_BoundaryCheckMin)
{
    EXPECT_EQ(fgdf->GetIndexFromStateId(static_cast<exm::FuncGroupStateId>(INT16_MIN)), mfe::MAX_STATES_PER_FG);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetFuncGroupName fails due to nullptr**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, SetFuncGroupName_Nullptr)
{
    EXPECT_EQ(fgdf->SetFuncGroupName(nullptr), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetFuncGroupName fails due to empty FG name**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, SetFuncGroupName_EmptyName)
{
    EXPECT_EQ(fgdf->SetFuncGroupName(""), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetFuncGroupName fails due to FG name being too long**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, SetFuncGroupName_NameTooLarge)
{
    char fg_name[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH + 2];

    for (uint32_t i = 0U; i < utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH + 2; i++)
    {
        fg_name[i] = 65;
    }
    fg_name[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH + 1] = 0;

    EXPECT_EQ(fgdf->SetFuncGroupName(fg_name), StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetFuncGroupName passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, SetFuncGroupName_Passes)
{
    const char* funcGroupName = "FG_TEST";
    EXPECT_EQ(fgdf->SetFuncGroupName(funcGroupName), StdReturnType::OK);
    ASSERT_STREQ(fgdf->name.AsStr(), funcGroupName);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetStateIdFromIndex passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetStateIdFromIndex_Passes)
{
    fgdf->usedStates = 1;
    EXPECT_EQ(fgdf->GetStateIdFromIndex(0), FuncGroupStateId::FIRST_VALID_ID);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the index_value parameter of the GetStateIdFromIndex method**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetStateIdFromIndex_BoundaryMax)
{
    fgdf->usedStates = 1;
    EXPECT_EQ(fgdf->GetStateIdFromIndex(UINT32_MAX), FuncGroupStateId::INVALID);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the index_value parameter of the GetStateIdFromIndex method**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetStateIdFromIndex_BoundaryMin)
{
    fgdf->usedStates = 1;
    EXPECT_NE(fgdf->GetStateIdFromIndex(-1), FuncGroupStateId::FIRST_VALID_ID);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail GetStateIdFromIndex when passing index that is too large.**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, FailGetStateIdFromIndexWhenPassingIndexThatIsTooLarge)
{
    fgdf->usedStates = 1;
    EXPECT_EQ(fgdf->GetStateIdFromIndex(10), FuncGroupStateId::INVALID);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ResetAllFields Passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, ResetAllFields_Passes)
{
    fgdf->usedStates = 0;
    fgdf->AddStateToGroup("A");
    fgdf->AddStateToGroup("B");
    fgdf->AddStateToGroup("C");

    FuncGroupStateId stateIds[10];
    uint32_t stateIdsSize;
    uint32_t stateIdsMaxSize = 10;

    fgdf->GetListOfStateIDs(stateIds, &stateIdsSize, stateIdsMaxSize);
    EXPECT_EQ(stateIdsSize, 3) << " wrong returned size";

    fgdf->ResetAllFields();

    fgdf->GetListOfStateIDs(stateIds, &stateIdsSize, stateIdsMaxSize);
    EXPECT_EQ(stateIdsSize, 0) << " wrong returned size";

    EXPECT_EQ(fgdf->HasName(""), true) << " wrong name";
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: CheckDependencyError fails**
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     CheckDependencyError with invalid parameters                          INVALID_ARGUMENTS
///     2     CheckDependencyError with valid parameters                            OK
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, CheckDependencyError)
{
    EXPECT_EQ(fgdf->CheckDependencyError(FuncGroupStateId::INVALID, AppInstId::INVALID), StdReturnType::INVALID_ARGUMENTS);
    fgdf->usedStates = 1;
    fgdf->AddApplicationToState(FuncGroupStateId::FIRST_VALID_ID, AppInstId::FIRST_VALID_ID);
    EXPECT_EQ(fgdf->CheckDependencyError(FuncGroupStateId::FIRST_VALID_ID, AppInstId::FIRST_VALID_ID), StdReturnType::OK);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail AllRemoveApplicationFromState due to RemoveApplication failed.**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, FailAllRemoveApplicationFromStateDueToRemoveApplicationFailed)
{
    AppInstId application = AppInstId::FIRST_VALID_ID;

    fgdf->usedStates = 1;

    EXPECT_EQ(fgdf->AllRemoveApplicationFromState(application), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetListOfAllAppInstanceIDs returns INVALID_ARGUMENTS**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetListOfAllAppInstanceIDs_Invalid)
{
    StdReturnType ret;
    AppInstId appInstIdList = AppInstId::FIRST_VALID_ID;
    uint32_t appInstIdListMaxSize = 10;

    ret = fgdf->GetListOfAllAppInstanceIDs(&appInstIdList, nullptr, appInstIdListMaxSize);
    EXPECT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Error getting list of AppInstance in GetListOfAllAppInstanceIDs**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetListOfAllAppInstanceIDs_GetListErr)
{
    StdReturnType ret;
    AppInstId appInstIdList = AppInstId::FIRST_VALID_ID;
    uint32_t appInstIdListSize = 1;
    uint32_t appInstIdListMaxSize = 1;
    fgdf->states[0].usedAppInstances = 2;

    fgdf->usedStates = 1;
    ret = fgdf->GetListOfAllAppInstanceIDs(&appInstIdList, &appInstIdListSize, appInstIdListMaxSize);
    EXPECT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetListOfAllAppInstanceIDs returns OK**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, GetListOfAllAppInstanceIDs_Passes)
{
    StdReturnType ret;
    AppInstId appInstIdList = AppInstId::FIRST_VALID_ID;
    uint32_t appInstIdListSize = 10;
    uint32_t appInstIdListMaxSize = 10;
    fgdf->usedStates = 10;

    ret = fgdf->GetListOfAllAppInstanceIDs(&appInstIdList, &appInstIdListSize, appInstIdListMaxSize);
    EXPECT_EQ(ret, StdReturnType::OK);
}

} // namespace testing
} // namespace exm
