/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#include "DataContainer.hpp"
//#include "common.hpp"
#define private public
#include "pipc/pimp/Queue.hpp"
#undef private
#include "gtest/gtest.h"

// TestData is a struct with uint64_t[2] as payload
#define DATA_CONTAINER DataContainer<16>

#define ASSERT_OK(expr) ASSERT_EQ((expr), ReturnCode::kOk)

using namespace pipc;

namespace test
{
namespace pimp_ut
{
class Queue_UT : public testing::Test
{
public:
    using Queue = pimp::Queue<56, 16, e2e::E2EProtection::kInverse>;
    Queue queue;
};

/** @test Call to getOverflowFlag. */
TEST_F(Queue_UT, getOverflowFlag)
{
    // Check overflow==false
    EXPECT_FALSE(queue.overflowFlag_);
    EXPECT_FALSE(queue.getOverflowFlag());

    // Check overflow==true & reset
    queue.overflowFlag_ = true;
    EXPECT_TRUE(queue.getOverflowFlag());
    EXPECT_TRUE(queue.overflowFlag_);
    EXPECT_TRUE(queue.getOverflowFlag(true));
    EXPECT_FALSE(queue.overflowFlag_);
}

/**
 * @test Push a value with known type fails.
 */
TEST_F(Queue_UT, Push_Typed_Error_Tail)
{
    DATA_CONTAINER tx;

    tx.payload[0] = 42;
    tx.payload[1] = 0;

    // Set free count to 0
    auto head_and_free_cnt_ptr = reinterpret_cast<pipc::pimp::SeqAndCnt<e2e::E2EProtection::kInverse>*>(
        &queue.head_and_free_cnt_);
    head_and_free_cnt_ptr->storage_ &= 0xFFFF0000U;
    head_and_free_cnt_ptr->inverse_ = ~head_and_free_cnt_ptr->storage_;

    // Corrupt the tail
    auto tail_ptr = reinterpret_cast<pipc::pimp::SeqAndCnt<e2e::E2EProtection::kInverse>*>(&queue.tail_);
    tail_ptr->storage_++;

    // Pushing the value into the queue should fail
    EXPECT_EQ(queue.try_push(tx), ReturnCode::kQueueStateCorrupt);
}

/**
 * @test Push and pop a value with known type.
 */
TEST_F(Queue_UT, Push_Pop_Typed_OK)
{
    DATA_CONTAINER tx;
    DATA_CONTAINER rx;

    // Push the value into the queue
    tx.payload[0] = 42;
    tx.payload[1] = 0;
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);

    // Check if we can find it in memory
    auto ptr = reinterpret_cast<DATA_CONTAINER*>(&queue.slots_[0].storage);
    ASSERT_EQ(ptr->payload[0], 42);
    ASSERT_EQ(ptr->payload[1], 0);

    // Pop it again
    ASSERT_EQ(queue.try_pop(rx), ReturnCode::kOk);
    ASSERT_EQ(rx.payload[0], 42);
    ASSERT_EQ(rx.payload[1], 0);
}

/**
 * @test Push and pop 2 values with max. payload up to the max size.
 *
 * This test ensures that the slot storages don't overlap.
 */
TEST_F(Queue_UT, Push_Pop_Typed_Max_OK)
{
    DataContainer<56> rx;

    // Push the values into the queue
    for (size_t i = 0; i < 16; i++)
    {
        DataContainer<56> tx;
        for (size_t j = 0; j < 56 / 8; j++)
        {
            tx.payload[j] = j + i;
        }
        ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);
    }

    // Pop the values from the queue
    for (size_t i = 0; i < 16; i++)
    {
        DataContainer<56> rx;
        ASSERT_EQ(queue.try_pop(rx), ReturnCode::kOk);
        for (size_t j = 0; j < 56 / 8; j++)
        {
            ASSERT_EQ(rx.payload[j], j + i) << "Failure at i=" << i << ", j=" << j;
        }
    }
}

/**
 * @test Push and pop values until the queue overflows.
 */
