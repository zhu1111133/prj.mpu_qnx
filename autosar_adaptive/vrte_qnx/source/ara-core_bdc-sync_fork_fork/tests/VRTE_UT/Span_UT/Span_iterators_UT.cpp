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
/// **Test Case:** Verify the behavior of Span iterators pointing to first and past the last element of Span.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::begin()``
///
/// ``ara::core::Span::end()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ReverseIteratorsTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01972` and :need:`SWS_CORE_01973`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Vector of integer type. Assign   | A vector instance has been created. A span |
/// |          | some values to it. Create an ara core Span with     | instance is created.                       |
/// |          | Vector.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an iterator (it_begin) assign the first      | An iterator has been created and the first |
/// |          | element in span class to it using begin() method.   | element from Span class is equal to the    |
/// |          |                                                     | the first element of Vector.               |
/// |          | Check if the first element of span instance is      |                                            |
/// |          | equal to the first element of vector.               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign some different value (5) to the span's last  | The last element of span class has been    |
/// |          | element. Check whether the Span instance is updated | updated with the latest value.             |
/// |          | or not.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an reverse iterator (rev_it_end) assign the  | A reverse iterator has been created and the|
/// |          | first element in span class to it using rend()      | first element from Span class is equal to  |
/// |          | method.                                             | the front element of Vector.               |
/// |          | Check if the first element of span instance is      |                                            |
/// |          | equal to the front element of vector.               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Assign some different value (0) to the span's first | The first element of span class has been   |
/// |          | element. Check whether the Span instance is updated | updated with the last value (0).           |
/// |          | or not.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, IteratorsTest) {
    using T = int;
    ara::core::Vector<T> vector{1, 2, 3, 4};
    ara::core::Span<T> span(vector);

    // SWS_CORE_01972
    ara::core::Span<T>::iterator it_begin = span.begin();
    T first_element = *it_begin;
    EXPECT_EQ(first_element, vector.front());

    *span.begin() = 0;
    EXPECT_THAT(span, ElementsAre(0, 2, 3, 4));

    // SWS_CORE_01973
    ara::core::Span<T>::iterator it_end = span.end();
    T last_element = *(--it_end);  // iterator is pointing past the last element
    EXPECT_EQ(last_element, vector.back());

    *(span.end() - 1) = 5;
    EXPECT_THAT(span, ElementsAre(0, 2, 3, 5));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of constant iterators for Span class.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::cbegin()``
///
/// ``ara::core::Span::cend()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstIteratorsTest_Span)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01974` and :need:`SWS_CORE_01975`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Vector of integer type. Assign   | A vector instance has been created. A span |
/// |          | some values to it. Create an ara core Span with     | instance is created.                       |
/// |          | Vector.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an const iterator (const_it_begin) assign    | A const iterator has been created and the  |
/// |          | the first element in span class to it using cbegin()| first element from Span class is equal to  |
/// |          | method.                                             | the front element of Vector.               |
/// |          | Check if the first element from span instance is    |                                            |
/// |          | equal to the front element of vector.               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an const iterator (const_it_end) assign the  | A const iterator has been created and the  |
/// |          | last element in span class to it using cend() method| last element from Span class is equal to   |
/// |          |                                                     | the last element of Vector.                |
/// |          | Check if the last element of span instance is       |                                            |
/// |          | equal to the last element of vector.                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstIteratorsTest_Span) {
    using T = int;
    ara::core::Vector<T> vector{1, 2, 3, 4};
    ara::core::Span<T> span(vector);

    // SWS_CORE_01974
    ara::core::Span<T>::const_iterator const_it_begin = span.cbegin();
    T first_element = *const_it_begin;
    EXPECT_EQ(first_element, vector.front());

    // ara::core::Span<T>::cbegin() returns const_iterator and it cannot be modified
    EXPECT_TRUE((std::is_const<std::remove_pointer<decltype(span.cbegin())>::type>::value));

    // SWS_CORE_01975
    ara::core::Span<T>::const_iterator const_it_end = span.cend();
    T last_element = *(--const_it_end);
    EXPECT_EQ(last_element, vector.back());

    // ara::core::Span<T>::cend() returns const_iterator and it cannot be modified
    EXPECT_TRUE((std::is_const<std::remove_pointer<decltype(span.cend())>::type>::value));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of Span class reverse iterators.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::rbegin()``
