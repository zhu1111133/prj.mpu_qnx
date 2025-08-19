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
/// @defgroup FastSemaphore_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FastSemaphore_UT
///     :id: TS_UT_FastSemaphore
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_interface, test_equi_class, test_boundary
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
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods
///         of the class (e.g. in test cases wait and post).
///         - **boundary testing**: applicable. Different superior or inferior limits are tested (e.g. test case post).
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the class are asserted.
///
///     .. doxygengroup:: FastSemaphore_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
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

/**
 * @test Call reset.
 */
TEST_F(FastSemaphore_UT, reset)
{
    semaphore.count_ = 1;

    EXPECT_CALL(semaphore.semaphore_, reset).Times(1);
    semaphore.reset();
    EXPECT_EQ(semaphore.count_, 0);
}

} // namespace utils_ut
} // namespace test
