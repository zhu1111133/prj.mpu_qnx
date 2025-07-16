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
//
/// @file      T_process_A.cpp
/// @brief     process_A implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Junya Sakamoto
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include "ara/core/error_code.h"
#include <sys/types.h>
#include <sys/procfs.h>
#include <csignal>
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <unistd.h>
#include <iostream>
#include <sys/stat.h>
#include <fcntl.h>

#ifdef __QNX__
#include <devctl.h>
#include "process.h"
#endif

#include "utils/NumCores.hpp"
#include "bosch/vrte/exm/Thread.hpp"
#include "test_support.hpp"

#define THREAD_NAME_LEN 16

volatile std::sig_atomic_t gSignalStatus;
pthread_t gThreadTid = 0;
bool gCheckStart = false;

// create an ara::log::Logger
ara::log::Logger logger = nullptr;

struct QTThreadAttr
{
    bool isCheck;
    char myThreadName[THREAD_NAME_LEN] = {};
    char threadName[THREAD_NAME_LEN] = {};
    int policy;
    int priority;
    uint32_t runMask;
    uint32_t stackSize;
};

void checkThreadAttributeFromMain(const ::bosch::vrte::exm::Thread* thread, const QTThreadAttr& Attributes)
{
    // set thread ::bosch::vrte::exm::ThreadAttr
    const ::bosch::vrte::exm::ThreadAttr* threadAttr = thread->getThreadAttr();

    // Check the Thread name
    if (strcmp(thread->getThreadName()->AsStr(), Attributes.threadName) == 0)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_216683 SWS_EM_EXT_216688 SWS_EM_EXT_216889 SWS_EM_EXT_216691 "
                            "SWS_EM_EXT_216695: TEST_RESULT=PASS --> Main thread checks,"
                         << Attributes.myThreadName << "the attribute set for Thread Name is" << Attributes.threadName;
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_216683 SWS_EM_EXT_216688 SWS_EM_EXT_216889 SWS_EM_EXT_216691 "
                             "SWS_EM_EXT_216695: TEST_RESULT=FAILED --> Main thread checks,"
                          << Attributes.myThreadName << "the attribute set for Thread Name is" << thread->getThreadName()->AsStr();
    }

    // // Check the scheduling policy & priority
    int policyCmp;
    struct sched_param paramCmp;
    if (threadAttr->getPthreadAttr() != nullptr)
    {
        if (pthread_attr_getschedpolicy(threadAttr->getPthreadAttr(), &policyCmp) == 0)
        {
            if (policyCmp == Attributes.policy)
            {
                logger.LogInfo() << "testing requirement SWS_EM_EXT_216683 SWS_EM_EXT_216688 SWS_EM_EXT_216889 SWS_EM_EXT_216692: "
                                    "TEST_RESULT=PASS --> Main thread checks,"
                                 << Attributes.myThreadName << "the attribute set for scheduling policy is" << Attributes.policy;
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_EXT_216683 SWS_EM_EXT_216688 SWS_EM_EXT_216889 SWS_EM_EXT_216692: "
                                     "TEST_RESULT=FAILED --> Main thread checks,"
                                  << Attributes.myThreadName << "the attribute set for scheduling policy is" << policyCmp;
            }
        }
        else
        {
            logger.LogError() << "TEST_RESULT=FAILED --> pthread_attr_getschedpolicy() in checkThreadAttributeFromMain() failed";
        }

        if (pthread_attr_getschedparam(threadAttr->getPthreadAttr(), &paramCmp) == 0)
        {
            if (paramCmp.sched_priority == Attributes.priority)
            {
                logger.LogInfo() << "testing requirement SWS_EM_EXT_216683 SWS_EM_EXT_216688 SWS_EM_EXT_216889 SWS_EM_EXT_216692: "
                                    "TEST_RESULT=PASS --> Main thread checks,"
                                 << Attributes.myThreadName << "the attribute set for scheduling priority is" << Attributes.priority;
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_EXT_216683 SWS_EM_EXT_216688 SWS_EM_EXT_216889 SWS_EM_EXT_216692: "
                                     "TEST_RESULT=FAILED --> Main thread checks,"
                                  << Attributes.myThreadName << "the attribute set for scheduling priority is" << paramCmp.sched_priority;
            }
        }
        else
        {
            logger.LogError() << "TEST_RESULT=FAILED --> thread_attr_getschedparam() in checkThreadAttributeFromMain() failed";
        }
    }
    else
    {
        logger.LogError() << "TEST_RESULT=FAILED --> threadAttr->getPthreadAttr() nullptr with" << Attributes.myThreadName;
    }

    // Check the CPU affinity
