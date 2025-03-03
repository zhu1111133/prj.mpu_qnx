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
/// @file      FuncGroupData_UT.cpp
/// @brief     Unit tests for the FuncGroupData class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"

#define private public

#include "mfe/FuncGroupData.hpp"

namespace exm
{
namespace testing
{

/// @brief   Fixture for testing the mfe_unit - FuncGroupData

/// @page FuncGroupData_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FuncGroupData_UT
///      :id: TS_UT_FuncGroupData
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
///         This unit test case is to verify the functionalities of FuncGroupData_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FuncGroupData_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | funcGroupId         | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `BoundaryGroupIDMIN`_                              |
///         |                     |              |                                  | | -1: `GroupIDInvalid`_                                         |
///         |                     |              |                                  | | INT16_MAX: `BoundaryGroupIDMAX`_                              |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | index_value         | Valid        | [0 <= UINT32_MAX]                | | -1: `BoundaryIndexMIN`_                                       |
///         |                     |              |                                  | | 0: `GetGroupIdFromIndex_Passes`_                              |
///         |                     |              |                                  | | UINT32_MAX: `BoundaryIndexMAX`_                               |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: FuncGroupData_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    FuncGroupData_UT
class FuncGroupData_UT : public ::testing::Test
{
public:
    FuncGroupData_UT() {}
    virtual ~FuncGroupData_UT() {}

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        fgd = new mfe::FuncGroupData();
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
        delete fgd;
    }

