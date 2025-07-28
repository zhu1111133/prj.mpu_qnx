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
/// @file      RobustCallQNX_UT.cpp
/// @brief     Unit tests for the RobustCallQNX class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#define protected public
#define private public
#include "prd/ProcessDriver.hpp"
#undef private
#undef protected

namespace exm
{
namespace testing
{
/// @brief   Fixture for unit testing of RobustCallQNX_UT

/// @page RobustCallQNX_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  RobustCallQNX_UT
///      :id: TS_UT_RobustCallQNX
///      :status: accepted
///      :tests: SC_EXM_PRD_QNX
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
///         This unit test case is to verify the functionalities of RobustCallQNX_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for RobustCallQNX_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                        |
///         +=====================+==============+=====================================+=================================================================+
///         | max_trials          | Valid        | [-1 <= 0 <= UINT32_MAX]             | | -1: `RobustCall_BoundaryMIN`_                                 |
///         |                     |              |                                     | | 0: `ZeroTrialReturningOK`_                                    |
///         |                     |              |                                     | | UINT32_MAX: `RobustCall_BoundaryMAX`_                         |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: RobustCallQNX_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for zero trial returning success**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, ZeroTrialReturningOK)
{
    int count = 0;
    ASSERT_ERR(prd::ProcessDriver::RobustCall(0, [&] {
        count++;
        return StdReturnType::OK;
    }));
    ASSERT_EQ(count, 0);
}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for RobustCall with MAX value**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, RobustCall_BoundaryMAX)
{
    uint32_t count = 0;
    ASSERT_OK(prd::ProcessDriver::RobustCall(UINT32_MAX, [&] {
        count++;
        return StdReturnType::OK;
    }));
    ASSERT_EQ(count, 1);
}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for RobustCall with wrong value**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, RobustCall_BoundaryWrong)
{
    uint32_t count = 0;
    ASSERT_OK(prd::ProcessDriver::RobustCall(-1, [&] {
        count++;
        return StdReturnType::OK;
    }));
    ASSERT_EQ(count, 1);
}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for three trial returning success**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, ThreeTrialReturningOK)
{
    int count = 0;
    ASSERT_OK(prd::ProcessDriver::RobustCall(3, [&] {
        count++;
        return StdReturnType::OK;
    }));
    ASSERT_EQ(count, 1);
}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for three trial returning error**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, ThreeTrialReturningError)
{
    int count = 0;
    ASSERT_ERR(prd::ProcessDriver::RobustCall(3, [&] {
        count++;
        return StdReturnType::GENERAL_ERROR;
    }));
    ASSERT_EQ(count, 1);
}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for three trial returning invalid once**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, ThreeTrialReturningInvalidOnce)
{
    int count = 0;
    ASSERT_OK(prd::ProcessDriver::RobustCall(3, [&] {
        StdReturnType rv = StdReturnType::OK;
        if (count < 1)
        {
            rv = StdReturnType::INVALID_STATE;
        }
        count++;
        return rv;
    }));
    ASSERT_EQ(count, 2);
}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for three trial returning twice**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, ThreeTrialReturningInvalidTwice)
{
    int count = 0;
    ASSERT_OK(prd::ProcessDriver::RobustCall(3, [&] {
        StdReturnType rv = StdReturnType::OK;
        if (count < 2)
        {
            rv = StdReturnType::INVALID_STATE;
        }
        count++;
        return rv;
    }));
    ASSERT_EQ(count, 3);
}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for three trial returning three time**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, ThreeTrialReturningInvalidThreeTime)
{
    int count = 0;
    ASSERT_ERR(prd::ProcessDriver::RobustCall(3, [&] {
        StdReturnType rv = StdReturnType::OK;
        if (count < 3)
        {
            rv = StdReturnType::INVALID_STATE;
        }
        count++;
        return rv;
    }));
    ASSERT_EQ(count, 3);
}

} // namespace testing
} // namespace exm
