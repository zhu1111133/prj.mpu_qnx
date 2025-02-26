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
/// @file      StateClientNotificator_UT.cpp
/// @brief     Unit tests for the StateClientNotificator class
/// @author    Jin Imamura
//====================================================================================

#include "FileSync.hpp"
#include "TestLogger.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include "ara_exec_state_client/StateClientNotificator.hpp"

namespace exm
{

namespace testing
{
/// @brief Fixture for State Client Notificator unit test

/// @page StateClientNotificator_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: StateClientNotificator_UT
///      :id: TS_UT_StateClientNotificator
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
///         This unit test case is to verify the functionalities of StateClientNotificator_UT class.
///
///      **Test Design**
///
///         Google test for StateClientNotificator_UT class.
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | result              | Valid        | [0 <= UINT32_MAX]                | | -1: `SetStatePartFinished_BoundaryMIN`_                       |
///         |                     |              |                                  | | 0: `SetStatePartFinished_BoundaryCheck`_                      |
///         |                     |              |                                  | | UINT32_MAX: `SetStatePartFinished_BoundaryMAX`_               |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         |nrOfFailedTransitions| Valid        | [0 <= UINT32_MAX]                | | -1: `SetStateFinished_BoundaryMIN`_                           |
///         |                     |              |                                  | | 0: `SetStateFinished_checkforZero`_                           |
///         |                     |              |                                  | | UINT32_MAX: `SetStateFinished_BoundaryMAX`_                   |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: StateClientNotificator_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    StateClientNotificator_UT
class StateClientNotificator_UT : public ::testing::Test
{
public:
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

/// @page StateClientNotificator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests for SetStatePartFinished() Failure**
///
/// @endverbatim
/// @}
TEST_F(StateClientNotificator_UT, SetStatePartFinishedFailure)
{
    ara::exec::StateClientNotificator notificator;
    notificator.SetStatePartFinished(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, "DefaultFG", "On");
    ASSERT_EQ(notificator.errorPartFinished, bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS);
}

/// @page StateClientNotificator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Maximum boundary check of the result parameter of the SetStatePartFinished method**
///
/// @endverbatim
/// @}
TEST_F(StateClientNotificator_UT, SetStatePartFinished_BoundaryMIN)
{
    ara::exec::StateClientNotificator notificator;
    notificator.SetStatePartFinished(static_cast<bosch::vrte::exm::StateClientResult>(-1), "DefaultFG", "On");
    ASSERT_NE(notificator.errorPartFinished, bosch::vrte::exm::StateClientResult::OK);
}

/// @page StateClientNotificator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the result parameter of the SetStatePartFinished method**
///
/// @endverbatim
/// @}
TEST_F(StateClientNotificator_UT, SetStatePartFinished_BoundaryCheck)
{
    ara::exec::StateClientNotificator notificator;
    notificator.SetStatePartFinished(static_cast<bosch::vrte::exm::StateClientResult>(0), "DefaultFG", "On");
    ASSERT_EQ(notificator.errorPartFinished, bosch::vrte::exm::StateClientResult::OK);
}

/// @page StateClientNotificator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ***Test case: Minimum boundary check of the result parameter of the SetStatePartFinished method**
///
/// @endverbatim
/// @}
TEST_F(StateClientNotificator_UT, SetStatePartFinished_BoundaryMAX)
{
    ara::exec::StateClientNotificator notificator;
    notificator.SetStatePartFinished(static_cast<bosch::vrte::exm::StateClientResult>(UINT32_MAX), "DefaultFG", "On");
    ASSERT_NE(notificator.errorPartFinished, bosch::vrte::exm::StateClientResult::OK);
}

/// @page StateClientNotificator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for SetStateFinished() to fail if an error is received in SetStatePartFinished**
///
/// @endverbatim
/// @}
TEST_F(StateClientNotificator_UT, SetStateFinishedFailure)
{
    ara::exec::StateClientNotificator notificator;
    auto future = notificator.promise.get_future();
    notificator.SetStateFinished(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, static_cast<uint32_t>(1));

    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
}

/// @page StateClientNotificator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ***Test case: Minimum boundary check of the nrOfFailedTransitions parameter of the SetStateFinished method**
///
/// @endverbatim
/// @}
TEST_F(StateClientNotificator_UT, SetStateFinished_BoundaryMIN)
{
    ara::exec::StateClientNotificator notificator;
    auto future = notificator.promise.get_future();
    notificator.SetStateFinished(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,(-1));

    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
}

/// @page StateClientNotificator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ***Test case: Boundary check for value zero of the nrOfFailedTransitions parameter of the SetStateFinished method**
///
/// @endverbatim
/// @}
TEST_F(StateClientNotificator_UT, SetStateFinished_checkforZero)
{
    ara::exec::StateClientNotificator notificator;
    auto future = notificator.promise.get_future();
    notificator.SetStateFinished(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, 0);

    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
}

/// @page StateClientNotificator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ***Test case: Maximum boundary check of the nrOfFailedTransitions parameter of the SetStateFinished method**
///
/// @endverbatim
/// @}
TEST_F(StateClientNotificator_UT, SetStateFinished_BoundaryMAX)
{
    ara::exec::StateClientNotificator notificator;
    auto future = notificator.promise.get_future();
    notificator.SetStateFinished(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, UINT32_MAX);

    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
}

/// @page StateClientNotificator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for SetStateFinished() to fail if no error is received in SetStatePartFinished**
///
/// @endverbatim
/// @}
TEST_F(StateClientNotificator_UT, SetStateFinishedStateClientResultToExecErrcFailure)
{
    ara::exec::StateClientNotificator notificator;
    auto future = notificator.promise.get_future();
    notificator.SetStateFinished(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, static_cast<uint32_t>(0));

    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
}

/// @page StateClientNotificator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests for GetStateFinished() Failure**
///
/// @endverbatim
/// @}
TEST_F(StateClientNotificator_UT, GetStateFinishedFailure)
{
    ara::exec::StateClientNotificator notificator;
    auto future = notificator.promise.get_future();
    notificator.GetStateFinished(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, "MachinFG", static_cast<uint32_t>(0));

    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
}

/// @page StateClientNotificator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests for GetExecutionErrorFinished() Failure**
///
/// @endverbatim
/// @}
TEST_F(StateClientNotificator_UT, GetExecutionErrorFinishedFailure)
{
    ara::exec::StateClientNotificator notificator;
    auto future = notificator.promise.get_future();
    notificator.GetExecutionErrorFinished(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, "MachinFG", static_cast<uint32_t>(0));

    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
}

} // namespace testing
} // namespace exm