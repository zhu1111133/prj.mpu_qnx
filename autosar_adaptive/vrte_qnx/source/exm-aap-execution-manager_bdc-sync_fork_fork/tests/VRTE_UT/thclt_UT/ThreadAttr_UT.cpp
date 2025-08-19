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
/// @file         ThreadAttr_UT.cpp
/// @brief        Thread API provides simplified interfaces to create threads.
/// @author       crg2fe

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "bosch/vrte/exm/ThreadAttr.hpp"
#include "function_replacement/Thread.hpp"

#include "utils/NumCores.hpp"

namespace exm
{
namespace testing
{

/// @brief Fixture for ThreadAttr unit testing
///
/// @page ThreadAttr_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ThreadAttr_UT
///      :id: TS_UT_ThreadAttr
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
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
///         This test is focusing on Thread Client.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ThreadAttr_UT class.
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
///      .. doxygenpage:: ThreadAttr_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ThreadAttr_UT
class ThreadAttr_UT : public ::testing::Test
{
public:
    ThreadAttr_UT() {}

    void SetUp() override
    {
        ASSERT_EQ(0, pthread_attr_init(&pAttr_default));
    }

    void TearDown() override
    {
        ASSERT_EQ(0, pthread_attr_destroy(&pAttr_default));
    }

    void assert_default_priority()
    {
        const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
        ASSERT_NE(pAttr, nullptr);

        sched_param schedParam;
        sched_param schedParam_default;
        ASSERT_EQ(0, pthread_attr_getschedparam(pAttr, &schedParam));
        ASSERT_EQ(0, pthread_attr_getschedparam(&pAttr_default, &schedParam_default));
        uint32_t priority = schedParam.sched_priority;
        uint32_t priority_default = schedParam_default.sched_priority;
        ASSERT_EQ(priority, priority_default);
        ASSERT_GE(priority, 0);
        ASSERT_GE(priority_default, 0);
    }

    void assert_default_policy()
    {
        const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
        ASSERT_NE(pAttr, nullptr);

        int32_t policy = -1;
        int32_t policy_default = -1;
        ASSERT_EQ(0, pthread_attr_getschedpolicy(pAttr, &policy));
        ASSERT_EQ(0, pthread_attr_getschedpolicy(&pAttr_default, &policy_default));
        ASSERT_EQ(policy, policy_default);
        ASSERT_GE(policy, 0);
        ASSERT_GE(policy_default, 0);
    }

    void assert_default_stack()
    {
        const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
        ASSERT_NE(pAttr, nullptr);

        size_t stacksize;
        size_t stacksize_default;
        ASSERT_EQ(0, pthread_attr_getstacksize(pAttr, &stacksize));
        ASSERT_EQ(0, pthread_attr_getstacksize(&pAttr_default, &stacksize_default));
        ASSERT_EQ(stacksize, stacksize_default);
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

    pthread_attr_t pAttr_default;
    bosch::vrte::exm::ThreadAttr threadAttr; // Object under tet
};

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Thread creation with custom attributes**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, NullAttrRef)
{
    StdReturnType stdRetval = threadAttr.readAttr(nullptr);
    ASSERT_NE(stdRetval, StdReturnType::OK);
    ASSERT_NE(stdRetval, StdReturnType::NOT_APPLICABLE);

    ASSERT_EQ(threadAttr.getPthreadAttr(), nullptr);
    ASSERT_EQ(threadAttr.getThreadNamePrefix(), nullptr);
    ASSERT_EQ(threadAttr.getThreadRunmask(), nullptr);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, EmptyAttrRef)
{
    StdReturnType stdRetval = threadAttr.readAttr("");
    ASSERT_NE(stdRetval, StdReturnType::OK);
    ASSERT_NE(stdRetval, StdReturnType::NOT_APPLICABLE);

    ASSERT_EQ(threadAttr.getPthreadAttr(), nullptr);
    ASSERT_EQ(threadAttr.getThreadNamePrefix(), nullptr);
    ASSERT_EQ(threadAttr.getThreadRunmask(), nullptr);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrParsing)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_OK(stdRetval);

