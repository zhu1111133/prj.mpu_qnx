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
/// @file      FunctionGroup_UT.cpp
/// @brief     Unit tests for the FunctionGroup class
/// @author   Jin Imamura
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

/// @brief   Fixture for Function Group unit test

/// @page FunctionGroup_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FunctionGroup_UT
///      :id: TS_UT_FunctionGroup
///      :status: accepted
///      :tests: SC_EXM_STATE_CLIENT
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
///         This unit test case is to verify the functionalities of FunctionGroup_UT class.
///
///      **Test Design**
///
///         Google test for FunctionGroup_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | index               | Valid        | [0 <= UINT32_MAX]                | | -1: `setState_boundaryChecks`_                                |
///         |                     |              |                                  | | 0: `setState_boundaryChecks`_                                 |
///         |                     |              |                                  | | UINT32_MAX: `setState_boundaryChecks`_                        |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: FunctionGroup_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    FunctionGroup_UT
class FunctionGroup_UT : public ::testing::Test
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

/// @page FunctionGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for FunctionGroup Move Constructor**
///
/// @endverbatim
/// @}
TEST_F(FunctionGroup_UT, FunctionGroupMoveConstructor)
{
    ara::exec::FunctionGroup fgroup = std::move(ara::exec::FunctionGroup::Create("MachineFG")).Value();

    ASSERT_EQ(fgroup.GetFunctionGroupNamePath(), "MachineFG");
}

/// @page FunctionGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for FunctionGroup Move Operator**
///
/// @endverbatim
/// @}
TEST_F(FunctionGroup_UT, FunctionGroupMoveOperator)
{
    ara::exec::FunctionGroup fgroup = std::move(ara::exec::FunctionGroup::Create("MachineFG")).Value();
    ara::exec::FunctionGroup fgroup_copy = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    fgroup_copy = std::move(fgroup);

    ASSERT_EQ(fgroup_copy.GetFunctionGroupNamePath(), "MachineFG");
}

/// @page FunctionGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Move Operator when the contents of FunctionGroup are the same**
///
/// @endverbatim
/// @}
TEST_F(FunctionGroup_UT, FunctionGroupMoveOperatorFalse)
{
    ara::exec::FunctionGroup fgroup = std::move(ara::exec::FunctionGroup::Create("MachineFG")).Value();
    fgroup = std::move(fgroup);

    ASSERT_EQ(fgroup.GetFunctionGroupNamePath(), "MachineFG");
}

/// @page FunctionGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for operator == Successful**
///
/// @endverbatim
/// @}
TEST_F(FunctionGroup_UT, FunctionGroupOperatorEq)
{
    ara::exec::FunctionGroup fgroup = std::move(ara::exec::FunctionGroup::Create("MachineFG")).Value();
    ara::exec::FunctionGroup fgroup_comparison = std::move(ara::exec::FunctionGroup::Create("MachineFG")).Value();

    bool result = (fgroup == fgroup_comparison);
    ASSERT_EQ(result, true);
}

/// @page FunctionGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for operator != Successful**
///
/// @endverbatim
/// @}
TEST_F(FunctionGroup_UT, FunctionGroupOperatorNe)
{
    ara::exec::FunctionGroup fgroup = std::move(ara::exec::FunctionGroup::Create("MachineFG")).Value();
    ara::exec::FunctionGroup fgroup_comparison = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();

    bool result = (fgroup != fgroup_comparison);
    ASSERT_EQ(result, true);
}

/// @page FunctionGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests where Create() succeeds**
/// @endverbatim
/// @}
TEST_F(FunctionGroup_UT, FunctionGroupCreateSuccess)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);
    const ara::core::String& f_funcGroupStateArPath = "xaap/MachineFG/";
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);

    processDatabaseMap->setState(0, prodStruct);

    // State Create
    auto fgroup_result = ara::exec::FunctionGroup::Create("xaap/MachineFG");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroup fgroup = std::move(fgroup_result).Value();
    ASSERT_EQ(fgroup.GetFunctionGroupNamePath(), "xaap/MachineFG");
}

/// @page FunctionGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the index parameter of the setState method**
/// @endverbatim
/// @}
TEST_F(FunctionGroup_UT, setState_boundaryChecks)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap;
    processDatabaseMap.init(pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME));
    processDatabaseMap.create(0600U);
    exm::psc::ARPathStruct prodStruct;

    ASSERT_TRUE(processDatabaseMap->setState(0, prodStruct));
    ASSERT_FALSE(processDatabaseMap->setState(-1, prodStruct));
    ASSERT_FALSE(processDatabaseMap->setState(UINT32_MAX, prodStruct));
}

/// @page FunctionGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test where Create() fails because argument FunctionGroup does not exist in ProcessDatabase**
/// @endverbatim
/// @}
TEST_F(FunctionGroup_UT, FunctionGroupCreateNotFindFailure)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);
    const ara::core::String& f_funcGroupStateArPath = "xaap/MachineFG/";
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);

    processDatabaseMap->setState(0, prodStruct);

    // State Create
    auto fgroup_result = ara::exec::FunctionGroup::Create("xaap/DefaultFG");
    ASSERT_EQ(fgroup_result, ara::core::Result<ara::exec::FunctionGroup>::FromError(ara::exec::ExecErrc::kMetaModelError).Error());
}

/// @page FunctionGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test where Create() fails because the argument State is not in DateBase**
/// @endverbatim
/// @}
TEST_F(FunctionGroup_UT, FunctionGroupCreateArgumentFailure)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);
    const ara::core::String& f_funcGroupStateArPath = "xaap/MachineFG";
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);

    processDatabaseMap->setState(0, prodStruct);

    // State Create
    auto fgroup_result = ara::exec::FunctionGroup::Create("MachineFG");
    ASSERT_EQ(fgroup_result, ara::core::Result<ara::exec::FunctionGroup>::FromError(ara::exec::ExecErrc::kGeneralError).Error());
}

/// @page FunctionGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test where ProcessDatabase open fails in Create()**
/// @endverbatim
/// @}
TEST_F(FunctionGroup_UT, FunctionGroupCreateOpenFailure)
{
    // MachineFG create
    auto fgroup_result = std::move(ara::exec::FunctionGroup::Create("MachineFG"));
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroup fgroup = std::move(fgroup_result).Value();
    ASSERT_EQ(fgroup.GetFunctionGroupNamePath(), "MachineFG");
}

} // namespace testing
} // namespace exm