#ifdef __QNX__
    bosch::vrte::exm::RunMask runMaskCmp = 0U;
    if (threadAttr->getThreadRunmask() != nullptr)
    {
        runMaskCmp = *threadAttr->getThreadRunmask();

        if (runMaskCmp == Attributes.runMask)
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_216683 SWS_EM_EXT_216688 SWS_EM_EXT_216889 : TEST_RESULT=PASS --> Main "
                                "thread checks,"
                             << Attributes.myThreadName << "the attribute set for CPU mask is" << Attributes.runMask;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_216683 SWS_EM_EXT_216688 SWS_EM_EXT_216889 : TEST_RESULT=FAILED --> Main "
                                 "thread checks,"
                              << Attributes.myThreadName << "the attribute set for CPU mask is" << runMaskCmp;
        }
    }
    else
    {
        // If SWS_EM_EXT_216693 is implemented correctly, this comment will be removed and judged correctly.
        // logger.LogError() << "TEST_RESULT=FAILED --> threadAttr->getThreadRunmask() nullptr with" << Attributes.myThreadName;
    }
#else // Linux
    // Behavior will be added once ThreadClient is implemented on Linux.
#endif

    // Check the Stack size
    if (threadAttr->getThreadStackSize() != nullptr)
    {
        uint32_t stackSizeCmp = *threadAttr->getThreadStackSize();

        if (stackSizeCmp == Attributes.stackSize)
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_216683 SWS_EM_EXT_216688 SWS_EM_EXT_216889 : TEST_RESULT=PASS --> Main "
                                "thread checks,"
                             << Attributes.myThreadName << "the attribute set for Stack size is" << Attributes.stackSize;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_216683 SWS_EM_EXT_216688 SWS_EM_EXT_216889 : TEST_RESULT=FAILED --> Main "
                                 "thread checks,"
                              << Attributes.myThreadName << "the attribute set for Stack size is" << stackSizeCmp;
        }
    }
    else
    {
        // If SWS_EM_EXT_216694 is implemented correctly, this comment will be removed and judged correctly.
        // logger.LogError() << "TEST_RESULT=FAILED --> threadAttr->getThreadStackSize() nullptr with" << Attributes.myThreadName;
    }

    gCheckStart = true;
    return;
}

// Function to check the attribute value of the thread itself.
void checkInternalThreadAttribute(const QTThreadAttr& Attributes)
{
    // Check the thread name
    char OwnThreadName[THREAD_NAME_LEN];
    if (pthread_getname_np(gThreadTid, OwnThreadName, THREAD_NAME_LEN) != 0)
    {
        logger.LogError() << "TEST_RESULT=FAILED -->" << Attributes.myThreadName << " pthread_getname_np() failed";
    }

    if (strcmp(OwnThreadName, Attributes.threadName) == 0)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_216889 SWS_EM_EXT_216691 SWS_EM_EXT_216695: TEST_RESULT=PASS -->"
                         << Attributes.myThreadName << "the attribute set for Thread name is" << Attributes.threadName;
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_216889 SWS_EM_EXT_216691 SWS_EM_EXT_216695: TEST_RESULT=FAILED -->"
                          << Attributes.myThreadName << "the attribute set for Thread name is" << OwnThreadName;
    }

    // Check the scheduling policy & priority
    int policy;
    struct sched_param Param;
    if (pthread_getschedparam(gThreadTid, &policy, &Param) == 0)
    {
        if (policy == Attributes.policy)
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_216889 SWS_EM_EXT_216692: TEST_RESULT=PASS -->" << Attributes.myThreadName
                             << "the attribute set for scheduling policy is" << Attributes.policy;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_216889: TEST_RESULT=FAILED -->" << Attributes.myThreadName
                              << "the attribute set for scheduling policy is" << policy;
        }

        if (Param.sched_priority == Attributes.priority)
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_216889 SWS_EM_EXT_216692: TEST_RESULT=PASS -->" << Attributes.myThreadName
                             << "the attribute set for scheduling priority value is" << Attributes.priority;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_216889 SWS_EM_EXT_216692: TEST_RESULT=FAILED -->"
                              << Attributes.myThreadName << "the attribute set for scheduling priority value is" << Param.sched_priority;
        }
    }
    else
    {
        logger.LogError() << "TEST_RESULT=FAILED -->" << Attributes.myThreadName << " pthread_getschedparam() failed";
    }

    // Check the CPU affinity
