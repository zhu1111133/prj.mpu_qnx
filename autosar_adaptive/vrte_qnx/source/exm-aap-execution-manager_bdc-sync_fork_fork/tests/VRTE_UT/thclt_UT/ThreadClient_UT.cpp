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
/// @file         ThreadClient_UT.cpp
/// @brief        Thread API provides simplified interfaces to create threads.
/// @author       crg2fe

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "function_replacement/Thread.hpp"

#include <functional> // functional required for using std::ref in the tests
#include <pthread.h>
#include <sys/neutrino.h>

#define private public
#include "bosch/vrte/exm/Thread.hpp"
#undef private
#include "utils/vector.hpp"
#include "utils/memory.hpp"

namespace exm
{
namespace testing
{
namespace ThreadClient_UT
{

int GlobalInt = 0;

// Simple global functions for testing value manipulation
void IncrementGlobalInt()
{
    GlobalInt++;
}

void IncrementArgByReference(int& i)
{
    i++;
}

void IncrementArgByPointer(int* i)
{
    (*i)++;
}

void IncrementArgByValue(int i)
{
    i++;
}

// Class for testing value manipulation and ctor/dtor invocations
class TestClass
{
public:
    // Default constructor
    TestClass()
    {
        CtorInvocations += 1;
    }

    // Copy constructor & assignment
    TestClass(const TestClass& obj)
    {
        intMember = obj.intMember;
        CtorInvocations += 1;
    }

    TestClass& operator=(const TestClass& obj) = delete;

    // Move constructor & assignment
    TestClass(TestClass&& obj)
    {
        intMember = obj.intMember;
        CtorInvocations++;
    }

    TestClass& operator=(TestClass&& obj) = delete;

    ~TestClass()
    {
        DtorInvocations++;
    }

    static void IncrementMemberInt(TestClass* obj)
    {
        obj->intMember++;
    }

    static void IncrementArgByValue(TestClass obj)
    {
        obj.intMember++;
    }

    void incrementMemberInt()
    {
        intMember++;
    }
    void incrementArgByReference(int& i)
    {
        i++;
    }

    void incrementArgByPointer(int* i)
    {
        (*i)++;
    }

    void incrementArgByValue(int i)
    {
        i++;
    }

