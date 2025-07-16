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
/// @file      FuncGroupStateDefinition_UT.cpp
/// @brief     Unit tests for FuncGroupStateDefinition class
/// @author    Denis Gurita
//====================================================================================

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
///         This unit test case is to verify the functionalities of FuncGroupStateDefinition_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FuncGroupStateDefinition_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | application         | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `AddApplication_BoundaryChecks`_                   |
///         |                     |              |                                  | | -1: `AddApplication_BoundaryChecks`_                          |
///         |                     |              |                                  | | INT16_MAX: `AddApplication_BoundaryChecks`_                   |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | application         | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `ApplicationInFunctionGroupState_BoundaryChecks`_  |
///         |                     |              |                                  | | -1: `ApplicationInFunctionGroupState_BoundaryChecks`_         |
///         |                     |              |                                  | | INT16_MAX: `ApplicationInFunctionGroupState_BoundaryChecks`_  |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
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
    char fgs_name[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH + 2];

    for (uint32_t i = 0; i < utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH + 2; i++)
    {
        fgs_name[i] = 'x';
    }
    fgs_name[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH + 1] = 0;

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
/// **Test case: call GetAppIndexById with invalid parameters**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, GetAppIndexByIdInvalidId)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    int index{1};
    ASSERT_EQ(FGStateDef.GetAppIndexById(AppInstId::INVALID, index), StdReturnType::INVALID_ARGUMENTS);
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
/// **Test case: Boundary check of the application parameter of the AddApplication method**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, AddApplication_BoundaryChecks)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    ASSERT_EQ(FGStateDef.AddApplication(static_cast<exm::AppInstId>(INT16_MIN)), StdReturnType::INVALID_ARGUMENTS);
    ASSERT_EQ(FGStateDef.AddApplication(static_cast<exm::AppInstId>(-1)), StdReturnType::INVALID_ARGUMENTS);
    ASSERT_EQ(FGStateDef.AddApplication(static_cast<exm::AppInstId>(INT16_MAX)), StdReturnType::OK);
}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call AddApplication too many times**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, AddApplication_MaxApp)
{
    mfe::FuncGroupStateDefinition FGStateDef;

    for (uint32_t i = 0; i < mfe::MAX_APPLICATIONS_PER_FG_STATE; i++)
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
/// **Test case: call AddApplication with an application already in FG State**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, AddApplicationApplicationInFunctionGroupState)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    FGStateDef.referencedApplications[0] = AppInstId::FIRST_VALID_ID;

    ASSERT_EQ(FGStateDef.AddApplication(AppInstId::FIRST_VALID_ID), StdReturnType::OK);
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
/// **Test case: call RemoveApplication failed for overrun**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, RemoveApplication_Fatal)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    FGStateDef.usedAppInstances = mfe::MAX_APPLICATIONS_PER_FG_STATE + 1;
    StdReturnType ret = FGStateDef.RemoveApplication(AppInstId::FIRST_VALID_ID);
    ASSERT_EQ(ret, StdReturnType::FATAL_ERROR);
}
/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call RemoveApplication failed for not founding valid ID**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, RemoveApplication_failed)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    FGStateDef.usedAppInstances = 1;
    FGStateDef.referencedApplications[0] = AppInstId::INVALID;
    StdReturnType ret = FGStateDef.RemoveApplication(AppInstId::FIRST_VALID_ID);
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
    for (int i = 0; i < 3; i++)
    {
        FGStateDef.referencedApplications[i] = AppInstId::FIRST_VALID_ID;
        FGStateDef.usedAppInstances++;
    }
    int index{};
    ASSERT_EQ(FGStateDef.GetAppIndexById(AppInstId::FIRST_VALID_ID, index), StdReturnType::OK);
    ASSERT_EQ(index, 0);
    ASSERT_EQ(FGStateDef.usedAppInstances, 3);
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
    for (int i = 0; i < 2; i++)
    {
        FGStateDef.AddApplication(AppInstId::FIRST_VALID_ID);
    }
    ASSERT_EQ(FGStateDef.ApplicationInFunctionGroupState(AppInstId::FIRST_VALID_ID), true);
}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the application parameter of the ApplicationInFunctionGroupState method**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, ApplicationInFunctionGroupState_BoundaryChecks)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    FGStateDef.usedAppInstances = 0;
    ASSERT_EQ(FGStateDef.ApplicationInFunctionGroupState(static_cast<exm::AppInstId>(INT16_MIN)), false);
    ASSERT_EQ(FGStateDef.ApplicationInFunctionGroupState(static_cast<exm::AppInstId>(-1)), false);
    ASSERT_EQ(FGStateDef.ApplicationInFunctionGroupState(static_cast<exm::AppInstId>(INT16_MAX)), false);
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

    ret = FGStateDef.GetListOfAppInstanceIDs(nullptr, &appInstIdListSize, 1);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = FGStateDef.GetListOfAppInstanceIDs(&appInstIdList, nullptr, 1);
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

    ret = FGStateDef.GetListOfAppInstanceIDs(&appInstIdList, &appInstIdListSize, 0);
    ASSERT_EQ(ret, StdReturnType::OK);

    AppInstId appid = static_cast<AppInstId>(1000);
    ret = FGStateDef.AddApplication(appid);
    ASSERT_EQ(ret, StdReturnType::OK);

    ret = FGStateDef.GetListOfAppInstanceIDs(&appInstIdList, &appInstIdListSize, 0);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = FGStateDef.GetListOfAppInstanceIDs(&appInstIdList, &appInstIdListSize, 1);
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

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: all GetUniqueListOfAppInstanceIDs with invalid parameters**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, GetUniqueListOfAppInstanceIDs_Invalid)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    StdReturnType ret;

    ret = FGStateDef.GetUniqueListOfAppInstanceIDs(nullptr, nullptr, 1);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: all GetUniqueListOfAppInstanceIDs with "alreadyListed" is false**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, GetUniqueListOfAppInstanceIDs_AlreadyListedFalse)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    StdReturnType ret;

    AppInstId appInstIdList[2];
    FGStateDef.usedAppInstances = 2;
    for (int i = 0; i < 3; i++){
        FGStateDef.referencedApplications[i] = AppInstId::FIRST_VALID_ID;
        appInstIdList[i]= AppInstId::INVALID; 
    }

    uint32_t appInstIdListSize = 2;

    ret = FGStateDef.GetUniqueListOfAppInstanceIDs(appInstIdList, &appInstIdListSize, 2);
    ASSERT_EQ(ret, StdReturnType::INSUFFICIENT_RESOURCES);

    ret = FGStateDef.GetUniqueListOfAppInstanceIDs(appInstIdList, &appInstIdListSize, 4);
    ASSERT_EQ(ret, StdReturnType::OK);
}

/// @page FuncGroupStateDefinition_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: all GetUniqueListOfAppInstanceIDs with "alreadyListed" is true**
///
/// @endverbatim
/// @}
TEST(FuncGroupStateDefinition_UT, GetUniqueListOfAppInstanceIDs_AlreadyListedTrue)
{
    mfe::FuncGroupStateDefinition FGStateDef;
    StdReturnType ret;

    AppInstId appInstIdList[2];
    FGStateDef.usedAppInstances = 2;
    for (int i = 0; i < 3; i++){
        FGStateDef.referencedApplications[i] = AppInstId::FIRST_VALID_ID;
        appInstIdList[i]= AppInstId::FIRST_VALID_ID;
    }
    uint32_t appInstIdListSize = 2;

    ret = FGStateDef.GetUniqueListOfAppInstanceIDs(appInstIdList, &appInstIdListSize, 4);
    ASSERT_EQ(ret, StdReturnType::OK);
}

} // namespace testing
} // namespace exm
