#define private public
#include "pipc/queue/MpScQueue.hpp"
#undef private
#include "DataContainer.hpp"

#include <gtest/gtest.h>
#include <iostream>

using TEST_DATA = DataContainer<8U, false>;

using namespace ::testing;
using namespace pipc;

#define ASSERT_OK(expr) ASSERT_EQ((expr), ReturnCode::kOk)

/**
 * @brief Basic function test.
 */
class MpScQueue_UT : public ::testing::Test
{
public:
    MpScQueue_UT()
    {
    }

    /** @brief Unit under Test. */
    MpScQueue<TEST_DATA, 2> queue;
};

/**
 * @test Some basic function tests.
 */
TEST_F(MpScQueue_UT, BasicTest)
{
    TEST_DATA tmp{42};

    ASSERT_OK(queue.try_push(tmp));
    ASSERT_OK(queue.try_push(tmp));
    ASSERT_EQ(queue.try_push(tmp), ReturnCode::kQueueFull);

    TEST_DATA tmp2;
    ASSERT_OK(queue.try_pop(tmp2));
    ASSERT_EQ(tmp2.payload[0], 42);
    ASSERT_OK(queue.try_pop(tmp2));
    ASSERT_EQ(tmp2.payload[0], 42);
    ASSERT_EQ(queue.try_pop(tmp2), ReturnCode::kQueueEmpty);
}
