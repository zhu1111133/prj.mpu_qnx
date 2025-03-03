//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// \file      Thread_UT.cpp
/// \brief     UTILS Test Cases for Threads
/// \copyright Robert Bosch GmbH  2018
/// \author    Jyothi Gowda
/// \version
/// \remarks   to be changed by user: no <BR>
///            platform dependent:    no
///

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
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of Thread class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for Thread class.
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
