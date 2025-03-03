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
/// @file      Thread_UT.cpp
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

/// @brief   Fixture for unit testing of Thread

/// @page Thread_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  Thread_UT
///      :id: TS_UT_Thread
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
///         This unit test case is to verify the functionalities of Thread class.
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
///      .. doxygenpage:: Thread_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    Thread_UT
class Thread_UT : public ::testing::Test, public utils::IThread
{
public:
    /// \brief UTILS Thread Test Constructor
    ///
    ///
    Thread_UT() {}

    /// \brief UTILS Ipc Test Destructor
    ///
    ///
    ~Thread_UT()
    {
        // intentionally left blank
    }
    /// \brief Component Under Test 1
    utils::Thread thread;

    void routine() {}
};

/// @page Thread_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Do nothing. Only call constructor and destructor without creating a thread. Test for fix of PJIF-13896**
///
/// @endverbatim
/// @}
TEST_F(Thread_UT, DoNothing) {}

/// @page Thread_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic creation of thread, without joining**
///
/// @endverbatim
/// @}
TEST_F(Thread_UT, CreateThread)
{
    StdReturnType rv = StdReturnType::OK;

    rv = thread.create(*this, "some thread");
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = thread.join();
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page Thread_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: **
///
/// @endverbatim
/// @}
TEST_F(Thread_UT, CreateThreadFailsWithPthreadCreateFail)
{
    StdReturnType rv = StdReturnType::OK;
    FailThreadCreateIn(1);
    FailThreadAttrDestroyIn(1);
    rv = thread.create(*this, "some thread");
    EXPECT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page Thread_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: **
///
/// @endverbatim
/// @}
TEST_F(Thread_UT, CreateThreadWithoutThreadNameSet)
{
    StdReturnType rv = StdReturnType::OK;
    FailThreadSetNameNpIn(1);
    FailThreadAttrDestroyIn(1);
    rv = thread.create(*this, "some thread");
    EXPECT_EQ(rv, StdReturnType::OK);
}

/// @page Thread_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic creating two threads**
///
/// @endverbatim
/// @}
TEST_F(Thread_UT, CreateThread_Two_Threads)
{
    StdReturnType rv = StdReturnType::OK;

    rv = thread.create(*this, "some thread");
    ASSERT_EQ(rv, StdReturnType::OK);

    // thread_created flag will be true
    rv = thread.create(*this, "some thread");
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    rv = thread.join();
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page Thread_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Joining Threads without creating thread**
///
/// @endverbatim
/// @}
TEST_F(Thread_UT, Join_WO_Thread)
{
    StdReturnType rv = StdReturnType::OK;

    // Calling thread.join() without creating thread
    rv = thread.join();
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page Thread_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Creating and joining multiple threads**
///
/// @endverbatim
/// @}
TEST_F(Thread_UT, Join_Multiple_Threads)
{
    static constexpr uint32_t nrOfThreads = 16;
    utils::Thread threadArray[nrOfThreads];
    StdReturnType result = StdReturnType::GENERAL_ERROR;

    // Create threads
    for (auto& t : threadArray)
    {
        result = t.create(*this, "some thread");
        ASSERT_EQ(result, StdReturnType::OK);
    }

    // Create threads
    for (auto& t : threadArray)
    {
        result = t.join();
        ASSERT_EQ(result, StdReturnType::OK);
    }
}

/// @page Thread_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Reuse thread object**
///
/// @endverbatim
/// @}
TEST_F(Thread_UT, Reuse_Thread)
{
    StdReturnType rv = StdReturnType::OK;
    rv = thread.create(*this, "some thread");
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = thread.join();
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = thread.create(*this, "some thread");
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = thread.join();
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = thread.create(*this, "some thread");
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = thread.join();
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page Thread_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that fail on Cancel and Join when executing a thread destructor **
///
/// @endverbatim
/// @}
TEST_F(Thread_UT, FaildDestructorThread)
{

    StdReturnType rv = StdReturnType::OK;
    rv = thread.create(*this, "some thread");
    ASSERT_EQ(rv, StdReturnType::OK);

    FailThreadJoinIn(1);
    FailThreadCancelIn(1);
}

/// @page Thread_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Various thread creation failure tests**
///
/// @endverbatim
/// @}
TEST_F(Thread_UT, FailCreatingThread)
{
    FailThreadCreateIn(1);
    ASSERT_NE(StdReturnType::OK, thread.create(*this, "some thread"));

    FailThreadAttrInitIn(1);
    ASSERT_NE(StdReturnType::OK, thread.create(*this, "some thread"));

    ASSERT_NE(StdReturnType::OK, thread.create(*this, nullptr));

    ASSERT_EQ(StdReturnType::OK, thread.create(*this, "some thread"));

    FailThreadJoinIn(1);
    ASSERT_NE(StdReturnType::OK, thread.join());

    FailThreadCancelIn(1);
    ASSERT_NE(StdReturnType::OK, thread.cancel());

    ASSERT_EQ(StdReturnType::OK, thread.join());

    ASSERT_NE(StdReturnType::OK, thread.cancel());
}

} // namespace testing
} // namespace exm
