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
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of LDR_StateMachine_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for LDR_StateMachine_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: LDR_StateMachine_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class LDR_StateMachine_UT: public ::testing::Test
{
public:

    LDR_StateMachine_UT()
    {
    }

    virtual ~LDR_StateMachine_UT()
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

    ASSERT_EQ(m_pTestStateMachine->set_error_state( code_expected ), 0);
    ASSERT_EQ(m_pTestStateMachine->get_error_code(), code_expected);

    ldr::ErrorCodeInstance code_actual = m_pTestStateMachine->error_code;
    ldr::InstanceState state_actual = m_pTestStateMachine->state;

    ASSERT_EQ(code_actual, code_expected);
    ASSERT_EQ(state_actual, state_expected);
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

}   // testing
}   // exm
