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
/// @file      LDR_StateMachine_UT.cpp
/// @brief     Unit tests for the StateMachine class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"

#define private public
#include "ldr/StateMachine.hpp"
#undef private

namespace exm
{
namespace testing
{

/// @class    LDR_StateMachine_UT
/// @brief   Fixture for component testing of the mfe_unit - LDR_StateMachine_UT
///
/// @page LDR_StateMachine_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LDR_StateMachine_UT
///      :id: TS_UT_LDR_StateMachine
///      :status: accepted
///      :tests: SC_EXM_LDR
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
///         This unit test case is to verify the functionalities of LDR_StateMachine_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for LDR_StateMachine_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | state_              | Valid        | [-1 <= 0 <= UINT8_MAX]           | | -1: `setstate_boundaryChecks`_                                |
///         |                     |              |                                  | | 0: `setstate_boundaryChecks`_                                 |
///         |                     |              |                                  | | UINT8_MAX: `setstate_boundaryChecks`_                         |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | code                | Valid        | [-1 <= 0 <= UINT8_MAX]           | | -1: `SetErrorState_boundaryChecks`_                           |
///         |                     |              |                                  | | 0: `SetErrorState_boundaryChecks`_                            |
///         |                     |              |                                  | | UINT8_MAX: `SetErrorState_boundaryChecks`_                    |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: LDR_StateMachine_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class LDR_StateMachine_UT : public ::testing::Test
{
public:
    LDR_StateMachine_UT() {}

    virtual ~LDR_StateMachine_UT() {}

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        m_pTestStateMachine = new ldr::StateMachine();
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
        delete m_pTestStateMachine;
    }

