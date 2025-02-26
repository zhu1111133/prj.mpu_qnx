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

#define ATOMIC_MOCK_LOAD_WITHOUT_TIMING_COUNT
#include "stubs/Stub_atomic.hpp"
#undef ATOMIC_MOCK_LOAD_WITHOUT_TIMING_COUNT

#include "DataContainer.hpp"
// #include "common.hpp"
#define private public
#define atomic Stub_atomic
#include "pipc/pimp/Queue.hpp"
#undef private
#undef atomic
#include "gtest/gtest.h"

// TestData is a struct with uint64_t[2] as payload
#define DATA_CONTAINER DataContainer<16>

#define ASSERT_OK(expr) ASSERT_EQ((expr), ReturnCode::kOk)

using namespace pipc;

namespace test
{
namespace pimp_ut
{
/// @defgroup Queue_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Queue_UT
///     :id: TS_UT_Queue
///     :status: accepted
///     :tests: SWS_PIPC_01000, SC_PIPC_PIMP
///     :tags: test_equi_class, test_boundary, test_req_based, test_interface
///
///     - bool pipc::pimp::Queue::getOverflowFlag(bool reset = false)
///         - equivalence classes testing: applicable, default value and passed value are used
///         - boundary testing: applicable, different scenarios, check default flag, check flag after manual modification, check flag after using reset = true
///         - requirement based testing: applicable, requirement present, extensive testing in COM
///         - interface testing: applicable, *getOverflowFlag* is a public function of Queue class and it is tested
///
///     - ReturnCode pipc::pimp::Queue::try_push(const T& v) noexcept
///         - equivalence classes testing: applicable, known and unknown values used
///         - boundary testing: applicable, different scenarios, pushing when queue is empty, queue state is corrupted, queue is full
///         - requirement based testing: applicable, requirement present, extensive testing in COM
///         - interface testing: applicable, *try_push(const T& v)* is a public function of Queue class and it is tested
///
///     - ReturnCode pipc::pimp::Queue::try_pop(T& v) noexcept
///         - equivalence classes testing: applicable, known and unkown values used
///         - boundary testing: applicable, different scenarios, popping when queue is empty, queue state is corrupted, queue is full
///         - requirement based testing: applicable, requirement present, extensive testing in COM
///         - interface testing: applicable, *try_pop(T& v)* is a public function of Queue class and it is tested
///
///     - ReturnCode pipc::pimp::Queue::try_pop()
///         - equivalence classes testing: not applicable, no parameter used
///         - boundary testing: applicable, popping when queue is empty, queue state is corrupted, queue is full, queue is half full
///         - requirement based testing: applicable, requirement present, extensive testing in COM
///         - interface testing: applicable, *try_pop* is a public function of Queue class and it is tested
///
///     - ReturnCode pipc::pimp::Queue::try_peek(T\*& v) noexcept
///         - equivalence classes testing: not applicable, only known element types used
///         - boundary testing: applicable, peeking when queue is empty, queue contains elements, queue state is corrupted
///         - requirement based testing: applicable, requirement present, extensive testing in COM  
///         - interface testing: applicable, *try_peek(T\*& v)* is a public function of Queue class and it is tested
///
///     - bool pipc::pimp::Queue::isHalfFull() const
///         - equivalence classes testing: not applicable, no parameter used
///         - boundary testing: applicable, calling isHalfFull when queue is empty, queue is almost half full, queue tail > queue head
///         - requirement based testing: applicable, requirement present, extensive testing in COM
///         - interface testing: applicable, *isHalfFull()* is a public function of Queue class and it is tested
///
///     .. doxygengroup:: Queue_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Queue_UT : public testing::Test
{
public:
    using Queue = pimp::Queue<56, 16, e2e::E2EProtection::kInverse>;
    Queue queue;
};

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to getOverflowFlag.**
///
/// **Test Steps**
///     #. By default, the overflowFlag is false
///     #. Call getOverflowFlag() with no argument, expect that the flag value is false
///     #. Set overflowFlag to true
///     #. Call getOverflowFlag() with no argument, expect that the flag value is true
///     #. Call getOverflowFlag(true), which resets the flag to the default value, expect that the flag value is false  
///
/// **Expected Result**
///     #. Value of the flag is as expected, no error occurs in the calling of getOverflowFlag()
///
/// @endverbatim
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

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Push a value with known type fails.**
///
/// **Test Steps**
///     #. Declare and initialize DATA_CONTAINER *tx* variable and set values of the payload to 42 and 0
///     #. Set free count to 0 for the SeqAndCnt class (counter of the free storage)
///     #. Corrupt the tail of the SeqAndCnt
///     #. Try to push the *tx* variable
///
/// **Expected Result:**
///     #. Expect the pushing fails and the returnCode is kQueueStateCorrupt
///
/// @endverbatim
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

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Push and pop a value with known type.**
///
/// **Test Steps**
///     #. Declare DATA_CONTAINER *rx* and *tx* variables
///     #. Initialize *tx* payload to be 42 and 0
///     #. Try to push *tx* into the queue
///     #. Check that the value was pushed correctly by finding it in the memory
///     #. Try to pop the value and save it in *rx* variable
///
/// **Expected Result:**
///     #. Push was successful
///     #. The value can be found in memory
///     #. Check that the value was popped correctly
///     #. Variable payload values are the expected ones 42 and 0
///
/// @endverbatim
TEST_F(Queue_UT, Push_Pop_Typed_OK)
{
    DATA_CONTAINER tx;
    DATA_CONTAINER rx;

    // Push the value into the queue
    tx.payload[0] = 42;
    tx.payload[1] = 0;
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);