#ifdef __QNX__
    bosch::vrte::exm::RunMask runMask = 0U;
    int result = ThreadCtl_r(_NTO_TCTL_RUNMASK_GET_AND_SET, &runMask);

    if (result == 0)
    {
        if (runMask == Attributes.runMask)
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_216889 : TEST_RESULT=PASS -->" << Attributes.myThreadName
                             << "the attribute set for CPU affinity is" << Attributes.runMask;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_216889 : TEST_RESULT=FAILED -->" << Attributes.myThreadName
                              << "the attribute set for CPU affinity is" << runMask;
        }
    }
    else
    {
        logger.LogError() << "TEST_RESULT=FAILED -->" << Attributes.myThreadName << "ThreadCtl_r() failed";
    }
#else // Linux
    // Behavior will be added once ThreadClient is implemented on Linux.
#endif

    // Check the Stack size
#ifdef __QNX__
    int fd = open("/proc/self/as", O_RDONLY);
    if (fd != -1)
    {
        procfs_status myStatus;
        myStatus.tid = pthread_self();
        int err = devctl(fd, DCMD_PROC_TIDSTATUS, &myStatus, sizeof(myStatus), NULL);
        if (err == 0)
        {
            uint32_t StackSize = myStatus.stksize;

            if (StackSize >= Attributes.stackSize)
            {
                logger.LogInfo() << "testing requirement SWS_EM_EXT_216889 : TEST_RESULT=PASS -->" << Attributes.myThreadName
                                 << "the attribute set for Stack size value is" << Attributes.stackSize;
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_EXT_216889 : TEST_RESULT=FAILED -->" << Attributes.myThreadName
                                  << "the attribute set for Stack size value is" << StackSize;
            }
        }
        else
        {
            logger.LogError() << "TEST_RESULT=FAILED -->" << Attributes.myThreadName << "devctl() failed";
        }
    }
    else
    {
        logger.LogError() << "TEST_RESULT=FAILED -->" << Attributes.myThreadName << "open() failed";
    }
    close(fd);
#else // Linux
    pthread_attr_t attr;
    size_t StackSize;

    if (pthread_attr_init(&attr) != -1)
    {
        if (pthread_attr_getstacksize(&attr, &StackSize) != -1)
        {
            if (StackSize >= Attributes.stackSize)
            {
                logger.LogInfo() << "testing requirement SWS_EM_EXT_216889 : TEST_RESULT=PASS -->" << Attributes.myThreadName
                                 << "the attribute set for Stack size value is" << Attributes.stackSize;
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_EXT_216889 : TEST_RESULT=FAILED -->" << Attributes.myThreadName
                                  << "the attribute set for Stack size value is" << StackSize;
            }
        }
        else
        {
            logger.LogError() << "TEST_RESULT=FAILED -->" << Attributes.myThreadName << "pthread_attr_getstacksize() failed";
        }
    }
    else
    {
        logger.LogError() << "TEST_RESULT=FAILED -->" << Attributes.myThreadName << "pthread_attr_init() failed";
    }
#endif
    gCheckStart = false;
    return;
}

// thread_A,thread_[C-H] function
void threadMainFunction(const QTThreadAttr& Attributes)
{
    // wait checkThreadAttributeFromMain() end
    while (1)
    {
        if (gCheckStart)
        {
            break;
        }

        sleep(1);
    }

    // get tid
    gThreadTid = pthread_self();

    if (Attributes.isCheck)
    {
        checkInternalThreadAttribute(Attributes);
    }
    return;
}