    ldr::StateMachine* m_pTestStateMachine;
};

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setstate - EMPTY**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, setstate_EMPTY)
{
    ASSERT_EQ(m_pTestStateMachine->set_state(ldr::InstanceState::EMPTY), -1);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the state_ parameter of the set_state method**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, setstate_boundaryChecks)
{
    ASSERT_EQ(m_pTestStateMachine->set_state(static_cast<exm::ldr::InstanceState>(0)), -1);
    ASSERT_EQ(m_pTestStateMachine->set_state(static_cast<exm::ldr::InstanceState>(-1)), -1);
    ASSERT_EQ(m_pTestStateMachine->set_state(static_cast<exm::ldr::InstanceState>(UINT8_MAX)), -1);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setstate - INSTALLING**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, setstate_INSTALLING)
{
    m_pTestStateMachine->state = ldr::InstanceState::INSTALLED;
    ASSERT_EQ(m_pTestStateMachine->set_state(ldr::InstanceState::INSTALLING), -1);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setstate - INSTALLING passes**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, setstate_INSTALLING_OK)
{
    m_pTestStateMachine->state = ldr::InstanceState::EMPTY;
    ASSERT_EQ(m_pTestStateMachine->set_state(ldr::InstanceState::INSTALLING), 0);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setstate - PREVIOUSLY_REMOVED basic workflow**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, setstate_PREVIOUSLY_REMOVED)
{
    m_pTestStateMachine->state = ldr::InstanceState::INSTALLED;
    ASSERT_EQ(m_pTestStateMachine->set_state(ldr::InstanceState::PREVIOUSLY_REMOVED), 0);

    m_pTestStateMachine->state = ldr::InstanceState::EMPTY;
    ASSERT_EQ(m_pTestStateMachine->set_state(ldr::InstanceState::PREVIOUSLY_REMOVED), -1);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setstate - INSTALLED**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, setstate_INSTALLED)
{
    m_pTestStateMachine->state = ldr::InstanceState::EMPTY;
    ASSERT_EQ(m_pTestStateMachine->set_state(ldr::InstanceState::INSTALLED), -1);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setstate - INSTALLED - no error**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, setstate_INSTALLEDnoerror)
{
    m_pTestStateMachine->state = ldr::InstanceState::INSTALLING;
    ASSERT_EQ(m_pTestStateMachine->set_state(ldr::InstanceState::INSTALLED), 0);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setstate - ERROR_NONE**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, setstate_ERROR)
{
    m_pTestStateMachine->error_code = ldr::ErrorCodeInstance::ERROR_NONE;
    ASSERT_EQ(m_pTestStateMachine->set_state(ldr::InstanceState::ERROR), -1);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setstate - Invalid**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, setstate_Invalid)
{
    ASSERT_EQ(m_pTestStateMachine->set_state(static_cast<ldr::InstanceState>(999)), -1);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setstate - reset error state**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, setstate_ResetError)
{
    ldr::InstanceState state_expected = ldr::InstanceState::ERROR;
    m_pTestStateMachine->state = ldr::InstanceState::ERROR;
    ldr::ErrorCodeInstance error_code_expected = ldr::ErrorCodeInstance::ERROR_NONE;
    m_pTestStateMachine->error_code = ldr::ErrorCodeInstance::ERROR_APP_NOT_AVAILABLE;

    ASSERT_EQ(m_pTestStateMachine->set_state(ldr::InstanceState::INSTALLING), -1);

    ldr::InstanceState state_actual = m_pTestStateMachine->state;
    ldr::ErrorCodeInstance error_code_actual = m_pTestStateMachine->error_code;

    ASSERT_EQ(state_actual, state_expected);
    ASSERT_EQ(error_code_actual, error_code_expected);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setstate - get_state**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, get_state)
{
    ldr::InstanceState state_expected = ldr::InstanceState::INSTALLING;
    m_pTestStateMachine->state = state_expected;

    ASSERT_EQ(m_pTestStateMachine->get_state(), state_expected);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setstate - set_error_state**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, SetErrorState)
{
    m_pTestStateMachine->state = ldr::InstanceState::INSTALLING;
    m_pTestStateMachine->error_code = ldr::ErrorCodeInstance::ERROR_NONE;

    ldr::ErrorCodeInstance code_expected = ldr::ErrorCodeInstance::ERROR_APP_NOT_AVAILABLE;
    ldr::InstanceState state_expected = ldr::InstanceState::ERROR;

    ASSERT_EQ(m_pTestStateMachine->set_error_state(code_expected), 0);
    ASSERT_EQ(m_pTestStateMachine->get_error_code(), code_expected);

    ldr::ErrorCodeInstance code_actual = m_pTestStateMachine->error_code;
    ldr::InstanceState state_actual = m_pTestStateMachine->state;

    ASSERT_EQ(code_actual, code_expected);
    ASSERT_EQ(state_actual, state_expected);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the code parameter of the set_error_state method**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, SetErrorState_boundaryChecks)
{
    ASSERT_EQ(m_pTestStateMachine->set_error_state(static_cast<exm::ldr::ErrorCodeInstance>(-1)), 0);
    ASSERT_EQ(m_pTestStateMachine->set_error_state(static_cast<exm::ldr::ErrorCodeInstance>(0)), -1);
    ASSERT_EQ(m_pTestStateMachine->set_error_state(static_cast<exm::ldr::ErrorCodeInstance>(UINT8_MAX)), 0);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setstate - get_error_code**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, GetErrorCode)
{
    ldr::ErrorCodeInstance code_expected = ldr::ErrorCodeInstance::ERROR_APP_NOT_AVAILABLE;
    m_pTestStateMachine->error_code = code_expected;

    ASSERT_EQ(m_pTestStateMachine->get_error_code(), code_expected);
}

/// @page LDR_StateMachine_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: reload_state**
///
/// @endverbatim
/// @}
TEST_F(LDR_StateMachine_UT, reload_state)
{
    m_pTestStateMachine->state = ldr::InstanceState::INSTALLED;
    m_pTestStateMachine->error_code = ldr::ErrorCodeInstance::ERROR_APP_NOT_AVAILABLE;

    m_pTestStateMachine->reload_state();

    ASSERT_EQ(m_pTestStateMachine->state, ldr::InstanceState::INSTALLING);
    ASSERT_EQ(m_pTestStateMachine->error_code, ldr::ErrorCodeInstance::ERROR_NONE);
}

} // namespace testing
} // namespace exm