TEST_F(Queue_UT, Push_Pop_Typed_Overflow)
{
    DataContainer<56> rx;

    // Push the values into the queue
    for (size_t i = 0; i < 16; i++)
    {
        DataContainer<56> tx;
        for (size_t j = 0; j < 56 / 8; j++)
        {
            tx.payload[j] = j + i;
        }
        ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);
    }

    // Check for overflow
    {
        DataContainer<56> tx;
        ASSERT_EQ(queue.try_push(tx), ReturnCode::kQueueFull);
    }

    // Popping once and then pushing again should work
    {
        DataContainer<56> rx;
        ASSERT_EQ(queue.try_pop(rx), ReturnCode::kOk);
        for (size_t j = 0; j < 56 / 8; j++)
        {
            ASSERT_EQ(rx.payload[j], j) << "Failure at j=" << j;
        }

        DataContainer<56> tx;
        ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);
    }
}

/**
 * @test Push and pop a value with known type.
 */
TEST_F(Queue_UT, Push_Pop_Typed_Error_Head)
{
    DATA_CONTAINER tx;
    DATA_CONTAINER rx;

    // Push a value 3 times
    tx.payload[0] = 42;
    tx.payload[1] = 0;
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);

    // Corrupt the head
    auto ptr = reinterpret_cast<uint64_t*>(&queue.head_and_free_cnt_);
    *ptr     = 0;

    // Pushing should fail from now and the head stays untouched
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kQueueStateCorrupt);
    ASSERT_EQ(*ptr, 0);

    // Popping should succeed for the slots written before
    ASSERT_OK(queue.try_pop(rx));
    ASSERT_OK(queue.try_pop(rx));
    ASSERT_OK(queue.try_pop(rx));
    ASSERT_EQ(queue.try_pop(rx), ReturnCode::kQueueEmpty);
}

/**
 * @test Push and pop a value with known type.
 */
TEST_F(Queue_UT, Push_Pop_Typed_Error_Tail)
{
    DATA_CONTAINER tx;
    DATA_CONTAINER rx;

    // Push a value
    tx.payload[0] = 42;
    tx.payload[1] = 0;
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);

    // Corrupt the tail
    auto ptr = reinterpret_cast<uint64_t*>(&queue.tail_);
    *ptr     = 0;

    // Popping should fail from now and the tail stays untouched
    ASSERT_EQ(queue.try_pop(rx), ReturnCode::kQueueStateCorrupt);
    ASSERT_EQ(*ptr, 0);

    // Pushing still succeeds
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);
}

/**
 * @test Push and pop a value with known type.
 */
TEST_F(Queue_UT, Push_Pop_Typed_Error_SeqCnt)
{
    DATA_CONTAINER tx;
    DATA_CONTAINER rx;

    // Push a value 3 times
    tx.payload[0] = 42;
    tx.payload[1] = 0;
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);

    // Corrupt the sequence cnt of the second value
    auto ptr = reinterpret_cast<uint64_t*>(&queue.slots_[1].seq);
    *ptr     = 0;

    // Popping should fail from the second value and the tail stays untouched
    auto ptr2 = reinterpret_cast<uint64_t*>(&queue.tail_);
    ASSERT_OK(queue.try_pop(rx));
    auto oldTail = *ptr2;
    ASSERT_EQ(queue.try_pop(rx), ReturnCode::kQueueStateCorrupt);
    ASSERT_EQ(*ptr2, oldTail);
}

/**
 * @test Push a value with known type and pop it as unknown value.
 */
TEST_F(Queue_UT, Push_Pop_Untyped_OK)
{
    DATA_CONTAINER tx;

    // Push the value into the queue
    tx.payload[0] = 42;
    tx.payload[1] = 0;
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);

    // Check if we can find it in memory
    auto ptr = reinterpret_cast<DATA_CONTAINER*>(&queue.slots_[0].storage);
    ASSERT_EQ(ptr->payload[0], 42);
    ASSERT_EQ(ptr->payload[1], 0);

    // Check if we can find the size count of the payload
    auto ptr2 = reinterpret_cast<uint16_t*>(&queue.slots_[0].payloadCnt);
    ASSERT_EQ(*ptr2, sizeof(DATA_CONTAINER) / 8U);

    // Pop it as unknown value
    Queue::SlotStorage buffer;
    ASSERT_OK(queue.try_pop(buffer));
    // Cast back to DATA_CONTAINER and check if it's valid
    auto& rx = *reinterpret_cast<DATA_CONTAINER*>(&buffer);
    ASSERT_EQ(rx.payload[0], 42);
    ASSERT_EQ(rx.payload[1], 0);
}

