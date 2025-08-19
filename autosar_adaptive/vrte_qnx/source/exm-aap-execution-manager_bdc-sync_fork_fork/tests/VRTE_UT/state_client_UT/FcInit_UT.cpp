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
/// @file      FcInit_UT.cpp
/// @brief     Declaration/Definition of FcInit_UT
/// @author    Alin Dumitrovici
//====================================================================================

#include "ara_exec_state_client/FcInit.hpp"
#include "ara_exec_state_client/MemoryPool.hpp"
#include "ara/core/vector.h"
#include "gtest/gtest.h"

namespace exm
{
namespace testing
{

/// @brief   Unit test for FC initialization functions of state-client library

/// @page FcInit_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FcInit_UT
///      :id: TS_UT_FcInit_UT
///      :status: accepted
///      :tests: SC_EXM_PSC
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a
///         QEMU machine, and calls the script `ut_run.py` to handle the test execution. The build artifacts are the test executables and
///         various dynamic and static libraries. The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallel. The test script opens a
///         SSH connection to the QEMU machine and runs the test executable. The script collects both the manner in which the test finishes
///         and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of FC initialization functions of psc library required by ara::core.
///
///      **Test Design**
///
///         Google test for ara_core_fcinit and ara_core_fcdeinit functions.
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different functions in different order and with different input values for
///         inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: FcInit_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @page FcInit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: successful initialization through ara_core_fcinit
///
/// @endverbatim
/// @}
TEST(FcInit_UT, InitDeinit)
{
    ara::core::Vector<ara::core::String> features;
    auto result = ara::core::Result<ara::core::InitializationStatus>::FromValue(
        ara::core::InitializationStatus::DEP_NEEDED);

    ara_core_fcinit(&features, &result);

    ASSERT_TRUE(ara::exec::ExecStateClientMemoryPool::get().is_initialized());

    auto deinitStatus = ara::core::Result<void>::FromValue();
    ara_core_fcdeinit(&deinitStatus);

    ASSERT_FALSE(ara::exec::ExecStateClientMemoryPool::get().is_initialized());
}

/// @page FcInit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call to ara_core_fcinit with features null parameter
///
/// @endverbatim
/// @}
TEST(FcInit_UT, Init_FeaturesNull)
{
    ara::core::Vector<ara::core::String> features;
    auto result = ara::core::Result<ara::core::InitializationStatus>::FromValue(
        ara::core::InitializationStatus::DEP_NEEDED);

    ara_core_fcinit(nullptr, &result);

    ASSERT_FALSE(ara::exec::ExecStateClientMemoryPool::get().is_initialized());
}

/// @page FcInit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call to ara_core_fcinit with result null parameter
///
/// @endverbatim
/// @}
TEST(FcInit_UT, DeInit_ResultNull)
{
    ara::core::Vector<ara::core::String> features;
    auto result = ara::core::Result<ara::core::InitializationStatus>::FromValue(
        ara::core::InitializationStatus::DEP_NEEDED);

    ara_core_fcinit(&features, &result);

    ASSERT_TRUE(ara::exec::ExecStateClientMemoryPool::get().is_initialized());

    ara_core_fcdeinit(nullptr);

    ASSERT_TRUE(ara::exec::ExecStateClientMemoryPool::get().is_initialized());

    auto deinitStatus = ara::core::Result<void>::FromValue();
    ara_core_fcdeinit(&deinitStatus);
}

/// @page FcInit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: InitAraExecStateClientMemoryPool doesn't initializes twice the ExecStateClientMemoryPool
///
/// @endverbatim
/// @}
TEST(FcInit_UT, InitAraExecStateClientMemoryPoolSecondCall)
{
    ara::exec::InitAraExecStateClientMemoryPool();
    ASSERT_TRUE(ara::exec::ExecStateClientMemoryPool::get().is_initialized());
    ara::exec::InitAraExecStateClientMemoryPool();
    ASSERT_TRUE(ara::exec::ExecStateClientMemoryPool::get().is_initialized());
    ara::exec::DeInitAraExecStateClientMemoryPool();
}

/// @page FcInit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: DeInitAraExecStateClientMemoryPool doesn't  deinitialize twice ExecStateClientMemoryPool
///
/// @endverbatim
/// @}
TEST(FcInit_UT, DeInitAraExecStateClientMemoryPoolSecondCall)
{
    ASSERT_FALSE(ara::exec::ExecStateClientMemoryPool::get().is_initialized());
    ara::exec::DeInitAraExecStateClientMemoryPool();
    ASSERT_FALSE(ara::exec::ExecStateClientMemoryPool::get().is_initialized());
}

} // namespace testing
} // namespace exm