    int intMember = 0;
    static int CtorInvocations;
    static int DtorInvocations;
};
int TestClass::CtorInvocations = 0;
int TestClass::DtorInvocations = 0;

// Test function to check join on destruction: Sleep for 50ms and then increment GlobalInt
void SleepAndIncrement()
{
    usleep(50000U);
    GlobalInt++;
}

// Test function to check correct setting of PThread default attributes
void IncrementAndCheckPThreadDefaultAttributes(::bosch::vrte::exm::Thread* thread, uint32_t parentInheritMask, int* val)
{
    char threadName[_NTO_THREAD_NAME_MAX + 1U];
    (*val)++;

    // Check the thread name
    ASSERT_EQ(pthread_getname_np(0, threadName, _NTO_THREAD_NAME_MAX), 0);
    ASSERT_EQ(thread->threadAttr->getThreadNamePrefix(), nullptr);
    ASSERT_STREQ(threadName, thread->getThreadName()->AsStr());

    // Check the CPU affinity
    uint32_t runmask = 0U;
    uint32_t runmaskCmp = (parentInheritMask == 0UL) ? 0xFFFFFFFFUL : parentInheritMask;

    ASSERT_EQ(ThreadCtl_r(_NTO_TCTL_RUNMASK_GET_AND_SET, reinterpret_cast<void*>(&runmask)), 0);
    ASSERT_EQ(runmask, runmaskCmp);
}

// Test function to check correct setting of PThread custom attributes
void IncrementAndCheckPThreadCustomAttributes(::bosch::vrte::exm::Thread* thread, int* val)
{
    char threadName[_NTO_THREAD_NAME_MAX + 1U];
    (*val)++;

    // Check the thread name
    ASSERT_EQ(pthread_getname_np(0, threadName, _NTO_THREAD_NAME_MAX), 0);
    ASSERT_NE(thread->threadAttr->getThreadNamePrefix(), nullptr);
    ASSERT_STREQ(threadName, thread->getThreadName()->AsStr());

    // Check the CPU affinity
    ASSERT_NE(thread->threadAttr->getThreadRunmask(), nullptr);
    uint32_t runmask = 0U;
    ASSERT_EQ(ThreadCtl_r(_NTO_TCTL_RUNMASK_GET_AND_SET, reinterpret_cast<void*>(&runmask)), 0);
    ASSERT_EQ(runmask, *thread->threadAttr->getThreadRunmask());
}

/// @class    ThreadClient_UT
/// @brief Fixture for Thread Client unit testing
///
/// @page ThreadClient_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ThreadClient_UT
///      :id: TS_UT_ThreadClient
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
///         Google test with mocked interfaces for ThreadClient_UT class.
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
///      .. doxygenpage:: ThreadClient_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class ThreadClient_UT : public ::testing::Test
{
public:
    ThreadClient_UT()
    {
        GlobalInt = 0;
    }

    utils::vector<::bosch::vrte::exm::Thread, 10> threads;
    TestClass testObj;
};

/// @page ThreadClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic creation of several threads for simple functions**
///
/// @endverbatim
/// @}
TEST_F(ThreadClient_UT, SimpleThreadFunctions)
{
    // Create some threads with & without arguments for simple functions
    ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", &IncrementGlobalInt));
    ASSERT_OK(threads.back().assertion());
    ASSERT_OK(threads.back().join());
    ASSERT_EQ(GlobalInt, 1);

    ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", &IncrementArgByPointer, &GlobalInt));
    ASSERT_OK(threads.back().assertion());
    ASSERT_OK(threads.back().join());
    ASSERT_EQ(GlobalInt, 2);

    // HINT: We need std::ref to pass references to the Thread constructor
    ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", &IncrementArgByReference, std::ref(GlobalInt)));
    ASSERT_OK(threads.back().assertion());
    ASSERT_OK(threads.back().join());
    ASSERT_EQ(GlobalInt, 3);

    ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", &IncrementArgByValue, GlobalInt));
    ASSERT_OK(threads.back().assertion());
    ASSERT_OK(threads.back().join());
    ASSERT_EQ(GlobalInt, 3);
}

/// @page ThreadClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic creation of several threads for member functions**
///
/// @endverbatim
/// @}
TEST_F(ThreadClient_UT, MemberThreadFunctions)
{
    ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", &TestClass::incrementMemberInt, &testObj));
    ASSERT_OK(threads.back().assertion());
    ASSERT_OK(threads.back().join());
    ASSERT_EQ(testObj.intMember, 1);

    ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", &TestClass::incrementArgByPointer, &testObj, &testObj.intMember));
    ASSERT_OK(threads.back().assertion());
    ASSERT_OK(threads.back().join());
    ASSERT_EQ(testObj.intMember, 2);

    // HINT: We need std::ref to pass references to the Thread constructor
    ASSERT_OK(threads.try_emplace_back(
            "NoThreadAttrRef", "MyThread", &TestClass::incrementArgByReference, &testObj, std::ref(testObj.intMember)));
    ASSERT_OK(threads.back().assertion());
    ASSERT_OK(threads.back().join());
    ASSERT_EQ(testObj.intMember, 3);

    ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", &TestClass::incrementArgByValue, &testObj, testObj.intMember));
    ASSERT_OK(threads.back().assertion());
    ASSERT_OK(threads.back().join());
    ASSERT_EQ(testObj.intMember, 3);
}

/// @page ThreadClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic creation of several threads for lambda functions**
///
/// @endverbatim
/// @}
TEST_F(ThreadClient_UT, LambdaFunctions)
{
    ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", [=]() { IncrementGlobalInt(); }));
    ASSERT_OK(threads.back().assertion());
    ASSERT_OK(threads.back().join());
    ASSERT_EQ(GlobalInt, 1);

    ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", []() { IncrementArgByPointer(&GlobalInt); }));
    ASSERT_OK(threads.back().assertion());
    ASSERT_OK(threads.back().join());
    ASSERT_EQ(GlobalInt, 2);

    ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", []() { IncrementArgByReference(GlobalInt); }));
    ASSERT_OK(threads.back().assertion());
    ASSERT_OK(threads.back().join());
    ASSERT_EQ(GlobalInt, 3);

    ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", [this]() { testObj.incrementMemberInt(); }));
    ASSERT_OK(threads.back().assertion());
    ASSERT_OK(threads.back().join());
    ASSERT_EQ(testObj.intMember, 1);

    ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", [this]() { testObj.incrementArgByPointer(&GlobalInt); }));
    ASSERT_OK(threads.back().assertion());
    ASSERT_OK(threads.back().join());
    ASSERT_EQ(GlobalInt, 4);
}

/// @page ThreadClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Constructor & destructor invocation for the created lambdas**
///
/// @endverbatim
/// @}
TEST_F(ThreadClient_UT, CtorDtorInvocations)
{
    TestClass localTestObj;
    TestClass::CtorInvocations = 0;
    TestClass::DtorInvocations = 0;
    int cmpCtorInvocations = 0;
    int cmpDtorInvocations = 0;
    {
        // For a pointer copy there should be no ctor/dtor invocations
        ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", &TestClass::IncrementMemberInt, &localTestObj));
        ASSERT_OK(threads.back().assertion());
        ASSERT_OK(threads.back().join());
        ASSERT_EQ(localTestObj.intMember, 1);
        ASSERT_EQ(TestClass::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(TestClass::DtorInvocations, cmpDtorInvocations);

        // We should create 2 copies of localTestObj and destroy 1:
        // Copy Construction @lambda creation
        // Copy Construction @function call
        // Destruction @function return
        ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", &TestClass::IncrementArgByValue, localTestObj));
        ASSERT_OK(threads.back().assertion());
        ASSERT_OK(threads.back().join());
        ASSERT_EQ(localTestObj.intMember, 1);
        cmpCtorInvocations += 2;
        cmpDtorInvocations += 1;
        ASSERT_EQ(TestClass::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(TestClass::DtorInvocations, cmpDtorInvocations);
        // Destruction of the thread should lead to destruction of the localTestObj inside of the lambda
        threads.pop_back();
        cmpDtorInvocations += 1;
        ASSERT_EQ(TestClass::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(TestClass::DtorInvocations, cmpDtorInvocations);

        // For a lambda in a lambda, we expect 3 constructors and 1 destructor:
        // Copy Construction @lambda 1 creation
        // Copy Construction @lambda 2 creation
        // Copy Construction @function call
        // Destruction @function return
        auto lambda = [localTestObj]() mutable { TestClass::IncrementArgByValue(localTestObj); };
        ASSERT_OK(threads.try_emplace_back("NoThreadAttrRef", "MyThread", lambda));
        ASSERT_OK(threads.back().assertion());
        ASSERT_OK(threads.back().join());
        ASSERT_EQ(localTestObj.intMember, 1);
        cmpCtorInvocations += 3;
        cmpDtorInvocations += 1;
        ASSERT_EQ(TestClass::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(TestClass::DtorInvocations, cmpDtorInvocations);

        // Destruction of the thread should lead to destruction of the localTestObj of the thread-stored lambda
        threads.pop_back();
        cmpDtorInvocations += 1;
        ASSERT_EQ(TestClass::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(TestClass::DtorInvocations, cmpDtorInvocations);
    }
    // Destruction of the lambda object should lead to one additional destruction within TestClass
    cmpDtorInvocations += 1;
    ASSERT_EQ(TestClass::CtorInvocations, cmpCtorInvocations);
    ASSERT_EQ(TestClass::DtorInvocations, cmpDtorInvocations);
}

/// @page ThreadClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Join invocation of a thread upon destruction**
///
/// @endverbatim
/// @}
TEST_F(ThreadClient_UT, JoinOnDestruction)
{
    {
        utils::placed_ptr<::bosch::vrte::exm::Thread> thread("NoThreadAttrRef", "MyThread", &SleepAndIncrement);
        ASSERT_OK(thread->assertion());
    }
    ASSERT_EQ(GlobalInt, 1);
}

/// @page ThreadClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Error handling of Thread API errors**
///
/// @endverbatim
/// @}
TEST_F(ThreadClient_UT, ThreadErrorHandling)
{
    utils::placed_ptr<::bosch::vrte::exm::Thread> thread;

    // Creating a thread with too many cores
    thread.reset(100UL, "NoThreadAttrRef", "MyThread", &IncrementGlobalInt);
    ASSERT_ERR(thread->assertion());
    ASSERT_ERR(thread->join());
    ASSERT_EQ(GlobalInt, 0);

    // Creating a thread with a string, which is too big (the 'X' should be out of range)
    const char name[_NTO_THREAD_NAME_MAX + 2U] = {
            "AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABX"};
    thread.reset("NoThreadAttrRef", name, &IncrementGlobalInt);
    ASSERT_ERR(thread->assertion());
    ASSERT_ERR(thread->join());
    ASSERT_EQ(GlobalInt, 0);

    // Creating a thread with a nullptr as thread name suffix
    thread.reset("NoThreadAttrRef", nullptr, &IncrementGlobalInt);
    ASSERT_ERR(thread->assertion());
    ASSERT_ERR(thread->join());
    ASSERT_EQ(GlobalInt, 0);

    // Creating a thread with a string that conbines threadNameSuffix and threadNamePrefix, which is too big (set "namePrefix + '/' +
    // nameSuffix" to 101 bytes)
    const char str[] =
            "{ \"namePrefix\" :\"AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAAB\", \"runmask\" :3, \"priority\" :1, \"policy\" "
            ":\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr2", str, 1);
    ASSERT_EQ(pRetval, 0);
    const char nameSuffix[] = {"AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAAB"};
    thread.reset("TestAttr2", nameSuffix, &IncrementGlobalInt);
    ASSERT_ERR(thread->assertion());
    ASSERT_ERR(thread->join());
    ASSERT_EQ(GlobalInt, 0);

    // Creating a thread with a string, which is too big for threadAttrRef (the 'X' should be out of range)
    const char threadAttrRefStr[_NTO_THREAD_NAME_MAX + 2U] = {
            "AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABX"};
    thread.reset(threadAttrRefStr, "MyThread", &IncrementGlobalInt);
    ASSERT_ERR(thread->assertion());
    ASSERT_ERR(thread->join());
    ASSERT_EQ(GlobalInt, 0);
}

/// @page ThreadClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Error handling of ThreadAttr API errors**
///
/// @endverbatim
/// @}
TEST_F(ThreadClient_UT, ThreadAttrErrorHandling)
{
    utils::placed_ptr<::bosch::vrte::exm::Thread> thread;

    // Creating a thread with a nullptr as thread attr reference
    thread.reset(static_cast<const char*>(nullptr), "MyThread", &IncrementGlobalInt);
    ASSERT_ERR(thread->assertion());
    ASSERT_ERR(thread->join());
    ASSERT_EQ(GlobalInt, 0);

    // Creating a thread with an empty string as thread attr reference
    thread.reset("", "MyThread", &IncrementGlobalInt);
    ASSERT_ERR(thread->assertion());
    ASSERT_ERR(thread->join());
    ASSERT_EQ(GlobalInt, 0);
}

/// @page ThreadClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Error handling of pthread API errors**
///
/// @endverbatim
/// @}
TEST_F(ThreadClient_UT, PThreadErrorHandling)
{
    utils::placed_ptr<::bosch::vrte::exm::Thread> thread;

    // Failure during thread creation
    FailThreadCreateIn(1);
    thread.reset("NoThreadAttrRef", "MyThread", &IncrementGlobalInt);
    ASSERT_ERR(thread->assertion());
    ASSERT_ERR(thread->join());
    ASSERT_EQ(GlobalInt, 0);

    // FAilure during thread join
    FailThreadJoinIn(1);
    thread.reset("NoThreadAttrRef", "MyThread", &IncrementGlobalInt);
    ASSERT_OK(thread->assertion());
    ASSERT_ERR(thread->join());
    // Wait and make sure that the last thread has executed for following tests
    usleep(10000U);
    ASSERT_EQ(GlobalInt, 1);
}

/// @page ThreadClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Error handling of ThreadCtl API errors**
///
/// @endverbatim
/// @}
TEST_F(ThreadClient_UT, ThreadCtlErrorHandling)
{
    utils::placed_ptr<::bosch::vrte::exm::Thread> thread;

    // Fail during 1st inherit mask modification
    FailThreadCtl_rIn(1);
    thread.reset("NoThreadAttrRef", "MyThread", &IncrementGlobalInt);
    ASSERT_ERR(thread->assertion());
    ASSERT_ERR(thread->join());
    ASSERT_EQ(GlobalInt, 0);

    // Fail during 2nd inherit mask modification
    FailThreadCtl_rIn(2);
    thread.reset("NoThreadAttrRef", "MyThread", &IncrementGlobalInt);
    ASSERT_OK(thread->assertion());
    ASSERT_OK(thread->join());
    // Wait and make sure that the last thread has executed for following tests
    usleep(10000U);
    ASSERT_EQ(GlobalInt, 1);
}

/// @page ThreadClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Thread creation with default attributes**
///
/// @endverbatim
/// @}
TEST_F(ThreadClient_UT, ThreadWithDefaultAttributes)
{
    // Remember the runmask to make sure its unaltered after the thread creation
    uint32_t runmaskBefore[3U] = {1U, 0U, 0U};
    ThreadCtl_r(_NTO_TCTL_RUNMASK_GET_AND_SET_INHERIT, reinterpret_cast<void*>(runmaskBefore));

    // Start two threads immediately, which check for correct initialization of their attributes
    int vals[2] = {0, 0};
    ASSERT_OK(threads.try_emplace_back(
            "TestAttr0", "MyThread", &IncrementAndCheckPThreadDefaultAttributes, &threads[0], runmaskBefore[2], &vals[0]));
    ASSERT_OK(threads.try_emplace_back(
            "TestAttr1", "MyThread", &IncrementAndCheckPThreadDefaultAttributes, &threads[1], runmaskBefore[2], &vals[1]));
    for (int i = 0; i < 2; i++)
    {
        ASSERT_OK(threads[i].assertion());
        ASSERT_OK(threads[i].join());
        ASSERT_EQ(vals[i], 1);
        i++;
    }

    // Check the runmask against the value before the threads creation
    uint32_t runmaskAfter[3U] = {1U, 0U, 0U};
    ThreadCtl_r(_NTO_TCTL_RUNMASK_GET_AND_SET_INHERIT, reinterpret_cast<void*>(runmaskAfter));
    ASSERT_EQ(memcmp(runmaskBefore, runmaskAfter, 3 * sizeof(uint32_t)), 0);
}

/// @page ThreadClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Thread creation with custom attributes**
///
/// @endverbatim
/// @}
TEST_F(ThreadClient_UT, ThreadWithCustomAttributes)
{
    const char str0[] = "{ \"namePrefix\" :\"threadName0\", \"runmask\" :1, \"priority\" :1, \"policy\" :\"SCHED_FIFO\"}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str0, 1);
    ASSERT_EQ(pRetval, 0);

    const char str1[] = "{ \"namePrefix\" :\"threadName0\", \"runmask\" :2, \"priority\" :1, \"policy\" :\"SCHED_FIFO\"}";
    pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr1", str1, 1);
    ASSERT_EQ(pRetval, 0);

    // Remember the runmask to make sure its unaltered after the thread creation
    uint32_t runmaskBefore[3] = {1U, 0U, 0U};
    ThreadCtl_r(_NTO_TCTL_RUNMASK_GET_AND_SET_INHERIT, reinterpret_cast<void*>(runmaskBefore));

    // Start two threads immediately, which check for correct initialization of their attributes
    int vals[2] = {0, 0};
    ASSERT_OK(threads.try_emplace_back("TestAttr0", "MyThread", &IncrementAndCheckPThreadCustomAttributes, &threads[0], &vals[0]));
    ASSERT_OK(threads.try_emplace_back("TestAttr1", "MyThread", &IncrementAndCheckPThreadCustomAttributes, &threads[1], &vals[1]));
    for (int i = 0; i < 2; i++)
    {
        ASSERT_OK(threads[i].assertion());
        ASSERT_OK(threads[i].join());
        ASSERT_EQ(vals[i], 1);
        i++;
    }

    // Check the runmask against the value before the threads creation
    uint32_t runmaskAfter[3] = {1U, 0U, 0U};
    ThreadCtl_r(_NTO_TCTL_RUNMASK_GET_AND_SET_INHERIT, reinterpret_cast<void*>(runmaskAfter));
    ASSERT_EQ(memcmp(runmaskBefore, runmaskAfter, 3 * sizeof(uint32_t)), 0);
}

} // namespace ThreadClient_UT
} // namespace testing
} // namespace exm
