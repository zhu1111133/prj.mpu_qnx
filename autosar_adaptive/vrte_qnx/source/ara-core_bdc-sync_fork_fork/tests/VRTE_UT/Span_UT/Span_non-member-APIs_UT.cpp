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
/// **Test Case:** Verify the elements in a Span constructed using ``MakeSpan()`` method are correct.
///
/// *Methods under Test:*
///
/// ``template <typename T> ara::core::MakeSpan(T* ptr, typename Span<T>::size_type count)``
///
/// ``template <typename T> ara::core::MakeSpan(T* firstElem, T* lastElem)``
///
/// ``template <typename T, std::size_t N> ara::core::MakeSpan(T (&arr)[N])``
///
/// ``template <typename Container> ara::core::MakeSpan(Container& cont)``
///
/// ``template <typename Container> ara::core::MakeSpan(Container const& cont)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_Subspan_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01990`, :need:`SWS_CORE_01991`, :need:`SWS_CORE_01992`, :need:`SWS_CORE_01993` and :need:`SWS_CORE_01994`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an integer array (buffer) of 5 elements.     | An integer array is created & initialized. |
/// |          | Assign some values to it.                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create two instances of ara core Array of int type  | Two ara core integer arrays are created &  |
/// |          | with 5 elements (array & carray). carray being the  | initialized.                               |
/// |          | constant int array. Initialize them with some value.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an instance of Span of type int (sp1).       | Instance of Span is created & Initialized  |
/// |          | Initialize it with the element of buffer at pos 1,  | and the value is same as buffer element.   |
/// |          | till count (3) using ara core MakeSpan method.      |                                            |
/// |          | Check if the created span (sp1) has same elements as|                                            |
/// |          | buffer (2, 3, 4).                                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an instance of Span of type int (sp2).       | Instance of Span is created & Initialized  |
/// |          | Initialize it with the element of buffer from pos 1 | and the value is same as buffer element.   |
/// |          | till position 4 using ara core MakeSpan method.     |                                            |
/// |          | Check if the created span (sp2) has same elements as|                                            |
/// |          | buffer (2, 3, 4).                                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Create an instance of Span of type int (sp3) with 5 | Instance of Span is created & Initialized  |
/// |          | elements. Initialize it with buffer using ara core  | and the value is same as buffer element.   |
/// |          | MakeSpan method.                                    |                                            |
/// |          | Check if the created span (sp3) has same as buffer. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create an instance of Span of type int (sp4).       | Instance of Span is created & Initialized  |
/// |          | Initialize it with array using ara core MakeSpan    | and the value is same as array.            |
/// |          | method.                                             |                                            |
/// |          | Check if the created span (sp4) has same as array.  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Create an instance of Span of type int const (sp5). | Instance of Span is created & Initialized  |
/// |          | Initialize it with carray using ara core MakeSpan   | and the value is same as carray.           |
/// |          | method.                                             |                                            |
/// |          | Check if the created span (sp5) has same as carray. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_MakeSpan_Success) {
    int buffer[5] = {1, 2, 3, 4, 5};
    ara::core::Array<int, 5> array{10, 11, 12, 13, 14};
    ara::core::Array<int, 5> const carray{10, 11, 12, 13, 14};

    Span<int> sp1 = ara::core::MakeSpan(&buffer[1], 3);
    EXPECT_THAT(sp1, ElementsAre(2, 3, 4));

    Span<int> sp2 = ara::core::MakeSpan(&buffer[1], &buffer[4]);
    EXPECT_THAT(sp2, ElementsAre(2, 3, 4));

    Span<int, 5> sp3 = ara::core::MakeSpan(buffer);
    EXPECT_THAT(sp3, ElementsAre(1, 2, 3, 4, 5));

    Span<int> sp4 = ara::core::MakeSpan(array);
    EXPECT_THAT(sp4, ElementsAre(10, 11, 12, 13, 14));

    Span<int const> sp5 = ara::core::MakeSpan(carray);
    EXPECT_THAT(sp5, ElementsAre(10, 11, 12, 13, 14));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the elements in a read-only ``Span<Byte>`` converted from ``Span<T>``.