void ThreadBCreateFunction()
{
    // create thread_B in scope
    QTThreadAttr Attr;
    Attr.isCheck = false;
    gCheckStart = true;
    ::bosch::vrte::exm::Thread thread_B("AllAttrSet", "QTThread", &threadMainFunction, Attr);
    if (thread_B.assertion() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685: TEST_RESULT=PASS --> thread_B is create successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685: TEST_RESULT=FAILED --> thread_B is create failed";
    }

    return;
}

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

int main(int argc, char* argv[])
{
    CONSUME_ARGC_AND_ARGV_PARAM;

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    // initialize ara::core
    auto rez = ara::core::Initialize();

    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        /**
         * An error in Initialize is according to specification not
         * recoverable, we are in an undefined state and ARA APIs SHALL not be
         * called.
         **/
        std::cout << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    // execution an ara::log::Logger
    logger = ara::log::CreateLogger("PROA", "process_A DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // thread_A expected value of default attribute
    QTThreadAttr Attr;

    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_A");
    strcpy(Attr.threadName, "SetA/QTThread");
    Attr.policy = SCHED_FIFO;
    Attr.priority = 1;
    Attr.runMask = 2;
    Attr.stackSize = 524288;

    // create thread_A
    ::bosch::vrte::exm::Thread thread_A("AllAttrSet", "QTThread", &threadMainFunction, Attr);

    // check thread_A assertion success
    if (thread_A.assertion() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=PASS --> thread_A is "
                            "create successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=FAILED --> thread_A "
                             "is create failed";
    }

    // check thread_A attribute
    checkThreadAttributeFromMain(&thread_A, Attr);

    // check thread_A join success
    if (thread_A.join() == exm::StdReturnType::OK)
    {
        logger.LogInfo()
                << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=PASS --> join to thread_A is successfully";
    }
    else
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=FAILED --> join to thread_A is failed";
    }

    // check thread_A assertion failed
    if (thread_A.assertion() != exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216686: TEST_RESULT=PASS --> assertion "
                            "check, thread_A is destruction";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216686: TEST_RESULT=FAILED --> assertion "
                             "check, thread_A is not destruction";
    }

    // check thread_A destruction
    char ThreadName[THREAD_NAME_LEN];
    if (pthread_getname_np(gThreadTid, ThreadName, THREAD_NAME_LEN) != 0)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279: TEST_RESULT=PASS --> thread_A is destruction";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279: TEST_RESULT=FAILED --> thread_A is not destruction";
    }

    // check thread_B behavior is destruction then object goes out of scope
    ThreadBCreateFunction();
    if (pthread_getname_np(gThreadTid, ThreadName, THREAD_NAME_LEN) != 0)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_216687: TEST_RESULT=PASS --> thread_B is destruction";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_216687: TEST_RESULT=FAILED --> thread_B is not destruction";
    }

    // Overwrite the value of the ThreadAttr structure with the expected value of thread_C.
#ifdef __QNX__
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_C");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_RR;
    Attr.priority = 10;
    Attr.runMask = 15;
    Attr.stackSize = 262144;
#else // Linux
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_C");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_OTHER;
    Attr.priority = 0;
    Attr.runMask = 15;
    Attr.stackSize = 8388608;
#endif
    // create thread_C
    ::bosch::vrte::exm::Thread thread_C("NoThreadAttrRef", "QTThread", &threadMainFunction, Attr);

    // check thread_C assertion success
    if (thread_C.assertion() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685: TEST_RESULT=PASS --> thread_C is create successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685: TEST_RESULT=FAILED --> thread_C is create failed";
    }

    // check thread_C attribute
    checkThreadAttributeFromMain(&thread_C, Attr);

    // check thread_C join success
    if (thread_C.join() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=PASS --> thread_C is join successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=FAILED --> thread_C is join failed";
    }

    // Overwrite the value of the ThreadAttr structure with the expected value of thread_D.
#ifdef __QNX__
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_D");
    strcpy(Attr.threadName, "SetD/thread");
    Attr.policy = SCHED_RR;
    Attr.priority = 10;
    Attr.runMask = 15;
    Attr.stackSize = 262144;
#else // Linux
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_D");
    strcpy(Attr.threadName, "SetD/thread");
    Attr.policy = SCHED_OTHER;
    Attr.priority = 0;
    Attr.runMask = 15;
    Attr.stackSize = 8388608;
