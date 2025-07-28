//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/com/ErrorHandler.hpp"

// Unit Under Test
#define private public
#include "utils/FixedSizeQueue.hpp"
#undef private

#include "pipc/utils/Command.hpp"
#include "pipc/utils/Placeholder.hpp"

#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace com::utils;
using namespace ::testing;

namespace com
{
namespace utils
{
namespace testing
{
/// @defgroup FixedSizeQueue_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: FixedSizeQueue_UT
///     :id: TS_UT_FIXEDSIZEQUEUE
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          FixedSizeQueue class.
///
///      **Test Design**
///
///          GoogleTests that create instances with different capacities and
///          call the various member functions of the FixedSizeQueue class.
///
///          .. doxygengroup:: FixedSizeQueue_UT_Test_Cases
///              :project: VRTE
/// @endverbatim
class FixedSizeQueue_UT : public ::testing::Test
{
public:
    FixedSizeQueue_UT()
    {
        com::mock::ErrorHandler = &errorHandler;
    }

    /** @brief Mocked error handler. */
    com::mock::Mock_ErrorHandler errorHandler;
};

/// @addtogroup FixedSizeQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the default constructor with different types**
///
/// **Test Steps**
///
///  1. Create an instance with the default constructor for uint64_t
///  2. Create an instance with the default constructor for Command
///
/// **Expected Result**
///
///  1. For each instance: elements, front and back are set to 0, size() is 0 and empty() returns true
///
/// @endverbatim
TEST_F(FixedSizeQueue_UT, DefaultConstructor)
{
    {
        FixedSizeQueue<uint64_t, 12> queue{};
        EXPECT_EQ(queue.elements_, 0U);
        EXPECT_EQ(queue.front_, 0U);
        EXPECT_EQ(queue.back_, 0U);
        EXPECT_EQ(queue.size(), 0U);
        EXPECT_TRUE(queue.empty());
    }
    {
        FixedSizeQueue<pipc::utils::Command<void(pipc::utils::Placeholder&)>, 64> queue{};
        EXPECT_EQ(queue.elements_, 0U);
        EXPECT_EQ(queue.front_, 0U);
        EXPECT_EQ(queue.back_, 0U);
        EXPECT_EQ(queue.size(), 0U);
        EXPECT_TRUE(queue.empty());
    }
}

/// @addtogroup FixedSizeQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the functionality of the FixedSizeQueue for different types**
///
/// **Test Steps**
///
///  1. Create an instance of FixedSizeQueue with type uint64_t
///  2. Add elements with push()/emplace()
///  3. Check if correct elements are returned by front(), back()
///  4. Remove elements with pop()
///  5. Repeat the steps for type Command
///
/// **Expected Result**
///
///  1. After each step the number of elements in the queue matches the expected values
///
/// @endverbatim
TEST_F(FixedSizeQueue_UT, Functionality)
{
    {
        // create a FixedSizeQueue with uint64_t and capacity 12
        constexpr size_t CAPACITY = 12U;
        FixedSizeQueue<uint64_t, CAPACITY> queue{};
        EXPECT_TRUE(queue.empty());
        // Add some values with push function
        EXPECT_TRUE(queue.push(1U).HasValue());
        EXPECT_TRUE(queue.push(5U).HasValue());
        EXPECT_TRUE(queue.push(6U).HasValue());
        EXPECT_FALSE(queue.empty());
        // Check if values are added correctly
        EXPECT_EQ(queue.size(), 3U);
        auto back = queue.back();
        EXPECT_EQ(back, 6U);
        auto front = queue.front();
        EXPECT_EQ(front, 1U);
        // Add values until capacity is reached
        for (size_t i = 3U; i < CAPACITY; i++)
        {
            queue.push(i);
        }
        EXPECT_EQ(queue.size(), 12U);
        auto back2 = queue.back();
        EXPECT_EQ(back2, 11U);
        auto front2 = queue.front();
        EXPECT_EQ(front2, 1U);
        // Check that no element is added if queue is full
        queue.push(100U);
        EXPECT_EQ(queue.size(), 12U);
        auto back3 = queue.back();
        EXPECT_EQ(back3, 11U);
        auto front3 = queue.front();
        EXPECT_EQ(front3, 1U);
        // Remove the first two elements
        queue.pop();
        EXPECT_EQ(queue.size(), 11U);
        auto back4 = queue.back();
        EXPECT_EQ(back4, 11U);
        auto front4 = queue.front();
        EXPECT_EQ(front4, 5U);
        queue.pop();
        EXPECT_EQ(queue.size(), 10U);
        auto back5 = queue.back();
        EXPECT_EQ(back5, 11U);
        auto front5 = queue.front();
        EXPECT_EQ(front5, 6U);
        // Add new values with emplace function
        EXPECT_TRUE(queue.emplace(22).HasValue());
        EXPECT_EQ(queue.size(), 11U);
        auto back6 = queue.back();
        EXPECT_EQ(back6, 22U);
        auto front6 = queue.front();
        EXPECT_EQ(front6, 6U);
        EXPECT_TRUE(queue.emplace(40).HasValue());
        EXPECT_EQ(queue.size(), 12U);
        auto back7 = queue.back();
        EXPECT_EQ(back7, 40U);
        auto front7 = queue.front();
        EXPECT_EQ(front7, 6U);
        // Emplace does not work if queue is full
        auto result = queue.emplace(99);
        EXPECT_FALSE(result.HasValue());
        EXPECT_TRUE(result.CheckError(ara::com::ComErrc::kCommunicationStackError));
        EXPECT_EQ(queue.size(), 12U);
        auto back8 = queue.back();
        EXPECT_EQ(back8, 40U);
        auto front8 = queue.front();
        EXPECT_EQ(front8, 6U);
        queue.pop();
        queue.pop();
        EXPECT_EQ(queue.size(), 10U);
        // add and remove alternate with push
        EXPECT_TRUE(queue.push(0).HasValue());
        EXPECT_EQ(queue.size(), 11U);
        auto back9 = queue.back();
        EXPECT_EQ(back9, 0U);
        auto front9 = queue.front();
        EXPECT_EQ(front9, 4U);
        queue.pop();
        EXPECT_EQ(queue.size(), 10U);
        EXPECT_TRUE(queue.push(1).HasValue());
        EXPECT_EQ(queue.size(), 11U);
        auto back10 = queue.back();
        EXPECT_EQ(back10, 1U);
        auto front10 = queue.front();
        EXPECT_EQ(front10, 5U);
        queue.pop();
        EXPECT_EQ(queue.size(), 10U);
    }
    {
        FixedSizeQueue<pipc::utils::Command<int(int&)>, 5> queue{};
        EXPECT_TRUE(queue.empty());

        int obj{1};
        pipc::utils::Command<int(int&)> command_0{
            pipc::utils::Command<int(int&)>::create([](int& a) { return a * 0; }, obj)};
        pipc::utils::Command<int(int&)> command_1{
            pipc::utils::Command<int(int&)>::create([](int& a) { return a * 1; }, obj)};
        pipc::utils::Command<int(int&)> command_2{
            pipc::utils::Command<int(int&)>::create([](int& a) { return a * 2; }, obj)};
        pipc::utils::Command<int(int&)> command_3{
            pipc::utils::Command<int(int&)>::create([](int& a) { return a * 3; }, obj)};
        pipc::utils::Command<int(int&)> command_4{
            pipc::utils::Command<int(int&)>::create([](int& a) { return a * 4; }, obj)};
        pipc::utils::Command<int(int&)> command_5{
            pipc::utils::Command<int(int&)>::create([](int& a) { return a * 5; }, obj)};

        // Add commands to end of the queue.
        EXPECT_TRUE(queue.emplace(command_0).HasValue());
        EXPECT_TRUE(queue.emplace(command_1).HasValue());
        EXPECT_TRUE(queue.emplace(command_2).HasValue());
        EXPECT_TRUE(queue.emplace(command_3).HasValue());
        EXPECT_TRUE(queue.emplace(command_4).HasValue());
        auto result_command5 = queue.emplace(command_5);
        EXPECT_FALSE(result_command5.HasValue());
        EXPECT_TRUE(result_command5.CheckError(ara::com::ComErrc::kCommunicationStackError));

        // Size is 5 due to capacity, last command will not be added.
        EXPECT_EQ(queue.size(), 5U);

        // Check the first element and remove it
        auto front  = std::move(queue.front());
        auto result = front();
        EXPECT_EQ(result, 0);
        queue.pop();
        EXPECT_EQ(queue.size(), 4U);

        // Repeat
        auto front1  = std::move(queue.front());
        auto result1 = front1();
        EXPECT_EQ(result1, 1);
        queue.pop();
        EXPECT_EQ(queue.size(), 3U);

        auto front2  = std::move(queue.front());
        auto result2 = front2();
        EXPECT_EQ(result2, 2);
        queue.pop();
        EXPECT_EQ(queue.size(), 2U);

        auto front3  = std::move(queue.front());
        auto result3 = front3();
        EXPECT_EQ(result3, 3);
        queue.pop();
        EXPECT_EQ(queue.size(), 1U);

        // get last element
        auto back    = std::move(queue.back());
        auto result4 = back();
        EXPECT_EQ(result4, 4);
        queue.pop();
        EXPECT_EQ(queue.size(), 0U);

        // add and remove alternate with emplace
        EXPECT_TRUE(queue.emplace(command_0).HasValue());
        EXPECT_EQ(queue.size(), 1U);
        auto front5  = std::move(queue.front());
        auto result5 = front5();
        EXPECT_EQ(result5, 0);
        queue.pop();
        EXPECT_EQ(queue.size(), 0U);
        EXPECT_TRUE(queue.emplace(command_1).HasValue());
        EXPECT_EQ(queue.size(), 1U);
        auto front6  = std::move(queue.front());
        auto result6 = front6();
        EXPECT_EQ(result6, 1);
        queue.pop();
        EXPECT_EQ(queue.size(), 0U);
        EXPECT_TRUE(queue.emplace(command_2).HasValue());
        EXPECT_EQ(queue.size(), 1U);
        auto front7  = std::move(queue.front());
        auto result7 = front7();
        EXPECT_EQ(result7, 2);
        queue.pop();
        EXPECT_EQ(queue.size(), 0U);
    }
}
/// @addtogroup FixedSizeQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Method calls on empty queue**
///
/// **Test Steps**
///
///  1. Create an empty fixed size queue
///  2. Call pop()
///  3. Mock CriticalError()
///  4. Call front()
///  5. Mock CriticalError()
///  6. Call back()
///
/// **Expected Result**
///
///  1. Calling pop() has no impact
///  2. Calling front() and back() with mocked CritialError calls CriticalError() of the error handler
///
/// @endverbatim
TEST_F(FixedSizeQueue_UT, emptyQueue)
{
    FixedSizeQueue<uint64_t, 12> queue{};
    EXPECT_TRUE(queue.empty());
    // Calling pop() on an empty queue does nothing. This call is only for coverage.
    queue.pop();

    EXPECT_CALL(errorHandler, CriticalError).WillOnce(Return());
    queue.front();
    EXPECT_CALL(errorHandler, CriticalError).WillOnce(Return());
    queue.back();
}
} // namespace testing
} // namespace utils
} // namespace com
