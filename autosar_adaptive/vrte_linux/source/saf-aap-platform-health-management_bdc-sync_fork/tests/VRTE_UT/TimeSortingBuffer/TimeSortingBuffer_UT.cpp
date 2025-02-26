//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      TimeSortingBuffer_UT.cpp
/// @brief     This unit test case is to verify the TimeSortingBuffer implementation.
//=============================================================================

#include <functional>
#include <queue>

#include "bosch/vrte/saf/common/TimeSortingBuffer.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace tests
{
namespace unittests
{
namespace timesortingbuffer_ut
{

using bosch::vrte::saf::common::TimeSortingBuffer;

using ::testing::Eq;
namespace
{
const int Epoch = 100;

//@brief Verify the next element with the expected result or fail incase of nullptr
void verifyNextElement(int* result_p, int expectedResult)
{
    if (result_p == nullptr)
    {
        FAIL() << "TimeSortingBuffer_UT: getNextElement returns nullptr\n";
    }
    else
    {
        ASSERT_THAT(*result_p, Eq(expectedResult));
    }
}
}  // namespace

TEST(TimeSortingBuffer_UT, ReturnsNullptrIfEmpty)
{
    TimeSortingBuffer<int> buffer(10);

    int* elem = buffer.getNextElement();

    ASSERT_THAT(elem, Eq(nullptr));
}

TEST(TimeSortingBuffer_UT, ReturnsNullptrIfNoMoreElements)
{
    TimeSortingBuffer<int> buffer(10);
    buffer.push(0, Epoch);
    (void)buffer.getNextElement();

    ASSERT_THAT(buffer.getNextElement(), Eq(nullptr));
}

TEST(TimeSortingBuffer_UT, RetriesOldestElement)
{
    TimeSortingBuffer<int> buffer(10);

    buffer.push(0, Epoch);
    buffer.push(1, Epoch + 1);
    buffer.push(2, Epoch + 2);

    verifyNextElement(buffer.getNextElement(), 0);
}

TEST(TimeSortingBuffer_UT, IsEmptyAfterClear)
{
    TimeSortingBuffer<int> buffer(10);
    buffer.push(0, Epoch);

    buffer.clear();

    int* elem = buffer.getNextElement();
    ASSERT_THAT(elem, Eq(nullptr));
}

TEST(TimeSortingBuffer_UT, IsEmptyAfterClearingAFullBuffer)
{
    TimeSortingBuffer<int> buffer(10);
    for (int i = 0; i < 10; i++)
    {
        buffer.push(i, Epoch + i);
    }

    buffer.clear();

    int* elem = buffer.getNextElement();
    ASSERT_THAT(elem, Eq(nullptr));
}

TEST(TimeSortingBuffer_UT, CanBeFilledAgainAfterClear)
{
    TimeSortingBuffer<int> buffer(10);
    buffer.push(0, Epoch);
    buffer.clear();

    buffer.push(1, Epoch + 1);

    verifyNextElement(buffer.getNextElement(), 1);
}

TEST(TimeSortingBuffer_UT, MaintainsOrder_WhenInsertingOlderElement)
{
    TimeSortingBuffer<int> buffer(10);

    buffer.push(1, Epoch);
    buffer.push(2, Epoch - 1);

    verifyNextElement(buffer.getNextElement(), 2);
    verifyNextElement(buffer.getNextElement(), 1);
}

TEST(TimeSortingBuffer_UT, MaintainsOrder_WhenInsertingYoungerElement)
{
    TimeSortingBuffer<int> buffer(10);

    buffer.push(1, Epoch);
    buffer.push(2, Epoch + 1);

    verifyNextElement(buffer.getNextElement(), 1);
    verifyNextElement(buffer.getNextElement(), 2);
}

TEST(TimeSortingBuffer_UT, CanInsertIntoTheMiddle)
{
    TimeSortingBuffer<int> buffer(10);

    buffer.push(1, Epoch - 1);
    buffer.push(2, Epoch + 1);
    buffer.push(3, Epoch);

    verifyNextElement(buffer.getNextElement(), 1);
    verifyNextElement(buffer.getNextElement(), 3);
    verifyNextElement(buffer.getNextElement(), 2);
}

TEST(TimeSortingBuffer_UT, CanInsertToTheFront)
{
    TimeSortingBuffer<int> buffer(10);

    buffer.push(1, Epoch);
    buffer.push(2, Epoch + 1);
    buffer.push(3, Epoch + 2);
    buffer.push(4, Epoch - 1);

    verifyNextElement(buffer.getNextElement(), 4);
    verifyNextElement(buffer.getNextElement(), 1);
    verifyNextElement(buffer.getNextElement(), 2);
    verifyNextElement(buffer.getNextElement(), 3);
}

TEST(TimeSortingBuffer_UT, CanInsertToTheBack)
{
    TimeSortingBuffer<int> buffer(10);

    buffer.push(1, Epoch);
    buffer.push(2, Epoch + 1);
    buffer.push(3, Epoch + 2);

    verifyNextElement(buffer.getNextElement(), 1);
    verifyNextElement(buffer.getNextElement(), 2);
    verifyNextElement(buffer.getNextElement(), 3);
}

TEST(TimeSortingBuffer_UT, CanPushSameTimestamps)
{
    TimeSortingBuffer<int> buffer(10);

    buffer.push(1, Epoch);
    buffer.push(2, Epoch);
    buffer.push(3, Epoch);

    verifyNextElement(buffer.getNextElement(), 1);
    verifyNextElement(buffer.getNextElement(), 2);
    verifyNextElement(buffer.getNextElement(), 3);
}

TEST(TimeSortingBuffer_UT, DoesNotPushBeyondBufferSize)
{
    TimeSortingBuffer<int> buffer(1);

    ASSERT_TRUE(buffer.push(1, Epoch));
    ASSERT_FALSE(buffer.push(2, Epoch));

    verifyNextElement(buffer.getNextElement(), 1);
    ASSERT_THAT(buffer.getNextElement(), Eq(nullptr));
}

TEST(TimeSortingBuffer_UT, CanInsertIntoTheMiddleOfList_WithMoreThanOneSuccessorElement)
{
    TimeSortingBuffer<int> buffer(20);

    ASSERT_TRUE(buffer.push(1, 5));
    ASSERT_TRUE(buffer.push(2, 11));
    ASSERT_TRUE(buffer.push(3, 19));
    ASSERT_TRUE(buffer.push(4, 20));
    ASSERT_TRUE(buffer.push(5, 10));
    ASSERT_TRUE(buffer.push(6, 11));

    ASSERT_THAT(*(buffer.getNextElement()), Eq(1));
    ASSERT_THAT(*(buffer.getNextElement()), Eq(5));
    ASSERT_THAT(*(buffer.getNextElement()), Eq(2));
    ASSERT_THAT(*(buffer.getNextElement()), Eq(6));
    ASSERT_THAT(*(buffer.getNextElement()), Eq(3));
    ASSERT_THAT(*(buffer.getNextElement()), Eq(4));
    ASSERT_THAT(buffer.getNextElement(), Eq(nullptr));
}

TEST(TimeSortingBuffer_UT, StressTest_WithPriorityQueueComparison)
{
    // Number of values to insert
    constexpr int size = 10000;

    struct Entry
    {
        unsigned int value;
        int time;
    };
    TimeSortingBuffer<Entry> buffer(size);
    auto compareAscending = [](const Entry& lhs, const Entry& rhs) { return lhs.time > rhs.time; };
    std::priority_queue<Entry, std::vector<Entry>, decltype(compareAscending)> pqueue(compareAscending);

    // Insert randomly generated values
    srand(static_cast<unsigned int>(time(NULL)));
    for (unsigned int i = 0; i < size; i++)
    {
        const int time = rand();
        buffer.push({i, time}, time);
        pqueue.push({i, time});
    }

    // Compare both data structures have sorted elements the same
    for (unsigned int i = 0; i < size; i++)
    {
        auto queueElem = pqueue.top();
        pqueue.pop();
        auto* bufferElem = buffer.getNextElement();
        ASSERT_EQ(bufferElem->time, queueElem.time);

        // cannot compare value, since the priority_qeue may arbitrarly sort values with same timestamp (at least under
        // QNX) ASSERT_EQ(bufferElem->value, queueElem.value);
    }
}

}  // namespace timesortingbuffer_ut
}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
