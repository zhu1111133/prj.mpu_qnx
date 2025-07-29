//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/utils/ErrorHandler.hpp"

// Units Under Test
#define private public
#include "pipc/utils/Semaphore.hpp"
#undef private

// Other includes
#include "pipc/psx/AccessControlList.hpp"

#include <gtest/gtest.h>
#include <iostream>
#include <process.h> // gettid
#include <thread>

using namespace testing;
using namespace pipc;
using namespace pipc::utils;
using namespace utils;
using namespace std::chrono_literals;

namespace test
{
namespace utils_ct
{
/// @defgroup CT_Semaphores_Qnx
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Semaphores_Qnx_CT
///     :id: TS_CT_QNX_Semaphores_Qnx
///     :status: accepted
///     :tests: SC_PIPC_QNX
///     :tags: test_interface
///
///         **Test Scope**
///
///             These component tests verify the public member functions of the
///             Semaphore class.
///
///         **Test Design**
///
///             Construct a new Semaphore instance, call its methods, and check the results.
///
///     .. doxygengroup:: CT_Semaphores_Qnx_Test_Cases
///         :project: PIPC
/// @endverbatim
class Semaphores_Qnx_CT : public ::testing::Test
{
    /**
     * @brief Function tests for semaphores on QNX.
     *
     * Runs a couple of assumptions as prerequisites of how the semaphores work
     * on QNX (as this could change in later versions).
     */
public:
    Semaphores_Qnx_CT()
    {
        // Redirect the mocks for static functions
        mock::ErrorHandler = &errorHandler;
        Mock::AllowLeak(&errorHandler);
        mock::CallExitInCriticalError = false;
    }

    /**
     * @brief Helper function to print the sem_t's content.
     *
     * Can print the content byte-wise. Useful for debugging.
     */
    static void printSemaphore(sem_t& sem)
    {
        std::stringstream ss;
        uint8_t* tmp = reinterpret_cast<uint8_t*>(&sem);
        for (size_t i = 0; i < sizeof(sem); i++)
        {
            if ((i > 0) && (i % 4 == 0))
            {
                ss << std::endl;
            }
            ss << std::hex << (int)*tmp++ << " ";
        }
    }

