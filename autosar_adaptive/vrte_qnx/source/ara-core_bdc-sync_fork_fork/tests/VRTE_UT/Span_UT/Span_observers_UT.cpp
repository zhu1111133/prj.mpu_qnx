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
/// **Test Case:** Verify that ``size_bytes()`` returns the size of Span in bytes.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::size_bytes()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_SizeBytesTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01968`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Vector of integer type. Assign   | A vector instance has been created. A span |
/// |          | some values to it. Create an ara core Span with     | instance is created.                       |
/// |          | Vector.                                             |                                            |
/// |          | Check if the size of Span class is same as that of  | The size of Span is same as the size of    |
/// |          | size of vector in bytes using size_bytes method.    | vector in bytes.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_SizeBytesTest_Success) {
    using T = int;
    ara::core::Vector<T> vector{1, 2, 3, 4};
    ara::core::Span<T> span(vector);
    auto span_size_bytes = vector.size() * sizeof(T);
    EXPECT_EQ(span.size_bytes(), span_size_bytes);
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``size()`` returns the number of elements contained in the Span.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::size()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_SizeTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01967`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Vector of double type. Assign    | A vector instance has been created. A span |
/// |          | some values to it. Create an ara core Span with     | instance is created.                       |
/// |          | Vector.                                             |                                            |
/// |          | Check if the size of Span class is same as that of  | The size of Span is same as the size of    |
/// |          | size of vector.                                     | vector.                                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Vector of char type. Assign      | A vector instance has been created. A span |
/// |          | some values to it. Create an ara core Span with     | instance is created.                       |
/// |          | Vector.                                             |                                            |
/// |          | Check if the size of Span class is same as that of  | The size of Span is same as the size of    |
/// |          | size of vector.                                     | vector.                                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(SpanTest, Span_SizeTest_Success) {
    using T = double;
    ara::core::Vector<T> vector{1.0, 2.0, 3.0, 4.0};
    ara::core::Span<T> span(vector);
    EXPECT_EQ(span.size(), vector.size());

    using U = char;
    ara::core::Vector<U> vector2{'a', 'b', 'c', 'd'};
    ara::core::Span<U> span2(vector2);
    EXPECT_EQ(span2.size(), vector2.size());
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``empty()`` correctly returns whether a span is empty.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::empty()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_EmptyTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01969`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an empty Vector of int type. Create an       | A vector instance has been created. A span |
/// |          | ara core Span with the Vector.                      | instance is created.                       |
/// |          | Check if the Span is empty                          | The empty() method returns true for the    |
/// |          |                                                     | empty span.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a non-empty Vector of int type and assign    | A vector instance has been created. A span |
/// |          | some values to it. Create an ara core Span with     | instance is created.                       |
/// |          | the Vector.                                         |                                            |
/// |          | Check if the Span is empty                          | The empty() method returns false for the   |
/// |          |                                                     | non-empty span.                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(SpanTest, Span_EmptyTest_Success) {
    // Test empty span
    ara::core::Vector<int> emptyVector;
    ara::core::Span<int> emptySpan(emptyVector);
    EXPECT_TRUE(emptySpan.empty());

    // Test non-empty span
    ara::core::Vector<int> nonEmptyVector{1, 2, 3};
    ara::core::Span<int> nonEmptySpan(nonEmptyVector);
    EXPECT_FALSE(nonEmptySpan.empty());
}
}  // namespace core_span_ut
