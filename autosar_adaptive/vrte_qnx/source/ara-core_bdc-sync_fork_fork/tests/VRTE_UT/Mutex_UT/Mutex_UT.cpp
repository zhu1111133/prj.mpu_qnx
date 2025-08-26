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

#include <gtest/gtest.h>

using ara::core::extension::Mutex;

namespace core_mutex_ut {

/// @brief Unit-Test of the Mutex class
///
/// @page MutexUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MutexFixture
///     :id: TS_UT_MUTEX
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_MUTEX
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222923, PUB_CORE_EXTENSION_MUTEX_INTERFACE
///     :tags: test_req_based, test_interface, test_fault_inj
///
///      **Test Goal:**
///
///          Verify the behaviour of the Mutex data-type implementation. All members and methods of the class are tested.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///          .. doxygenpage:: MutexUnitTestCases
///             :project: ara-core
///
/// @endverbatim
/// @}

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

class MutexFixture : public ::testing::Test {
   protected:
    void SetUp(void) {
        signal(SIGABRT, &abort_handler);
    }
    void TearDown(void) {
    }
};

/// @page MutexUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the static initializer sets the mutex attributes to ``Type = PTHREAD_MUTEX_ERRORCHECK`` and ``Protocol = PTHREAD_PRIO_INHERIT``
///
/// *Members under Test:*
/// 
/// .. doxygenfunction:: ara::core::extension::Mutex::Mutex()
///   :project: ara-core
///   :outline:
///
/// *Test Strategy:* Requirements-Based test.
///  
///  A mutex is created using the pthread API directly. The attributes are set to Type equals PTHREAD_MUTEX_ERRORCHECK
///  and Protocol equals PTHREAD_PRIO_INHERIT. This mutex is used to check that a ``ara::core::extension::Mutex`` 
///  has exactly the same attributes by comparing the underling data structures. 
///
/// @endverbatim
///
/// @code
    TEST_F(MutexFixture, Constructor_CheckStaticInitializer) {        
        // Arrange - using the pthread API
        pthread_mutexattr_t pthread_attr;
        pthread_mutex_t pthread_mut; 
        int ret = pthread_mutexattr_init(&pthread_attr);
        ASSERT_EQ(ret, 0);
        ret = pthread_mutexattr_settype(&pthread_attr, PTHREAD_MUTEX_ERRORCHECK);
        ASSERT_EQ(ret, 0);
        ret = pthread_mutexattr_setprotocol(&pthread_attr, PTHREAD_PRIO_INHERIT);
        ASSERT_EQ(ret, 0);
        ret = pthread_mutex_init(&pthread_mut, &pthread_attr);
        ASSERT_EQ(ret, 0);

        // core type API
        Mutex mut;
        auto handle = mut.native_handle();

        // Act & Assert 
        // Target independent check of mutex attributes
        int attr = 0;
        // Protocol
        ret = pthread_mutexattr_getprotocol(&pthread_attr,&attr);
        ASSERT_EQ(ret, 0);
        ASSERT_EQ(attr, PTHREAD_PRIO_INHERIT);
        // Process-shared
        ret =  pthread_mutexattr_getpshared(&pthread_attr,&attr);
        ASSERT_EQ(ret, 0);
        ASSERT_EQ(attr, PTHREAD_PROCESS_PRIVATE);

        // Robustness
        ret = pthread_mutexattr_getrobust(&pthread_attr,&attr);
        ASSERT_EQ(ret, 0);
        ASSERT_EQ(attr, PTHREAD_MUTEX_STALLED);

        // Type
        ret = pthread_mutexattr_gettype(&pthread_attr,&attr);
        ASSERT_EQ(ret, 0);
        ASSERT_EQ(attr, PTHREAD_MUTEX_ERRORCHECK);

        // The Mutex API does not grant access to the mutex attributes,
        // instead the mutex data struct is checked

        // The GNU C Library defines struct __pthread_mutex_s
        // The QNX C Library defines struct _sync 
        #if defined(__x86_64__) && !defined(__QNX__)
            ASSERT_EQ(handle->__data.__count, pthread_mut.__data.__count);
            ASSERT_EQ(handle->__data.__elision, pthread_mut.__data.__elision);
            ASSERT_EQ(handle->__data.__kind, pthread_mut.__data.__kind);
            ASSERT_EQ(handle->__data.__list.__next, pthread_mut.__data.__list.__next);
            ASSERT_EQ(handle->__data.__list.__prev, pthread_mut.__data.__list.__prev);
            ASSERT_EQ(handle->__data.__lock, pthread_mut.__data.__lock);
            ASSERT_EQ(handle->__data.__nusers, pthread_mut.__data.__nusers);
            ASSERT_EQ(handle->__data.__owner, pthread_mut.__data.__owner);
            ASSERT_EQ(handle->__data.__spins, pthread_mut.__data.__spins);
        #elif defined(__x86_64__) && defined(__QNX__)
            ASSERT_EQ(handle->__u.__count, pthread_mut.__u.__count);
            ASSERT_EQ(handle->__owner, pthread_mut.__owner);
        #elif defined(__aarch64__) && !defined(__QNX__)
            ASSERT_EQ(handle->__data.__count, pthread_mut.__data.__count);
            // ASSERT_EQ(handle->__data.__elision, pthread_mut.__data.__elision); not present on __aarch64__
            ASSERT_EQ(handle->__data.__kind, pthread_mut.__data.__kind);
            ASSERT_EQ(handle->__data.__list.__next, pthread_mut.__data.__list.__next);
            ASSERT_EQ(handle->__data.__list.__prev, pthread_mut.__data.__list.__prev);
            ASSERT_EQ(handle->__data.__lock, pthread_mut.__data.__lock);
            ASSERT_EQ(handle->__data.__nusers, pthread_mut.__data.__nusers);
            ASSERT_EQ(handle->__data.__owner, pthread_mut.__data.__owner);
            ASSERT_EQ(handle->__data.__spins, pthread_mut.__data.__spins);
        #elif defined(__aarch64__) && defined(__QNX__)
            ASSERT_EQ(handle->__u.__count, pthread_mut.__u.__count);
            ASSERT_EQ(handle->__owner, pthread_mut.__owner);
        #endif

        // clean up
        ret = pthread_mutex_destroy(&pthread_mut);
        ASSERT_EQ(ret, 0);
        ret = pthread_mutexattr_destroy(&pthread_attr);
        ASSERT_EQ(ret, 0);
    }
/// @endcode
/// @}

/// @page MutexUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a mutex instance can be locked and unlocked using the ``lock()`` and ``unlock()`` APIs
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::extension::Mutex::lock()
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::extension::Mutex::unlock()
///   :project: ara-core
///   :outline:
///
/// *Test Strategy:* Interface-based Test.
///
/// @endverbatim
///
/// @code
    TEST_F(MutexFixture, Mutex_LockUnlock_Success) {
        Mutex mut;
        // try lock API
        mut.lock();

        // critical section

        // try unlock API
        mut.unlock();
    }
/// @endcode
/// @}

/// @page MutexUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``try_lock()`` returns true if the lock was acquired successfully, otherwise false.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::extension::Mutex::try_lock()
///   :project: ara-core
///   :outline:
///
/// *Test Strategy:* Interface-based Test.
///
/// @endverbatim
///
/// @code
    TEST_F(MutexFixture, Mutex_TryLock_Success) {
        Mutex mut;
        mut.lock();
        ASSERT_FALSE(mut.try_lock()); // mut is already locked

        mut.unlock();
        ASSERT_TRUE(mut.try_lock());
        ASSERT_FALSE(mut.try_lock()); // mut is already locked
        mut.unlock();
    }
/// @endcode
/// @}

/// @page MutexUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``unlock()`` calls ``Abort()`` when invoked on an already unlocked mutex instance.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::extension::Mutex::unlock()
///   :project: ara-core
///   :outline:
///
/// *Test Strategy:* Fault-Injection Test.
///
/// @endverbatim
///
/// @code
    TEST_F(MutexFixture, Mutex_UnlockBeforeLock_Abort) {
        ASSERT_DEATH({ Mutex mut;
            mut.unlock();
        }
        ,"Operation not permitted");
    }
/// @endcode
/// @}

} // namespace core_mutex_ut
