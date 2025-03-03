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

#include "ara/core/extension/mutex.h"

#include <chrono>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace std::chrono_literals;
using ara::core::extension::Mutex;

namespace core_mutex_ct {

/// @brief Component-Test of Mutex class interactions with threads
///
/// @page MutexComponentTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MutexCT
///     :id: TS_CT_MUTEX
///     :status: accepted
///     :satisfied_by: CT_TESTFILE_MUTEX
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222923, PUB_CORE_EXTENSION_MUTEX_INTERFACE, SC_ARA_CORE_CONCURRENCY 
///     :tags: test_operational, test_fault_inj, test_req_based, test_interface
///
///      **Test Goal:**
///
///          The modeled dynamic behavior of the Mutex data-type is verified. 
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///     **Test Strategies:**
///
///         Described in the individual test cases below.
///
///      **Test Cases:**
///
///          .. doxygenpage:: MutexComponentTestCases
///             :project: ara-core
///
/// @endverbatim
/// @}


/// @page MutexComponentTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** :ref:`deadlock <puml_seq_deadlock>`.
///
///  A deadlock leads to program termination.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_mutex_ct::TEST(MutexCT, seq_deadlock)
///   :project: ara-core
///
/// *Test Strategy:* This is a requirements & fault injection test, validating :need:`SWS_AUTOSAR_CORETYPES_EXT_222923`
///  
/// @endverbatim
/// @}
TEST(MutexCT, seq_deadlock) {

    ASSERT_DEATH({ 
        Mutex mut;
        mut.lock();
        mut.lock();
    }
    ,"Resource deadlock avoided");
}


/// @page MutexComponentTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** :ref:`operation not permitted <puml_seq_operation_not_permitted>`.
/// 
///  Unlocking a mutex which is not locked is not permitted and leads to program termination.
///
/// *Test Methods:*
///
/// .. doxygenfunction:: core_mutex_ct::TEST(MutexCT, seq_operation_not_permitted)
///   :project: ara-core
///
/// *Test Strategy:* This is a requirements & fault injection test, validating :need:`SWS_AUTOSAR_CORETYPES_EXT_222923`
///  
/// @endverbatim
/// @}
TEST(MutexCT, seq_operation_not_permitted) {
    ASSERT_DEATH({Mutex mut;
        mut.unlock();
    }
    ,"Operation not permitted");

    ASSERT_DEATH({ 
        Mutex mut;
        mut.lock();
        mut.unlock();
        mut.unlock();
    }
    ,"Operation not permitted");

    ASSERT_DEATH({
        Mutex mutex;
        mutex.lock();

        std::thread b([&](){
            mutex.unlock();
        });
        b.join();
    }, "Operation not permitted");
}

/// @page MutexComponentTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** :ref:`try lock <puml_seq_try_lock>`.
///   
/// The test implementation is slightly different to the sequence diagram, but has the same testing end-goal.
/// Synchronization must be established artificially by the join call,
/// as threads are not necessarily started directly.  
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_mutex_ct::TEST(MutexCT, seq_try_lock)
///   :project: ara-core
///
/// *Test Strategy:* Operational use-case and Interface-based.
///
/// @endverbatim
/// @}
TEST(MutexCT, seq_try_lock) {

    Mutex mutex;
    ASSERT_TRUE(mutex.try_lock()); // Thread A holds the lock
    std::thread b([&](){
        ASSERT_FALSE(mutex.try_lock());
    });
    b.join(); 
    ASSERT_FALSE(mutex.try_lock());

    mutex.unlock(); // lock is released 

    std::thread b2([&](){ 
        ASSERT_TRUE(mutex.try_lock());
        ASSERT_FALSE(mutex.try_lock());  // Thread B holds the lock 
        mutex.unlock();
    });
    b2.join();
}  

/// @page MutexComponentTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** :ref:`lock unlock <puml_seq_lock_unlock_success>`.
///   
/// *Test Method:*
///
/// .. doxygenfunction:: core_mutex_ct::TEST(MutexCT, seq_lock_unlock_success)
///   :project: ara-core
///
/// *Test Strategy:* Requirement Based, validating :need:`SWS_AUTOSAR_CORETYPES_EXT_222923`
///  
/// @endverbatim
/// @}
TEST(MutexCT, seq_lock_unlock_success) {

    Mutex mutex;
    int shared_resource{0};

    auto foo = [](Mutex & mut, int &sr){ 
        std::lock_guard<Mutex> lock(mut);
        std::this_thread::sleep_for(1s);
        ++sr;
    };

    std::thread a(foo, std::ref(mutex), std::ref(shared_resource));
    std::thread b(foo, std::ref(mutex), std::ref(shared_resource));
    a.join();
    b.join();

    ASSERT_EQ(shared_resource, 2);
}

} // namespace core_mutex_ct
