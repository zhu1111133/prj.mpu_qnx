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
//
/// @file   MachineStateManager_UT.cpp
/// @brief  test for MachineStateManager class
//====================================================================================

#include <stdio.h>

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "msm/MachineStateManager.hpp"

namespace exm
{
namespace testing
{

static constexpr uint8_t NAME_SIZE_MAX = 100;
static constexpr FuncGroupId MACHINE_STATE_ID = static_cast<FuncGroupId>(2);
static constexpr FuncGroupStateId OFF_ID = static_cast<FuncGroupStateId>(1);
static constexpr FuncGroupStateId SHUTDOWN_ID = static_cast<FuncGroupStateId>(5);
static constexpr FuncGroupStateId RESTART_ID = static_cast<FuncGroupStateId>(6);

/// @class MachineStateManager_UT
/// @brief Fixture for Machine State Manager unit testing
///
/// @page MachineStateManager_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MachineStateManager_UT
///      :id: TS_UT_MachineStateManager
///      :status: accepted
///      :tests:
///         SC_EXM_FGCHNL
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
///         This test is focusing on Machine state manager.
///
///      **Test Design**
///
///         Google test with mocked interfaces for MachineStateManager_UT class.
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
///      .. doxygenpage:: MachineStateManager_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class MachineStateManager_UT : public ::testing::Test
{

public:
    MachineStateManager_UT() {}

    virtual void SetUp()
    {
        msm_default = new msm::MachineStateManager();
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
        delete msm_default;
    }

    msm::MachineStateManager* msm_default;
};

/// @page MachineStateManager_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test the CheckTransition() api for negative cases**
///
/// @endverbatim
/// @}
/* test the CheckTransition() api for negative cases */
TEST_F(MachineStateManager_UT, CheckTransition)
{
    /* calling CheckTransition() to disabled shm */
    msm::SpecialAction ret2 = msm_default->CheckTransition(MACHINE_STATE_ID, OFF_ID);
    ASSERT_NE(ret2, msm::SpecialAction::IGNORE_REQUEST);
    ASSERT_EQ(ret2, msm::SpecialAction::NOTHING_SPECIAL);

    /* calling CheckTransition() to disabled shm */
    ret2 = msm_default->CheckTransition(MACHINE_STATE_ID, SHUTDOWN_ID);
    ASSERT_NE(ret2, msm::SpecialAction::IGNORE_REQUEST);
    ASSERT_EQ(ret2, msm::SpecialAction::NOTHING_SPECIAL);

    /* calling CheckTransition() to disabled shm */
    ret2 = msm_default->CheckTransition(MACHINE_STATE_ID, RESTART_ID);
    ASSERT_NE(ret2, msm::SpecialAction::IGNORE_REQUEST);
    ASSERT_EQ(ret2, msm::SpecialAction::NOTHING_SPECIAL);
}
} // namespace testing
} // namespace exm
