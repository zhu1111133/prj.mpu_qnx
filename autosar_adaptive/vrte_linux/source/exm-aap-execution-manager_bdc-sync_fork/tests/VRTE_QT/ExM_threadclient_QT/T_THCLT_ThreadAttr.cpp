//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      threadAttribute_test_app.cpp
/// @brief     Test application for running threads via the ThreadClient API
/// @author    Avnish Kasbi
//=============================================================================

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "TestMacros.hpp"
#include "FileSync.hpp"
#include "utils/NumCores.hpp"

#include "bosch/vrte/exm/Thread.hpp"

#include "AraExecMacros.hpp"

namespace exm
{
namespace testing
{

/// Test fixture for testing Threads
class T_THCLT_ThreadAttr : public ::testing::Test
{
public:

    void SetUp() override
    {
        ASSERT_EQ(0,pthread_attr_init(&defaultAttr));
    }

    void TearDown() override
    {
        ASSERT_EQ(0,pthread_attr_destroy(&defaultAttr));
    }

    void assert_default_priority()
    {
        const pthread_attr_t *pAttr = threadAttr.getPthreadAttr();
        ASSERT_NE(pAttr, nullptr);

        sched_param schedParam;
        sched_param schedParam_default;
        ASSERT_EQ(0,pthread_attr_getschedparam(pAttr,&schedParam));
        ASSERT_EQ(0,pthread_attr_getschedparam(&defaultAttr,&schedParam_default));
        uint32_t priority = schedParam.sched_priority;
        uint32_t priority_default = schedParam_default.sched_priority;
        ASSERT_EQ(priority,priority_default);
        ASSERT_GE(priority, 0);
        ASSERT_GE(priority_default, 0);
    }

    void assert_default_policy()
    {
        const pthread_attr_t *pAttr = threadAttr.getPthreadAttr();
        ASSERT_NE(pAttr, nullptr);

        int32_t policy = -1;
        int32_t policy_default = -1;
        ASSERT_EQ(0,pthread_attr_getschedpolicy(pAttr,&policy));
        ASSERT_EQ(0,pthread_attr_getschedpolicy(&defaultAttr,&policy_default));
        ASSERT_EQ(policy,policy_default);
        ASSERT_GE(policy, 0);
        ASSERT_GE(policy_default, 0);
    }

    void assert_default_stack()
    {
        const pthread_attr_t *pAttr = threadAttr.getPthreadAttr();
        ASSERT_NE(pAttr, nullptr);

        size_t stacksize;
        size_t stacksize_default;
        ASSERT_EQ(0,pthread_attr_getstacksize(pAttr,&stacksize));
        ASSERT_EQ(0,pthread_attr_getstacksize(&defaultAttr,&stacksize_default));
        ASSERT_EQ(stacksize,stacksize_default);
    }

    void assert_default_runmask()
    {
        auto runmask = threadAttr.getThreadRunmask();
        ASSERT_EQ(runmask, nullptr);
    }

    void assert_default_name()
    {
        auto threadName = threadAttr.getThreadNamePrefix();
        ASSERT_EQ(threadName, nullptr);
    }

    pthread_attr_t defaultAttr;
    bosch::vrte::exm::ThreadAttr threadAttr;
};

TEST_F(T_THCLT_ThreadAttr, ThreadAttrConfigured)
{
    ASSERT_EQ(threadAttr.readAttr("TestAttrSet"), StdReturnType::OK );
    ASSERT_EQ(threadAttr.assertion(), StdReturnType::OK );

    const pthread_attr_t *pAttr = threadAttr.getPthreadAttr();

    auto runmask = threadAttr.getThreadRunmask();
    ASSERT_EQ(*runmask,3);

    auto threadName = threadAttr.getThreadNamePrefix();
    ASSERT_STREQ(threadName->AsStr(),"threadNameSet");

    sched_param schedParam;
    ASSERT_EQ(0,pthread_attr_getschedparam(pAttr,&schedParam));
    uint32_t priority = schedParam.sched_priority;
    ASSERT_EQ(priority,1);

    int32_t policy;
    ASSERT_EQ(0,pthread_attr_getschedpolicy(pAttr,&policy));
    ASSERT_EQ(policy,SCHED_FIFO);

    size_t stacksize;
    ASSERT_EQ(0,pthread_attr_getstacksize(pAttr,&stacksize));
    ASSERT_EQ(stacksize,*threadAttr.getThreadStackSize());

}
TEST_F(T_THCLT_ThreadAttr, ThreadAttrDefault)
{
    const pthread_attr_t *pAttr = threadAttr.getPthreadAttr();
    ASSERT_NE(pAttr, nullptr);

    assert_default_runmask();
    assert_default_name();
    assert_default_priority();
    assert_default_policy();
    assert_default_stack();
 
}

} //testing  
} //exm
