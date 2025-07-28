//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// \file      ThreadCancelling_UT.cpp
/// \brief     UTILS Test Cases for Threads
/// \copyright Robert Bosch GmbH  2018
/// \author    Adrian Pass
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
/// @brief   Fixture for additional unit testing of Thread

/// @page ThreadCancelling_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  ThreadCancelling_UT
///      :id: TS_UT_ThreadCancelling
///      :status: accepted
///      :tests: SC_EXM_UTILS
///
///      **Test Scope**
///
///          This unit test case is to verify the cancellation functionality of Thread class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for Thread class.
///
///      **Test cases**
///
///      .. doxygenpage:: ThreadCancelling_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ThreadCancelling_UT
class ThreadCancelling_UT : public ::testing::Test, public utils::IThread
{
public:
    /// \brief UTILS Thread Test Constructor
    ///
    ///
    ThreadCancelling_UT() {}

    /// \brief UTILS Ipc Test Destructor
    ///
    ///
    ~ThreadCancelling_UT()
    {
        // intentionally left blank
    }
    /// \brief Component Under Test 1
    utils::Thread thread;

    void routine()
    {
        while (true)
        {
            sched_yield();
            pthread_testcancel();
        }
    }
};

/// @page ThreadCancelling_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Various thread cancelling tests.**
///
/// @endverbatim
/// @}
TEST_F(ThreadCancelling_UT, ThreadCancelling)
{
    ASSERT_EQ(StdReturnType::OK, thread.create(*this, "some manual cancel thread"));
    ASSERT_EQ(StdReturnType::OK, thread.cancel());
    ASSERT_EQ(StdReturnType::OK, thread.join());

    // Test its auto cancellation.
    ASSERT_EQ(StdReturnType::OK, thread.create(*this, "some auto cancel thread"));
}

} // namespace testing
} // namespace exm