//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "Span_UT_common.h"

namespace core_span_ut {
/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of array index operator to retrieve the Span elements.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::operator[]``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_createVector_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01942` and :need:`SWS_CORE_01970`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std Vector of char types (block_data).     | A Vector of type char is created.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Span variable of char types      | An ara core Span of type char is created   |
/// |          | (writeSpan). Initialize it with reference of the    | and initialized.                           |
/// |          | first index of block_data. Update the first index of|                                            |
/// |          | writeSpan with char 'y' & second index with char 'o'|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the Vector (block_data) created initialized| The Vector variable created is initialized |
/// |          | with char 'y' & 'o'.                                | with the char 'y' & 'o'.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_createVector_Success) {
    std::size_t this_blocksize = 5;
    std::vector<char> block_data(this_blocksize);
    ara::core::Span<char> writeSpan(&block_data[0], this_blocksize);

    writeSpan[0] = 'y';
    writeSpan[1] = 'o';

    EXPECT_EQ(block_data[0], 'y');
    EXPECT_EQ(block_data[1], 'o');
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``front()`` and ``back()`` to retrieve the Span elements.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::front()``
///
/// ``ara::core::Span::back()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_accessInitializedAndEmptySpanValue_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault injection and Interface based test for :need:`SWS_CORE_01959` and :need:`SWS_CORE_01960`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an array of integer (buffer) & initialize it.| An array of type integer is created.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Span variable of int types (sp1).| An ara core Span of type int is created and|
/// |          | Initialize it with reference of the first index     | initialized with integer array.            |
/// |          | till last index of buffer. Check if the value of sp1| The value of sp1 is equal to that of array.|
/// |          | is equal to that of array(buffer).                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another Span type variable of int types (sp2)| The Span variable is created and checked   |
/// |          | without any initialization. Check for the empty span| for the values without initialization.     |
/// |          | value.                                              | Empty span is terminated.                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_accessInitializedAndEmptySpanValue_Success) {
    int buffer[4] = {1, 2, 3, 4};
    Span<int> sp1(&buffer[0], &buffer[4]);
    EXPECT_EQ(sp1.front(), 1);
    EXPECT_EQ(sp1.back(), 4);

    // empty span should terminated
    Span<int> sp2;
    EXPECT_DEATH(sp2.front(),
                 "\\[core-types\\]\\[Span<T>\\]\\[FATAL\\] front\\(\\) - called on an empty Span instance");
    EXPECT_DEATH(sp2.back(), "\\[core-types\\]\\[Span<T>\\]\\[FATAL\\] back\\(\\) - called on an empty Span instance");
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``data()`` function.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::data()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_dataInitializedAndEmptySpanValue_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_CORE_01971`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an array of integer (buffer) & initialize it.| An array of type integer is created.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Span variable of int types (sp1).| An ara core Span of type int is created and|
/// |          | Initialize it with reference of the first index     | initialized with integer array.            |
/// |          | till last index of buffer. Check the value of data()| data() returns a pointer to the beginning  |
/// |          |                                                     | of buffer                                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another Span type variable of int types (sp2)| The Span variable is created and checked   |
/// |          | without any initialization. Check the value of      | for the values without initialization.     |
/// |          | data().                                             | data() contains the nullptr.               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(SpanTest, Span_dataInitializedAndEmptySpanValue_Success) {
    int buffer[4] = {1, 2, 3, 4};
    Span<int> sp1(&buffer[0], &buffer[4]);
    EXPECT_EQ(sp1.data(), &buffer[0]);

    Span<int> sp2;
    EXPECT_EQ(sp2.data(), nullptr);
}
}  // namespace core_span_ut
