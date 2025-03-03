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
/// @file      DaemonMemoryPool_UT.cpp
/// @brief     DaemonMemoryPool test cases
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Laura Strizu
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "utils/PmrTypes.hpp"
#include "utils/DaemonMemoryPool.hpp"

namespace exm
{
namespace testing
{

/// @brief   Unit test of DaemonMemoryPool initialization and deinitialization

/// @page DaemonMemoryPool_UnitCase
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  DaemonMemoryPool_UT
///      :id: TS_UT_DaemonMemoryPool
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
///         This unit test case is to verify the functionalities of DaemonMemoryPool initialization and deinitialization.
///
///      **Test Design**
///
///         Google test for DaemonMemoryPool initialization and deinitialization.
///
///      **Test Method Rationales**
///
///         DaemonMemoryPool initialization and deinitialization were tested by calling the functions in different order, thus all test
///         cases identified to be verified.
///
///      **Test cases**
///
///      .. doxygenpage:: DaemonMemoryPool_TestCase
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @page DaemonMemoryPool_TestCase
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: InitDaemonMemoryPool successfully initializes the DaemonMemoryPool
///
/// @endverbatim
/// @}
TEST(DaemonMemoryPool_UT, InitDaemonMemoryPoolSuccess)
{
    ASSERT_FALSE(exm::utils::DaemonMemoryPool::get().is_initialized());
    exm::utils::InitDaemonMemoryPool();
    ASSERT_TRUE(exm::utils::DaemonMemoryPool::get().is_initialized());
    exm::utils::DeInitDaemonMemoryPool();
}

/// @page DaemonMemoryPool_TestCase
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: InitDaemonMemoryPool doesn't initializes twice the DaemonMemoryPool
///
/// @endverbatim
/// @}
TEST(DaemonMemoryPool_UT, InitDaemonMemoryPoolSecondCall)
{
    exm::utils::InitDaemonMemoryPool();
    ASSERT_TRUE(exm::utils::DaemonMemoryPool::get().is_initialized());
    exm::utils::InitDaemonMemoryPool();
    ASSERT_TRUE(exm::utils::DaemonMemoryPool::get().is_initialized());
    exm::utils::DeInitDaemonMemoryPool();
}

/// @page DaemonMemoryPool_TestCase
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: DeInitDaemonMemoryPool successfully deinitialize DaemonMemoryPool
///
/// @endverbatim
/// @}
TEST(DaemonMemoryPool_UT, DeInitDaemonMemoryPoolSuccess)
{
    exm::utils::InitDaemonMemoryPool();
    ASSERT_TRUE(exm::utils::DaemonMemoryPool::get().is_initialized());
    exm::utils::DeInitDaemonMemoryPool();
    ASSERT_FALSE(exm::utils::DaemonMemoryPool::get().is_initialized());
}

/// @page DaemonMemoryPool_TestCase
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: DeInitDaemonMemoryPool doesn't  deinitialize twice DaemonMemoryPool
///
/// @endverbatim
/// @}
TEST(DaemonMemoryPool_UT, DeInitDaemonMemoryPoolSecondCall)
{
    ASSERT_FALSE(exm::utils::DaemonMemoryPool::get().is_initialized());
    exm::utils::DeInitDaemonMemoryPool();
    ASSERT_FALSE(exm::utils::DaemonMemoryPool::get().is_initialized());
}

TEST(DaemonMemoryPool_UT, DefaultMemoryPool_PmrString)
{
    exm::utils::InitDaemonMemoryPool();

    EXPECT_EXIT(
            {
                exm::utils::PmrString msg;
                msg.reserve(100);
            },
            ::testing::KilledBySignal(SIGABRT),
            "");

    exm::utils::DeInitDaemonMemoryPool();
}
} // namespace testing
} // namespace exm
