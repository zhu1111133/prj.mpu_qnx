//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <thread>
#include <chrono>
#include <iostream>
#include <cstring>
#include <mutex>
#include <string>
#include <pthread.h>
#include <gtest/gtest.h>
#ifdef __QNX__
#include <sys/neutrino.h>
#endif

#include "ara/core/extension/mutex.h"

using namespace std::chrono_literals;

namespace core_mutex_bt {

/// @brief Binary-Tests of the ara::core::extension::Mutex type
///
/// @page MutexBinaryTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Mutex_BT
///      :id: TS_BT_MUTEX
///      :status: accepted
///      :tests: SWS_AUTOSAR_CORETYPES_EXT_222923, PUB_CORE_EXTENSION_MUTEX_INTERFACE, SC_ARA_CORE_CONCURRENCY, SB_CORETYPES
///      :tags: test_req_based, test_fault_inj
///      :satisfied_by: BT_TESTFILE_MUTEX
///       
///       **Test Goal:**
///         
///         It is verified that when a thread is blocking higher-priority threads by locking an ``ara::core::extension::Mutex``,
///         the thread's priority is raised to that of the highest priority thread waiting on the same mutex.    
///
///         .. _dia_unbounded_priority_inversion:
///         .. image:: diagrams/unbound_priority_inversion.png
///
///         .. _dia_priority_inheritance:
///         .. image:: diagrams/priority_inheritance.png
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///          .. doxygenpage:: MutexBinaryTestCases
///             :project: ara-core
///
/// @endverbatim
/// @}

/// @brief The scheduling policy used for this test 
const int kSched = SCHED_FIFO;

/// @brief Name of the task with the lowest priority  
const std::string kTaskL = "Task L";

/// @brief Name of the task with the medium priority  
const std::string kTaskM = "Task M";

/// @brief Name of the task with the highest priority  
const std::string kTaskH = "Task H";

/// @brief Set the CPU core on which the current thread can run on to the CPU with the highest number
/// @note This test needs to be run on a single core 
void SetCPU() {
    const auto cpu = static_cast<std::uint32_t>(std::thread::hardware_concurrency()-1);
#ifdef __QNX__
    ThreadCtl(_NTO_TCTL_IO_PRIV, 0);
    std::uint64_t run_mask = 1u << cpu;
    ThreadCtl(_NTO_TCTL_RUNMASK, (void*)run_mask);
#else
    cpu_set_t  mask;
    CPU_ZERO(&mask);
    CPU_SET(static_cast<int32_t>(cpu), &mask);
    if(sched_setaffinity(0, sizeof(mask), &mask)) {
        std::cout << "sched_setaffinity " << std::strerror(errno) << '\n';
    }
#endif
}

/// @brief Sets the scheduling policy and priority
/// @param nh handle to thread
/// @param prio schedule priority
void SetSched(std::thread::native_handle_type nh, int prio) {
    sched_param sch;
    int policy; 
    pthread_getschedparam(nh, &policy, &sch);
    sch.sched_priority = prio;
    if (pthread_setschedparam(nh, kSched, &sch))
        std::cout << "Failed to setschedparam: " << std::strerror(errno) << '\n';
}

/// @brief Task to be run with low medium and high priority  
/// @tparam MutexType 
/// @param task name of task 
/// @param mutex mutex protecting critical section 
/// @param finish_time finish time of the task
template <typename MutexType>
void ThreadFunc(std::string task, MutexType & mutex, std::chrono::steady_clock::time_point & finish_time) {
        SetCPU();
        // below sleeps guarantee that
        // task_l starts before task_h 
        // and task_h before task_m
        if(task == kTaskL) {
            std::this_thread::sleep_for(0.01s);
        } else if(task == kTaskH) {
            std::this_thread::sleep_for(1.1s);
        } else if(task == kTaskM) {
            std::this_thread::sleep_for(2s);
        } 

        std::cout << task << " running" << std::endl;
        auto now = std::chrono::steady_clock::now();
        
        // busy waits for 1s 
        while (std::chrono::steady_clock::now() - now < 1s);
        
        if((task == kTaskL) || (task == kTaskH)) {
            std::cout << task << " locked" << std::endl;
            std::lock_guard<MutexType> lock(mutex);
            std::cout << task << " in critical section" << std::endl;
            now = std::chrono::steady_clock::now();
            while (std::chrono::steady_clock::now() - now < 2s);
            std::cout << task << " unlocked" << std::endl;
        }

        finish_time = std::chrono::steady_clock::now();
        std::cout << task << " finished" << std::endl;
}

/// @brief Function to check whether using a given mutex type leads to priority inversion
/// @note Priority inversion takes places if the medium task finishes before the high priority task
/// @tparam MutexType Mutex type to be used
template <typename MutexType>
bool TestPriorityInversion() {
    SetCPU();
    std::chrono::steady_clock::time_point task_l_finish_time;
    std::chrono::steady_clock::time_point task_m_finish_time;
    std::chrono::steady_clock::time_point task_h_finish_time;

    MutexType mut;
    std::thread low(ThreadFunc<MutexType>, kTaskL, std::ref(mut), std::ref(task_l_finish_time));
    std::thread high(ThreadFunc<MutexType>, kTaskH, std::ref(mut), std::ref(task_h_finish_time));
    std::thread mid(ThreadFunc<MutexType>, kTaskM,  std::ref(mut), std::ref(task_m_finish_time));

    SetSched(low.native_handle(), sched_get_priority_max(kSched)/4);
    SetSched(high.native_handle(), sched_get_priority_max(kSched));
    SetSched(mid.native_handle(), sched_get_priority_max(kSched)/2);
    
    low.join();
    high.join();
    mid.join();

    return (task_m_finish_time < task_h_finish_time);
}

/// @page MutexBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Check that priority inversion occurs using ``std::mutex`` for systems other than QNX.
/// 
/// *Test Methods:*
///
/// .. doxygenfunction:: core_mutex_bt::TEST(Mutex_BT, PriorityInversion_StlMutex)
///   :project: ara-core
///
/// *Test Strategy:* Fault Injection and Requirement Based, validating :need:`SWS_AUTOSAR_CORETYPES_EXT_222923`
///
/// This test case has the purpose to validate the test method modeled in :ref:`Unbounded Priority Inversion <dia_unbounded_priority_inversion>`.
///
/// @endverbatim
/// @}
TEST(Mutex_BT, PriorityInversion_StlMutex) {
  
#ifdef __QNX__
    EXPECT_FALSE(TestPriorityInversion<std::mutex>());
#else
    EXPECT_TRUE(TestPriorityInversion<std::mutex>());
#endif
}

/// @page MutexBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Check that no priority inversion occurs.
/// 
/// *Test Methods:*
///
/// .. doxygenfunction:: core_mutex_bt::TEST(Mutex_BT, PriorityInversion_CoreMutex)
///   :project: ara-core
///
/// *Test Strategy:* Requirement Based, validating :need:`SWS_AUTOSAR_CORETYPES_EXT_222923`
/// 
/// Priority inheritance takes place as modeled in :ref:`Priority Inheritance <dia_priority_inheritance>`.
///
/// @endverbatim
/// @}
TEST(Mutex_BT, PriorityInversion_CoreMutex) {
    EXPECT_FALSE(TestPriorityInversion<ara::core::extension::Mutex>());
}

}  // namespace core_mutex_bt
