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

#include "mfe/FuncGroupStateDefinition.hpp"

namespace exm
{
namespace testing
{


/// @brief   Test fixture for Function Group State Definition unit testing.

/// @page FuncGroupStateDefinition_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FuncGroupStateDefinition_UT
///      :id: TS_UT_FuncGroupStateDefinition
///      :status: accepted
///      :tests: SC_EXM_MFE
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of FuncGroupStateDefinition_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FuncGroupStateDefinition_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FuncGroupStateDefinition_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call SetFuncGroupStateName with a too large string**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, SetFuncGroupStateName_TooLarge)
{
    char fgs_name[mfe::FUNC_GROUP_STATE_NAME_SIZE +2];

    for(uint32_t i=0; i< mfe::FUNC_GROUP_STATE_NAME_SIZE +2; i++)
    {
        fgs_name[i] = 'x';
    }
    fgs_name[mfe::FUNC_GROUP_STATE_NAME_SIZE+1] = 0;

    mfe::FuncGroupStateDefinition FGStateDef;
    StdReturnType ret = FGStateDef.SetFuncGroupStateName(fgs_name);
    ASSERT_NE(ret, StdReturnType::OK);
}


/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call HasName with a nullptr**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, HasName_Nullptr)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    bool ret = FGStateDef.HasName(nullptr);
    ASSERT_FALSE(ret);
}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call AddApplication with an invalid id**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, AddApplication_Invalid)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    StdReturnType ret = FGStateDef.AddApplication(AppInstId::INVALID);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call AddApplication to much time**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, AddApplication_MaxApp)
{
    mfe::FuncGroupStateDefinition FGStateDef;

    for(uint32_t i=0; i<mfe::MAX_APPLICATIONS_PER_FG_STATE; i++)
    {
        AppInstId appid = static_cast<AppInstId>(i);
        StdReturnType ret = FGStateDef.AddApplication(appid);
        ASSERT_EQ(ret, StdReturnType::OK);
    }

    AppInstId appid = static_cast<AppInstId>(1000);
    StdReturnType ret = FGStateDef.AddApplication(appid);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call RemoveApplication fails**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, RemoveApplication_Invalid)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    FGStateDef.usedAppInstances = 0;
    StdReturnType ret = FGStateDef.RemoveApplication(AppInstId::INVALID);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call RemoveApplication passes**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, RemoveApplication_Passes)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    FGStateDef.usedAppInstances = 0;

    FGStateDef.AddApplication(AppInstId::FIRST_VALID_ID);

    StdReturnType ret = FGStateDef.RemoveApplication(AppInstId::FIRST_VALID_ID);
    ASSERT_EQ(ret, StdReturnType::OK);
}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call ApplicationInFunctionGroupState passes**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, ApplicationInFunctionGroupState_Passes)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    FGStateDef.usedAppInstances = 0;

    FGStateDef.AddApplication(AppInstId::FIRST_VALID_ID);

    ASSERT_EQ(FGStateDef.ApplicationInFunctionGroupState(AppInstId::FIRST_VALID_ID), true);
}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call ApplicationInFunctionGroupState fails**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, ApplicationInFunctionGroupState_NoSuchApp)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    FGStateDef.usedAppInstances = 0;

    ASSERT_EQ(FGStateDef.ApplicationInFunctionGroupState(AppInstId::FIRST_VALID_ID), false);
}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetListOfAppInstanceIDs with invalid parameters**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, GetListOfAppInstanceIDs_Invalid)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    StdReturnType ret;

    uint32_t appInstIdListSize;
    AppInstId appInstIdList;

    ret = FGStateDef.GetListOfAppInstanceIDs( nullptr, &appInstIdListSize, 1);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = FGStateDef.GetListOfAppInstanceIDs( &appInstIdList, nullptr, 1);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: all GetListOfAppInstanceIDs with a buffer which is too small**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, GetListOfAppInstanceIDs_Max)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    StdReturnType ret;

    uint32_t appInstIdListSize;
    AppInstId appInstIdList;

    ret = FGStateDef.GetListOfAppInstanceIDs( &appInstIdList, &appInstIdListSize, 0);
    ASSERT_EQ(ret, StdReturnType::OK);

    AppInstId appid = static_cast<AppInstId>(1000);
    ret = FGStateDef.AddApplication(appid);
    ASSERT_EQ(ret, StdReturnType::OK);

    ret = FGStateDef.GetListOfAppInstanceIDs( &appInstIdList, &appInstIdListSize, 0);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = FGStateDef.GetListOfAppInstanceIDs( &appInstIdList, &appInstIdListSize, 1);
    ASSERT_EQ(ret, StdReturnType::OK);
}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing of method CheckDependencyError with all possible returns**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     CheckDependencyError with invalid Application Instance ID             INVALID_ARGUMENTS
///     2     CheckDependencyError with invalid number of App Instances             INSUFFICIENT_RESOURCES
///     3     CheckDependencyError without valid App                                GENERAL_ERROR
///     4     CheckDependencyError with valid App                                   OK
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, CheckDependencyError)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    StdReturnType ret;

    AppInstId appInstId = exm::AppInstId::INVALID;

    ret = FGStateDef.CheckDependencyError(appInstId);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);

    appInstId = exm::AppInstId::FIRST_VALID_ID;
    FGStateDef.usedAppInstances = mfe::MAX_APPLICATIONS_PER_FG_STATE;
    ret = FGStateDef.CheckDependencyError(appInstId);
    ASSERT_EQ(ret, StdReturnType::INSUFFICIENT_RESOURCES);

    FGStateDef.usedAppInstances = 0;
    ret = FGStateDef.CheckDependencyError(appInstId);
    ASSERT_EQ(ret, StdReturnType::GENERAL_ERROR);

    FGStateDef.AddApplication(AppInstId::FIRST_VALID_ID);

    ret = FGStateDef.CheckDependencyError(appInstId);
    ASSERT_EQ(ret, StdReturnType::OK);
}

}   // testing
}   // exm