/**
 * @test Push a value with payload smaller 8 Byte with known type and pop it as unknown value.
 */
TEST_F(Queue_UT, Push_Pop_Untyped_SmallPayload_OK)
{
    struct MyData
    {
        alignas(8) uint8_t payload[2];
    };
    MyData tx;

    // Push the value into the queue
    tx.payload[0] = 42;
    tx.payload[1] = 0;
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);

    // Check if we can find it and its inverse in memory
    // TODO: We need to account for endianness to test this properly
    // auto ptr = reinterpret_cast<uint64_t*>(&queue.slots_[0].storage);
    // ASSERT_EQ(ptr[3], 42);
    // ASSERT_EQ(ptr[4], 0);
    // ptr += (sizeof(DATA_CONTAINER) / 8);
    // ASSERT_EQ(ptr[0], ~42);
    // ASSERT_EQ(ptr[1], ~0);

    // Check if we can find the size count of the payload
    auto ptr2 = reinterpret_cast<uint16_t*>(&queue.slots_[0].payloadCnt);
    ASSERT_EQ(*ptr2, 1U);

    // Pop it as unknown value
    Queue::SlotStorage buffer;
    ASSERT_OK(queue.try_pop(buffer));
    // Cast back to DATA_CONTAINER and check if it's valid
    auto& rx = *reinterpret_cast<MyData*>(&buffer);
    ASSERT_EQ(rx.payload[0], 42);
    ASSERT_EQ(rx.payload[1], 0);
}

/**
 * @test Push a value with known type and pop it as unknown value.
 */
TEST_F(Queue_UT, Push_Pop_Untyped_Error_PayloadCnt)
{
    DATA_CONTAINER tx;

    // Push the value into the queue
    tx.payload[0] = 42;
    tx.payload[1] = 0;
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);

    // Corrupt the size value with an OOB value
    auto ptr2 = reinterpret_cast<uint16_t*>(&queue.slots_[0].payloadCnt);
    *ptr2     = 12345;

    // Popping should fail with payload corruption
    Queue::SlotStorage buffer;
    ASSERT_EQ(queue.try_pop(buffer), ReturnCode::kQueuePayloadCorrupt);

    // Pushing and popping again should work
    ASSERT_OK(queue.try_push(tx));
    ASSERT_OK(queue.try_pop(buffer));
}

/**
 * @test Push a value with known type then perform a pop without getting the value.
 */
TEST_F(Queue_UT, Pop_Without_Getting_Value_Fail)
{
    DATA_CONTAINER tx;

    // Push the value into the queue
    tx.payload[0] = 42;
    tx.payload[1] = 0;
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);

    // Corrupt the tail
    auto ptr = reinterpret_cast<uint64_t*>(&queue.tail_);
    *ptr     = 0;

    // Popping should fail from now and the tail stays untouched
    ASSERT_EQ(queue.try_pop(), ReturnCode::kQueueStateCorrupt);
    ASSERT_EQ(*ptr, 0);

    // Pushing still succeeds
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);
}

/**
 * @test Check the peek function.
 */
TEST_F(Queue_UT, Check_peek_function)
{
    DATA_CONTAINER tx;
    DATA_CONTAINER* rx;

    // Empty queue
    ASSERT_EQ(queue.try_peek(rx), ReturnCode::kQueueEmpty);

    // Queue not empty
    tx.payload[0] = 42;
    tx.payload[1] = 0;
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);
    ASSERT_EQ(queue.try_peek(rx), ReturnCode::kOk);

    // Corrupt the tail
    auto ptr = reinterpret_cast<uint64_t*>(&queue.tail_);
    *ptr     = 0;
    ASSERT_EQ(queue.try_peek(rx), ReturnCode::kQueueStateCorrupt);
    ASSERT_EQ(*ptr, 0);
}

} // namespace pimp_ut
} // namespace test
