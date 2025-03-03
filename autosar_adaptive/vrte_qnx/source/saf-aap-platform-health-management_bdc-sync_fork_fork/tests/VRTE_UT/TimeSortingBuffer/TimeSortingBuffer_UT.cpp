//=======================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------------
/// @copyright (c) 2022 - 2024, by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=======================================================================================
//
/// @file      TimeSortingBuffer_UT.cpp
/// @brief     This unit test case is to verify the TimeSortingBuffer implementation.
//=======================================================================================

#include <functional>
#include <limits>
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

// clang-format off
/// @brief Unit Test of TimeSortingBuffer class
///
/// @page TimeSortingBufferUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: TimeSortingBuffer_UT
///     :id: TS_CT_TS_UT_COMMON-TimeSortingBuffer
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_COMMON
///     :tags:
///         test_equi_class,
///         test_boundary,
///         no_test_req_based,
///         test_interface,
///         test_fault_inj
///
///     **Test Scope**
///
///        Verify the behaviour of the TimeSortingBuffer interface.
///
///     **Test Design**
///
///        Google test for TimeSortingBuffer class.
///
///     **Test Method Rationales**
///
///        +---------------------------------+------------------+-----------------------------------+----------------------------------------------------------------------------------------------+
///        | Method                          | Test Method      | Details                           | Test case reference                                                                          |
///        +=================================+==================+===================================+==============================================================================================+
///        | TimeSortingBuffer(buffer_size)  | Boundary,        | | - min: 1                        | | `ConstructWithDifferentBufferSizes`_                                                       |
///        |                                 | Fault Injection, | | - mid: 100                      | | `ConstructWithDifferentBufferSizes`_                                                       |
///        |                                 | Interface,       | | - max: UINT16_MAX               | | `ConstructWithDifferentBufferSizes`_                                                       |
///        |                                 | Equivalence      | | - Error: Pass through exception | | `TimeSortedBufferVerifyExceptionPassThrough`_                                              |
///        +---------------------------------+------------------+-----------------------------------+----------------------------------------------------------------------------------------------+
///        | TimeSortingBuffer(&&)           | Interface,       | | - move empty buffer             | | `MoveConstructAndAssignWithEmptyBuffer`_                                                   |
///        |                                 | Boundary,        | | - move buffer with elements     | | `MoveConstructWithDifferentBufferSizes`_                                                   |
///        |                                 | Equivalence      | |   - min: 1                      | | `MoveConstructWithDifferentBufferSizes`_                                                   |
///        |                                 |                  | |   - mid: 100                    | | `MoveConstructWithDifferentBufferSizes`_                                                   |
///        |                                 |                  | |   - max: UINT16_MAX             | | `MoveConstructWithDifferentBufferSizes`_                                                   |
///        +---------------------------------+------------------+-----------------------------------+----------------------------------------------------------------------------------------------+
///        | TimeSortingBuffer=(&&)          | Interface,       | | - move empty buffer             | | `MoveConstructAndAssignWithEmptyBuffer`_                                                   |
///        |                                 | Boundary,        | | - move buffer with elements     | | `MoveAssignWithDifferentBufferSizes`_                                                      |
///        |                                 | Equivalence      | |   - min: 1                      | | `MoveAssignWithDifferentBufferSizes`_                                                      |
///        |                                 |                  | |   - mid: 100                    | | `MoveAssignWithDifferentBufferSizes`_                                                      |
///        |                                 |                  | |   - max: UINT16_MAX             | | `MoveAssignWithDifferentBufferSizes`_                                                      |
///        +---------------------------------+------------------+-----------------------------------+----------------------------------------------------------------------------------------------+
///        | clear()                         | Interface,       | | - empty buffer                  | | `EmptyBufferCanBeCleared`_                                                                 |
///        |                                 | Equivalence      | | - non-empty buffer              | | `IsEmptyAfterClear`_, `IsEmptyAfterClearingAFullBuffer`_, `CanBeFilledAgainAfterClear`_    |
///        +---------------------------------+------------------+-----------------------------------+----------------------------------------------------------------------------------------------+
///        | push(element, timestamp)        | Equivalence,     | | - success                       | |                                                                                            |
///        |                                 | Interface,       | |   - POD type                    | | `MaintainsOrder_WhenInsertingOlderElement`_                                                |
///        |                                 | Fault Injection  | |   - Non-POD type                | | `PushAndGetWithNonPodType`_                                                                |
///        |                                 |                  | |   - Sort to front of the queue  | | `CanInsertToTheFront`_                                                                     |
///        |                                 |                  | |   - Sort to middle of the queue | | `CanInsertIntoTheMiddle`_, `CanInsertIntoTheMiddleOfList_WithMoreThanOneSuccessorElement`_ |
///        |                                 |                  | |   - Sort to back of the queue   | | `CanInsertToTheBack`_                                                                      |
///        |                                 |                  | |   - Sort same timestamps        | | `CanPushSameTimestamps`_                                                                   |
///        |                                 |                  | |     (stable sort property)      | |                                                                                            |
///        |                                 |                  | | - Error: Buffer is full         | | `DoesNotPushBeyondBufferSize`_                                                             |
///        +---------------------------------+------------------+-----------------------------------+----------------------------------------------------------------------------------------------+
///        | getNextElement()                | Equivalence,     | | - success                       | |                                                                                            |
///        |                                 | Interface,       | |   - POD type                    | | `RetrievesOldestElement`_                                                                  |
///        |                                 | Fault Injection  | |   - Non-POD type                | | `PushAndGetWithNonPodType`_                                                                |
///        |                                 |                  | | - Error: Buffer is empty        | | `ReturnsNullptrIfEmpty`_, `ReturnsNullptrIfNoMoreElements`_                                |
///        +---------------------------------+------------------+-----------------------------------+----------------------------------------------------------------------------------------------+
///
///     Additional testing comparing the behavior of TimeSortedBuffer and std::priority_queue:
///         - `StressTest_WithPriorityQueueComparison`_
///
///     As there are no dedicated requirements for this data structure, requirements based testing method is not
///     applicable.
///
///     .. doxygenpage:: TimeSortingBufferUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