    mfe::FuncGroupData* fgd;
};

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetListOfAppInstanceIDs fails**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, GetListOfAppInstanceIDs_Fails)
{
    FuncGroupId funcGroupId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGroupStateId = FuncGroupStateId::OFF;
    AppInstId appInstIdList = AppInstId::FIRST_VALID_ID;
    uint32_t appInstIdListSize = 10;
    uint32_t appInstIdListMaxSize = 10;

    fgd->m_usedFunctionGroups = 0;

    StdReturnType rv =
            fgd->GetListOfAppInstanceIDs(funcGroupId, funcGroupStateId, &appInstIdList, &appInstIdListSize, appInstIdListMaxSize);

    ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetListOfAppInstanceIDs passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, GetListOfAppInstanceIDs_Passes)
{
    FuncGroupId funcGroupId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGroupStateId = FuncGroupStateId::OFF;
    AppInstId appInstIdList = AppInstId::FIRST_VALID_ID;
    uint32_t appInstIdListSize = 10;
    uint32_t appInstIdListMaxSize = 10;

    fgd->m_usedFunctionGroups = 10;

    StdReturnType rv =
            fgd->GetListOfAppInstanceIDs(funcGroupId, funcGroupStateId, &appInstIdList, &appInstIdListSize, appInstIdListMaxSize);

    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroup fails due to FuctionGroupId index is out of list range**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, GetFuncGroup_Fails)
{
    FuncGroupId funcGroupId = FuncGroupId::FIRST_VALID_ID;
    fga::FuncGroupArPath funcGroup;

    fgd->m_usedFunctionGroups = 0;

    StdReturnType rv = fgd->GetFuncGroup(funcGroupId, funcGroup);

    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroup failes due to Disabled FunctionGroupId**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, GetFuncGroup_DisabledID)
{
    FuncGroupId funcGroupId = FuncGroupId::FIRST_VALID_ID;
    fga::FuncGroupArPath funcGroup;

    fgd->m_usedFunctionGroups = 2;

    StdReturnType rv = fgd->GetFuncGroup(funcGroupId, funcGroup);

    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupId fails due to nullptr**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, GetFuncGroupId_FailsDueToNullptr)
{
    ASSERT_EQ(fgd->GetFuncGroupId(nullptr), FuncGroupId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupId fails due to empty function group**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, GetFuncGroupId_FailsDueToEmptyFunctionGroup)
{
    fgd->m_usedFunctionGroups = 0;
    ASSERT_EQ(fgd->GetFuncGroupId(""), FuncGroupId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupId fails due to wrong name**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, GetFuncGroupId_FailsDueWrongName)
{
    fgd->m_usedFunctionGroups = 1;
    char testName[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = {"FUNC_GROUP_NAME_WRONG"};

    fgd->data[0].name.TrySetNonEmptyStr("FUNC_GROUP_NAME");

    ASSERT_EQ(fgd->GetFuncGroupId(testName), FuncGroupId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupId passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, GetFuncGroupId_Passes)
{
    fgd->m_usedFunctionGroups = 1;
    char testName[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = {"FUNC_GROUP_NAME"};

    fgd->data[0].name.TrySetNonEmptyStr("FUNC_GROUP_NAME");

    ASSERT_EQ(fgd->GetFuncGroupId(testName), FuncGroupId::FIRST_VALID_ID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetFuncGroupState fails due to invalid arguments**
///
/// @endverbatim
/// @}
/// test for GetFuncGroupState fails due to invalid arguments
TEST_F(FuncGroupData_UT, GetFuncGroupState_Fails)
{
    FuncGroupId funcGroupId = FuncGroupId::INVALID;
    FuncGroupStateId funcGroupStateId = FuncGroupStateId::FIRST_VALID_ID;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_EQ(fgd->GetFuncGroupState(funcGroupId, funcGroupStateId, fgStateName), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupState passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, GetFuncGroupState_Passes)
{
    FuncGroupId funcGroupId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGroupStateId = FuncGroupStateId::INTRANSITION;
    fga::FuncGroupStateArPath funcGroupState;

    fgd->m_usedFunctionGroups = 1;

    ASSERT_NE(fgd->GetFuncGroupState(funcGroupId, funcGroupStateId, funcGroupState), StdReturnType::OK);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetFuncGroupStateId passes**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, GetFuncGroupStateId_Passes)
{
    FuncGroupId funcGroupId = FuncGroupId::FIRST_VALID_ID;
    fgd->m_usedFunctionGroups = 1;

    ASSERT_EQ(fgd->GetFuncGroupStateId(funcGroupId, nullptr), FuncGroupStateId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetFuncGroupStateId fails due to invalid FuncGroupId**
///
/// @endverbatim
/// @}
/// test for GetFuncGroupStateId fails due to invalid FuncGroupId
TEST_F(FuncGroupData_UT, GetFuncGroupStateId_Fails)
{
    FuncGroupId funcGroupId = FuncGroupId::INVALID;
    const char* const funcGroupState = "";
    ASSERT_EQ(fgd->GetFuncGroupStateId(funcGroupId, funcGroupState), FuncGroupStateId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for AddApplicationToState fails**
///
/// @endverbatim
/// @}
/// test for AddApplicationToState fails
TEST_F(FuncGroupData_UT, AddApplicationToState_Fails)
{
    FuncGroupId funcGroupId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId state = FuncGroupStateId::FIRST_VALID_ID;
    AppInstId application = AppInstId::FIRST_VALID_ID;

    fgd->m_usedFunctionGroups = 0;

    ASSERT_EQ(fgd->AddApplicationToState(funcGroupId, state, application), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for AddApplicationToState passes**
///
/// @endverbatim
/// @}
/// test for AddApplicationToState passes
TEST_F(FuncGroupData_UT, AddApplicationToState_Passes)
{
    FuncGroupId funcGroupId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId state = FuncGroupStateId::FIRST_VALID_ID;
    AppInstId application = AppInstId::FIRST_VALID_ID;

    fgd->m_usedFunctionGroups = 1;
    fgd->data[0].usedStates = 1;

    ASSERT_EQ(fgd->AddApplicationToState(funcGroupId, state, application), StdReturnType::OK);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for RemoveApplicationFromState passes**
///
/// @endverbatim
/// @}
// test for RemoveApplicationFromState passes
TEST_F(FuncGroupData_UT, RemoveApplicationFromState_Passes)
{
    fgd->m_usedFunctionGroups = 0;
    AppInstId application = AppInstId::FIRST_VALID_ID;
    FuncGroupId A = fgd->FuncGroup_GetOrCreate("A");
    FuncGroupStateId S = fgd->FuncGroupState_GetOrCreate("State0", A);

    fgd->AddApplicationToState(A, S, application);
    ASSERT_EQ(fgd->RemoveApplicationFromState(A, S, application), StdReturnType::OK);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for RemoveApplicationFromState fails**
///
/// @endverbatim
/// @}
// test for RemoveApplicationFromState fails
TEST_F(FuncGroupData_UT, RemoveApplicationFromState_NoSuchApp)
{
    fgd->m_usedFunctionGroups = 0;
    AppInstId application = AppInstId::FIRST_VALID_ID;
    FuncGroupId A = fgd->FuncGroup_GetOrCreate("A");
    FuncGroupStateId S = fgd->FuncGroupState_GetOrCreate("State0", A);

    ASSERT_EQ(fgd->RemoveApplicationFromState(A, S, application), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for RemoveApplicationFromState fails due to invalid index**
///
/// @endverbatim
/// @}
// test for RemoveApplicationFromState fails due to invalid index
TEST_F(FuncGroupData_UT, RemoveApplicationFromState_failsInvalidIndex)
{
    fgd->m_usedFunctionGroups = 0;
    AppInstId application = AppInstId::FIRST_VALID_ID;
    FuncGroupId fgId = static_cast<FuncGroupId>(1);
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;

    ASSERT_EQ(fgd->RemoveApplicationFromState(fgId, fgsId, application), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetIndexFromGroupId fails**
///
/// @endverbatim
/// @}
/// test for GetIndexFromGroupId fails
TEST_F(FuncGroupData_UT, GetIndexFromGroupId_Fails)
{
    ASSERT_EQ(fgd->GetIndexFromGroupId(FuncGroupId::INVALID), utils::MAX_FUNC_GROUP);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the funcGroupId parameter of the GetIndexFromGroupId method**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, BoundaryGroupIDMAX)
{
    ASSERT_NE(fgd->GetIndexFromGroupId(static_cast<exm::FuncGroupId>(INT16_MAX)), utils::MAX_FUNC_GROUP);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check of the funcGroupId parameter of the GetIndexFromGroupId method**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, GroupIDInvalid)
{
    ASSERT_EQ(fgd->GetIndexFromGroupId(static_cast<exm::FuncGroupId>(-1)), utils::MAX_FUNC_GROUP);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the funcGroupId parameter of the GetIndexFromGroupId method**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, BoundaryGroupIDMIN)
{
    ASSERT_EQ(fgd->GetIndexFromGroupId(static_cast<exm::FuncGroupId>(INT16_MIN)), utils::MAX_FUNC_GROUP);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for FuncGroup_GetOrCreate passes**
///
/// @endverbatim
/// @}
/// test for FuncGroup_GetOrCreate passes
TEST_F(FuncGroupData_UT, FuncGroup_GetOrCreate_Passes)
{
    ASSERT_NE(fgd->FuncGroup_GetOrCreate("FUNC_GROUP"), FuncGroupId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for FuncGroup_GetOrCreate fails**
///
/// @endverbatim
/// @}
/// test for FuncGroup_GetOrCreate fails
TEST_F(FuncGroupData_UT, FuncGroup_GetOrCreate_Fails)
{
    ASSERT_EQ(fgd->FuncGroup_GetOrCreate(nullptr), FuncGroupId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for FuncGroup_GetOrCreate finds ID**
///
/// @endverbatim
/// @}
/// test for FuncGroup_GetOrCreate finds ID
TEST_F(FuncGroupData_UT, FuncGroup_GetOrCreate_FindsId)
{
    FuncGroupId fgid = fgd->FuncGroup_GetOrCreate("FUNC_GROUP");
    ASSERT_EQ(fgd->FuncGroup_GetOrCreate("FUNC_GROUP"), fgid);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for FuncGroup_GetOrCreate fails due to no space**
///
/// @endverbatim
/// @}
/// test for FuncGroup_GetOrCreate fails due to no space
TEST_F(FuncGroupData_UT, FuncGroup_GetOrCreateNoSpace)
{
    fgd->m_usedFunctionGroups = utils::MAX_FUNC_GROUP;
    ASSERT_EQ(fgd->FuncGroup_GetOrCreate("FUNC_GROUP"), FuncGroupId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for FuncGroup_Remove pass**
///
/// @endverbatim
/// @}
/// test for FuncGroup_Remove pass
TEST_F(FuncGroupData_UT, FuncGroup_Remove_RemovesGroup)
{
    fgd->m_usedFunctionGroups = 0;
    fgd->FuncGroup_GetOrCreate("A");
    fgd->FuncGroup_GetOrCreate("B");
    fgd->FuncGroup_GetOrCreate("C");

    ASSERT_EQ(fgd->FuncGroup_Remove("A"), StdReturnType::OK);
    ASSERT_EQ(fgd->GetFuncGroupId("A"), FuncGroupId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for FuncGroup_Remove fail**
///
/// @endverbatim
/// @}
/// test for FuncGroup_Remove fail
TEST_F(FuncGroupData_UT, FuncGroup_Remove_NoSuchGroup)
{
    fgd->m_usedFunctionGroups = 0;
    fgd->FuncGroup_GetOrCreate("A");
    fgd->FuncGroup_GetOrCreate("B");
    fgd->FuncGroup_GetOrCreate("C");

    ASSERT_EQ(fgd->FuncGroup_Remove("D"), StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for FuncGroupState_GetOrCreate fails due to invalid ID**
///
/// @endverbatim
/// @}
/// test for FuncGroupState_GetOrCreate fails due to invalid ID
TEST_F(FuncGroupData_UT, FuncGroupState_GetOrCreateInvalidID)
{
    ASSERT_EQ(fgd->FuncGroupState_GetOrCreate(nullptr, FuncGroupId::INVALID), FuncGroupStateId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for FuncGroupState_GetOrCreate fails due to no FGs**
///
/// @endverbatim
/// @}
/// test for FuncGroupState_GetOrCreate fails due to no FGs
TEST_F(FuncGroupData_UT, FuncGroupState_GetOrCreateNoFGs)
{
    fgd->m_usedFunctionGroups = 0;
    ASSERT_EQ(fgd->FuncGroupState_GetOrCreate(nullptr, static_cast<FuncGroupId>(999)), FuncGroupStateId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for FuncGroupState_GetOrCreate fails due to nullptr**
///
/// @endverbatim
/// @}
/// test for FuncGroupState_GetOrCreate fails due to nullptr
TEST_F(FuncGroupData_UT, FuncGroupState_GetOrCreateNullptr)
{
    fgd->m_usedFunctionGroups = 1;
    ASSERT_EQ(fgd->FuncGroupState_GetOrCreate(nullptr, FuncGroupId::FIRST_VALID_ID), FuncGroupStateId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for FuncGroupState_Remove passes**
///
/// @endverbatim
/// @}
// test for FuncGroupState_Remove passes
TEST_F(FuncGroupData_UT, FuncGroupState_Remove_State)
{
    fgd->m_usedFunctionGroups = 0;
    FuncGroupId A = fgd->FuncGroup_GetOrCreate("A");
    fgd->FuncGroupState_GetOrCreate("State0", A);

    ASSERT_NE(fgd->GetFuncGroupStateId(A, "State0"), FuncGroupStateId::INVALID);
    ASSERT_EQ(fgd->FuncGroupState_Remove("State0", A), StdReturnType::OK);
    ASSERT_EQ(fgd->GetFuncGroupStateId(A, "State0"), FuncGroupStateId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for FuncGroupState_Remove fails due to no state being found**
///
/// @endverbatim
/// @}
// test for FuncGroupState_Remove fails due to no state being found
TEST_F(FuncGroupData_UT, FuncGroupState_Remove_noSuchState)
{
    fgd->m_usedFunctionGroups = 0;
    FuncGroupId A = fgd->FuncGroup_GetOrCreate("A");
    fgd->FuncGroupState_GetOrCreate("State0", A);

    ASSERT_EQ(fgd->FuncGroupState_Remove("State1", A), StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetListOfFuncGroupIds fails due to nullptr**
///
/// @endverbatim
/// @}
/// test for GetListOfFuncGroupIds fails due to nullptr
TEST_F(FuncGroupData_UT, GetListOfFuncGroupIds_FAILSfuncGroupIdListMaxSize)
{
    FuncGroupId funcGroupIdList = FuncGroupId::FIRST_VALID_ID;
    uint32_t funcGroupIdListSize = 10;
    uint32_t funcGroupIdListMaxSize = 0;

    fgd->m_usedFunctionGroups = 1;

    ASSERT_EQ(fgd->GetListOfFuncGroupIds(&funcGroupIdList, &funcGroupIdListSize, funcGroupIdListMaxSize), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetListOfFuncGroupIds fails due to nullptr**
///
/// @endverbatim
/// @}
/// test for GetListOfFuncGroupIds fails due to nullptr
TEST_F(FuncGroupData_UT, GetListOfFuncGroupIds_FAILSfuncGroupIdList)
{
    uint32_t funcGroupIdListSize = 10;
    uint32_t funcGroupIdListMaxSize = 10;

    fgd->m_usedFunctionGroups = 1;

    ASSERT_EQ(fgd->GetListOfFuncGroupIds(nullptr, &funcGroupIdListSize, funcGroupIdListMaxSize), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetListOfFuncGroupIds fails due to nullptr**
///
/// @endverbatim
/// @}
/// test for GetListOfFuncGroupIds fails due to nullptr
TEST_F(FuncGroupData_UT, GetListOfFuncGroupIds_FAILSfuncGroupIdListSize)
{
    FuncGroupId funcGroupIdList = FuncGroupId::FIRST_VALID_ID;
    uint32_t funcGroupIdListMaxSize = 10;

    fgd->m_usedFunctionGroups = 1;

    ASSERT_EQ(fgd->GetListOfFuncGroupIds(&funcGroupIdList, nullptr, funcGroupIdListMaxSize), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetListOfFuncGroupIds passes**
///
/// @endverbatim
/// @}
/// test for GetListOfFuncGroupIds passes
TEST_F(FuncGroupData_UT, GetListOfFuncGroupIds)
{
    FuncGroupId funcGroupIdList = FuncGroupId::FIRST_VALID_ID;
    uint32_t funcGroupIdListSize = 10;
    uint32_t funcGroupIdListMaxSize = 10;

    fgd->m_usedFunctionGroups = 1;

    ASSERT_EQ(fgd->GetListOfFuncGroupIds(&funcGroupIdList, &funcGroupIdListSize, funcGroupIdListMaxSize), StdReturnType::OK);

    uint32_t expected_size = fgd->m_usedFunctionGroups;

    ASSERT_EQ(expected_size, funcGroupIdListSize);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetGroupIdFromIndex fails - index out of bounds**
///
/// @endverbatim
/// @}
/// test for GetGroupIdFromIndex fails - index out of bounds
TEST_F(FuncGroupData_UT, GetGroupIdFromIndex_Fails)
{
    ASSERT_EQ(fgd->GetGroupIdFromIndex(utils::MAX_FUNC_GROUP + 1), FuncGroupId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetGroupIdFromIndex fails - index out of bounds**
///
/// @endverbatim
/// @}
/// test for GetGroupIdFromIndex fails - index out of bounds
TEST_F(FuncGroupData_UT, GetGroupIdFromIndex_Passes)
{
    ASSERT_EQ(fgd->GetGroupIdFromIndex(0), FuncGroupId::FIRST_VALID_ID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the index_value parameter of the GetGroupIdFromIndex method**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, BoundaryIndexMAX)
{
    ASSERT_NE(fgd->GetGroupIdFromIndex(UINT32_MAX), FuncGroupId::FIRST_VALID_ID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ***Test case: Boundary check of the index_value parameter of the GetGroupIdFromIndex method**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, BoundaryIndexMIN)
{
    ASSERT_EQ(fgd->GetGroupIdFromIndex(-1), FuncGroupId::INVALID);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetListOfStateIds fails - funcGroupId invalid**
///
/// @endverbatim
/// @}
/// test for GetListOfStateIds fails - funcGroupId invalid
TEST_F(FuncGroupData_UT, GetListOfStateIds_Fails)
{
    FuncGroupStateId funcGroupStateIds[utils::MAX_FUNC_GROUP_STATE_PER_FG];
    uint32_t funcGroupStateIdsSize;

    FuncGroupId funcGroupId = FuncGroupId::INVALID;

    ASSERT_NE(
            fgd->GetListOfStateIds(funcGroupId, funcGroupStateIds, &funcGroupStateIdsSize, utils::MAX_FUNC_GROUP_STATE_PER_FG),
            StdReturnType::OK);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetListOfStateIds passes**
///
/// @endverbatim
/// @}
/// test for GetListOfStateIds passes
TEST_F(FuncGroupData_UT, GetListOfStateIds_Passes)
{
    FuncGroupStateId funcGroupStateIds[utils::MAX_FUNC_GROUP_STATE_PER_FG];
    uint32_t funcGroupStateIdsSize;

    FuncGroupId funcGroupId = FuncGroupId::FIRST_VALID_ID;

    ASSERT_EQ(
            fgd->GetListOfStateIds(funcGroupId, funcGroupStateIds, &funcGroupStateIdsSize, utils::MAX_FUNC_GROUP_STATE_PER_FG),
            StdReturnType::OK);
}

/// @page FuncGroupData_TestCases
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
TEST_F(FuncGroupData_UT, CheckDependencyError)
{
    ASSERT_EQ(
            fgd->CheckDependencyError(FuncGroupId::INVALID, FuncGroupStateId::INVALID, AppInstId::INVALID),
            StdReturnType::INVALID_ARGUMENTS);

    FuncGroupId funcGroupId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId state = FuncGroupStateId::FIRST_VALID_ID;
    AppInstId application = AppInstId::FIRST_VALID_ID;

    fgd->m_usedFunctionGroups = 1;
    fgd->data[0].usedStates = 1;

    fgd->AddApplicationToState(funcGroupId, state, application);

    ASSERT_EQ(fgd->CheckDependencyError(funcGroupId, state, application), StdReturnType::OK);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for AllRemoveApplicationFromState returns OK**
///
/// @endverbatim
/// @}
/// test for AllRemoveApplicationFromState returns OK
TEST_F(FuncGroupData_UT, AllRemoveApplicationFromState_OK)
{
    AppInstId application = AppInstId::FIRST_VALID_ID;

    fgd->m_usedFunctionGroups = 1;
    fgd->data[0].usedStates = 1;
    fgd->data[0].states[0].usedAppInstances = 0;

    ASSERT_EQ(fgd->data[0].states[0].AddApplication(AppInstId::FIRST_VALID_ID), StdReturnType::OK);
    ASSERT_EQ(fgd->AllRemoveApplicationFromState(application), StdReturnType::OK);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for AllRemoveApplicationFromState fails due to FunctionGroupDifinition::AllRemoveApplicationFromState failed**
///
/// @endverbatim
/// @}
/// test for AllRemoveApplicationFromState fails due to FunctionGroupDifinition::AllRemoveApplicationFromState failed
TEST_F(FuncGroupData_UT, AllRemoveApplicationFromState_Fails_FunctionGroupDifinition)
{
    AppInstId application = AppInstId::FIRST_VALID_ID;

    fgd->m_usedFunctionGroups = 1;

    ASSERT_EQ(fgd->AllRemoveApplicationFromState(application), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetListOfAllAppInstanceIDs returns INVALID_ARGUMENTS**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, GetListOfAllAppInstanceIDs_Invalid)
{
    StdReturnType ret;

    FuncGroupId funcGroupId = FuncGroupId::FIRST_VALID_ID;
    AppInstId appInstIdList = AppInstId::FIRST_VALID_ID;
    uint32_t appInstIdListSize = 10;
    uint32_t appInstIdListMaxSize = 10;
    fgd->m_usedFunctionGroups = 0;

    ret = fgd->GetListOfAllAppInstanceIDs(funcGroupId, &appInstIdList, &appInstIdListSize, appInstIdListMaxSize);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetListOfAllAppInstanceIDs returns OK**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupData_UT, GetListOfAllAppInstanceIDs_Passes)
{
    StdReturnType ret;
    
    FuncGroupId funcGroupId = FuncGroupId::FIRST_VALID_ID;
    AppInstId appInstIdList = AppInstId::FIRST_VALID_ID;
    uint32_t appInstIdListSize = 10;
    uint32_t appInstIdListMaxSize = 10;
    fgd->m_usedFunctionGroups = 2;

    ret = fgd->GetListOfAllAppInstanceIDs(funcGroupId, &appInstIdList, &appInstIdListSize, appInstIdListMaxSize);
    ASSERT_EQ(ret, StdReturnType::OK);
}

} // namespace testing
} // namespace exm
