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
/// **Test Case:** Verify the elements in a subspan returned by first().
///
/// *Methods under Test:*
///
/// ``template <std::size_t Count> Span<element_type, Count> ara::core::Span::first() const``
///
/// ``Span<element_type, dynamic_extent> ara::core::Span::first(size_type count) const``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_FirstOperationReturnsSubspan_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault injection & Interface based test for :need:`SWS_CORE_01961` and :need:`SWS_CORE_01962`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an integer array (buffer) of 4 elements.     | An integer array is created & initialized. |
/// |          | Assign some values to it.                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int(sp1) with 4  | Three instances of Span are created (sp1,  |
/// |          | elements & assign buffer to it. Create another      | sp2 & sp10).                               |
/// |          | instance of Span of type int(sp2).Initialize it with| sp1 is initialized with buffer data.       |
/// |          | the value of buffer. Create the 3rd instance of Span| sp2 is initialized with the buffer data.   |
/// |          | Span class (sp10) with 2 elements. Initialize it    | The value of sp10 is equal to the first two|
/// |          | with the first two elements of sp1 using "first()"  | values of sp1.                             |
/// |          | operator. Check with the expect call whether the    |                                            |
/// |          | value of sp10 is equal to the first two elements of |                                            |
/// |          | sp1.                                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an instance of Span of type int (sp11) with 0| An instances of Span is created (sp11) &   |
/// |          | elements. Initialize it with the 0th value of sp1   | is equals empty.                           |
/// |          | using the "first()" operator.                       |                                            |
/// |          | Check with the expect call whether the value of sp11|                                            |
/// |          | is empty or not.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an instance of Span class (sp12). Initialize | sp12 is initialized with first three       |
/// |          | it with first three elements of sp1 using "first()" | elements of sp1.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Create an instance of Span of type int (sp13).      | An instances of Span is created (sp13) &   |
/// |          | Initialize it with the 0th value of sp1 using the   | is empty.                                  |
/// |          | "first()" operator.                                 |                                            |
/// |          | Check with the expect call whether the value of sp13|                                            |
/// |          | is empty or not.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create an instance of Span class (sp14). Initialize | sp14 is initialized with first three       |
/// |          | it with first three elements of sp2 using "first()" | elements of sp2.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Create an instance of Span of type int(sp15) with 3 | Three instances of Span are created (sp1,  |
/// |          | elements & Initialize it with the first 3 elements  | The value of sp10 is equal to the first two|
/// |          | of sp2 using first() operator. Check with the expect| values of sp1.                             |
/// |          | call whether initialization is successful or not.   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  8       | Create an instance of Span of type int (sp16).      | An instances of Span is created (sp16) &   |
/// |          | Initialize it with the 0th value of sp2 using the   | is empty.                                  |
/// |          | "first()" operator.                                 |                                            |
/// |          | Check with the expect call whether the value of sp13|                                            |
/// |          | is empty or not.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  9       | Call both versions of the ``first`` function on sp2 | The program aborts in both cases           |
/// |          | with an argument that is larger than the size of    |                                            |
/// |          | the Span                                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_FirstOperationReturnsSubspan_Success) {
    int buffer[4] = {1, 2, 3, 4};
    Span<int, 4> sp1(buffer);
    Span<int> sp2(buffer);

    Span<int, 2> sp10 = sp1.first<2>();
    EXPECT_THAT(sp10, ElementsAre(1, 2));

    Span<int, 0> sp11 = sp1.first<0>();
    EXPECT_THAT(sp11, IsEmpty());

    Span<int> sp12 = sp1.first(3);
    EXPECT_THAT(sp12, ElementsAre(1, 2, 3));

    Span<int> sp13 = sp1.first(0);
    EXPECT_THAT(sp13, IsEmpty());

    Span<int> sp14 = sp2.first(3);
    EXPECT_THAT(sp14, ElementsAre(1, 2, 3));

    Span<int, 3> sp15 = sp2.first<3>();
    EXPECT_THAT(sp15, ElementsAre(1, 2, 3));

    Span<int, 0> sp16 = sp2.first<0>();
    EXPECT_THAT(sp16, IsEmpty());

    EXPECT_DEATH(sp2.first<5>(), "first\\(\\) - Count is out of range");
    EXPECT_DEATH(sp2.first(5), "first\\(count\\) - Count is out of range");
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the elements in a subspan returned by last().
///
/// *Methods under Test:*
///
/// ``template <std::size_t Count> Span<element_type, Count> ara::core::Span::last() const``
///
/// ``Span<element_type, dynamic_extent> ara::core::Span::last(size_type count) const``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_LastOperationReturnsSubspan_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault injection & Interface based test for :need:`SWS_CORE_01963` and :need:`SWS_CORE_01964`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an integer array (buffer) of 4 elements.     | An integer array is created & initialized. |
/// |          | Assign some values to it.                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int(sp1) with 4  | Three instances of Span are created (sp1,  |
/// |          | elements & assign buffer to it. Create another      | sp2 & sp10).                               |
/// |          | instance of Span of type int(sp2).Initialize it with| sp1 is initialized with buffer data.       |
/// |          | the value of buffer. Create the 3rd instance of Span| sp2 is initialized with the buffer data.   |
/// |          | Span class (sp10) with 2 elements. Initialize it    | The value of sp10 is equal to the last two |
/// |          | with the last two elements of sp1 using "last()"    | values of sp1.                             |
/// |          | operator. Check with the expect call whether the    |                                            |
/// |          | value of sp10 is equal to the last two elements of  |                                            |
/// |          | sp1.                                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an instance of Span of type int (sp11) with 0| An instances of Span is created (sp11) &   |
/// |          | elements. Initialize it with the 0th value of sp1   | is equals empty.                           |
/// |          | using the "last()" operator.                        |                                            |
/// |          | Check with the expect call whether the value of sp11|                                            |
/// |          | is empty or not.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an instance of Span class (sp12). Initialize | sp12 is initialized with last three        |
/// |          | it with last three elements of sp1 using "last()"   | elements of sp1.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Create an instance of Span of type int (sp13).      | An instances of Span is created (sp13) &   |
/// |          | Initialize it with the 0th value of sp1 using the   | is empty.                                  |
/// |          | "last()" operator.                                  |                                            |
/// |          | Check with the expect call whether the value of sp13|                                            |
/// |          | is empty or not.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create an instance of Span class (sp14). Initialize | sp14 is initialized with last three        |
/// |          | it with last three elements of sp2 using "last()"   | elements of sp2.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Create an instance of Span of type int(sp15) with 3 | Three instances of Span are created (sp1,  |
/// |          | elements & Initialize it with the last 3 elements   | The value of sp10 is equal to the last two |
/// |          | of sp2 using last() operator. Check with the expect | values of sp1.                             |
/// |          | call whether initialization is successful or not.   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  8       | Create an instance of Span of type int (sp16).      | An instances of Span is created (sp16) &   |
/// |          | Initialize it with the 0th value of sp2 using the   | is empty.                                  |
/// |          | "last()" operator.                                  |                                            |
/// |          | Check with the expect call whether the value of sp13|                                            |
/// |          | is empty or not.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  9       | Call both versions of the ``last`` function on sp2  | The program aborts in both cases           |
/// |          | with an argument that is larger than the size of    |                                            |
/// |          | the Span                                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_LastOperationReturnsSubspan_Success) {
    int buffer[4] = {1, 2, 3, 4};
    Span<int, 4> sp1(buffer);
    Span<int> sp2(buffer);

    Span<int, 2> sp10 = sp1.last<2>();
    EXPECT_THAT(sp10, ElementsAre(3, 4));

    Span<int, 0> sp11 = sp1.last<0>();
    EXPECT_THAT(sp11, IsEmpty());

    Span<int> sp12 = sp1.last(3);
    EXPECT_THAT(sp12, ElementsAre(2, 3, 4));

    Span<int> sp13 = sp1.last(0);
    EXPECT_THAT(sp13, IsEmpty());

    Span<int> sp14 = sp2.last(3);
    EXPECT_THAT(sp14, ElementsAre(2, 3, 4));

    Span<int, 3> sp15 = sp2.last<3>();
    EXPECT_THAT(sp15, ElementsAre(2, 3, 4));

    Span<int, 0> sp16 = sp2.last<0>();
    EXPECT_THAT(sp16, IsEmpty());

    EXPECT_DEATH(sp2.last<5>(), "last\\(\\) - Count is out of range");
    EXPECT_DEATH(sp2.last(5), "last\\(count\\) - Count is out of range");
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the elements in a subspan returned by subspan().
///
/// *Methods under Test:*
///
/// ``template <std::size_t Offset, std::size_t Count> Span<element_type, Count> ara::core::Span::subspan() const``
///
/// ``Span<element_type, dynamic_extent> ara::core::Span::subspan(size_type offset, size_type count = dynamic_extent) const``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_Subspan_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault injection & Interface based test for :need:`SWS_CORE_01965` and :need:`SWS_CORE_01966`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an integer array (buffer) of 5 elements.     | An integer array is created & initialized. |
/// |          | Assign some values to it.                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int(sp1) with 5  | Three instances of Span are created (sp1,  |
/// |          | elements & assign buffer to it. Create another      | sp2 & sp3).                                |
/// |          | instance of Span of type int(sp2).Initialize it with| sp1 is initialized with buffer data.       |
/// |          | the value of buffer. Create the 3rd instance of Span| sp2 is initialized with the buffer data.   |
/// |          | Span class (sp3). Initialize it with the subspan of | The value of sp3 is equal to the subspan of|
/// |          | sp1 using "subspan()" operator.                     | sp1.                                       |
/// |          | Check with the expect call whether the value of sp3 |                                            |
/// |          | is equal to the subspan of sp1.                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an instance of Span class (sp3). Initialize  | The value of sp3 is equal to the subspan of|
/// |          | it with the subspan of sp1 using "subspan()"        | sp1.                                       |
/// |          | operator. Check with the expect call whether the    |                                            |
/// |          | value of sp3 is equal to the subspan of sp1.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an instance of Span class (sp4). Initialize  | The value of sp4 is equal to the subspan of|
/// |          | it with the subspan of sp1 using "subspan()"        | sp1.                                       |
/// |          | operator. Check with the expect call whether the    |                                            |
/// |          | value of sp4 is equal to the subspan of sp1.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Create an instance of Span class (sp10) of 2 element| The value of sp10 is equal to the subspan  |
/// |          | & Initialize it with the subspan of sp1 using       | of sp1.                                    |
/// |          | "subspan()" operator from offset(1) till count(2).  |                                            |
/// |          | Check with the expect call whether the value of sp10|                                            |
/// |          | is equal to the subspan of sp1.                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create an instance of Span class (sp11) of 4 element| The value of sp11 is equal to the subspan  |
/// |          | & Initialize it with the subspan of sp1 using       | of sp1.                                    |
/// |          | "subspan()" operator from offset(1)                 |                                            |
/// |          | Check with the expect call whether the value of sp11|                                            |
/// |          | is equal to the subspan of sp1.                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Create an instance of Span class (sp20) of 2 element| The value of sp20 is equal to the subspan  |
/// |          | & Initialize it with the subspan of sp2 using       | of sp2.                                    |
/// |          | "subspan()" operator from offset(1) till count(2).  |                                            |
/// |          | Check with the expect call whether the value of sp20|                                            |
/// |          | is equal to the subspan of sp2.                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  8       | Create an instance of Span class (sp21) of 4 element| The value of sp21 is equal to the subspan  |
/// |          | & Initialize it with the subspan of sp2 using       | of sp2.                                    |
/// |          | "subspan()" operator from offset(1) till count (4). |                                            |
/// |          | Check with the expect call whether the value of sp21|                                            |
/// |          | is equal to the subspan of sp2.                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  9       | Create an instance of Span class (sp22). Initialize | The value of sp22 is equal to the subspan  |
/// |          | it with the subspan of sp2 using subspan() operator | of sp2.                                    |
/// |          | from offset(1)                                      |                                            |
/// |          | Check with the expect call whether the value of sp22|                                            |
/// |          | is equal to the subspan of sp2.                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  10      | Call the ``subspan`` function on sp1 once with a    | The program aborts in both cases with      |
/// |          | count larger than the size and with count+offset    | different error messages                   |
/// |          | larger than size                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  11      | Repeat step 10 with the templated version of        | The program aborts in both cases with      |
/// |          | ``subspan`` on sp2                                  | different error messages                   |
/// |          |                                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_Subspan_Success) {
    int buffer[5] = {1, 2, 3, 4, 5};
    Span<int, 5> sp1(buffer);
    Span<int> sp2(buffer);

    Span<int> sp3 = sp1.subspan(1, 2);
    EXPECT_THAT(sp3, ElementsAre(2, 3));

    Span<int> sp4 = sp1.subspan(1);
    EXPECT_THAT(sp4, ElementsAre(2, 3, 4, 5));

    Span<int, 2> sp10 = sp1.subspan<1, 2>();
    EXPECT_THAT(sp10, ElementsAre(2, 3));

    Span<int, 4> sp11 = sp1.subspan<1>();
    EXPECT_THAT(sp11, ElementsAre(2, 3, 4, 5));

    Span<int, 2> sp20 = sp2.subspan<1, 2>();
    EXPECT_THAT(sp20, ElementsAre(2, 3));

    Span<int, 4> sp21 = sp2.subspan<1, 4>();
    EXPECT_THAT(sp21, ElementsAre(2, 3, 4, 5));

    Span<int> sp22 = sp2.subspan<1>();
    EXPECT_THAT(sp22, ElementsAre(2, 3, 4, 5));

    // Needed because the gtest macros don't play nice with commas in templated functions
    auto fail_1 = [&]() { sp2.subspan<6, 2>(); };

    auto fail_2 = [&]() { sp2.subspan<4, 2>(); };

    EXPECT_DEATH(sp1.subspan(6, 2), "subspan\\(offset, count\\) - Offset is out of range");
    EXPECT_DEATH(sp1.subspan(4, 2), "subspan\\(offset, count\\) - Count \\+ Offset is out of range");
    EXPECT_DEATH(fail_1();, "subspan\\(\\) - Offset is out of range");
    EXPECT_DEATH(fail_2();, "subspan\\(\\) - Count \\+ Offset is out of range");
}
}  // namespace core_span_ut
