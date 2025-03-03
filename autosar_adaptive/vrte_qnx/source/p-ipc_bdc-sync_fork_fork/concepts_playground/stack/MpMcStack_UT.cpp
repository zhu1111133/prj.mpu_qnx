#define private public
#include "pipc/stack/MpMcStack.hpp"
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
class T_MpMcStack_UT : public ::testing::Test
{
public:
    T_MpMcStack_UT()
    {
    }
};

/**
 * @test Some basic function tests.
 */
TEST_F(T_MpMcStack_UT, BasicTest)
{
    MpMcStack<uint32_t, 4> stack;
    ASSERT_EQ(stack.try_push(1), ReturnCode::kOk);
    ASSERT_EQ(stack.try_push(2), ReturnCode::kOk);
    ASSERT_EQ(stack.try_push(3), ReturnCode::kOk);

    uint32_t rx;
    ASSERT_EQ(stack.try_pop(rx), ReturnCode::kOk);
    ASSERT_EQ(rx, 3);
    ASSERT_EQ(stack.try_pop(rx), ReturnCode::kOk);
    ASSERT_EQ(rx, 2);
    ASSERT_EQ(stack.try_pop(rx), ReturnCode::kOk);
    ASSERT_EQ(rx, 1);
    ASSERT_EQ(stack.try_pop(rx), ReturnCode::kQueueEmpty);

    ASSERT_EQ(stack.try_push(4), ReturnCode::kOk);
    ASSERT_EQ(stack.try_push(5), ReturnCode::kOk);

    ASSERT_EQ(stack.try_pop(rx), ReturnCode::kOk);
    ASSERT_EQ(rx, 5);
    ASSERT_EQ(stack.try_pop(rx), ReturnCode::kOk);
    ASSERT_EQ(rx, 4);
    ASSERT_EQ(stack.try_pop(rx), ReturnCode::kQueueEmpty);

    ASSERT_EQ(stack.try_push(1), ReturnCode::kOk);
    ASSERT_EQ(stack.try_push(2), ReturnCode::kOk);
    ASSERT_EQ(stack.try_push(3), ReturnCode::kOk);
    ASSERT_EQ(stack.try_push(4), ReturnCode::kOk);
    ASSERT_EQ(stack.try_push(5), ReturnCode::kQueueFull);

    ASSERT_EQ(stack.try_pop(rx), ReturnCode::kOk);
    ASSERT_EQ(rx, 4);
    ASSERT_EQ(stack.try_pop(rx), ReturnCode::kOk);
    ASSERT_EQ(rx, 3);
    ASSERT_EQ(stack.try_pop(rx), ReturnCode::kOk);
    ASSERT_EQ(rx, 2);
    ASSERT_EQ(stack.try_pop(rx), ReturnCode::kOk);
    ASSERT_EQ(rx, 1);
    ASSERT_EQ(stack.try_pop(rx), ReturnCode::kQueueEmpty);
}