///
/// ``ara::core::Span::rend()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ReverseIteratorsTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01976` and :need:`SWS_CORE_01977`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Vector of integer type. Assign   | A vector instance has been created. A span |
/// |          | some values to it. Create an ara core Span with     | instance is created.                       |
/// |          | Vector.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an reverse iterator (rev_it_begin) assign    | A reverse iterator has been created and the|
/// |          | the last element in span class to it using rbegin() | last element from Span class is equal to   |
/// |          | method.                                             | the last element of Vector.                |
/// |          | Check if the last element of span instance is       |                                            |
/// |          | equal to the last element of vector.                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign some different value (5) to the span's last  | The last element of span class has been    |
/// |          | element. Check whether the Span instance is updated | updated with the last value.               |
/// |          | or not.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an reverse iterator (rev_it_end) assign the  | A reverse iterator has been created and the|
/// |          | first element in span class to it using rend()      | first element from Span class is equal to  |
/// |          | method.                                             | the front element of Vector.               |
/// |          | Check if the first element of span instance is      |                                            |
/// |          | equal to the front element of vector.               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Assign some different value (0) to the span's first | The first element of span class has been   |
/// |          | element. Check whether the Span instance is updated | updated with the last value (0).           |
/// |          | or not.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ReverseIteratorsTest_Success) {
    using T = int;
    ara::core::Vector<T> vector{1, 2, 3, 4};
    ara::core::Span<T> span(vector);

    // SWS_CORE_01976
    ara::core::Span<T>::reverse_iterator rev_it_begin = span.rbegin();
    T last_element = *rev_it_begin;
    EXPECT_EQ(last_element, vector.back());

    *span.rbegin() = 5;
    EXPECT_THAT(span, ElementsAre(1, 2, 3, 5));

    // SWS_CORE_01977
    ara::core::Span<T>::reverse_iterator rev_it_end = span.rend();
    T first_element = *(--rev_it_end);  // iterator is pointing past the first element
    EXPECT_EQ(first_element, vector.front());

    *(span.rend() - 1) = 0;
    EXPECT_THAT(span, ElementsAre(0, 2, 3, 5));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of Span class const reverse iterators.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::crbegin()``
///
/// ``ara::core::Span::crend()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ReverseIteratorsTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01978` and :need:`SWS_CORE_01979`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Vector of integer type. Assign   | A vector instance has been created. A span |
/// |          | some values to it. Create an ara core Span with     | instance is created.                       |
/// |          | Vector.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an const reverse iterator(const_rev_it_begin)| A const reverse iterator has been created &|
/// |          | assign the last element in span class to it using   | the last element from Span class is equal  |
/// |          | crbegin() method.                                   | to the last element of Vector.             |
/// |          | Check if the last element of span instance is       |                                            |
/// |          | equal to the last element of vector.                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an const reverse iterator (const_it_end)     | A const reverse iterator has been created &|
/// |          | assign the first element in span class to it using  | the first element from Span class is equal |
/// |          | rend() method.                                      | to the front element of Vector.            |
/// |          | Check if the first element of span instance is      |                                            |
/// |          | equal to the front element of vector.               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstReverseIteratorsTest_Success) {
    using T = int;
    ara::core::Vector<T> vector{1, 2, 3, 4};
    ara::core::Span<T> span(vector);

    // SWS_CORE_01978
    ara::core::Span<T>::const_reverse_iterator const_rev_it_begin = span.crbegin();
    T last_element = *const_rev_it_begin;
    EXPECT_EQ(last_element, vector.back());

    // SWS_CORE_01979
    ara::core::Span<T>::const_reverse_iterator const_it_end = span.crend();
    T first_element = *(--const_it_end);
    EXPECT_EQ(first_element, vector.front());
}
}  // namespace core_span_ut