    const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
    auto runmask = threadAttr.getThreadRunmask();
    ASSERT_EQ(*runmask, 3);
    auto threadName = threadAttr.getThreadNamePrefix();
    ASSERT_STREQ(threadName->AsStr(), "threadName0");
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
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrParsingSchedRR)
{
    const char str[] = "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_RR\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_OK(stdRetval);
    const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
    auto runmask = threadAttr.getThreadRunmask();
    ASSERT_EQ(*runmask, 3);
    auto threadName = threadAttr.getThreadNamePrefix();
    ASSERT_STREQ(threadName->AsStr(), "threadName0");
    sched_param schedParam;
    ASSERT_EQ(0, pthread_attr_getschedparam(pAttr, &schedParam));
    uint32_t priority = schedParam.sched_priority;
    ASSERT_EQ(priority, 1);
    int32_t policy;
    ASSERT_EQ(0, pthread_attr_getschedpolicy(pAttr, &policy));
    ASSERT_EQ(policy, SCHED_RR);
    size_t stacksize;
    ASSERT_EQ(0, pthread_attr_getstacksize(pAttr, &stacksize));
    ASSERT_EQ(stacksize, (512 + PTHREAD_STACK_MIN));
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference**
///
/// @endverbatim
/// @}
#ifdef __linux__
TEST_F(ThreadAttr_UT, SimpleThreadAttrParsingSchedOther)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_OTHER\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_OK(stdRetval);
    const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
    auto runmask = threadAttr.getThreadRunmask();
    ASSERT_EQ(*runmask, 3);
    auto threadName = threadAttr.getThreadNamePrefix();
    ASSERT_STREQ(threadName->AsStr(), "threadName0");
    sched_param schedParam;
    ASSERT_EQ(0, pthread_attr_getschedparam(pAttr, &schedParam));
    uint32_t priority = schedParam.sched_priority;
    ASSERT_EQ(priority, 1);
    int32_t policy;
    ASSERT_EQ(0, pthread_attr_getschedpolicy(pAttr, &policy));
    ASSERT_EQ(policy, SCHED_OTHER);
    size_t stacksize;
    ASSERT_EQ(0, pthread_attr_getstacksize(pAttr, &stacksize));
    ASSERT_EQ(stacksize, (512 + PTHREAD_STACK_MIN));
}
#endif

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference via ctor**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrParsingCtor)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    bosch::vrte::exm::ThreadAttr threadAttrCtor("TestAttr0");
    ASSERT_OK(threadAttrCtor.assertion());
    const pthread_attr_t* pAttr = threadAttrCtor.getPthreadAttr();
    auto runmask = threadAttrCtor.getThreadRunmask();
    ASSERT_EQ(*runmask, 3);
    auto threadName = threadAttrCtor.getThreadNamePrefix();
    ASSERT_STREQ(threadName->AsStr(), "threadName0");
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
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid reference / Default settings**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrParsingInvalidRef)
{
    StdReturnType stdRetval = threadAttr.readAttr("SomeWrongAttributeRef");
    ASSERT_EQ(stdRetval, StdReturnType::NOT_APPLICABLE);

    const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
    ASSERT_NE(pAttr, nullptr);

    assert_default_runmask();
    assert_default_name();
    assert_default_priority();
    assert_default_policy();
    assert_default_stack();
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Simple Thread Attr Parsing Empty Json**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrParsingEmptyJson)
{
    const char str[] = "{}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);

    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_EQ(stdRetval, StdReturnType::OK);

    const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
    ASSERT_NE(pAttr, nullptr);

    assert_default_runmask();
    assert_default_name();
    assert_default_priority();
    assert_default_policy();
    assert_default_stack();
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Simple Thread Attr Parsing Empty Var**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrParsingEmptyVar)
{
    const char str[] = "";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);

    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_EQ(stdRetval, StdReturnType::NOT_APPLICABLE);

    const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
    ASSERT_NE(pAttr, nullptr);

    assert_default_runmask();
    assert_default_name();
    assert_default_priority();
    assert_default_policy();
    assert_default_stack();
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid reference via ctor / Default settings**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrParsingInvalidRefCtor)
{
    bosch::vrte::exm::ThreadAttr threadAttrCtor("SomeWrongAttributeRef");
    ASSERT_EQ(threadAttrCtor.assertion(), StdReturnType::NOT_APPLICABLE);

    const pthread_attr_t* pAttr = threadAttrCtor.getPthreadAttr();
    ASSERT_NE(pAttr, nullptr);

    assert_default_runmask();
    assert_default_name();
    assert_default_priority();
    assert_default_policy();
    assert_default_stack();
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid reference via ctor**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrParsingAttrInitFails)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    FailThreadAttrInitIn(1);
    bosch::vrte::exm::ThreadAttr threadAttrCtor("TestAttr0");
    ASSERT_ERR(threadAttrCtor.assertion());
    ASSERT_ERR(threadAttrCtor.readAttr("TestAttr0"));
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference without thread name**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrMissingThreadName)
{
    const char str[] = "{\"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_OK(stdRetval);
    const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
    auto runmask = threadAttr.getThreadRunmask();
    ASSERT_EQ(*runmask, 3);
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

    assert_default_name();
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid sched policy**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrInvalidPol)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"InvalidPol\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid sched priority in FIFO**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrInvalidPrioInFIFO)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :-1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid sched priority in RR**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrInvalidPrioInRR)
{
    const char str[] = "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :-1, \"stacksize\" :512, \"policy\" :\"SCHED_RR\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid sched priority in OTHER**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrInvalidPrioInOTHER)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :-1, \"stacksize\" :512, \"policy\" :\"SCHED_OTHER\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid runmask**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrInvalidRunmask)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :-1, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);

    ASSERT_EQ(threadAttr.getPthreadAttr(), nullptr);
    ASSERT_EQ(threadAttr.getThreadNamePrefix(), nullptr);
    ASSERT_EQ(threadAttr.getThreadRunmask(), nullptr);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid stack size**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrInvalidStackSize)
{
    const char str[] = "{ \"namePrefix\" :\"threadName0\", \"runmask\" :1, \"priority\" :1, \"stacksize\" :-1, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);

    ASSERT_EQ(threadAttr.getPthreadAttr(), nullptr);
    ASSERT_EQ(threadAttr.getThreadNamePrefix(), nullptr);
    ASSERT_EQ(threadAttr.getThreadRunmask(), nullptr);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid format on Name Prefix**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrInvalidFormatNamePrefix)
{
    const char str[] = "{ \"namePrefix\" :1, \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid format on runmask**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrInvalidFormatRunmask)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :\"3\", \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid format on sched priority**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrInvalidFormatPrio)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :\"12\", \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid format on stacksize**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrInvalidFormatStacksize)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :\"512\", \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference with invalid format on sched policy**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrInvalidFormatPol)
{
    const char str[] = "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :1}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of unsupported thread attribute reference**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrUnsupported)
{
    const char str[] = "{ \"dummy\" :\"dummy\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference in case setting priority fails**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrSetPrioFails)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    FailThreadSetSchedParam(1);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference in case setting policy fails**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrSetPpolicyFails)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    FailThreadSetSchedPolicy(1);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference in case setting sched inheritance fails**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrSetInheritSchedFails)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    FailThreadSetInheritSched(1);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference in case setting stack size fails**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrStackSizeFails)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    FailThreadSetStackSize(1);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
    auto threadStackSize = threadAttr.getThreadStackSize();
    ASSERT_EQ(threadStackSize, nullptr);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference in case setting sched param fails**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrSetSchedParamFails)
{
    const char str[] =
            "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    FailThreadSetSchedParam(1);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_ERR(stdRetval);
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference without scheduling policy**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrMissingPol)
{
    const char str[] = "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"stacksize\" :512}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_OK(stdRetval);

    const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
    auto runmask = threadAttr.getThreadRunmask();
    ASSERT_EQ(*runmask, 3);
    auto threadName = threadAttr.getThreadNamePrefix();
    ASSERT_STREQ(threadName->AsStr(), "threadName0");
    sched_param schedParam;
    ASSERT_EQ(0, pthread_attr_getschedparam(pAttr, &schedParam));
    uint32_t priority = schedParam.sched_priority;
    // QNX default scheduling is set(SCHED_RR, 10)
    ASSERT_EQ(priority, 10);
    size_t stacksize;
    ASSERT_EQ(0, pthread_attr_getstacksize(pAttr, &stacksize));
    ASSERT_EQ(stacksize, (512 + PTHREAD_STACK_MIN));
    auto threadStackSize = threadAttr.getThreadStackSize();
    ASSERT_EQ(*threadStackSize, 512);

    assert_default_policy();
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference without scheduling priority**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrMissingPrio)
{
    const char str[] = "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"stacksize\" :512, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_OK(stdRetval);

    const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
    auto runmask = threadAttr.getThreadRunmask();
    ASSERT_EQ(*runmask, 3);
    auto threadName = threadAttr.getThreadNamePrefix();
    ASSERT_STREQ(threadName->AsStr(), "threadName0");
    int32_t policy;
    ASSERT_EQ(0, pthread_attr_getschedpolicy(pAttr, &policy));
    // QNX default scheduling is set(SCHED_RR, 10)
    ASSERT_EQ(policy, SCHED_RR);
    size_t stacksize;
    ASSERT_EQ(0, pthread_attr_getstacksize(pAttr, &stacksize));
    ASSERT_EQ(stacksize, (512 + PTHREAD_STACK_MIN));
    auto threadStackSize = threadAttr.getThreadStackSize();
    ASSERT_EQ(*threadStackSize, 512);

    assert_default_priority();
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference without runmask**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrMissingRunmask)
{
    const char str[] = "{ \"namePrefix\" :\"threadName0\", \"stacksize\" :512, \"priority\" :1, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_OK(stdRetval);

    const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
    auto threadName = threadAttr.getThreadNamePrefix();
    ASSERT_STREQ(threadName->AsStr(), "threadName0");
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
    auto threadStackSize = threadAttr.getThreadStackSize();
    ASSERT_EQ(*threadStackSize, 512);

    assert_default_runmask();
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic parsing of a thread attribute reference without stacksize**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, SimpleThreadAttrMissingStackSize)
{
    const char str[] = "{ \"namePrefix\" :\"threadName0\", \"runmask\" :3, \"priority\" :1, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_OK(stdRetval);

    const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
    auto runmask = threadAttr.getThreadRunmask();
    ASSERT_EQ(*runmask, 3);
    auto threadName = threadAttr.getThreadNamePrefix();
    ASSERT_STREQ(threadName->AsStr(), "threadName0");
    auto threadStackSize = threadAttr.getThreadStackSize();
    ASSERT_EQ(threadStackSize, nullptr);
    sched_param schedParam;
    ASSERT_EQ(0, pthread_attr_getschedparam(pAttr, &schedParam));
    uint32_t priority = schedParam.sched_priority;
    ASSERT_EQ(priority, 1);
    int32_t policy;
    ASSERT_EQ(0, pthread_attr_getschedpolicy(pAttr, &policy));
    ASSERT_EQ(policy, SCHED_FIFO);

    assert_default_stack();
}

/// @page ThreadAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Parsing of a thread attribute reference with maximum character size**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttr_UT, ThreadAttrMaxStringSize)
{
    const char str[] =
            "{ \"namePrefix\" :\"ThisIsTheMaximumLengthOfAnNamePrefixItContains100CharacterFillFillFillFillFillFillFillFillFillFillFi\", "
            "\"runmask\" :2147483647, \"priority\" :2147483647, \"stacksize\" :2147483391, \"policy\" :\"SCHED_RR\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_EQ(pRetval, 0);
    StdReturnType stdRetval = threadAttr.readAttr("TestAttr0");
    ASSERT_OK(stdRetval);
    const pthread_attr_t* pAttr = threadAttr.getPthreadAttr();
    auto runmask = threadAttr.getThreadRunmask();
    ASSERT_EQ(*runmask, 2147483647);
    auto threadName = threadAttr.getThreadNamePrefix();
    ASSERT_STREQ(
            threadName->AsStr(), "ThisIsTheMaximumLengthOfAnNamePrefixItContains100CharacterFillFillFillFillFillFillFillFillFillFillFi");
    sched_param schedParam;
    ASSERT_EQ(0, pthread_attr_getschedparam(pAttr, &schedParam));
    uint32_t priority = schedParam.sched_priority;
    ASSERT_EQ(priority, 2147483647);
    int32_t policy;
    ASSERT_EQ(0, pthread_attr_getschedpolicy(pAttr, &policy));
    ASSERT_EQ(policy, SCHED_RR);
    size_t stacksize;
    ASSERT_EQ(0, pthread_attr_getstacksize(pAttr, &stacksize));
    // checks stack size is int max(2147483647) including PTHREAD_STACK_MIN
    ASSERT_EQ(stacksize, (2147483391 + PTHREAD_STACK_MIN));
}

} // namespace testing
} // namespace exm