namespace
{
const int Epoch = 100;

//@brief Verify the next element with the expected result or fail incase of nullptr
template <typename T>
void verifyNextElement(T* result_p, T expectedResult)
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

/// @brief Create a full buffer with integer elements starting from 0
/// @param[in] bufferSize The size of the buffer
/// @returns full buffer
TimeSortingBuffer<int> createFullBuffer(std::uint16_t bufferSize)
{
    TimeSortingBuffer<int> buffer(bufferSize);
    for (std::size_t i = 0; i < bufferSize; i++)
    {
        buffer.push(static_cast<int>(i), static_cast<bosch::vrte::saf::timers::NanoSecondType>(i));
    }
    return buffer;
}
}  // namespace

class TimeSortingBuffer_ParameterizedBufferSize : public ::testing::TestWithParam<std::uint16_t>
{
};

// start_ConstructWithDifferentBufferSizes
TEST_P(TimeSortingBuffer_ParameterizedBufferSize, ConstructWithDifferentBufferSizes)
{
    const auto bufferSize = GetParam();

    TimeSortingBuffer<int> buffer(bufferSize);

    // Push elements to fill the buffer
    for (int i = 0; i < bufferSize; i++)
    {
        buffer.push(static_cast<int>(i), static_cast<bosch::vrte::saf::timers::NanoSecondType>(i));
    }
    // Retrieve elements from the buffer
    for (int i = 0; i < bufferSize; i++)
    {
        verifyNextElement(buffer.getNextElement(), i);
    }
    // Buffer should be empty now
    ASSERT_THAT(buffer.getNextElement(), Eq(nullptr));
}
// end_ConstructWithDifferentBufferSizes

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ConstructWithDifferentBufferSizes`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_ConstructWithDifferentBufferSizes
///        :end-before: end_ConstructWithDifferentBufferSizes
///
///    Test is run multiple times with buffer sizes: 1, 100, UINT16_MAX
///
/// @endverbatim
/// @}

// start_MoveConstructWithDifferentBufferSizes
TEST_P(TimeSortingBuffer_ParameterizedBufferSize, MoveConstructWithDifferentBufferSizes)
{
    const auto bufferSize = GetParam();

    // create a full buffer
    auto fullBuffer = createFullBuffer(bufferSize);
    // Move construct a new buffer
    TimeSortingBuffer<int> newBuffer(std::move(fullBuffer));

    // original buffer is now empty
    ASSERT_THAT(fullBuffer.getNextElement(), Eq(nullptr));
    // new buffer has all elements
    for (int i = 0; i < bufferSize; i++)
    {
        verifyNextElement(newBuffer.getNextElement(), i);
    }
    // new buffer is now empty
    ASSERT_THAT(newBuffer.getNextElement(), Eq(nullptr));
}
// end_MoveConstructWithDifferentBufferSizes

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`MoveConstructWithDifferentBufferSizes`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_MoveConstructWithDifferentBufferSizes
///        :end-before: end_MoveConstructWithDifferentBufferSizes
///
///    Test is run multiple times with buffer sizes: 1, 100, UINT16_MAX
///
/// @endverbatim
/// @}

// start_MoveAssignWithDifferentBufferSizes
TEST_P(TimeSortingBuffer_ParameterizedBufferSize, MoveAssignWithDifferentBufferSizes)
{
    const auto bufferSize = GetParam();

    // create a full buffer
    auto fullBuffer = createFullBuffer(bufferSize);
    // Move assign a new buffer
    TimeSortingBuffer<int> newBuffer = std::move(fullBuffer);

    // original buffer is now empty
    ASSERT_THAT(fullBuffer.getNextElement(), Eq(nullptr));
    // new buffer has all elements
    for (int i = 0; i < bufferSize; i++)
    {
        verifyNextElement(newBuffer.getNextElement(), i);
    }
}
// end_MoveAssignWithDifferentBufferSizes

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`MoveAssignWithDifferentBufferSizes`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_MoveAssignWithDifferentBufferSizes
///        :end-before: end_MoveAssignWithDifferentBufferSizes
///
///    Test is run multiple times with buffer sizes: 1, 100, UINT16_MAX
///
/// @endverbatim
/// @}

INSTANTIATE_TEST_CASE_P(TestWithDifferentBufferSizes, TimeSortingBuffer_ParameterizedBufferSize,
                        ::testing::Values(1, 100, std::numeric_limits<std::uint16_t>::max()),
                        [](const ::testing::TestParamInfo<TimeSortingBuffer_ParameterizedBufferSize::ParamType>& info) {
                            const std::string name =
                                "BufferSize_" + std::to_string(static_cast<std::size_t>(info.param));
                            return name;
                        });

// start_TimeSortedBufferVerifyExceptionPassThrough
static_assert(std::is_nothrow_constructible<TimeSortingBuffer<int>>::value == false,
              "TimeSortingBuffer constructor is not noexcept(false)");
// end_TimeSortedBufferVerifyExceptionPassThrough

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`TimeSortedBufferVerifyExceptionPassThrough`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_TimeSortedBufferVerifyExceptionPassThrough
///        :end-before: end_TimeSortedBufferVerifyExceptionPassThrough
///
/// @endverbatim
/// @}

// start_MoveConstructAndAssignWithEmptyBuffer
TEST(TimeSortingBuffer_UT, MoveConstructAndAssignWithEmptyBuffer)
{
    TimeSortingBuffer<int> oldBuffer(10);
    TimeSortingBuffer<int> moveConstructed(std::move(oldBuffer));

    ASSERT_THAT(oldBuffer.getNextElement(), Eq(nullptr));
    ASSERT_THAT(moveConstructed.getNextElement(), Eq(nullptr));

    TimeSortingBuffer<int> moveAssigned = std::move(moveConstructed);

    ASSERT_THAT(oldBuffer.getNextElement(), Eq(nullptr));
    ASSERT_THAT(moveConstructed.getNextElement(), Eq(nullptr));
    ASSERT_THAT(moveAssigned.getNextElement(), Eq(nullptr));
}
// end_MoveConstructAndAssignWithEmptyBuffer

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`MoveConstructAndAssignWithEmptyBuffer`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_MoveConstructAndAssignWithEmptyBuffer
///        :end-before: end_MoveConstructAndAssignWithEmptyBuffer
///
/// @endverbatim
/// @}

// start_ReturnsNullptrIfEmpty
TEST(TimeSortingBuffer_UT, ReturnsNullptrIfEmpty)
{
    TimeSortingBuffer<int> buffer(10);

    int* elem = buffer.getNextElement();

    ASSERT_THAT(elem, Eq(nullptr));
}
// end_ReturnsNullptrIfEmpty

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ReturnsNullptrIfEmpty`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_ReturnsNullptrIfEmpty
///        :end-before: end_ReturnsNullptrIfEmpty
///
/// @endverbatim
/// @}

