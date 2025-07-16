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
/// @file      ThreadNoExecute_UT.cpp
/// @brief     Unit tests for the Thread class
/// @author    Jyothi Gowda
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "utils/Thread.hpp"
#include "utils/StdReturnType.hpp"
#include "function_replacement/Thread.hpp"
#include <pthread.h>

namespace exm
{
namespace testing
{
/// @brief   Fixture for additional unit testing of Thread

/// @page ThreadNoExecute_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  ThreadNoExecute_UT
///      :id: TS_UT_ThreadNoExecute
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
///         This unit test case is to verify the behaviour of Thread when created with nullptr.
///
///      **Test Design**
///
///         Google test with mocked interfaces for Thread class.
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
///      .. doxygenpage:: ThreadNoExecute_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ThreadNoExecute_UT
class ThreadNoExecute_UT : public ::testing::Test, public utils::IThread
{
public:
    /// \brief UTILS Thread Test Constructor
    ///
    ///
    ThreadNoExecute_UT() {}

    /// \brief UTILS Ipc Test Destructor
    ///
    ///
    ~ThreadNoExecute_UT()
    {
        // intentionally left blank
    }
    /// \brief Component Under Test 1
    utils::Thread thread;

    void routine()
    {
        ASSERT_FALSE(true) << "Executed thread, but shouldn't have";
    }
};

/// @page ThreadNoExecute_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Don't execute thread if nullptr is provided.**
///
/// @endverbatim
/// @}
TEST_F(ThreadNoExecute_UT, DontExecuteThreadIfNullptrIsProvided)
{
    ReplaceThreadCreateArgWithNullptrIn(1);
    ASSERT_OK(thread.create(*this, "some thread"));
    ASSERT_OK(thread.join());
}

} // namespace testing
} // namespace exm