///
/// *Methods under Test:*
///
/// ``template <typename T, std::size_t Extent> ara::core::as_bytes(Span<T, Extent> s)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ReadOnlySpanBytesFromSpanClass_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01980` and :need:`SWS_CORE_01970`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an integer array (buffer) of 2 elements.     | An integer array is created & initialized. |
/// |          | Assign values to it {42, 43}.                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instances of const Span class of const ara| An instance of Span class has been created |
/// |          | core Byte types (const_bytes1). Assign the buffer   | and Buffer value has been assigned to it.  |
/// |          | value to it.                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the const_bytes1 is same as the elements   | The value of const_bytes1 is equal to the  |
/// |          | present in the buffer.                              | buffer value.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create a custom container (structure) which contains| A custom struct has been created and       |
/// |          | two uint8 type values (a{7} & b{2}).                | value has been initialized.                |
/// |          | Create an object of the structure (s).              |                                            |
/// |          | Create an instance of Span class with ara core Byte |                                            |
/// |          | (const_bytes2).Create a Span instance using MakeSpan|                                            |
/// |          | method with customized structure (s).               |                                            |
/// |          | Check whether the value of const_bytes2 at 0th index| The structure's 0th & 1st index is same as |
/// |          | is same as the structure's first data and 1st index | const_bytes2's 0th & 1st index.            |
/// |          | is same as the structure's second data.             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ReadOnlySpanBytesFromSpanClass_Success) {
    int32_t buffer[2] = {42, 43};
    const Span<const ara::core::Byte> const_bytes1 = ara::core::as_bytes(Span<int>{buffer});
    EXPECT_THAT(const_bytes1,
                ElementsAre(ara::core::Byte{42}, ara::core::Byte{0}, ara::core::Byte{0}, ara::core::Byte{0},
                            ara::core::Byte{43}, ara::core::Byte{0}, ara::core::Byte{0}, ara::core::Byte{0}));

    struct MyStruct {
        uint8_t a{7};
        uint8_t b{2};
    };

    MyStruct s;
    const Span<const ara::core::Byte> const_bytes2 = ara::core::as_bytes(ara::core::MakeSpan(&s, sizeof(s)));
    EXPECT_THAT(const_bytes2[0], ara::core::Byte{7});
    EXPECT_THAT(const_bytes2[1], ara::core::Byte{2});
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the elements in a writable ``Span<Byte>`` converted from ``Span<T>``.
///
/// *Methods under Test:*
///
/// ``template <typename T, std::size_t Extent> ara::core::as_writable_bytes(Span<T, Extent> s)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_WritableSpanBytesFromSpanClass_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01981` and :need:`SWS_CORE_01970`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an integer array (buffer) of 2 elements.     | An integer array is created & initialized. |
/// |          | Assign values to it {42, 43}.                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instances of const Span class of const ara| An instance of Span class has been created |
/// |          | core Byte types (writeable_bytes1).Assign the buffer| and Buffer value has been assigned to it.  |
/// |          | value to it.                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the writeable_bytes1 is same as the element| The value of writeable_bytes1 is equal to  |
/// |          | present in the buffer.                              | the buffer value.                          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create a custom container (structure) which contains| A custom struct has been created and       |
/// |          | two uint8 type values (a{7} & b{2}).                | value has been initialized.                |
/// |          | Create an object of the structure (s).              |                                            |
/// |          | Create an instance of Span class with ara core Byte |                                            |
/// |          | (writeable_bytes2).                                 |                                            |
/// |          | Create a Span instance using MakeSpan method with   |                                            |
/// |          | customized Structure (s).                           |                                            |
/// |          | Check whether the value of writeable_bytes2 at 0th  | The structure's 0th & 1st index is same as |
/// |          | index is same as the structure's first data and 1st | writeable_bytes2's 0th & 1st index.        |
/// |          | index is same as the structure's second data.       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Reassign the 1st index value in structure to a new  | The value of structure has been reassigned.|
/// |          | value (12).                                         |                                            |
/// |          | Recreate a new Span instance with the updated value | A new Span instance has been created with  |
/// |          | (writeable_bytes3). Check whether the 1st index of  | updated value and the 1st index of new span|
/// |          | writeable_bytes3 is same as structure's 1st index.  | instance is same as structure's 1st index. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Update the writeable_bytes3's 0th index with a new  | The writeable_bytes3's 0th index is updated|
/// |          | value (34).                                         | with a new value.                          |
/// |          | Check whether the new value is same as the 0th index| Writing in a Span instance is succesfully  |
/// |          | of writeable_bytes3.                                | tested and hence Span class is writable.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_WritableSpanBytesFromSpanClass_Success) {
    int32_t buffer[2] = {42, 43};
    const Span<ara::core::Byte> writeable_bytes1 = ara::core::as_writable_bytes(Span<int>{buffer});
    EXPECT_THAT(writeable_bytes1,
                ElementsAre(ara::core::Byte{42}, ara::core::Byte{0}, ara::core::Byte{0}, ara::core::Byte{0},
                            ara::core::Byte{43}, ara::core::Byte{0}, ara::core::Byte{0}, ara::core::Byte{0}));

    struct MyStruct {
        uint8_t a{7};
        uint8_t b{2};
    };

    MyStruct s;
    const Span<ara::core::Byte> writeable_bytes2 = ara::core::as_writable_bytes(ara::core::MakeSpan(&s, sizeof(s)));
    EXPECT_THAT(writeable_bytes2[0], ara::core::Byte{7});
    EXPECT_THAT(writeable_bytes2[1], ara::core::Byte{2});

    int32_t a[1] = {12};
    const Span<ara::core::Byte> writeable_bytes3 = ara::core::as_writable_bytes(Span<int>{a});
    EXPECT_THAT(writeable_bytes3[0], ara::core::Byte{12});
    writeable_bytes3[0] = ara::core::Byte{34};
    EXPECT_THAT(writeable_bytes3[0], ara::core::Byte{34});
}
}  // namespace core_span_ut
