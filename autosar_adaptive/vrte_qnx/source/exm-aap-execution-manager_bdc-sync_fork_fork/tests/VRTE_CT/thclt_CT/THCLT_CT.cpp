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
/// @file      THCLT_CT.cpp
/// @brief     Component test for the Thread.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Riho Miyake
//=====================================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "bosch/vrte/exm/Thread.hpp"
#include <stdio.h>

using testing::_;
using ::testing::Return;

namespace exm
{
namespace testing
{

int GlobalInt = 0;
void dummyThread()
{
    GlobalInt++;
}

class THCLT_CT : public ::testing::Test
{
public:
    void SetUp() override
    {
        ASSERT_EQ(0, pthread_attr_init(&pAttr_default));
    }

    void TearDown() override
    {
        ASSERT_EQ(0, pthread_attr_destroy(&pAttr_default));
    }
    pthread_attr_t pAttr_default;
};

TEST_F(THCLT_CT, ThreadSuccess)
{
    const char str[] = "{ \"namePrefix\" :\"th0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);

    // Create Thread
    ::bosch::vrte::exm::Thread thread("TestAttr0", "MyThread", &dummyThread);

    // Test assertion
    ASSERT_EQ(thread.assertion(), StdReturnType::OK);

    // Test getThreadAttr
    const ::bosch::vrte::exm::ThreadAttr* threadAttr = thread.getThreadAttr();
    ASSERT_NE(threadAttr, nullptr);
    const pthread_attr_t* pAttr = threadAttr->getPthreadAttr();
    auto runmask = threadAttr->getThreadRunmask();
    ASSERT_EQ(*runmask, 3);
    auto threadName = threadAttr->getThreadNamePrefix();
    ASSERT_STREQ(threadName->AsStr(), "th0");
    sched_param schedParam;
    ASSERT_EQ(0, pthread_attr_getschedparam(pAttr, &schedParam));
    uint32_t priority = schedParam.sched_priority;
    ASSERT_EQ(priority, 1);
    int32_t policy;
    ASSERT_EQ(0, pthread_attr_getschedpolicy(pAttr, &policy));
    ASSERT_EQ(policy, SCHED_FIFO);
    size_t stacksize;
    ASSERT_EQ(0, pthread_attr_getstacksize(pAttr, &stacksize));
    ASSERT_EQ(stacksize, (512 + PTHREAD_STACK_MIN));

    // Test getThreadName
    ASSERT_STREQ(thread.getThreadName()->AsStr(), "th0/MyThread");

    // Test join
    ASSERT_EQ(thread.join(), StdReturnType::OK);
}

} // namespace testing
} // namespace exm