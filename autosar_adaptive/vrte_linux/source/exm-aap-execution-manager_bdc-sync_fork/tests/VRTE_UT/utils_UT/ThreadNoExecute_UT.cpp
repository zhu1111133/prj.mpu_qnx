//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// \file      ThreadNoExecute_UT.cpp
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
/// @brief   Fixture for additional unit testing of Thread

/// @page ThreadNoExecute_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  ThreadNoExecute_UT
///      :id: TS_UT_ThreadNoExecute
///      :status: accepted
///      :tests: SC_EXM_UTILS
///
///      **Test Scope**
///
///          This unit test case is to verify the behaviour of Thread when created with nullptr.
///
///      **Test Design**
///
///          Google test with mocked interfaces for Thread class.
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

    void routine() {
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