#endif
    // create thread_D
    ::bosch::vrte::exm::Thread thread_D("ThreadNameAttrSet", "", &threadMainFunction, Attr);

    // check thread_D assertion success
    if (thread_D.assertion() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=PASS --> thread_D is "
                            "create successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=FAILED --> thread_D "
                             "is create failed";
    }

    // check thread_D attribute
    checkThreadAttributeFromMain(&thread_D, Attr);

    // check thread_D join success
    if (thread_D.join() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=PASS --> thread_D is join successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=FAILED --> thread_D is join failed";
    }

    // Overwrite the value of the ThreadAttr structure with the expected value of thread_E.
#ifdef __QNX__
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_E");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_RR;
    Attr.priority = 10;
    Attr.runMask = 15;
    Attr.stackSize = 262144;
#else // Linux
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_E");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_OTHER;
    Attr.priority = 0;
    Attr.runMask = 15;
    Attr.stackSize = 8388608;
#endif
    // create thread_E
    ::bosch::vrte::exm::Thread thread_E("NoThreadAttrRef", "QTThread", &threadMainFunction, Attr);

    // check thread_E assertion success
    if (thread_E.assertion() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685: TEST_RESULT=PASS --> thread_E is create successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685: TEST_RESULT=FAILED --> thread_E is create failed";
    }

    // check thread_E attribute
    checkThreadAttributeFromMain(&thread_E, Attr);

    // check thread_E join success
    if (thread_E.join() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=PASS --> thread_E is join successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=FAILED --> thread_E is join failed";
    }

    // Overwrite the value of the ThreadAttr structure with the expected value of thread_F.
#ifdef __QNX__
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_F");
    strcpy(Attr.threadName, "thread");
    Attr.policy = SCHED_RR;
    Attr.priority = 10;
    Attr.runMask = 15;
    Attr.stackSize = 262144;
#else // Linux
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_F");
    strcpy(Attr.threadName, "thread");
    Attr.policy = SCHED_OTHER;
    Attr.priority = 0;
    Attr.runMask = 15;
    Attr.stackSize = 8388608;
#endif
    // create thread_F
    ::bosch::vrte::exm::Thread thread_F("NoThreadAttrRef", "", &threadMainFunction, Attr);

    // check thread_F assertion success
    if (thread_F.assertion() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685: TEST_RESULT=PASS --> thread_F is create successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685: TEST_RESULT=FAILED --> thread_F is create failed";
    }

    // check thread_F attribute
    checkThreadAttributeFromMain(&thread_F, Attr);

    // check thread_F join success
    if (thread_F.join() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=PASS --> thread_F is join successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=FAILED --> thread_F is join failed";
    }

    // Overwrite the value of the ThreadAttr structure with the expected value of thread_G.
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_G");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_FIFO;
    Attr.priority = 1;
    Attr.runMask = 15;
    Attr.stackSize = 262144;

    // create thread_G
    ::bosch::vrte::exm::Thread thread_G("SchedulingFIFOAttrSet", "QTThread", &threadMainFunction, Attr);

    // check thread_G assertion success
    if (thread_G.assertion() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=PASS --> thread_G is "
                            "create successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=FAILED --> thread_G "
                             "is create failed";
    }

    // check thread_G attribute
    checkThreadAttributeFromMain(&thread_G, Attr);

    // check thread_G join success
    if (thread_G.join() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=PASS --> thread_G is join successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=FAILED --> thread_G is join failed";
    }

    // Overwrite the value of the ThreadAttr structure with the expected value of thread_H.
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_H");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_RR;
    Attr.priority = 1;
    Attr.runMask = 15;
    Attr.stackSize = 262144;

    // create thread_H
    ::bosch::vrte::exm::Thread thread_H("SchedulingRRAttrSet", "QTThread", &threadMainFunction, Attr);

    // check thread_H assertion success
    if (thread_H.assertion() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=PASS --> thread_H is "
                            "create successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=FAILED --> thread_H "
                             "is create failed";
    }

    // check thread_H attribute
    checkThreadAttributeFromMain(&thread_H, Attr);

    // check thread_H join success
    if (thread_H.join() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=PASS --> thread_H is join successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=FAILED --> thread_H is join failed";
    }

    // Overwrite the value of the ThreadAttr structure with the expected value of thread_I.
