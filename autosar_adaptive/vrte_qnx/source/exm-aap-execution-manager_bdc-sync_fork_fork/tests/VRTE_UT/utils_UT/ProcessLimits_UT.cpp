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
/// @file      ProcessLimits_UT.cpp
/// @brief     Unit tests for the ProcessLimits class
/// @author    Arnaud Riess
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#define private public
#include "utils/ProcessLimits.hpp"
#undef private

#include "test_support.hpp"
#include "FileSync.hpp"

extern "C" void __gcov_flush();

namespace exm
{
namespace testing
{

/// @brief   Fixture for unit testing of ProcessLimits

/// @page ProcessLimits_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  ProcessLimits_UT
///      :id: TS_UT_ProcessLimits
///      :status: accepted
///      :tests: SC_EXM_UTILS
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
///         This unit test case is to verify the functionalities of ProcessLimits class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ProcessLimits class.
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
///      .. doxygenpage:: ProcessLimits_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessLimits_UT
class ProcessLimits_UT : public ::testing::Test
{
public:
    utils::ProcessLimits limits; // Object under test

    virtual void SetUp() override {}

    virtual void TearDown() override {}
};

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Pushing a new process limit**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, PushLimit)
{
    utils::ProcessLimit tlimit0(utils::ProcessLimit::LimitType::STACK, 100);
    ASSERT_EQ(limits.PushLimit(tlimit0), StdReturnType::OK);

    utils::ProcessLimit tlimit1(utils::ProcessLimit::LimitType::STACK, 4300000000);
    ASSERT_EQ(limits.PushLimit(tlimit1), StdReturnType::GENERAL_ERROR);
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: clear limit**
///
/// @endverbatim
/// @}a
TEST_F(ProcessLimits_UT, ClearLimit)
{
    utils::ProcessLimit::LimitValue limitValue = 0U;
    utils::ProcessLimit tlimit(utils::ProcessLimit::LimitType::STACK, 100);
    limits.PushLimit(tlimit);
    limits.ClearLimit();
    StdReturnType rv = limits.GetLimitByType(utils::ProcessLimit::LimitType::STACK, limitValue);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Pushing a new process limit when limit type is already set (bad case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, PushLimitWhenTypeAlreadySet)
{
    utils::ProcessLimit tlimit_stack0(utils::ProcessLimit::LimitType::STACK, 100);
    ASSERT_EQ(limits.PushLimit(tlimit_stack0), StdReturnType::OK);

    utils::ProcessLimit tlimit_stack1(utils::ProcessLimit::LimitType::STACK, 1000);
    ASSERT_EQ(limits.PushLimit(tlimit_stack1), StdReturnType::GENERAL_ERROR);

    utils::ProcessLimit tlimit_cpu(utils::ProcessLimit::LimitType::CPU, 10);
    ASSERT_EQ(limits.PushLimit(tlimit_cpu), StdReturnType::OK);
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Pushing a new process limit with invalid type (bad case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, PushLimitWithInvalidType)
{
    utils::ProcessLimit tlimit_invalid(utils::ProcessLimit::LimitType::INVALID, 100);
    ASSERT_EQ(limits.PushLimit(tlimit_invalid), StdReturnType::GENERAL_ERROR);
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: fails to push a new process limit(bad case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, PushLimitFails)
{
    utils::ProcessLimit tlimit_invalid(utils::ProcessLimit::LimitType::INVALID, 100);
    utils::ProcessLimit tlimit_stack0(utils::ProcessLimit::LimitType::STACK, 100);
    utils::ProcessLimit tlimit_cpu(utils::ProcessLimit::LimitType::CPU, 10);
    utils::ProcessLimit tlimit_addressspace(utils::ProcessLimit::LimitType::ADDRESSSPACE, 10);
    utils::ProcessLimit tlimit_heap(utils::ProcessLimit::LimitType::HEAP, 10);
    limits.limits.Push_back(tlimit_invalid);
    limits.limits.Push_back(tlimit_stack0);
    limits.limits.Push_back(tlimit_cpu);
    limits.limits.Push_back(tlimit_addressspace);
    ASSERT_EQ(limits.PushLimit(tlimit_heap), StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get the limit of a defined type (good case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, GetLimitByType)
{
    utils::ProcessLimit::LimitValue limitValue;

    utils::ProcessLimit tlimit_stack(utils::ProcessLimit::LimitType::STACK, 100);
    ASSERT_EQ(limits.PushLimit(tlimit_stack), StdReturnType::OK);

    utils::ProcessLimit tlimit_cpu(utils::ProcessLimit::LimitType::CPU, 1);
    ASSERT_EQ(limits.PushLimit(tlimit_cpu), StdReturnType::OK);

    utils::ProcessLimit tlimit_addressspace(utils::ProcessLimit::LimitType::ADDRESSSPACE, 10);
    ASSERT_EQ(limits.PushLimit(tlimit_addressspace), StdReturnType::OK);

    StdReturnType rv = limits.GetLimitByType(utils::ProcessLimit::LimitType::STACK, limitValue);

    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(limitValue, 100);

    rv = limits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, limitValue);

    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(limitValue, 1);

    rv = limits.GetLimitByType(utils::ProcessLimit::LimitType::ADDRESSSPACE, limitValue);

    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(limitValue, 10);
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get the limit of a defined type, which is not yet set (bad case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, GetLimitByTypeNotYetSet)
{
    utils::ProcessLimit::LimitValue limitValue = 0U;
    utils::ProcessLimit tlimit_stack(utils::ProcessLimit::LimitType::STACK, 100);
    ASSERT_EQ(limits.PushLimit(tlimit_stack), StdReturnType::OK);

    utils::ProcessLimit tlimit_addressspace(utils::ProcessLimit::LimitType::ADDRESSSPACE, 10);
    ASSERT_EQ(limits.PushLimit(tlimit_addressspace), StdReturnType::OK);

    StdReturnType rv = limits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, limitValue);

    ASSERT_EQ(rv, StdReturnType::INVALID_STATE);
    ASSERT_EQ(limitValue, 0);
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Creating a new process limit (good case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, CreateLimitDefaultCtor)
{
    utils::ProcessLimit tlimit;

    ASSERT_EQ(tlimit.GetLimitType(), utils::ProcessLimit::LimitType::INVALID);
    ASSERT_EQ(tlimit.GetLimitValue(), 0U);
    ASSERT_TRUE(tlimit.IsOfType(utils::ProcessLimit::LimitType::INVALID));
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Creating a new process limit (good case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, CreateLimit)
{
    utils::ProcessLimit tlimit(utils::ProcessLimit::LimitType::CPU, 10U);

    ASSERT_EQ(tlimit.GetLimitType(), utils::ProcessLimit::LimitType::CPU);
    ASSERT_EQ(tlimit.GetLimitValue(), 10U);
    ASSERT_TRUE(tlimit.IsOfType(utils::ProcessLimit::LimitType::CPU));
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Normal operation of copy assignment operator (intended for ProcessLimit)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, CopyOperator)
{
    utils::ProcessLimit tlimit(utils::ProcessLimit::LimitType::CPU, 10U);
    utils::ProcessLimit tlimitOther;

    tlimitOther = tlimit;

    ASSERT_EQ(tlimit.GetLimitType(), tlimitOther.GetLimitType());
    ASSERT_EQ(tlimit.GetLimitValue(), tlimitOther.GetLimitValue());
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Copy itself with copy assignment operator**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, CopyOperatorItself)
{
    utils::ProcessLimit tlimit(utils::ProcessLimit::LimitType::CPU, 10U);

    tlimit = tlimit;

    ASSERT_EQ(tlimit.GetLimitType(), utils::ProcessLimit::LimitType::CPU);
    ASSERT_EQ(tlimit.GetLimitValue(), 10U);

    utils::ProcessLimits tlimits;

    tlimits.PushLimit(tlimit);
    tlimits = tlimits;

    utils::ProcessLimit::LimitValue value = 0;
    tlimits.GetLimitByType(tlimit.GetLimitType(), value);

    ASSERT_EQ(value, tlimit.GetLimitValue());
}

/*int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("gtest_utils_unit");

    int result = RUN_ALL_TESTS();
    ASSERT_EQUAL(0, result, "One or more test cases failed.");

    TEST_PASSED();
    #ifdef DO_COVERAGE
        __gcov_flush();
    #endif
    FileSync::LockIfPossible("test_finished.log");

    return 0;
}*/

} // namespace testing
} // namespace exm
