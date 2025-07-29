//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */


#include "gtest/gtest.h"

#define private public

#include "mfe/FuncGroupDefinition.hpp"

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
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of FuncGroupDefinition_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FuncGroupDefinition_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FuncGroupDefinition_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FuncGroupDefinition_UT: public ::testing::Test
{
public:

    FuncGroupDefinition_UT()
    {
    }
    virtual ~FuncGroupDefinition_UT()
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

    mfe::FuncGroupDefinition*          fgdf;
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
    ASSERT_EQ(fgdf->AddStateToGroup(nullptr), FuncGroupStateId::INVALID);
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
    ASSERT_EQ(fgdf->AddStateToGroup(FuncGroupState::OFF), FuncGroupStateId::OFF);
}

/// @page FuncGroupDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AddStateToGroup and GetFuncGroupStateId while FG State name having prefix "off"**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupDefinition_UT, FGStateStartingWithOff)
{
    FuncGroupStateId id_add, id_get;

    id_add = fgdf->AddStateToGroup(FuncGroupState::OFF);
    ASSERT_EQ(id_add, FuncGroupStateId::OFF);

    id_add = fgdf->AddStateToGroup("OffState");
    ASSERT_NE(id_add, FuncGroupStateId::INVALID) << "Adding 'OffState' returned INVALID!";
    ASSERT_NE(id_add, FuncGroupStateId::OFF) << "Adding 'OffState' returned OFF!";

    id_get = fgdf->GetFuncGroupStateId("OffState");
    ASSERT_NE(id_get, FuncGroupStateId::INVALID) << "Adding 'OffState' returned INVALID!";
    ASSERT_NE(id_get, FuncGroupStateId::OFF) << "Adding 'OffState' returned OFF!";
    ASSERT_EQ(id_add, id_get) << "for 'OffState' AddStateToGroup and GetFuncGroupStateId ids are not same";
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
    ASSERT_EQ(fgdf->AddStateToGroup("FG_Other"), FuncGroupStateId::INVALID);
}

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
    ASSERT_EQ(fgdf->AddStateToGroup(""), FuncGroupStateId::INVALID);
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
    ASSERT_EQ(fgdf->AddStateToGroup("FG_Other"), FuncGroupStateId::FIRST_VALID_ID);
    ASSERT_EQ(fgdf->usedStates, 1);
    ASSERT_EQ(fgdf->AddStateToGroup("FG_Other"), FuncGroupStateId::FIRST_VALID_ID);
    ASSERT_EQ(fgdf->usedStates, 1);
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
    ASSERT_EQ(fgdf->AddApplicationToState(FuncGroupStateId::FIRST_VALID_ID, AppInstId::FIRST_VALID_ID), StdReturnType::INVALID_ARGUMENTS);
    ASSERT_EQ(fgdf->states[0].usedAppInstances, 0);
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
    ASSERT_EQ(fgdf->AddApplicationToState(FuncGroupStateId::FIRST_VALID_ID, AppInstId::FIRST_VALID_ID), StdReturnType::OK);
    ASSERT_EQ(fgdf->states[0].usedAppInstances, 1);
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

    ASSERT_EQ(fgdf->GetListOfAppInstanceIDs(funcGroupStateId, &appInstIdList, nullptr, appInstIdListMaxSize), StdReturnType::INVALID_ARGUMENTS);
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

    ASSERT_EQ(fgdf->GetListOfAppInstanceIDs(funcGroupStateId, &appInstIdList, &appInstIdListSize, appInstIdListMaxSize), StdReturnType::OK);
    ASSERT_EQ(appInstIdListSize, 0);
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
    ASSERT_EQ(fgdf->GetListOfAppInstanceIDs(funcGroupStateId, &appInstIdList, &appInstIdListSize, appInstIdListMaxSize), StdReturnType::INVALID_ARGUMENTS);
    ASSERT_EQ(appInstIdListSize, 10);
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
    ASSERT_EQ(fgdf->GetListOfAppInstanceIDs(funcGroupStateId, &appInstIdList, &appInstIdListSize, appInstIdListMaxSize), StdReturnType::OK);
    ASSERT_EQ(appInstIdListSize, fgdf->states[0].usedAppInstances);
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

    ASSERT_EQ(fgdf->GetListOfStateIDs(stateIds, nullptr, stateIdsMaxSize), StdReturnType::INVALID_ARGUMENTS);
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

    ASSERT_EQ(stateIdsSize, 3) << " wrong returned size";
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
    ASSERT_EQ(fgdf->RemoveApplicationFromState(FuncGroupStateId::FIRST_VALID_ID, AppInstId::FIRST_VALID_ID), StdReturnType::INVALID_ARGUMENTS);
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

    ASSERT_EQ(appInstIdListSize, 1);
    fgdf->RemoveApplicationFromState(state, AppInstId::FIRST_VALID_ID);

    fgdf->GetListOfAppInstanceIDs(state, appInstIdList, &appInstIdListSize, appInstIdListMaxSize);
    ASSERT_EQ(appInstIdListSize, 0) << " number of App inst ids is not 0";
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
    ASSERT_EQ(fgdf->RemoveStateFromGroup(nullptr), StdReturnType::GENERAL_ERROR);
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
    ASSERT_EQ(fgdf->RemoveStateFromGroup(FuncGroupState::OFF), StdReturnType::GENERAL_ERROR);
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
    ASSERT_EQ(BId, BId2) << " state 'B' wasn't added properly";

    fgdf->RemoveStateFromGroup("B");
    BId2 = fgdf->GetFuncGroupStateId("B");

    ASSERT_EQ(BId2, FuncGroupStateId::INVALID) << " state 'B' wasn't removed properly, id is not INVALID";
    ASSERT_EQ(fgdf->GetFuncGroupStateId("A"), AId) << " state id for 'A' no longer valid after 'B' removal";
    ASSERT_EQ(fgdf->GetFuncGroupStateId("C"), CId) << " state id for 'C' no longer valid after 'B' removal";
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

    ASSERT_EQ(fgdf->RemoveStateFromGroup("D"), StdReturnType::GENERAL_ERROR);
    (void)AId;
    (void)BId;
    (void)CId;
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
    fga::FuncGroupStateName funcGroupState;

    ASSERT_EQ(fgdf->GetFuncGroupState(funcGroupStateId, funcGroupState), StdReturnType::OK);
    ASSERT_STREQ(funcGroupState.AsStr(), "Off");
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
    fga::FuncGroupStateName funcGroupState;
    fgdf->usedStates = 0;

    ASSERT_EQ(fgdf->GetFuncGroupState(funcGroupStateId, funcGroupState), StdReturnType::INVALID_ARGUMENTS);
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
    fga::FuncGroupStateName funcGroupState;
    fgdf->usedStates = 1;
    const char* test_name = "FG_TEST";
    fgdf->states[0].name.TrySetNonEmptyStr(test_name);

    ASSERT_EQ(fgdf->GetFuncGroupState(funcGroupStateId, funcGroupState), StdReturnType::OK);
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
    ASSERT_EQ(fgdf->GetFuncGroupStateId(nullptr), FuncGroupStateId::INVALID);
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
    ASSERT_EQ(fgdf->GetFuncGroupStateId(FuncGroupState::OFF), FuncGroupStateId::OFF);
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

    ASSERT_EQ(fgdf->GetFuncGroupStateId(test_name), FuncGroupStateId::INVALID);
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

    ASSERT_EQ(fgdf->GetFuncGroupStateId(test_name), FuncGroupStateId::INVALID);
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

    ASSERT_EQ(fgdf->GetFuncGroupStateId(test_name), FuncGroupStateId::FIRST_VALID_ID);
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
    fga::FuncGroupName funcGroupName;

    const char* test_name = "FG_TEST";
    fgdf->name.TrySetNonEmptyStr(test_name);

    ASSERT_EQ(fgdf->GetFuncGroupName(funcGroupName), StdReturnType::OK);
    ASSERT_STREQ(funcGroupName.AsStr(), test_name);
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

    ASSERT_EQ(fgdf->HasName(groupNam), false);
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

    ASSERT_EQ(fgdf->HasName(groupNam), false);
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

    ASSERT_EQ(fgdf->HasName(groupNam), true);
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
    ASSERT_EQ(fgdf->GetIndexFromStateId(FuncGroupStateId::INVALID), mfe::MAX_STATES_PER_FG);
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
    ASSERT_EQ(fgdf->GetIndexFromStateId(FuncGroupStateId::FIRST_VALID_ID), 0);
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
    ASSERT_EQ(fgdf->SetFuncGroupName(nullptr), StdReturnType::INVALID_ARGUMENTS);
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
    ASSERT_EQ(fgdf->SetFuncGroupName(""), StdReturnType::INVALID_ARGUMENTS);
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
    char fg_name[mfe::FUNC_GROUP_NAME_SIZE+2];

    for(uint32_t i=0U; i< mfe::FUNC_GROUP_NAME_SIZE+2; i++)
    {
        fg_name[i] = 65;
    }
    fg_name[mfe::FUNC_GROUP_NAME_SIZE+1] = 0;

    ASSERT_EQ(fgdf->SetFuncGroupName(fg_name), StdReturnType::INSUFFICIENT_RESOURCES);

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
    ASSERT_EQ(fgdf->SetFuncGroupName(funcGroupName), StdReturnType::OK);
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
    ASSERT_EQ(fgdf->GetStateIdFromIndex(0), FuncGroupStateId::FIRST_VALID_ID);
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
    ASSERT_EQ(fgdf->GetStateIdFromIndex(10), FuncGroupStateId::INVALID);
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
    ASSERT_EQ(stateIdsSize, 3) << " wrong returned size";

    fgdf->ResetAllFields();

    fgdf->GetListOfStateIDs(stateIds, &stateIdsSize, stateIdsMaxSize);
    ASSERT_EQ(stateIdsSize, 0) << " wrong returned size";

    ASSERT_EQ(fgdf->HasName(""), true) << " wrong name";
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
    ASSERT_EQ(fgdf->CheckDependencyError(FuncGroupStateId::INVALID, AppInstId::INVALID), StdReturnType::INVALID_ARGUMENTS);
    fgdf->usedStates = 1;
    fgdf->AddApplicationToState(FuncGroupStateId::FIRST_VALID_ID, AppInstId::FIRST_VALID_ID);
    ASSERT_EQ(fgdf->CheckDependencyError(FuncGroupStateId::FIRST_VALID_ID, AppInstId::FIRST_VALID_ID), StdReturnType::OK);
}

}   // testing
}   // exm
