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
/// @file      ErrorConversion_UT.cpp
/// @brief     Unit tests for the ErrorConversion
/// @author    Iulian Roman
//====================================================================================

#include "FileSync.hpp"
#include "TestLogger.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include <unistd.h>
#include "ara_exec_state_client/ErrorConversion.hpp"
#include <iostream>

namespace exm
{

namespace testing
{

/// @brief   Fixture for Error Conversion unit test

/// @page ErrorConversion_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ErrorConversion_UT
///      :id: TS_UT_ErrorConversion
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
///         This unit test case is to verify the functionalities of ErrorConversion_UT class.
///
///      **Test Design**
///
///         Google test for ErrorConversion_UT class.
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
///      .. doxygenpage:: ErrorConversion_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ErrorConversion_UT
class ErrorConversion_UT : public ::testing::Test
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

/// @page ErrorConversion_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for StateClientResultToExecErrc()**
///
/// @endverbatim
/// @}
TEST_F(ErrorConversion_UT, StateClientResultToExecErrcConversions)
{
    ara::exec::ExecErrc errc;
    ASSERT_EQ(StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult::OK, errc), false);

    ASSERT_EQ(StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult::STARTING_PROCESS_FAILED, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kFailedUnexpectedTerminationOnEnter);

    ASSERT_EQ(StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult::CANCELLED, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kCancelled);

    ASSERT_EQ(StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult::CHANNEL_ERROR, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kCommunicationError);

    ASSERT_EQ(StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult::IN_TRANSITION, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kInTransitionToSameState);

    ASSERT_EQ(StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult::ALREADY_IN_STATE, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kAlreadyInState);

    ASSERT_EQ(StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult::IN_ERROR_STATE, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kFailedUnexpectedTerminationOnExit);

    ASSERT_EQ(StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult::FAILED, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kFailed);

    ASSERT_EQ(StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kGeneralError);

    ASSERT_EQ(StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult::TIMEOUT, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kGeneralError);

    ASSERT_EQ(StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult::INVALID_MESSAGE, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kGeneralError);

    ASSERT_EQ(StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kInvalidArguments);

    ASSERT_EQ(StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult::INVALID_TRANSITION, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kInvalidTransition);

    ASSERT_EQ(StateClientResultToExecErrc(static_cast<bosch::vrte::exm::StateClientResult>(-1), errc), true);
}

/// @page ErrorConversion_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetInitialMachineStateResultToExecErrc()**
///
/// @endverbatim
/// @}
TEST_F(ErrorConversion_UT, GetInitialMachineStateResultToExecErrcConversions)
{
    ara::exec::ExecErrc errc;
    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult::OK, errc), false);

    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult::CANCELLED, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kCancelled);

    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult::CHANNEL_ERROR, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kCommunicationError);

    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult::STARTING_PROCESS_FAILED, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kFailed);

    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult::IN_ERROR_STATE, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kFailed);

    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult::FAILED, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kFailed);

    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kGeneralError);

    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult::TIMEOUT, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kGeneralError);

    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult::IN_TRANSITION, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kGeneralError);

    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult::ALREADY_IN_STATE, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kGeneralError);

    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult::INVALID_MESSAGE, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kGeneralError);

    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kGeneralError);

    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult::INVALID_TRANSITION, errc), true);
    ASSERT_EQ(errc, ara::exec::ExecErrc::kGeneralError);

    ASSERT_EQ(GetInitialMachineStateResultToExecErrc(static_cast<bosch::vrte::exm::StateClientResult>(-1), errc), true);
}

} // namespace testing
} // namespace exm