//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      threaclient_test_app.cpp
/// @brief     Test application for running threads via the ThreadClient API
/// @author    Christian Granzin
//=============================================================================

#include <sys/types.h>
#include <sys/procfs.h>
#include <unistd.h>

#ifdef __QNX__
#include <devctl.h>
#include "process.h"
#endif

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

int GlobalInt;

void SleepAndIncrement()
{
    usleep(50000U);
    GlobalInt++;
}

// Test function to check correct setting of current thread attributes
void IncrementAndCheckCurrentThreadAttributes(const ::bosch::vrte::exm::Thread* thread, int* val)
{
#ifdef __QNX__
    const ::bosch::vrte::exm::ThreadAttr* threadAttr = thread->getThreadAttr();

    // Check the thread name
    char threadName[_NTO_THREAD_NAME_MAX+1U];
    ASSERT_EQ(pthread_getname_np(0,threadName,_NTO_THREAD_NAME_MAX), 0);
    ASSERT_STREQ(threadName, thread->getThreadName()->AsStr());
    
    // Check the CPU affinity
    bosch::vrte::exm::RunMask runmask = 0UL;
    ASSERT_EQ(ThreadCtl_r(_NTO_TCTL_RUNMASK_GET_AND_SET, reinterpret_cast<void*>(&runmask)), 0);
    bosch::vrte::exm::RunMask runmaskCmp = ::exm::utils::NumCores().ToMask();
    if (threadAttr->getThreadRunmask() != nullptr)
    {
        runmaskCmp = *threadAttr->getThreadRunmask();
    }
    ASSERT_EQ(runmask, runmaskCmp);

    // Check the scheduling policy & priority
    int schedPolicy = 0;
    struct sched_param schedParam{};
    ASSERT_EQ(pthread_getschedparam(pthread_self(), &schedPolicy, &schedParam), 0);
    int schedPolicyCmp = 0;
    struct sched_param schedParamCmp{};
    ASSERT_EQ(pthread_attr_getschedpolicy(threadAttr->getPthreadAttr(), &schedPolicyCmp), 0);
    ASSERT_EQ(pthread_attr_getschedparam(threadAttr->getPthreadAttr(), &schedParamCmp), 0);
    ASSERT_EQ(schedPolicy, schedPolicyCmp);
    ASSERT_EQ(schedParam.sched_priority, schedParamCmp.sched_priority);

    // Check the stack size, if it's configured
    if (threadAttr->getThreadStackSize() != nullptr)
    {
        int fd = open("/proc/self/as", O_RDONLY);
        ASSERT_NE(fd, -1);
        procfs_status myStatus;
        myStatus.tid = pthread_self();
        int err = devctl(fd, DCMD_PROC_TIDSTATUS, &myStatus, sizeof(myStatus), NULL);
        ASSERT_EQ(err, 0);
        close(fd);
        
        // Hint: We don't know the actual stack size set by the OS and can't compare 1 to 1!
        // Assert that the actual stack size is in the range of what we have configured
        uint32_t stackSize = myStatus.stksize;
        uint32_t stackSizeCmp = *threadAttr->getThreadStackSize();
        ASSERT_LE(stackSize, stackSizeCmp*2);
    }
    
    // Increment the pointer variable to signal this thread was running    
    (*val)++;
#endif
}


/// Test fixture for testing Threads
class T_THCLT_Thread : public ::testing::Test
{
public:
    T_THCLT_Thread()
    {
        GlobalInt = 0;
    }
};


/// @test Qualification test for thread join
/// RQID 216685 : Successful thread creation
/// RQID 216686 : Provide interface for joining threads
TEST_F(T_THCLT_Thread, JoinExplicit)
{
        ::bosch::vrte::exm::Thread thread("NoThreadAttrRef", "MyThread", &SleepAndIncrement);
        ASSERT_OK(thread.assertion());
        ASSERT_OK(thread.join());
        ASSERT_EQ(GlobalInt, 1);
}

/// @test Qualification test for thread destroy
/// RQID 216687 : Join thread when moving out of scope
TEST_F(T_THCLT_Thread, JoinOnDestroy)
{
    int val = 0;
    {
        ::bosch::vrte::exm::Thread thread("TestAttrSet", "MyThread", &IncrementAndCheckCurrentThreadAttributes, &thread, &val);
        ASSERT_OK(thread.assertion());
    }
    ASSERT_EQ(val, 1);
}


/// @test Qualification test for threads with a single custom attribute each
/// RQID 216683 : Thread creation with a thread attribute reference string
TEST_F(T_THCLT_Thread, ThreadSingleAttr)
{
    int val = 0;
    ::exm::utils::placed_ptr<::bosch::vrte::exm::Thread> thread;

    thread.reset("TestAttrName", "MyThread", &IncrementAndCheckCurrentThreadAttributes, thread.getRaw(), &val);
    ASSERT_OK(thread->assertion());
    ASSERT_OK(thread->join());
    ASSERT_EQ(val, 1);

    thread.reset("TestAttrRunmask", "MyThread", &IncrementAndCheckCurrentThreadAttributes, thread.getRaw(), &val);
    ASSERT_OK(thread->assertion());
    ASSERT_OK(thread->join());
    ASSERT_EQ(val, 2);

    thread.reset("TestAttrPriority", "MyThread", &IncrementAndCheckCurrentThreadAttributes, thread.getRaw(), &val);
    ASSERT_OK(thread->assertion());
    ASSERT_OK(thread->join());
    ASSERT_EQ(val, 3);

    thread.reset("TestAttrPolicy", "MyThread", &IncrementAndCheckCurrentThreadAttributes, thread.getRaw(), &val);
    ASSERT_OK(thread->assertion());
    ASSERT_OK(thread->join());
    ASSERT_EQ(val, 4);
}

/// @test Qualification test for thread with custom attributes
/// RQID 216683 : Thread creation with a thread attribute reference string
TEST_F(T_THCLT_Thread, ThreadAllAttr)
{
    int val = 0;
    ::bosch::vrte::exm::Thread thread("TestAttrSet", "MyThread", &IncrementAndCheckCurrentThreadAttributes, &thread, &val);
    ASSERT_OK(thread.assertion());
    ASSERT_OK(thread.join());
    ASSERT_EQ(val, 1);
}


/// @test Qualification test for thread with default attributes
// RQID 216684 : Thread creation with default attributes
TEST_F(T_THCLT_Thread, ThreadDefaultAttr)
{
    int val = 0;
    ::bosch::vrte::exm::Thread thread("NoThreadAttrRef", "MyThread", &IncrementAndCheckCurrentThreadAttributes, &thread, &val);
    ASSERT_OK(thread.assertion());
    ASSERT_OK(thread.join());
    ASSERT_EQ(val, 1);
}


}
} // namespaces