#ifdef __QNX__
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_I");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_RR;
    Attr.priority = 10;
    Attr.runMask = 15;
    Attr.stackSize = 262144;
#else // Linux
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_I");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_OTHER;
    Attr.priority = 0;
    Attr.runMask = 15;
    Attr.stackSize = 8388608;
#endif
    // create thread_I
    ::bosch::vrte::exm::Thread thread_I("SchedulingPolOnlyAttrSet", "QTThread", &threadMainFunction, Attr);

    // check thread_I assertion success
    if (thread_I.assertion() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=PASS --> thread_I is "
                            "create successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=FAILED --> thread_I "
                             "is create failed";
    }

    // check thread_I attribute
    checkThreadAttributeFromMain(&thread_I, Attr);

    // check thread_I join success
    if (thread_I.join() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=PASS --> thread_I is join successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=FAILED --> thread_I is join failed";
    }

    // Overwrite the value of the ThreadAttr structure with the expected value of thread_J.
#ifdef __QNX__
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_J");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_RR;
    Attr.priority = 10;
    Attr.runMask = 15;
    Attr.stackSize = 262144;
#else // Linux
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_J");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_OTHER;
    Attr.priority = 0;
    Attr.runMask = 15;
    Attr.stackSize = 8388608;
#endif
    // create thread_J
    ::bosch::vrte::exm::Thread thread_J("SchedulingPrioOnlyAttrSet", "QTThread", &threadMainFunction, Attr);

    // check thread_J assertion success
    if (thread_J.assertion() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=PASS --> thread_J is "
                            "create successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=FAILED --> thread_J "
                             "is create failed";
    }

    // check thread_J attribute
    checkThreadAttributeFromMain(&thread_J, Attr);

    // check thread_J join success
    if (thread_J.join() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=PASS --> thread_J is join successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=FAILED --> thread_J is join failed";
    }

    // Overwrite the value of the ThreadAttr structure with the expected value of thread_K.
#ifdef __QNX__
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_K");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_RR;
    Attr.priority = 10;
    Attr.runMask = 2;
    Attr.stackSize = 262144;
#else // Linux
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_K");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_OTHER;
    Attr.priority = 0;
    Attr.runMask = 2;
    Attr.stackSize = 8388608;
#endif
    // create thread_K
    ::bosch::vrte::exm::Thread thread_K("CpuAffinityAttrSet", "QTThread", &threadMainFunction, Attr);

    // check thread_K assertion success
    if (thread_K.assertion() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=PASS --> thread_K is "
                            "create successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=FAILED --> thread_K "
                             "is create failed";
    }

    // check thread_K attribute
    checkThreadAttributeFromMain(&thread_K, Attr);

    // check thread_K join success
    if (thread_K.join() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=PASS --> thread_K is join successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=FAILED --> thread_K is join failed";
    }

    // Overwrite the value of the ThreadAttr structure with the expected value of thread_L.
#ifdef __QNX__
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_L");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_RR;
    Attr.priority = 10;
    Attr.runMask = 15;
    Attr.stackSize = 1048576;
#else // Linux
    Attr.isCheck = true;
    strcpy(Attr.myThreadName, "thread_L");
    strcpy(Attr.threadName, "QTThread");
    Attr.policy = SCHED_OTHER;
    Attr.priority = 0;
    Attr.runMask = 15;
    Attr.stackSize = 1048576;
#endif
    // create thread_L
    ::bosch::vrte::exm::Thread thread_L("StackSizeAttrSet", "QTThread", &threadMainFunction, Attr);

    // check thread_L assertion success
    if (thread_L.assertion() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=PASS --> thread_L is "
                            "create successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216685 SWS_EM_EXT_216690: TEST_RESULT=FAILED --> thread_L "
                             "is create failed";
    }

    // check thread_L attribute
    checkThreadAttributeFromMain(&thread_L, Attr);

    // check thread_L join success
    if (thread_L.join() == exm::StdReturnType::OK)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=PASS --> thread_L is join successfully";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_181279 SWS_EM_EXT_216686: TEST_RESULT=FAILED --> thread_L is join failed";
    }

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(1);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";

    // deinitialize ara::core
    rez = ara::core::Deinitialize();
    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    return 0;
}