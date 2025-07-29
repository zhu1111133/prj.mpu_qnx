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
/// **Test Case:** Verify the static type-trait property ``extent`` of the Span class.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::extent``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_StaticTypeProperties_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Boundary value & Interface based test for :need:`SWS_CORE_01931` and :need:`SWS_CORE_01900`.
///
///                  The tested boundaries are 0 and dynamic_extent for the ``Extent`` parameter
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of Span of type int (ex1).       | An instance of Span is created and         |
/// |          | Initialize the variable with the static member      | Initialized with extent.                   |
/// |          | extent. Check whether the value of ex1 is equal to  | The value of ex1 is equals to ara::core::  |
/// |          | ara::core::dynamic_extent.                          | dynamic_extent.                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int &            | An instance of Span is created and         |
/// |          | dynamic_extent (ex2). Initialize the variable with  | Initialized with extent.                   |
/// |          | the static member extent. Check whether the value of| The value of ex2 is equals to ara::core::  |
/// |          | ex2 is equal to ara::core::dynamic_extent.          | dynamic_extent.                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an instance of Span of type int & 0 (ex3).   | An instance of Span is created and         |
/// |          | Initialize the variable with the static member      | Initialized with extent.                   |
/// |          | extent.Check whether the value of ex3 is equal to 0.| The value of ex1 is equals to 0.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an instance of Span of type int & 42 (ex4).  | An instance of Span is created and         |
/// |          | Initialize the variable with the static member      | Initialized with extent.                   |
/// |          | extent.Check whether the value of ex4 is equal to 42| The value of ex4 is equals to 42.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_StaticTypeProperties_Success) {
    std::ptrdiff_t ex1 = Span<int>::extent;
    EXPECT_THAT(ex1, Eq(dynamic_extent));

    std::ptrdiff_t ex2 = Span<int, dynamic_extent>::extent;
    EXPECT_THAT(ex2, Eq(dynamic_extent));

    std::ptrdiff_t ex3 = Span<int, 0>::extent;
    EXPECT_THAT(ex3, Eq(0));

    std::ptrdiff_t ex4 = Span<int, 42>::extent;
    EXPECT_THAT(ex4, Eq(42));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the static type-trait property ``difference_type`` of the Span class.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::difference_type``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_DiffTypeTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01914`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Span class of integer type with 2| A Span instance has been created.          |
/// |          | elements.                                           |                                            |
/// |          | Check if the difference_type is defined and is of   | difference_type has been defined and the   |
/// |          | type ptrdiff_t.                                     | type is equal to ptrdiff_t.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_DiffTypeTest_Success) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::difference_type, ptrdiff_t>::value));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the static type-trait property ``pointer`` of the Span class.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::pointer``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_PointerSetToElementTypeTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01915`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Span class of integer type with 2| A Span instance has been created.          |
/// |          | elements.                                           |                                            |
/// |          | Check if the pointer is defined and is of type      | Pointer has been defined and the type is   |
/// |          | element_type.                                       | equal to element_type.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_PointerSetToElementTypeTest_Success) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::pointer, span_inst::element_type*>::value));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the static type-trait property ``reference`` of the Span class.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::reference``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ReferenceElementTypeTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01916`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Span class of integer type with 2| A Span instance has been created.          |
/// |          | elements.                                           |                                            |
/// |          | Check if the reference is defined and is of type    | Reference has been defined and the type is |
/// |          | element_type&.                                      | equal to element_type&.                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ReferenceElementTypeTest_Success) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::reference, span_inst::element_type&>::value));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the static type-trait property ``iterator`` of the Span class.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::iterator``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_IteratorTypeTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01917`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Span class of integer type with 2| A Span instance has been created.          |
/// |          | elements.                                           |                                            |
/// |          | Check if the iterator is defined.                   | The iterator is defined.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_IteratorTypeTest_Success) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::iterator, span_inst::element_type*>::value));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the static type-trait property ``const_iterator`` of the Span class.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::const_iterator``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstElementTypeTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01918`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Span class of integer type with 2| A Span instance has been created.          |
/// |          | elements.                                           |                                            |
/// |          | Check if the const iterator is defined.             | The const iterator is defined.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstElementTypeTest_Success) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::const_iterator, span_inst::element_type const*>::value));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the static type-trait property ``reverse_iterator`` of the Span class.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::reverse_iterator``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ReverseIteratorTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01919`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Span class of integer type with 2| A Span instance has been created.          |
/// |          | elements.                                           |                                            |
/// |          | Check if the reverse iterator is defined.           | The reverse iterator is defined.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ReverseIteratorTest_Success) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::reverse_iterator, std::reverse_iterator<span_inst::iterator>>::value));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the static type-trait property ``const_reverse_iterator`` of the Span class.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::const_reverse_iterator``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstReverseIteratorTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01920`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Span class of integer type with 2| A Span instance has been created.          |
/// |          | elements.                                           |                                            |
/// |          | Check if the const reverse iterator is defined.     | The const reverse iterator is defined.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstReverseIteratorTest_Success) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE(
        (std::is_same<span_inst::const_reverse_iterator, std::reverse_iterator<span_inst::const_iterator>>::value));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the static type-trait property ``size_type`` of the Span class.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::size_type``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_SizeIndexTypeTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01921`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a temporary instance of ara core Span types  | An span types instance has been created.   |
/// |          | with 2 elements.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if the size type of the instance created is   | size type of span instance and size_t is   |
/// |          | of type size_t.                                     | same.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_SizeIndexTypeTest_Success) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::size_type, std::size_t>::value));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the static type-trait property ``const_pointer`` of the Span class.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::const_pointer``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstPointerTypeTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01922`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a temporary instance of ara core Span types  | An span types instance has been created.   |
/// |          | with 2 elements.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if the pointer of the instance created is of  | Pointer of instance created is of type     |
/// |          | type constant integer.                              | constant integer.                          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a struct with an int, a double and a string  | Pointer of instance created is of type     |
/// |          | value.Create an instance of ara core span class with| constant product.                          |
/// |          | product and 2 elements.                             |                                            |
/// |          | Check if the pointer of the instance created is of  |                                            |
/// |          | type constant product.                              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstPointerTypeTest_Success) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::const_pointer, const int*>::value));

    struct product {
        int weight;
        double price;
        std::string origin;
    };

    using span_inst_struct = ara::core::Span<product, 2>;
    EXPECT_TRUE((std::is_same<span_inst_struct::const_pointer, const product*>::value));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the static type-trait property ``const_reference`` of the Span class.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::const_reference``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstReferenceTypeTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01923`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a temporary instance of ara core Span types  | An span types instance has been created.   |
/// |          | with 2 elements.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if the reference of the instance created is of| Reference of instance created is of type   |
/// |          | type constant integer.                              | constant integer.                          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a struct with an int, a double and a string  | Reference of instance created is of type   |
/// |          | value.Create an instance of ara core span class with| constant product.                          |
/// |          | product and 2 elements.                             |                                            |
/// |          | Check if the Reference of the instance created is of|                                            |
/// |          | type constant product.                              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstReferenceTypeTest_Success) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::const_reference, const int&>::value));

    struct product {
        int weight;
        double price;
        std::string origin;
    };

    using span_inst_struct = ara::core::Span<product, 2>;
    EXPECT_TRUE((std::is_same<span_inst_struct::const_reference, const product&>::value));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``dynamic_extent`` is always equal to maximum value of ``size_t``.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::dynamic_extent``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_DynamicExtentTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01901`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of span class with integer. Store| The extent value of created instance is    |