    /** @brief Mocked error callback. */
    utils::mock::Mock_ErrorHandler errorHandler;
};

/// @addtogroup CT_Semaphores_Qnx_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check parameters.**
///
/// **Test Steps**
///
///  1. Check that sem_t is the same as _sync.
///  2. Check size.
///  3. Call Semaphore API which increment or decrement count.
///  4. Call wait while blocking waits.
///  5. Create new instance and compare its second parameter with other instance.
///
/// **Expected Result:**
///
///  1. true is returned.
///  2. Sizes are correct.
///  3. Count is correct.
///  4. Count is 0.
///  5. The compared two are the same.
///
/// @endverbatim
TEST_F(Semaphores_Qnx_CT, Unnamed_BasicAssumptions)
{
    // The following test checks whether certain assumptions about QNX
    // semaphores are valid. In particular unnamed semaphores have only
    // one relevant field 'count', while the other field does not contain
    // individual information.

    Semaphore semaphore{0, true};
    // sem_t is the same as _sync on QNX
    // If this is not true, all other assumptions might become invalid
    // in the future
    static_assert(std::is_same<sem_t, _sync>::value,
                  "sem_t should be same as struct _sync.\n"
                  "If not, safety requirements of semaphores might need to"
                  "be reevaluated.");

    // Size during evaluation was 8 Byte:
    // - 4 Byte for the count
    // - 4 Byte left unused (thread id, valid for mutex only)
    static_assert(sizeof(sem_t) == 8,
                  "sizeof(sem_t) should be 8.\n"
                  "If not, safety requirements of semaphores might need to"
                  "be reevaluated.");
    static_assert(sizeof(semaphore.sem_.__u) == 4, "");
    static_assert(sizeof(semaphore.sem_.__owner) == 4, "");

    // Count should be reflected in the first param
    ASSERT_EQ(semaphore.sem_.__u.__count, 0);
    semaphore.post();
    ASSERT_EQ(semaphore.sem_.__u.__count, 1);
    semaphore.wait();
    ASSERT_EQ(semaphore.sem_.__u.__count, 0);

    // Count stays at 0 even with blocking waits
    auto lambda = [&]() { semaphore.wait(); };
    std::thread thread1{lambda};
    std::thread thread2{lambda};
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    ASSERT_EQ(semaphore.sem_.__u.__count, 0);
    semaphore.post();
    ASSERT_EQ(semaphore.sem_.__u.__count, 0);
    semaphore.post();
    ASSERT_EQ(semaphore.sem_.__u.__count, 0);
    thread1.join();
    thread2.join();

    // The second parameter doesn't hold any information
    // about a semaphore's id or the pshared flag
    Semaphore semaphore2{0, true};
    ASSERT_EQ(semaphore2.sem_.__owner, semaphore.sem_.__owner);
    Semaphore semaphore3{0, false};
    ASSERT_EQ(semaphore3.sem_.__owner, semaphore.sem_.__owner);
}

/// @addtogroup CT_Semaphores_Qnx_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check count increase and decrease.**
///
/// **Test Steps**
///
///  1. Increment the count field from max.
///  2. Increment the count field manually while a blocking process is waiting
///  3. Increment the count field while a not blocking process is waiting
///  4. Decrement the count field manually after call post three times and call waitFor.
///
/// **Expected Result:**
///
///  1. CriticalError is called.
///  2. Error does not occur and not unblock waiting process.
///  3. The count field value is correct.
///  4. waitFor returns false.
///
/// @endverbatim
TEST_F(Semaphores_Qnx_CT, Unnamed_Corruption_Count)
{
    // The following test checks whether corruption of the semaphore's
    // count value can be handled gracefully.

    Semaphore semaphore{0, true};
    auto timedWait = [&](bool result) { ASSERT_EQ(semaphore.waitFor(100ms), result); };

    // Corrupting the count field to uint32_max shall report an error
    EXPECT_CALL(errorHandler, CriticalError(ErrorType::kPosix, _, _));
    semaphore.sem_.__u.__count = 0xFFFFFFFF;
    semaphore.post();

    semaphore.sem_.__u.__count = 0;

    // Incrementing the count field while a process is waiting
    // would probably not unblock it automatically
    {
        std::thread thread{timedWait, false};
        std::this_thread::sleep_for(50ms);
        semaphore.sem_.__u.__count = 1;
        thread.join();
    }

    // Incrementing the count field while a process is waiting
    // shall still unblock it on the next API call
    {
        std::thread thread{timedWait, true};
        std::this_thread::sleep_for(50ms);
        semaphore.sem_.__u.__count = 42;
        semaphore.post();
        thread.join();
        // The unblocking thread doesn't actually decrement the count value,
        // meaning the signal will be incremented instead of decremented
        ASSERT_EQ(semaphore.sem_.__u.__count, 43);
        // In case of using semaphores for signaling and not for locking,
        // this error can be handled gracefully by subsequent waits
        for (size_t i = 0; i < 43; i++)
        {
            ASSERT_TRUE(semaphore.waitFor(100ms));
        }
        ASSERT_EQ(semaphore.sem_.__u.__count, 0);
    }

    // Decrementing the count field manually should lead to lost signals,
    // this error can lead to issues and needs to be accounted for
    {
        semaphore.post();
        semaphore.post();
        semaphore.post();
        ASSERT_EQ(semaphore.sem_.__u.__count, 3);
        semaphore.sem_.__u.__count = 2;
        ASSERT_TRUE(semaphore.waitFor(10ms));
        ASSERT_TRUE(semaphore.waitFor(10ms));
        ASSERT_FALSE(semaphore.waitFor(10ms));
    }
}

/// @addtogroup CT_Semaphores_Qnx_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check behavior when semaphore is corrupted.**
///
/// **Test Steps**
///
///  1. Invoke any of the API calls with a corrupted second value.
///  2. Corrupt the semaphore while it's waited on.
///  3. Corrupt the semaphore and call post while a process is waiting.
///  4. Call pthread_cancel for the wait operation.
///
/// **Expected Result:**
///
///  1. CriticalError is called.
///  2. Error does not occur.
///  3. CriticalError is called.
///  4. sem_wait is failed and errno is EINTR.
///
/// @endverbatim
TEST_F(Semaphores_Qnx_CT, Unnamed_Corruption_SecondValue)
{
    // The following test checks whether corruption of the semaphore's
    // second value can be handled gracefully.

    // Invoking any of the API calls with a corrupted second value
    // shall trigger a critical error
    {
        Semaphore semaphore{0, true};
        semaphore.sem_.__owner++;
        EXPECT_CALL(errorHandler, CriticalError(ErrorType::kPosix, _, _)).Times(3);
        semaphore.wait();
        ASSERT_FALSE(semaphore.waitFor(1ms));
        semaphore.post();
        ::testing::Mock::VerifyAndClearExpectations(&errorHandler);
    }

    // Corrupting the semaphore while it's waited on would not unblock the sender
    // (risking a deadlock without additional validation logic)
    // and neither report an error in case of a timed wait
    {
        Semaphore semaphore{0, true};
        auto timedWait = [&](bool result) { ASSERT_EQ(semaphore.waitFor(100ms), result); };
        std::thread thread{timedWait, false};
        std::this_thread::sleep_for(50ms);
        EXPECT_CALL(errorHandler, CriticalError(ErrorType::kPosix, _, _)).Times(0);
        semaphore.sem_.__owner++;
        thread.join();
        ::testing::Mock::VerifyAndClearExpectations(&errorHandler);
    }

    // Check if sem.wait(..) also returns after a sem.post() to the corrupted semaphore.
    // Doesn't seem to work unfortunately...
    {
        Semaphore semaphore{0, true};
        auto timedWait = [&](bool result) { ASSERT_EQ(semaphore.waitFor(100ms), result); };
        EXPECT_CALL(errorHandler, CriticalError(ErrorType::kPosix, _, _)).Times(1);
        std::thread thread{timedWait, false};
        std::this_thread::sleep_for(50ms);
        semaphore.sem_.__owner++;
        semaphore.post();
        thread.join();
        ::testing::Mock::VerifyAndClearExpectations(&errorHandler);
    }

    // Check if we can cancel the wait operation with pthread_* APIs
    // TODO: Surprisingly works; we need feedback from QNX as sem_wait is not a cancellation point.
    {
        // We need a sem_t directly, our own Semaphore's wait() loops on EINTR
        sem_t semaphore;
        sem_init(&semaphore, 1, 0);
        int ret;
        int tid;
        auto wait = [&]() {
            tid = gettid();
            ret = sem_wait(&semaphore);
            EXPECT_EQ(ret, -1);
            EXPECT_EQ(errno, EINTR);
        };
        std::thread thread{wait};
        std::this_thread::sleep_for(50ms);
        pthread_cancel(tid);
        semaphore.__owner++;
        thread.join();
    }

    // Trying to destroy a corrupt semaphore with active waiter shall unblock the waiter,
    // so the waiter thread can return
    // TODO: Risky assumption? We need feedback from QNX for this.
    // TODO: This test is disabled because the assumption provided above is not valid any more.
    //       We need to check whether this has any impact on the safety assumptions. See PWI #72881
    if (false)
    {
        Semaphore semaphore{0, true};
        auto wait = [&]() { semaphore.wait(); };
        EXPECT_CALL(errorHandler, CriticalError(ErrorType::kPosix, _, _)).Times(2);
        std::thread thread{wait};
        std::this_thread::sleep_for(50ms);
        semaphore.sem_.__owner++;
        semaphore.~Semaphore();
        thread.join();
        ::testing::Mock::VerifyAndClearExpectations(&errorHandler);
    }
}

} // namespace utils_ct
} // namespace test
