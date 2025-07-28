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
/// @file      FunctionGroupState_UT.cpp
/// @brief     Unit tests for the FunctionGroupState class
/// @author    Jin Imamura
//====================================================================================

#include "FileSync.hpp"
#include "TestLogger.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include "ara/exec/state_client.h"
#include "ara/core/string.h"
#include "ara_exec_state_client/FuncGroupChecker.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "exm/psc/common.hpp"
#include "utils/PmrTypes.hpp"
#include "ara_exec_state_client/MemoryPool.hpp"

namespace exm
{

namespace testing
{

/// @brief   Fixture for Function Group State unit test

/// @page FunctionGroupState_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FunctionGroupState_UT
///      :id: TS_UT_FunctionGroupState
///      :status: accepted
///      :tests: SC_EXM_STATE_CLIENT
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
///         This unit test case is to verify the functionalities of FunctionGroupState_UT class.
///
///      **Test Design**
///
///         Google test for FunctionGroupState_UT class.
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
///      .. doxygenpage:: FunctionGroupState_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    FunctionGroupState_UT
class FunctionGroupState_UT : public ::testing::Test
{
public:
    /*! \brief  Sets up the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::SetUpTestCase() before running the first
     * test in test case Foo.  Hence a sub-class can define its own
     * SetUpTestCase() method to shadow the one defined in the super class
     */
    static void SetUpTestCase()
    {
        ara::exec::InitAraExecStateClientMemoryPool();
    }

    /*! \brief Tears down the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::TearDownTestCase() after running the last
     * test in test case Foo.  Hence a sub-class can define its own
     * TearDownTestCase() method to shadow the one defined in the super class
     */
    static void TearDownTestCase()
    {
        ara::exec::DeInitAraExecStateClientMemoryPool();
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp() {}

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown() {}
};

/// @page FunctionGroupState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for FunctionGroupState Move Constructor**
///
/// @endverbatim
/// @}
TEST_F(FunctionGroupState_UT, FunctionGroupStateMoveConstructor)
{
    auto fgroup = std::move(ara::exec::FunctionGroup::Create("MachineFG")).Value();
    auto fgState = std::move(ara::exec::FunctionGroupState::Create(fgroup, "Startup"));
    ara::exec::FunctionGroupState fgroupState = std::move(fgState).Value();

    ASSERT_EQ(fgroupState.GetFunctionGroupNamePath(), "MachineFG");
    ASSERT_EQ(fgroupState.GetFunctionGroupStateNamePath(), "Startup");
}

/// @page FunctionGroupState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for FunctionGroupState Move Operator**
///
/// @endverbatim
/// @}
TEST_F(FunctionGroupState_UT, FunctionGroupStateMoveOperator)
{
    auto machineFG = std::move(ara::exec::FunctionGroup::Create("MachineFG")).Value();
    auto defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    ara::exec::FunctionGroupState fgroupState = std::move(ara::exec::FunctionGroupState::Create(machineFG, "Startup")).Value();
    ara::exec::FunctionGroupState fgroupState_copy = std::move(ara::exec::FunctionGroupState::Create(defaultFG, "ON")).Value();
    fgroupState_copy = std::move(fgroupState);

    ASSERT_EQ(fgroupState_copy.GetFunctionGroupNamePath(), "MachineFG");
    ASSERT_EQ(fgroupState_copy.GetFunctionGroupStateNamePath(), "Startup");
}

/// @page FunctionGroupState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Move Operator when the contents of FunctionGroupState are the same**
///
/// @endverbatim
/// @}
TEST_F(FunctionGroupState_UT, FunctionGroupStateMoveOperatorFalse)
{
    auto machineFG = std::move(ara::exec::FunctionGroup::Create("MachineFG")).Value();
    ara::exec::FunctionGroupState fgroupState = std::move(ara::exec::FunctionGroupState::Create(machineFG, "Startup")).Value();
    fgroupState = std::move(fgroupState);

    ASSERT_EQ(fgroupState.GetFunctionGroupNamePath(), "MachineFG");
    ASSERT_EQ(fgroupState.GetFunctionGroupStateNamePath(), "Startup");
}

/// @page FunctionGroupState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for operator == in FunctionGroupState**
///
/// @endverbatim
/// @}
TEST_F(FunctionGroupState_UT, FunctionGroupStateOperatorEq)
{
    auto machineFG = std::move(ara::exec::FunctionGroup::Create("MachineFG")).Value();
    ara::exec::FunctionGroupState fgroupState = std::move(ara::exec::FunctionGroupState::Create(machineFG, "Startup")).Value();
    ara::exec::FunctionGroupState fgroupState_comparison = std::move(ara::exec::FunctionGroupState::Create(machineFG, "Startup")).Value();

    bool result = (fgroupState == fgroupState_comparison);
    ASSERT_EQ(result, true);
}

/// @page FunctionGroupState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for operator != in FunctionGroupState**
///
/// @endverbatim
/// @}
TEST_F(FunctionGroupState_UT, FunctionGroupStateOperatorNe)
{
    auto machineFG = std::move(ara::exec::FunctionGroup::Create("MachineFG")).Value();
    ara::exec::FunctionGroupState fgroupState = std::move(ara::exec::FunctionGroupState::Create(machineFG, "Startup")).Value();
    ara::exec::FunctionGroupState fgroupState_comparison = std::move(ara::exec::FunctionGroupState::Create(machineFG, "On")).Value();

    bool result = (fgroupState != fgroupState_comparison);
    ASSERT_EQ(result, true);
}

/// @page FunctionGroupState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests where Create() succeeds**
/// @endverbatim
/// @}
TEST_F(FunctionGroupState_UT, FunctionGroupStateCreateSuccess)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);

    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{""};
    exm::psc::ARPathStruct prodStruct;

