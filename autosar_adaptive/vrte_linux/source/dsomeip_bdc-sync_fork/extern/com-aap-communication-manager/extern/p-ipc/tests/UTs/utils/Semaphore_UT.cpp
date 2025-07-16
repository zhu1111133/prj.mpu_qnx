/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/psx/Psx.hpp"
#include "mockins/pipc/utils/ErrorHandler.hpp"

// Unit Under Test
#define private public
#include "pipc/utils/Semaphore.hpp"
#undef private

// Other includes
#include "pipc/utils/Optional.hpp"

#include <gtest/gtest.h>
#include <iostream>

using namespace testing;
using namespace pipc;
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
class Semaphore_UT : public ::testing::Test
{
public:
    Semaphore_UT()
    {
        psx::mock::MockPsx = &mockPsx;
        testing::Mock::AllowLeak(&mockPsx);
        semaphoreOptional.emplace(0);
    }

    ~Semaphore_UT()
    {
        mockPsx.setDefaultExpectations();
    }

    /** @brief The mocked(-in) posix callouts. */
    psx::mock::Mock_Psx mockPsx;

    /** @brief Unit Under Test. */
    utils::Optional<Semaphore> semaphoreOptional;
    Semaphore& semaphore = *semaphoreOptional;
};

/**
 * @test Constructor & destructor calls.
 *
 * @remark
 * Using the Optional doesn't work in a straight-forward way,
 * as EXPECT_DEATH forks a new process and the Optional in the original proc
 * will make gtest exit.
 */
TEST_F(Semaphore_UT, Constructor_Destructor)
{
    // Constructor: sem_init returns an error
    EXPECT_CALL(mockPsx, sem_init).Times(AnyNumber()).WillRepeatedly(Return(-1));
    EXPECT_DEATH(Semaphore{0}, "");

    // Destructor: sem_destroy returns an error
    EXPECT_CALL(mockPsx, sem_init).Times(AnyNumber()).WillRepeatedly(Return(0));
    EXPECT_CALL(mockPsx, sem_destroy).Times(AnyNumber()).WillRepeatedly(Return(-1));
    EXPECT_DEATH(Semaphore(0, true), "");
}

/**
 * @test Calls to wait.
 */
TEST_F(Semaphore_UT, wait)
{
    // sem_wait returns an error
    EXPECT_CALL(mockPsx, sem_wait).Times(AnyNumber()).WillOnce(Return(-1));
    EXPECT_DEATH(semaphore.wait(), "");

    // sem_wait returns EINTR once and then no error
    EXPECT_CALL(mockPsx, sem_wait)
        .Times(AnyNumber())
        .WillOnce([]() {
            psx::errno_val = EINTR;
            return -1;
        })
        .WillOnce(Return(0));
    semaphore.wait();
}

/**
 * @test Calls to waitFor.
 */
TEST_F(Semaphore_UT, waitFor)
{
    // sem_timedwait returns an error != ETIMEDOUT
    EXPECT_CALL(mockPsx, sem_timedwait).Times(AnyNumber()).WillOnce([]() {
        psx::errno_val = EPERM;
        return -1;
    });
    EXPECT_DEATH(semaphore.waitFor(1s), "");

    // sem_timedwait returns an error == ETIMEDOUT
    EXPECT_CALL(mockPsx, sem_timedwait).Times(AnyNumber()).WillOnce([]() {
        psx::errno_val = ETIMEDOUT;
        return -1;
    });
    EXPECT_FALSE(semaphore.waitFor(1s));

    // sem_wait returns EINTR once and then no error
    EXPECT_CALL(mockPsx, sem_timedwait)
        .Times(AnyNumber())
        .WillOnce([]() {
            psx::errno_val = EINTR;
            return -1;
        })
        .WillOnce(Return(0));
    semaphore.waitFor(100ms);
}

/**
 * @test Calls to post.
 */
TEST_F(Semaphore_UT, post)
{
    // sem_post returns an error
    EXPECT_CALL(mockPsx, sem_post).Times(AnyNumber()).WillOnce(Return(-1));
    EXPECT_DEATH(semaphore.post(), "");

    // sem_post returns no error
    EXPECT_CALL(mockPsx, sem_post).Times(AnyNumber()).WillOnce(Return(0));
    semaphore.post();
}

} // namespace utils_ut
} // namespace test
