//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/common_thread_std/thread_std_UT.cpp
/// @brief     Unit tests for STM class CThread
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CThread class.</ts_dd>
///
/// Notes on testing all used CThread::start() template parameters in order to
/// fulfill safety requirements:
///     start() only uses template parameters in order to forward them to
///     std::thread or exm::Thread. We expect std::thread and exm::Thread to
///     be fully tested and thus do not create additional unit tests.

#include "bosch/vrte/stm/thread.hpp"

#include <gtest/gtest.h>

#include <chrono>
#include <thread>

using namespace bosch::vrte::stm;

class Thread_Std_Test : public ::testing::Test
{
protected:
};

/// <dt>Description</dt><dd>Create and start a CThread.</dd>
/// <dt>Expected result</dt><dd>Thread is started and joined successfully.</dd>
TEST_F(Thread_Std_Test, constructor__nameAndConnectionIdAvailable)
{
    CThread thread("MyRef", "MyName");

    EXPECT_FALSE(thread.isRunning());

    bool stopped = false;

    thread.start([&stopped]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        stopped = true;
    });

    EXPECT_FALSE(stopped);
    EXPECT_TRUE(thread.isRunning());

    thread.join();

    EXPECT_TRUE(stopped);
}