// start_ReturnsNullptrIfNoMoreElements
TEST(TimeSortingBuffer_UT, ReturnsNullptrIfNoMoreElements)
{
    TimeSortingBuffer<int> buffer(10);
    buffer.push(0, Epoch);
    (void)buffer.getNextElement();

    ASSERT_THAT(buffer.getNextElement(), Eq(nullptr));
}
// end_ReturnsNullptrIfNoMoreElements

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ReturnsNullptrIfNoMoreElements`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_ReturnsNullptrIfNoMoreElements
///        :end-before: end_ReturnsNullptrIfNoMoreElements
///
/// @endverbatim
/// @}

// start_RetrievesOldestElement
TEST(TimeSortingBuffer_UT, RetrievesOldestElement)
{
    TimeSortingBuffer<int> buffer(10);

    buffer.push(0, Epoch);
    buffer.push(1, Epoch + 1);
    buffer.push(2, Epoch + 2);

    verifyNextElement(buffer.getNextElement(), 0);
}
// end_RetrievesOldestElement

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`RetrievesOldestElement`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_RetrievesOldestElement
///        :end-before: end_RetrievesOldestElement
///
/// @endverbatim
/// @}

// start_IsEmptyAfterClear
TEST(TimeSortingBuffer_UT, IsEmptyAfterClear)
{
    TimeSortingBuffer<int> buffer(10);
    buffer.push(0, Epoch);

    buffer.clear();

    int* elem = buffer.getNextElement();
    ASSERT_THAT(elem, Eq(nullptr));
}
// end_IsEmptyAfterClear

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`IsEmptyAfterClear`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_IsEmptyAfterClear
///        :end-before: end_IsEmptyAfterClear
///
/// @endverbatim
/// @}

// start_EmptyBufferCanBeCleared
TEST(TimeSortingBuffer_UT, EmptyBufferCanBeCleared)
{
    TimeSortingBuffer<int> buffer(10);
    buffer.clear();

    // Still empty after clear
    ASSERT_THAT(buffer.getNextElement(), Eq(nullptr));
}
// end_EmptyBufferCanBeCleared

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`EmptyBufferCanBeCleared`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_EmptyBufferCanBeCleared
///        :end-before: end_EmptyBufferCanBeCleared
///
/// @endverbatim
/// @}

// start_IsEmptyAfterClearingAFullBuffer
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
// end_IsEmptyAfterClearingAFullBuffer

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`IsEmptyAfterClearingAFullBuffer`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_IsEmptyAfterClearingAFullBuffer
///        :end-before: end_IsEmptyAfterClearingAFullBuffer
///
/// @endverbatim
/// @}

// start_CanBeFilledAgainAfterClear
TEST(TimeSortingBuffer_UT, CanBeFilledAgainAfterClear)
{
    TimeSortingBuffer<int> buffer(10);
    buffer.push(0, Epoch);
    buffer.clear();

    buffer.push(1, Epoch + 1);

    verifyNextElement(buffer.getNextElement(), 1);
}
// end_CanBeFilledAgainAfterClear

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`CanBeFilledAgainAfterClear`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_CanBeFilledAgainAfterClear
///        :end-before: end_CanBeFilledAgainAfterClear
///
/// @endverbatim
/// @}

// start_PushAndGetWithNonPodType
TEST(TimeSortingBuffer_UT, PushAndGetWithNonPodType)
{
    TimeSortingBuffer<std::string> buffer(10);

    // Fill buffer with strings
    for (int i = 0; i < 10; i++)
    {
        buffer.push(std::to_string(i), i);
    }

    // Retrieve elements from the buffer
    for (int i = 0; i < 10; i++)
    {
        verifyNextElement(buffer.getNextElement(), std::to_string(i));
    }
}
// end_PushAndGetWithNonPodType

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`PushAndGetWithNonPodType`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_PushAndGetWithNonPodType
///        :end-before: end_PushAndGetWithNonPodType
///
/// @endverbatim
/// @}

// start_MaintainsOrder_WhenInsertingOlderElement
TEST(TimeSortingBuffer_UT, MaintainsOrder_WhenInsertingOlderElement)
{
    TimeSortingBuffer<int> buffer(10);

    buffer.push(1, Epoch);
    buffer.push(2, Epoch - 1);

    verifyNextElement(buffer.getNextElement(), 2);
    verifyNextElement(buffer.getNextElement(), 1);
}
// end_MaintainsOrder_WhenInsertingOlderElement

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`MaintainsOrder_WhenInsertingOlderElement`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_MaintainsOrder_WhenInsertingOlderElement
///        :end-before: end_MaintainsOrder_WhenInsertingOlderElement
///
/// @endverbatim
/// @}

// start_MaintainsOrder_WhenInsertingYoungerElement
TEST(TimeSortingBuffer_UT, MaintainsOrder_WhenInsertingYoungerElement)
{
    TimeSortingBuffer<int> buffer(10);

    buffer.push(1, Epoch);
    buffer.push(2, Epoch + 1);

    verifyNextElement(buffer.getNextElement(), 1);
    verifyNextElement(buffer.getNextElement(), 2);
}
// end_MaintainsOrder_WhenInsertingYoungerElement

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`MaintainsOrder_WhenInsertingYoungerElement`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_MaintainsOrder_WhenInsertingYoungerElement
///        :end-before: end_MaintainsOrder_WhenInsertingYoungerElement
///
/// @endverbatim
/// @}

// start_CanInsertIntoTheMiddle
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
// end_CanInsertIntoTheMiddle

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`CanInsertIntoTheMiddle`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_CanInsertIntoTheMiddle
///        :end-before: end_CanInsertIntoTheMiddle
///
/// @endverbatim
/// @}

// start_CanInsertToTheFront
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
// end_CanInsertToTheFront

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`CanInsertToTheFront`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_CanInsertToTheFront
///        :end-before: end_CanInsertToTheFront
///
/// @endverbatim
/// @}

// start_CanInsertToTheBack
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
// end_CanInsertToTheBack

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`CanInsertToTheBack`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_CanInsertToTheBack
///        :end-before: end_CanInsertToTheBack
///
/// @endverbatim
/// @}

// start_CanPushSameTimestamps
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
// end_CanPushSameTimestamps

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`CanPushSameTimestamps`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_CanPushSameTimestamps
///        :end-before: end_CanPushSameTimestamps
///
/// @endverbatim
/// @}

// start_DoesNotPushBeyondBufferSize
TEST(TimeSortingBuffer_UT, DoesNotPushBeyondBufferSize)
{
    TimeSortingBuffer<int> buffer(1);

    ASSERT_TRUE(buffer.push(1, Epoch));
    ASSERT_FALSE(buffer.push(2, Epoch));

    verifyNextElement(buffer.getNextElement(), 1);
    ASSERT_THAT(buffer.getNextElement(), Eq(nullptr));
}
// end_DoesNotPushBeyondBufferSize

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`DoesNotPushBeyondBufferSize`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_DoesNotPushBeyondBufferSize
///        :end-before: end_DoesNotPushBeyondBufferSize
///
/// @endverbatim
/// @}

// start_CanInsertIntoTheMiddleOfList_WithMoreThanOneSuccessorElement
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
// end_CanInsertIntoTheMiddleOfList_WithMoreThanOneSuccessorElement

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`CanInsertIntoTheMiddleOfList_WithMoreThanOneSuccessorElement`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_CanInsertIntoTheMiddleOfList_WithMoreThanOneSuccessorElement
///        :end-before: end_CanInsertIntoTheMiddleOfList_WithMoreThanOneSuccessorElement
///
/// @endverbatim
/// @}

// start_StressTest_WithPriorityQueueComparison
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

        // cannot compare value, since the priority_queue may arbitrarily sort values with same timestamp (at least
        // under QNX) ASSERT_EQ(bufferElem->value, queueElem.value);
    }
}
// end_StressTest_WithPriorityQueueComparison

/// @page TimeSortingBufferUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`StressTest_WithPriorityQueueComparison`
///
///     .. literalinclude:: ../TimeSortingBuffer/TimeSortingBuffer_UT.cpp
///        :language: cpp
///        :start-after: start_StressTest_WithPriorityQueueComparison
///        :end-before: end_StressTest_WithPriorityQueueComparison
///
/// @endverbatim
/// @}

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