/// |          | the extent value to a variable size_t_maximum_value.| stored in a variable & is equal to         |
/// |          | Check if the maximum value of size_t is equal to    | dynamic_extent.                            |
/// |          | dynamic_extent.                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_DynamicExtentTest_Success) {
    auto size_t_maximum_value = ara::core::Span<int>::extent;
    EXPECT_EQ(size_t_maximum_value, dynamic_extent);
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the static type-trait property ``element_type`` of the Span class.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::element_type``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ElementTypeTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01911`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of span class with integer. Store| The element_type value of created instance |
/// |          | the element_type value to a variable span_int_t.    | is stored in a variable & is of type       |
/// |          | Check if the element type of span instance is equal | integer.                                   |
/// |          | to integer.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ElementTypeTest_Success) {
    using T = int;
    using span_int_t = ara::core::Span<T>::element_type;
    EXPECT_TRUE((std::is_same<span_int_t, T>::value));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the static type-trait property ``value_type`` of the Span class.
///
/// *Properties under Test:*
///
/// ``ara::core::Span::value_type``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ValueTypeTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01912`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of span class with integer. Store| The value_type value of created instance   |
/// |          | the value_type value to a variable span_int_t.      | is stored in a variable & is of type       |
/// |          | Check if the element type of span instance is equal | integer.                                   |
/// |          | to integer.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ValueTypeTest_Success) {
    using span_const_int_t = const int;
    using span_int_t = ara::core::Span<span_const_int_t>::value_type;
    EXPECT_TRUE((std::is_same<span_int_t, int>::value));
}
}  // namespace core_span_ut
