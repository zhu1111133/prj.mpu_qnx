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
/// @file      NoisyResource_UT.cpp
/// @brief     NoisyResource_UT test cases
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Alin Maris
//====================================================================================

#include "gtest/gtest.h"
#define private public
#include "utils/NoisyResource.hpp"
#undef private

namespace exm
{
namespace testing
{

/// @brief   Unit test of NoisyResource class

/// @page NoisyResource_UnitCase
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  NoisyResource_UT
///      :id: TS_UT_NoisyResource
///      :status: drafted
///      :tests: SC_EXM_UTILS
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a
///         QEMU machine, and calls the script `ut_run.py` to handle the test execution. The build artifacts are the test executables and
///         various dynamic and static libraries. The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens
///         a SSH connection to the QEMU machine and runs the test executable. The script collects both the manner in which the test
///         finishes and its output for creating the test reports which will be available as artifacts and also for generating the
///         documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of NoisyResource methods.
///
///      **Test Design**
///
///         Google test for NoisyResource class.
///
///      **Test Method Rationales**
///
///         NoisyResource methods were tested by calling them in individually.
///
///      **Test cases**
///
///      .. doxygenpage:: NoisyResource_TestCase
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @page NoisyResource_TestCase
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: do_allocate abnormal termination
///
/// @endverbatim
/// @}
TEST(NoisyResource_UT, do_allocate)
{
    utils::NoisyResource obj{};
    std::size_t bytes{1};
    std::size_t alignment{1};

    EXPECT_EXIT(
        {
            obj.do_allocate(bytes, alignment);
        },
        ::testing::KilledBySignal(SIGABRT),
        "");
}

/// @page NoisyResource_TestCase
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: do_deallocate abnormal termination
///
/// @endverbatim
/// @}
TEST(NoisyResource_UT, do_deallocate)
{
    utils::NoisyResource obj{};
    std::size_t bytes{1};
    std::size_t alignment{1};
    int* ptr =new int{1};

    EXPECT_EXIT(
        {
            obj.do_deallocate(ptr, bytes, alignment);
        },
        ::testing::KilledBySignal(SIGABRT),
        "");
    
    delete ptr;
}

/// @page NoisyResource_TestCase
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: do_is_equal abnormal termination
///
/// @endverbatim
/// @}
TEST(NoisyResource_UT, do_is_equal)
{
    utils::NoisyResource obj{};
    utils::NoisyResource other{};

    EXPECT_EXIT(
        {
            obj.do_is_equal(other);
        },
        ::testing::KilledBySignal(SIGABRT),
        "");
}

} // namespace testing
} // namespace exm