    // Check if we can find it in memory
    auto ptr = reinterpret_cast<DATA_CONTAINER*>(&queue.slots_[0].storage_);
    ASSERT_EQ(ptr->payload[0], 42);
    ASSERT_EQ(ptr->payload[1], 0);

    // Pop it again
    ASSERT_EQ(queue.try_pop(rx), ReturnCode::kOk);
    ASSERT_EQ(rx.payload[0], 42);
    ASSERT_EQ(rx.payload[1], 0);
}

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Push and pop 2 values with payload up to the max size.**
///
/// **Test Steps**
///     #. Declare DATA_CONTAINER *rx* variable
///     #. Declare and initialize DATA_CONTAINER *tx* with maximum payload capacity and maximum queue capacity
///     #. Push the values into the queue
///     #. Pop the values from the queue
///
/// **Expected Result:**
///     #. The pushing was successful and values are stored in the queue
///     #. Popping was successful and the values are the expected ones that were stored previously in the queue
///
/// @endverbatim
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

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Push a value.**
///
/// **Test Steps**
///     #. Set testCompareExchangeWeak to "false", to ensure that the method "compare_exchange_weak" returns false.
///     #. Declare and initialize DATA_CONTAINER *tx* with a small capacity
///     #. Push the values into the queue
///
/// **Expected Result:**
///     #. The pushing was successful and values are stored in the queue
///     #. The expected loop-count in try_emplace is two
///
/// @endverbatim
TEST_F(Queue_UT, Push_Check_If_Head_And_Free_Count_Different_Is_Realize)
{
    DataContainer<8> tx;
    for (size_t i = 0; i < 8; i++)
    {
        tx.payload[i] = i;
    }
    queue.head_and_free_cnt_.testCompareExchangeWeak = false;
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);
    ASSERT_EQ(queue.head_and_free_cnt_.testCompareExchangeWeakCounter, 2);
}

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Push and pop values until the queue overflows.**
///
/// **Test Steps**
///     #. Declare DATA_CONTAINER *rx* variable
///     #. Declare and initialize DATA_CONTAINER *tx* with maximum payload capacity and maximum queue capacity
///     #. Push the values into the queue
///     #. Try to push one more value when the queue is at its maximum capacity
///     #. Pop the values from the queue
///     #. Push the values back in the queue
///
/// **Expected Result:**
///     #. The pushing of first values was successful and values are stored in the queue
///     #. The pushing of the last value was not successful and the returnCode is kQueueFull
///     #. Popping was successful and the values are the expected ones that were stored previously in the queue
///     #. Pushing of the values back into the queue was successful
///
/// @endverbatim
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

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Push and pop a value with known type, corrupt the head.**
///
/// **Test Steps**
///     #. Declare DATA_CONTAINER *rx* variable
///     #. Declare and initialize DATA_CONTAINER *tx* with payload values 42 and 0
///     #. Try to push *tx* into the queue three times
///     #. Corrupt the head of the queue
///     #. Try to push *tx* one more time
///     #. Pop the values stored in the queue
///
/// **Expected Result:**
///     #. Pushing the first three times was successful
///     #. After corruption of the queue head, the push of *tx* was not successful and the returnCode is kQueueStateCorrupt
///     #. Popping of the stored values was successful
///     #. Queue is empty after the popping
///
/// @endverbatim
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

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Push and pop a value with known type, corrupt the tail.**
///
/// **Test Steps**
///     #. Declare DATA_CONTAINER *rx* variable
///     #. Declare and initialize DATA_CONTAINER *tx* with payload values 42 and 0
///     #. Try to push *tx* into the queue
///     #. Corrupt the tail of the queue
///     #. Try to pop the value from the queue
///     #. Try to push *tx* back into the queue
///
/// **Expected Result:**
///     #. Pushing of *tx* was successful
///     #. Popping of the first value stored in the queue was not successful and the returnCode is kQueueStateCorrupt
///     #. Pushing after the corruption of the tail was successful
///
/// @endverbatim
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

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Push and pop a value with known type, corrupt the tail-1 value**
///
/// **Test Steps**
///     #. Declare DATA_CONTAINER *rx* variable
///     #. Declare and initialize DATA_CONTAINER *tx* with payload values 42 and 0
///     #. Try to push *tx* three into the queue three times
///     #. Corrupt the tail-1 of the queue
///     #. Try to pop one value (original queue tail)
///     #. Try to pop one value (original queue tail-1)
///
/// **Expected Result:**
///     #. Pushing the first three times was successful
///     #. After corruption of the tail-1, the first pop is successful and the returnCode is kOk
///     #. Popping of the new tail is not successful (original queue tail-1), and the returnCode is kQueueStateCorrupt
///
/// @endverbatim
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
    auto ptr = reinterpret_cast<uint64_t*>(&queue.slots_[1].seq_);
    *ptr     = 0;

    // Popping should fail from the second value and the tail stays untouched
    auto ptr2 = reinterpret_cast<uint64_t*>(&queue.tail_);
    ASSERT_OK(queue.try_pop(rx));
    auto oldTail = *ptr2;
    ASSERT_EQ(queue.try_pop(rx), ReturnCode::kQueueStateCorrupt);
    ASSERT_EQ(*ptr2, oldTail);
}

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Push a value with known type and pop it as unknown value.**
///
/// **Test Steps**
///     #. Declare and initialize DATA_CONTAINER *tx* variable with payload values 42 and 0
///     #. Try to push *tx* into the queue
///     #. Check if the value can be found in the queue and the payload values are 42 and 0
///     #. Try to pop the first value stored in the queue as unknown type (Queue::SlotStorage)
///     #. Reinterpret the popped value from Queue::SlotStorage to DATA_CONTAINER
///     #. Check the the payload values are the expected ones (42 and 0)
///
/// **Expected Result:**
///     #. Pushing was successful and the value is stored correctly in the queue
///     #. Popping as unkown type was successful and the payload values are the expected ones (42 and 0)
///
/// @endverbatim
TEST_F(Queue_UT, Push_Pop_Untyped_OK)
{
    DATA_CONTAINER tx;

    // Push the value into the queue
    tx.payload[0] = 42;
    tx.payload[1] = 0;
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);

    // Check if we can find it in memory
    auto ptr = reinterpret_cast<DATA_CONTAINER*>(&queue.slots_[0].storage_);
    ASSERT_EQ(ptr->payload[0], 42);
    ASSERT_EQ(ptr->payload[1], 0);

    // Check if we can find the size count of the payload
    auto ptr2 = reinterpret_cast<uint16_t*>(&queue.slots_[0].payloadCnt_);
    ASSERT_EQ(*ptr2, sizeof(DATA_CONTAINER) / 8U);

    // Pop it as unknown value
    Queue::SlotStorage buffer;
    ASSERT_OK(queue.try_pop(buffer));
    // Cast back to DATA_CONTAINER and check if it's valid
    auto& rx = *reinterpret_cast<DATA_CONTAINER*>(&buffer);
    ASSERT_EQ(rx.payload[0], 42);
    ASSERT_EQ(rx.payload[1], 0);
}

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Push a value with payload smaller 8 Byte with known type and pop it as unknown value.**
///
/// **IMPORTANT\: additional check needed for endianess**
///
/// **Test Steps**
///     #. Declare and initialize MyData *tx* variable with payload values 42 and 0
///     #. Try to push *tx* into the queue
///     #. Try to pop the first value stored in the queue as unknown type (Queue::SlotStorage)
///     #. Reinterpret the popped value from Queue::SlotStorage to MyData
///     #. Check the the payload values are the expected ones (42 and 0)
///
/// **Expected Result:**
///     #. Pushing was successful and the value is stored correctly in the queue
///     #. Popping as unkown type was successful and the payload values are the expected ones (42 and 0)
///
/// @endverbatim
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
    // auto ptr = reinterpret_cast<uint64_t*>(&queue.slots_[0].storage_);
    // ASSERT_EQ(ptr[3], 42);
    // ASSERT_EQ(ptr[4], 0);
    // ptr += (sizeof(DATA_CONTAINER) / 8);
    // ASSERT_EQ(ptr[0], ~42);
    // ASSERT_EQ(ptr[1], ~0);

    // Check if we can find the size count of the payload
    auto ptr2 = reinterpret_cast<uint16_t*>(&queue.slots_[0].payloadCnt_);
    ASSERT_EQ(*ptr2, 1U);

    // Pop it as unknown value
    Queue::SlotStorage buffer;
    ASSERT_OK(queue.try_pop(buffer));
    // Cast back to DATA_CONTAINER and check if it's valid
    auto& rx = *reinterpret_cast<MyData*>(&buffer);
    ASSERT_EQ(rx.payload[0], 42);
    ASSERT_EQ(rx.payload[1], 0);
}

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Push a value with known type and pop it as unknown value, corrupt payload 8-byte chunks counter.**
///
/// **Test Steps**
///     #. Declare and initialize DATA_CONTAINER *tx* variable with payload values of 42 and 0
///     #. Try to push *tx* into the queue
///     #. Modify the payload 8-byte chunks counter with a value that is out of bounds (12345)
///     #. Try to pop the first value stored in the queue as Queue::SlotStorage
///     #. Try to push *tx* again into the queue
///     #. Try to pop the first value stored in the queue as Queue::SlotStorage
///
/// **Expected Result:**
///     #. First push of *tx* into the queue was successful
///     #. After the corruption of the payload 8-byte chunks counter, the pop should fail and the returnCode is kQueuePayloadCorrupt
///     #. Pushing *tx* back into the queue was successful
///     #. Popping the first value stored in the queue without corrupting the payload should be successful and the returnCode is kOk
///
/// @endverbatim
TEST_F(Queue_UT, Push_Pop_Untyped_Error_PayloadCnt)
{
    DATA_CONTAINER tx;

    // Push the value into the queue
    tx.payload[0] = 42;
    tx.payload[1] = 0;
    ASSERT_EQ(queue.try_push(tx), ReturnCode::kOk);

    // Corrupt the size value with an OOB value
    auto ptr2 = reinterpret_cast<uint16_t*>(&queue.slots_[0].payloadCnt_);
    *ptr2     = 12345;

    // Popping should fail with payload corruption
    Queue::SlotStorage buffer;
    ASSERT_EQ(queue.try_pop(buffer), ReturnCode::kQueuePayloadCorrupt);

    // Pushing and popping again should work
    ASSERT_OK(queue.try_push(tx));
    ASSERT_OK(queue.try_pop(buffer));
}

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Push a value with known type then perform a pop without getting the value.**
///
/// **Test Steps**
///     #. Declare and initialize DATA_CONTAINER *tx* variable with payload values of 42 and 0
///     #. Try to push *tx* into the queue
///     #. Corrupt the tail of the queue
///     #. Try to pop the first value in the queue without getting (saving) the value
///     #. Try to push *tx* back into the queue
///
/// **Expected Result:**
///     #. Pushing of *tx* was successful
///     #. Popping of the first value without getting the value saved in the queue was not successful after corrupting the tail of the queue
///     #. Pushing in the queue still succeeds after the popping
///
/// @endverbatim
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

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the peek function.**
///
/// **Test Steps**
///     #. Declare DATA_CONTAINER *rx* and *tx* variables
///     #. Try to peek into the queue while the queue is empty
///     #. Initialize *tx* payload with values of 42 and 0
///     #. Try to push *tx* into the queue
///     #. Try to peek the first value in the queue while the queue is not empty
///     #. Corrupt the tail of the queue
///     #. Try to peek the first value in the queue while the value is corrupted
///
/// **Expected Result:**
///     #. Pushing values into the queue was successful
///     #. Peeking in the queue while the queue is empty returns kQueueEmpty
///     #. Peeking in the queue while the queue is not empty returns kOk
///     #. Peeking in the queue while the first value is corrupted return kQueueStateCorrupt
///
/// @endverbatim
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

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the isHalfFull function.**
///
/// **Test Steps**
///     #. Declare and initialize DATA_CONTAINER *tx* variable with empty payload value
///     #. Try to push *tx* into the queue 8 times
///     #. Call isHalfFull(), expect the response to be false
///     #. Try to push *tx* one more time into the queue
///     #. Call isHalfFull(), expect the response to be true (9 values stored so far)
///     #. Try to pop first value stored in the queue
///     #. Call isHalfFull(), expect the response to be false (8 values stored)
///     #. Try to pop 7 values from the queue
///     #. Try to push 9 values in the queue so that tail \> head
///     #. Call isHalfFull(), expect the response to be true ()
///
/// **Expected Result:**
///     #. Behaviour of isHalfFull() is as expected, described in test steps above
///
/// @endverbatim
TEST_F(Queue_UT, Check_isHalfFull)
{
    DATA_CONTAINER tx;

    EXPECT_FALSE(queue.isHalfFull());
    for (size_t i = 0; i < 16 / 2; i++)
    {
        queue.try_push(tx);
    }
    // isHalfFull should still return false
    EXPECT_FALSE(queue.isHalfFull());

    // push one more element; isHalfFull should now return true
    queue.try_push(tx);
    EXPECT_TRUE(queue.isHalfFull());

    // pop one element; isHalfFull should now return false
    queue.try_pop();
    EXPECT_FALSE(queue.isHalfFull());

    // pop 7 elements and push 9 elements, so that tail > head
    for (size_t i = 0; i < 7; i++)
    {
        queue.try_pop();
    }
    for (size_t i = 0; i < 9; i++)
    {
        queue.try_push(tx);
    }
    EXPECT_TRUE(queue.isHalfFull());
}

/// @addtogroup Queue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the copy_ function.**
///
/// **Test Steps**
///     #. Call the function to copy elements from src to dst and call std::equal to check the result.
///
/// **Expected Result:**
///     #. The dst and src are identical and the call of copy\_ was successful
///
/// @endverbatim
TEST_F(Queue_UT, Check_copy_)
{
    const size_t tmpPayloadCnt = 8;
    uint64_t src[tmpPayloadCnt]{0UL, 1UL, 2UL, 3UL, 4UL, 5UL, 6UL, 7UL};
    uint64_t dst[tmpPayloadCnt]{};
    pimp::internal::Slot<tmpPayloadCnt, pipc::e2e::E2EProtection::kInverse>::copy_(src, dst, tmpPayloadCnt);
    EXPECT_TRUE(std::equal(src, std::end(src), dst));
}

} // namespace pimp_ut
} // namespace test
