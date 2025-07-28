/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/utils/Semaphore.hpp"

// Unit Under Test
#define private public
#include "pipc/utils/FastSemaphore.hpp"
#undef private

// Other includes
#include "pipc/utils/Optional.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace testing;
using namespace pipc;
using namespace utils;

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
class FastSemaphore_UT : public ::testing::Test
{
public:
    FastSemaphore_UT()
    {
    }

    /** @brief the mocked Semaphore calls. */
    utils::mock::Mock_Semaphore mockSemaphore;

    /** @brief Unit Under Test. */
    FastSemaphore semaphore{0, false};
};

/**
 * @test Calls to wait.
 */
TEST_F(FastSemaphore_UT, wait)
{
    // semaphore wait because count_ equal zero.
    EXPECT_CALL(semaphore.semaphore_, wait).Times(1);
    EXPECT_NO_FATAL_FAILURE(semaphore.wait());

    // semaphore is not contested because count_ larger than zero.
    EXPECT_CALL(semaphore.semaphore_, wait).Times(0);
    semaphore.count_ = 1;
    EXPECT_NO_FATAL_FAILURE(semaphore.wait());

    // semaphore wait because count_ equal zero.
    EXPECT_CALL(semaphore.semaphore_, wait).Times(0);
    semaphore.count_ = 2;
    EXPECT_NO_FATAL_FAILURE(semaphore.wait());
}

/**
 * @test Calls to post.
 */
TEST_F(FastSemaphore_UT, post)
{
    // dont semaphore post because no contested wait.
    EXPECT_CALL(semaphore.semaphore_, post).Times(0);
    semaphore.count_ = 0;
    EXPECT_NO_FATAL_FAILURE(semaphore.post());

    // semaphore is contested because count_ lower zero.
    EXPECT_CALL(semaphore.semaphore_, post).Times(1);
    semaphore.count_ = -1;
    EXPECT_NO_FATAL_FAILURE(semaphore.post());
}

} // namespace utils_ut
} // namespace test
