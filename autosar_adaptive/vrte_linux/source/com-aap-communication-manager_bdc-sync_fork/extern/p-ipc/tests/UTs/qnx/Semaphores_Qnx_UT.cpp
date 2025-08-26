/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
namespace utils_ut
{
/**
 * @brief Function tests for semaphores on QNX.
 *
 * Runs a couple of assumptions as prerequisites of how the semaphores work
 * on QNX (as this could change in later versions).
 */
class Semaphores_Qnx_UT : public ::testing::Test
{
public:
    Semaphores_Qnx_UT()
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
        std::cout << ss.str() << std::endl;
    }

    /** @brief Mocked error callback. */
    utils::mock::Mock_ErrorHandler errorHandler;
};

/**
 * @test Validation of unnamed semaphores for mixed criticality usage.
 *
 * The following test checks whether certain assumptions about QNX
 * semaphores are valid. In particular unnamed semaphores have only
 * one relevant field 'count', while the other field does not contain
 * individual information.
 */
TEST_F(Semaphores_Qnx_UT, Unnamed_BasicAssumptions)
{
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

/**
 * @test Validation of unnamed semaphores for mixed criticality usage.
 *
 * The following test checks whether corruption of the semaphore's
 * count value can be handled gracefully.
 */
TEST_F(Semaphores_Qnx_UT, Unnamed_Corruption_Count)
{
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

/**
 * @test Validation of unnamed semaphores for mixed criticality usage.
 *
 * The following test checks whether corruption of the semaphore's
 * second value can be handled gracefully.
 */
TEST_F(Semaphores_Qnx_UT, Unnamed_Corruption_SecondValue)
{
    // Invoking any of the API calls with a corrupted second value
    // shall trigger a critical error
    {
        Semaphore semaphore{0, true};
        semaphore.sem_.__owner++;
        EXPECT_CALL(errorHandler, CriticalError(ErrorType::kPosix, _, _)).Times(3);
        semaphore.wait();
        ASSERT_FALSE(semaphore.waitFor(1ms));
        semaphore.post();
    }

    // Corrupting the semaphore while it's waited on would not unblock the sender
    // (risking a deadlock without additional validation logic)
    // and neither report an error in case of a timed wait
    {
        Semaphore semaphore{0, true};
        auto timedWait = [&](bool result) { ASSERT_EQ(semaphore.waitFor(100ms), result); };
        std::thread thread{timedWait, false};
        std::this_thread::sleep_for(50ms);
        semaphore.sem_.__owner++;
        thread.join();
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
    {
        Semaphore semaphore{0, true};
        auto wait = [&]() { semaphore.wait(); };
        EXPECT_CALL(errorHandler, CriticalError(ErrorType::kPosix, _, _)).Times(2);
        std::thread thread{wait};
        std::this_thread::sleep_for(50ms);
        semaphore.sem_.__owner++;
        semaphore.~Semaphore();
        thread.join();
    }
}

} // namespace utils_ut
} // namespace test