    const ara::core::String& f_funcGroupStateArPath2 = "xaap/MachineFG/On\0";
    std::copy(f_funcGroupStateArPath2.begin(), f_funcGroupStateArPath2.end(), pathArray.data());

    prodStruct.setArPath(pathArray);

    processDatabaseMap->setState(0, prodStruct);
    for (uint32_t i = 0U; i < exm::psc::FUNCTION_GROUP_STATE_MAX; i++)
    {
        exm::psc::ARPathStruct state;
        (void)processDatabaseMap->getState(i, &state);
        std::cerr << state.getArPath().data();
        if (ara::core::String(state.getArPath().data()).length() == 0U)
        {
            break;
        }
    }
    // State Create
    ara::exec::FunctionGroup fgroup = std::move(ara::exec::FunctionGroup::Create("xaap/MachineFG")).Value();
    auto fgroup_result = ara::exec::FunctionGroupState::Create(fgroup, "xaap/MachineFG/On");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroupState fgroup_check = std::move(fgroup_result).Value();
    ASSERT_EQ(fgroup_check.GetFunctionGroupNamePath(), "xaap/MachineFG");
    ASSERT_EQ(fgroup_check.GetFunctionGroupStateNamePath(), "xaap/MachineFG/On");
}

/// @page FunctionGroupState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test where Create() fails because argument FunctionGroupState does not exist in ProcessDatabase**
/// @endverbatim
/// @}
TEST_F(FunctionGroupState_UT, FunctionGroupStateCreateNotFindFailure)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);

    const ara::core::String& f_funcGroupStateArPath = "xaap/MachineFG/\0";
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{""};
    exm::psc::ARPathStruct prodStruct;
    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());
    prodStruct.setArPath(pathArray);

    processDatabaseMap->setState(0, prodStruct);

    // State Create
    ara::exec::FunctionGroup fgroup = std::move(ara::exec::FunctionGroup::Create("xaap/MachineFG")).Value();
    auto fgroup_result = ara::exec::FunctionGroupState::Create(fgroup, "xaap/MachineFG/Startup");
    ASSERT_EQ(fgroup_result, ara::core::Result<ara::exec::FunctionGroupState>::FromError(ara::exec::ExecErrc::kMetaModelError).Error());
}

/// @page FunctionGroupState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that fail due to problems with arguments to Create()**
/// @endverbatim
/// @}
TEST_F(FunctionGroupState_UT, FunctionGroupStateCreateArgumentFailure)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);

    const ara::core::String& f_funcGroupStateArPath = "xaap/MachineFG/\0";
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{""};
    exm::psc::ARPathStruct prodStruct;
    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());
    prodStruct.setArPath(pathArray);

    processDatabaseMap->setState(0, prodStruct);

    // State Create
    ara::exec::FunctionGroup fgroup = std::move(ara::exec::FunctionGroup::Create("xaap/MachineFG")).Value();
    auto fgroup_result = ara::exec::FunctionGroupState::Create(fgroup, "");
    ASSERT_EQ(fgroup_result, ara::core::Result<ara::exec::FunctionGroupState>::FromError(ara::exec::ExecErrc::kGeneralError).Error());
}

/// @page FunctionGroupState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test where ProcessDatabase open fails in Create()**
/// @endverbatim
/// @}
TEST_F(FunctionGroupState_UT, FunctionGroupStateCreateOpenFailure)
{
    // MachineFG::Startup state create
    ara::exec::FunctionGroup fgroup = std::move(ara::exec::FunctionGroup::Create("MachineFG")).Value();
    auto fgroup_result = ara::exec::FunctionGroupState::Create(fgroup, "Startup");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroupState fgroup_check = std::move(fgroup_result).Value();
    ASSERT_EQ(fgroup_check.GetFunctionGroupNamePath(), "MachineFG");
    ASSERT_EQ(fgroup_check.GetFunctionGroupStateNamePath(), "Startup");
}

} // namespace testing
} // namespace exm