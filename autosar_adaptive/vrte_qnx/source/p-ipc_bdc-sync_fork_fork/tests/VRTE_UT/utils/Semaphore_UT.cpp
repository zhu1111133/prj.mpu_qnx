//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/psx/Psx.hpp"
#include "mockins/pipc/utils/ErrorHandler.hpp"

#include <gtest/gtest-death-test.h>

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
/// @defgroup Semaphore_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Semaphore_UT
///     :id: TS_UT_Semaphore
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///         Function tests for semaphores on QNX.
///
///         Runs a couple of assumptions as prerequisites of how the semaphores work
///         on QNX (as this could change in later versions).
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the class (e.g. in test case waitFor).
///         - **boundary testing**: not applicable. No superior nor inferior limits are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the class are asserted.
///
///     .. doxygengroup:: Semaphore_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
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

/**
 * @test Calls to getValue.
 */
TEST_F(Semaphore_UT, getValue)
{
    // sem_getvalue returns an error
    EXPECT_CALL(mockPsx, sem_getvalue(_, _)).Times(AnyNumber()).WillOnce(Return(-1));
    EXPECT_DEATH(semaphore.getValue(), "");

    // sem_getvalue returns no error
    EXPECT_CALL(mockPsx, sem_getvalue(_, _)).Times(AnyNumber()).WillOnce(DoAll(SetArgPointee<1>(2), Return(0)));
    EXPECT_EQ(semaphore.getValue(), 2);
}

/**
 * @test Calls to reset.
 */
TEST_F(Semaphore_UT, reset)
{
    // Fail sem_destroy
    {
        EXPECT_DEATH(
            {
                EXPECT_CALL(mockPsx, sem_init).WillOnce(Return(0));
                EXPECT_CALL(mockPsx, sem_destroy).WillOnce(Return(-1));
                Semaphore sem(0);
                sem.reset();
            },
            "");
    }
    // Fail sem_init
    {
        EXPECT_DEATH(
            {
                int initReturn = 0;
                EXPECT_CALL(mockPsx, sem_init).WillRepeatedly([&](auto, auto, auto) { return initReturn; });
                EXPECT_CALL(mockPsx, sem_destroy).WillRepeatedly(Return(0));
                Semaphore sem(0);
                initReturn = -1;
                sem.reset();
            },
            "");
    }
    // All ok
    {
        Semaphore sem(0);
        EXPECT_CALL(mockPsx, sem_destroy).WillRepeatedly(Return(0));
        EXPECT_CALL(mockPsx, sem_init).WillRepeatedly(Return(0));
        sem.reset();
    }
}

} // namespace utils_ut
} // namespace test
