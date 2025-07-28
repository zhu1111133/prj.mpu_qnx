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

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

namespace core_span_ut {
/// @brief Unit/Component/Binary Tests of Span class
///
/// @page SpanUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: SpanTest
///     :id: TS_UT_TS_CT_TS_BT_SPAN
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_SPAN
///     :tests: SWS_CORE_01970, SWS_CORE_01959, SWS_CORE_01960, SWS_CORE_01941, SWS_CORE_01969, SWS_CORE_01971, SWS_CORE_01942, SWS_CORE_01967, SWS_CORE_01969, SWS_CORE_01943,
///             SWS_CORE_01944, SWS_CORE_01945, SWS_CORE_01946, SWS_CORE_01953, SWS_CORE_01954, SWS_CORE_01947, SWS_CORE_01948, SWS_CORE_01949, SWS_CORE_01952, SWS_CORE_01950,
///             SWS_CORE_01961, SWS_CORE_01962, SWS_CORE_01963, SWS_CORE_01964, SWS_CORE_01965, SWS_CORE_01966, SWS_CORE_01990, SWS_CORE_01991, SWS_CORE_01992, SWS_CORE_01993,
///             SWS_CORE_01994, SWS_CORE_01980, SWS_CORE_01981, SWS_CORE_01914, SWS_CORE_01915, SWS_CORE_01916, SWS_CORE_01917, SWS_CORE_01918, SWS_CORE_01919, SWS_CORE_01920,
///             SWS_CORE_01921, SWS_CORE_01922, SWS_CORE_01923, SWS_CORE_01931, SWS_CORE_01901, SWS_CORE_01911, SWS_CORE_01912, SWS_CORE_01951, SWS_CORE_01968, SWS_CORE_01972,
///             SWS_CORE_01973, SWS_CORE_01974, SWS_CORE_01975, SWS_CORE_01976, SWS_CORE_01977, SWS_CORE_01978, SWS_CORE_01979, SWS_CORE_01900, SC_ARA_CORE_STATICVIEW,
///             SB_CORETYPES, PUB_CORE_SPAN_INTERFACE
///     :tags: test_req_based, test_interface, test_boundary, test_fault_inj
///
///      **Test Goal:**
///
///          Verify the behaviour of the Span data-type implementation. All members and methods of the class are tested.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: SpanUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the basic operations on Span instance constructed from pointer & size.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::Span(pointer ptr, size_type count)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstructFromPointerWithSize_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault injection & Interface based test for :need:`SWS_CORE_01942`, :need:`SWS_CORE_01971`, :need:`SWS_CORE_01967` and :need:`SWS_CORE_01969`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two integer arrays (buffer & cbuffer) &      | Two integer array is created & initialized.|
/// |          | assign some values to it.                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int (sp1).       | An instance of Span is created and         |
/// |          | Initialize sp1 with value of buffer.                | Initialized with buffer data.              |
/// |          | Check whether sp1 is not empty & contains the buffer| The sp1 is not empty.                      |
/// |          | data.                                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an instance of Span of type int (sp2).       | An instance of Span is created and         |
/// |          | Initialize sp2 with value of buffer.                | Initialized with buffer data.              |
/// |          | Check whether sp2 is empty or not.                  | The sp2 is not empty & contains the buffer |
/// |          |                                                     | data.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an instance of Span of type int (sp3).       | An instance of Span is created and         |
/// |          | Initialize sp3 with value of buffer.                | Initialized with buffer data.              |
/// |          | Check whether sp3 is empty or not.                  | The sp3 is not empty & contains the buffer |
/// |          |                                                     | data.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Try to construct a Span with a size parameter that  | The program aborts                         |
/// |          | differs from the extent template parameter          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create an instance of Span of type int (sp4).       | An instance of Span is created and         |
/// |          | Initialize sp4 with value of cbuffer.               | Initialized with buffer data.              |
/// |          | Check whether sp4 is empty or not.                  | The sp4 is not empty & contains the cbuffer|
/// |          |                                                     | data.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstructFromPointerWithSize_Success) {
    int buffer[4] = {1, 2, 3, 4};
    int const cbuffer[4] = {10, 11, 12, 13};

    Span<int> sp1(&buffer[0], 4);
    EXPECT_THAT(sp1, Not(IsEmpty()));
    ASSERT_FALSE(sp1.empty());
    EXPECT_THAT(sp1.data(), NotNull());
    EXPECT_THAT(sp1.size(), Eq(4));
    EXPECT_THAT(sp1, ElementsAre(1, 2, 3, 4));

    Span<int> sp2(&buffer[0], 3);
    EXPECT_THAT(sp2, Not(IsEmpty()));
    EXPECT_THAT(sp2.data(), NotNull());
    EXPECT_THAT(sp2.size(), Eq(3));
    EXPECT_THAT(sp2, ElementsAre(1, 2, 3));

    Span<int, 3> sp3(&buffer[1], 3);
    EXPECT_THAT(sp3, Not(IsEmpty()));
    EXPECT_THAT(sp3.data(), NotNull());
    EXPECT_THAT(sp3.size(), Eq(3));
    EXPECT_THAT(sp3, ElementsAre(2, 3, 4));

    // Helper function for calling a multi-argument constructor that assert()s.
    // The EXPECT_DEATH() macro cannot cope with the ctor call we need here
    // because of the commas contained therein.
    auto f = [&buffer] { Span<int, 4> sp(&buffer[0], 3); };
    EXPECT_DEATH(f(), "Constructor - Extent inconsistent with count");

    Span<int const, 3> sp4(&cbuffer[1], 3);
    EXPECT_THAT(sp4, ElementsAre(11, 12, 13));

    // Span<int, 3> sp5(&cbuffer[1], 3);  // shall not compile!
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that constructing a Span instance from pointer & size fails when size is inconsistent with extent.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::Span(pointer ptr, size_type count)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstructorPointerAndSizeAbortDueToInconsistentExtent_FailingConstructor)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Fault injection based test for :need:`SWS_CORE_01942`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an integer arrays (buffer) & assign some     | An integer array is created & initialized. |
/// |          | values to it.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int (sp1) with 7 | An instance of Span is created and         |
/// |          | elements. Initialize sp1 with value of buffer from  | Initialized with buffer data.              |
/// |          | 0th index till count (4).                           |                                            |
/// |          | Check whether sp1 when created, fails and exit is   | The Exit call has been triggered when sp1  |
/// |          | called.                                             | is created and initialized with buffer data|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstructorPointerAndSizeAbortDueToInconsistentExtent_FailingConstructor) {
    signal(SIGABRT, &abort_handler);

    auto failing_constructor = []() {
        int buffer[4] = {1, 2, 3, 4};
        Span<int, 7> sp1(&buffer[0], 4);
    };

    EXPECT_EXIT(failing_constructor(), testing::KilledBySignal(SIGABRT),
                "\\[core-types\\]\\[Span<T>\\]\\[FATAL\\] Constructor - Extent inconsistent with count");
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the basic operations on Span instance constructed from start & end pointer.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::Span(pointer firstElem, pointer lastElem)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstructFromStartEndPointer_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault injection & Interface based test for :need:`SWS_CORE_01943`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two integer arrays (buffer & cbuffer) &      | Two integer array is created & initialized.|
/// |          | assign some values to it.                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int (sp1).       | An instance of Span is created and         |
/// |          | Initialize sp1 with value of buffer from element 0  | Initialized with the same buffer data.     |
/// |          | to 4. Check whether sp1 has the same buffer data.   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an instance of Span of type int (sp2).       | An instance of Span is created and         |
/// |          | Initialize sp2 with value of buffer from element 0  | Initialized with the same buffer data.     |
/// |          | to 3. Check whether sp2 has the same buffer data.   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an instance of Span of type int (sp3).       | An instance of Span is created and         |
/// |          | Initialize sp3 with value of buffer from element 1  | Initialized with the same buffer data.     |
/// |          | to 4. Check whether sp3 has the same buffer data.   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Try to construct a Span with a size that            | The program aborts                         |
/// |          | differs from the extent template parameter          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create an instance of Span of type int (sp4).       | An instance of Span is created and         |
/// |          | Initialize sp4 with value of cbuffer from element 1 | Initialized with the same cbuffer data.    |
/// |          | to 4. Check whether sp4 has the same cbuffer data.  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstructFromStartEndPointer_Success) {
    int buffer[4] = {1, 2, 3, 4};
    int const cbuffer[4] = {10, 11, 12, 13};

    Span<int> sp1(&buffer[0], &buffer[4]);
    EXPECT_THAT(sp1, ElementsAre(1, 2, 3, 4));

    Span<int> sp2(&buffer[0], &buffer[3]);
    EXPECT_THAT(sp2, ElementsAre(1, 2, 3));

    Span<int, 3> sp3(&buffer[1], &buffer[4]);
    EXPECT_THAT(sp3, ElementsAre(2, 3, 4));

    auto f = [&buffer] { Span<int, 4> sp(&buffer[0], &buffer[3]); };
    EXPECT_DEATH(f(), "Constructor - Extent inconsistent with count");

    Span<int const, 3> sp4(&cbuffer[1], &cbuffer[4]);
    EXPECT_THAT(sp4, ElementsAre(11, 12, 13));

    // Span<int, 3> sp5(&cbuffer[1], &cbuffer[4]);  // shall not compile!
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that constructing a Span instance from start & end pointer fails when the order of pointers is wrong.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::Span(pointer firstElem, pointer lastElem)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstructorStartEndPtrAbortDueToNegativeDifference_FailingConstructor)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Fault injection based test for :need:`SWS_CORE_01943`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an integer arrays (buffer) & assign some     | An integer array is created & initialized. |
/// |          | values to it.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int (sp1).       | An instance of Span is created and         |
/// |          | Initialize sp1 with value of buffer from the end    | Initialized with buffer data.              |
/// |          | pointer till the first pointer (buffer[0]).         |                                            |
/// |          | Check whether sp1 when created, fails and exit is   | The Exit call has been triggered when sp1  |
/// |          | called.                                             | is created and initialized with buffer data|
/// |          |                                                     | as the second pointer is smaller than the  |
/// |          |                                                     | first pointer.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstructorStartEndPtrAbortDueToNegativeDifference_FailingConstructor) {
    signal(SIGABRT, &abort_handler);

    auto failing_constructor = []() {
        int buffer[4] = {1, 2, 3, 4};
        Span<int> sp1(&buffer[4], &buffer[0]);
    };

    EXPECT_EXIT(failing_constructor(), testing::KilledBySignal(SIGABRT),
                "\\[core-types\\]\\[Span<T>\\]\\[FATAL\\] Constructor - End pointer smaller than Start pointer");
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the basic operations on Span instance constructed from a raw array.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::Span(element_type (&arr)[N])``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstructFromRawArray_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01944`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two integer arrays (buffer & cbuffer) &      | Two integer array is created & initialized.|
/// |          | assign some values to it. Cbuffer is a const int.   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int (sp1).       | An instance of Span is created (sp1) and   |
/// |          | Initialize sp1 with value of buffer.                | Initialized with the same buffer data.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an instance of Span of type int const (sp2). | An instance of Span is created (sp2) and   |
/// |          | Initialize sp2 with value of buffer.                | Initialized with the same buffer data.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an instance of Span of type int (sp3).       | An instance of Span is created (sp3) and   |
/// |          | Initialize sp3 with value of const buffer (cbuffer).| Initialized with the same cbuffer data.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Create an instance of Span of type int (sp5) of 4   | An instance of Span (sp5) is created and   |
/// |          | elements. Initialize sp5 with value of buffer.      | Initialized with the same buffer data.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create an instance of Span of type const int (sp6)  | An instance of Span (sp6) is created and   |
/// |          | of 4 elements. Initialize sp6 with value of cbuffer.| Initialized with the same cbuffer data.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstructFromRawArray_Success) {
    int buffer[4] = {1, 2, 3, 4};
    int const cbuffer[4] = {10, 11, 12, 13};

    Span<int> sp1(buffer);
    EXPECT_THAT(sp1, ElementsAre(1, 2, 3, 4));

    Span<int const> sp2(buffer);
    EXPECT_THAT(sp2, ElementsAre(1, 2, 3, 4));

    Span<int const> sp3(cbuffer);
    EXPECT_THAT(sp3, ElementsAre(10, 11, 12, 13));

    // Span<int> sp4(cbuffer);  // shall not compile!

    Span<int, 4> sp5(buffer);
    EXPECT_THAT(sp5, ElementsAre(1, 2, 3, 4));

    Span<int const, 4> sp6(cbuffer);
    EXPECT_THAT(sp6, ElementsAre(10, 11, 12, 13));

    // Span<int, 5> sp7(buffer);  // shall not compile (mismatching size)

    // Span<int const, 5> sp8(cbuffer);  // shall not compile (mismatching size)
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the basic operations on Span instance constructed from an ``ara::core::Array``.
///
/// *Methods under Test:*
///
/// ``template <typename U, std::size_t N> ara::core::Span::Span(Array<U, N>& arr)``
///
/// ``template <typename U, std::size_t N> ara::core::Span::Span(Array<U, N> const& arr)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstructFromArrayClass_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01945` and :need:`SWS_CORE_01946`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two ara core arrays (array & carray) with 4  | Two ara core array is created &            |
/// |          | elements & assign some values to it. carray is a    | initialized.                               |
/// |          | const int array.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int (sp1).       | An instance of Span is created (sp1) and   |
/// |          | Initialize sp1 with value of array.                 | Initialized with the same array data.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an instance of Span of type int const (sp2). | An instance of Span is created (sp2) and   |
/// |          | Initialize sp2 with value of array.                 | Initialized with the same array data.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an instance of Span of type const int (sp3). | An instance of Span is created (sp3) and   |
/// |          | Initialize sp3 with value of const array (carray)   | Initialized with the same carray data.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Create an instance of Span of type int (sp4) of 4   | An instance of Span (sp4) is created and   |
/// |          | elements. Initialize sp4 with value of array.       | Initialized with the same array data.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create an instance of Span of type const int (sp5)  | An instance of Span (sp5) is created and   |
/// |          | of 4 elements. Initialize sp5 with value of carray. | Initialized with the same carray data.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstructFromArrayClass_Success) {
    ara::core::Array<int, 4> array{1, 2, 3, 4};
    ara::core::Array<int, 4> const carray{10, 11, 12, 13};

    Span<int> sp1(array);
    EXPECT_THAT(sp1, ElementsAre(1, 2, 3, 4));

    Span<int const> sp2(array);
    EXPECT_THAT(sp2, ElementsAre(1, 2, 3, 4));

    Span<int const> sp3(carray);
    EXPECT_THAT(sp3, ElementsAre(10, 11, 12, 13));

    Span<int, 4> sp4(array);
    EXPECT_THAT(sp4, ElementsAre(1, 2, 3, 4));

    Span<int const, 4> sp5(carray);
    EXPECT_THAT(sp5, ElementsAre(10, 11, 12, 13));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the basic operations on Span instance constructed from a ``std::array``.
///
/// *Methods under Test:*
///
/// ``template <typename U, std::size_t N> ara::core::Span::Span(std::array<U, N>& arr)``
///
/// ``template <typename U, std::size_t N> ara::core::Span::Span(std::array<U, N> const& arr)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstructFromArrayClass_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01953` and :need:`SWS_CORE_01954`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two std arrays (array & carray) with 4       | Two std arrays are created & initialized.  |
/// |          | elements & assign some values to it. carray is a    |                                            |
/// |          | const int array.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int (sp1).       | An instance of Span is created (sp1) and   |
/// |          | Initialize sp1 with value of array.                 | Initialized with the same array data.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an instance of Span of type int const (sp2). | An instance of Span is created (sp2) and   |
/// |          | Initialize sp2 with value of array.                 | Initialized with the same array data.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an instance of Span of type const int (sp3). | An instance of Span is created (sp3) and   |
/// |          | Initialize sp3 with value of const array (carray).  | Initialized with the same carray data.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Create an instance of Span of type int (sp4) of 4   | An instance of Span (sp4) is created and   |
/// |          | elements. Initialize sp4 with value of array.       | Initialized with the same array data.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create an instance of Span of type const int (sp5)  | An instance of Span (sp5) is created and   |
/// |          | of 4 elements. Initialize sp5 with value of carray. | Initialized with the same carray data.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstructFromStdArrayClass_Success) {
    std::array<int, 4> array{1, 2, 3, 4};
    std::array<int, 4> const carray{10, 11, 12, 13};

    Span<int> sp1(array);
    EXPECT_THAT(sp1, ElementsAre(1, 2, 3, 4));

    Span<int const> sp2(array);
    EXPECT_THAT(sp2, ElementsAre(1, 2, 3, 4));

    Span<int const> sp3(carray);
    EXPECT_THAT(sp3, ElementsAre(10, 11, 12, 13));

    Span<int, 4> sp4(array);
    EXPECT_THAT(sp4, ElementsAre(1, 2, 3, 4));

    Span<int const, 4> sp5(carray);
    EXPECT_THAT(sp5, ElementsAre(10, 11, 12, 13));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the basic operations on Span instance constructed from a Container type (``Vector``).
///
/// *Methods under Test:*
///
/// ``template <typename Container> ara::core::Span::Span(Container& cont)``
///
/// ``template <typename Container> ara::core::Span::Span(Container const& cont)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstructFromArrayClass_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01947` and :need:`SWS_CORE_01948`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two ara core Vector (vec & cvec) with 4      | Two ara core vectors are created &         |
/// |          | elements & assign some values to it. cvec is a const| initialized.                               |
/// |          | int vector.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int (sp1).       | An instance of Span is created (sp1) and   |
/// |          | Initialize sp1 with value of vector.                | Initialized with the same vector data.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an instance of Span of type int const (sp2). | An instance of Span is created (sp2) and   |
/// |          | Initialize sp2 with value of vector. Verify with    | Initialized with the same vector data.     |
/// |          | the Expect call.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an instance of Span of type const int (sp3). | An instance of Span is created (sp3) and   |
/// |          | Initialize sp3 with value of const vector (cvec).   | Initialized with the same cvec data.       |
/// |          | Verify with the Expect call.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Create an instance of Span of type int (sp6).       | An instance of Span (sp4) is created and   |
/// |          | Initialize sp6 with value of vector (vec). Verify   | Initialized with the same vector data.     |
/// |          | with the Expect call.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create an instance of Span of type int (sp7) of 4   | An instance of Span (sp7) is created and   |
/// |          | elements. Initialize sp7 with value of vector (vec).| Initialized with the same vector data.     |
/// |          | Verify with the Expect call.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Create an instance of Span of type int (sp8) of 2   | An instance of Span (sp8) is created and   |
/// |          | elements. Initialize sp8 with value of vector (vec).| Initialized with the same vector data.     |
/// |          | Verify with the Expect call.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, ConstructFromContainer) {
    ara::core::Vector<int> vec{1, 2, 3, 4};
    ara::core::Vector<int> const cvec{10, 11, 12, 13};

    Span<int> sp1(vec);
    EXPECT_THAT(sp1, ElementsAre(1, 2, 3, 4));

    Span<int const> sp2(vec);
    EXPECT_THAT(sp2, ElementsAre(1, 2, 3, 4));

    Span<int const> sp3(cvec);
    EXPECT_THAT(sp3, ElementsAre(10, 11, 12, 13));

    // Span<int> sp4(cvec);    // shall not compile!
    // Span<int, 4> sp5(vec);  // shall not compile!

    Span<int> sp6(vec.data(), vec.size());
    EXPECT_THAT(sp6, ElementsAre(1, 2, 3, 4));

    Span<int, 4> sp7(vec.data(), 4);
    EXPECT_THAT(sp7, ElementsAre(1, 2, 3, 4));

    Span<int, 2> sp8(vec.data(), 2);
    EXPECT_THAT(sp8, ElementsAre(1, 2));
}

struct MyMinimalContainer {
    using pointer = int*;

    int buf[4] = {1, 2, 3, 4};

    int const* data() const {
        return buf;
    }
    int* data() {
        return buf;
    }

    size_t size() const {
        return 4;
    }
};

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the construction of Span class using a custom Container is successful.
///
/// *Methods under Test:*
///
/// ``template <typename Container> ara::core::Span::Span(Container& cont)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstructFromCustomContainer_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01947`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a custom Container (MyMinimalContainer) with | A custom Container has been created and    |
/// |          | few member functions and an integer array (buff).   | array & member functions has been defined. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of custom Container (cont).      | An instance of custom Container is created |
/// |          | Create an instance of Span class (sp1) of integer   | A span instance has been created and has is|
/// |          | types. Initialize sp1 with the value of cont.       | initialized with Container data.           |
/// |          | Check whether the Span value is equal to the        | The Span value is equal to the value of    |
/// |          | Container value.                                    | Container.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstructFromCustomContainer_Success) {
    MyMinimalContainer cont;

    Span<int> sp1(cont);
    EXPECT_THAT(sp1, ElementsAre(1, 2, 3, 4));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the construction of Span class using a const custom Container is successful.
///
/// *Methods under Test:*
///
/// ``template <typename Container> ara::core::Span::Span(Container const& cont)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConstructFromConstCustomContainer_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01948`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a custom Container (MyMinimalContainer) with | A custom Container has been created and    |
/// |          | few member functions and an integer array (buff).   | array & member functions has been defined. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of const custom Container (cont).| An instance of custom Container is created |
/// |          | Create an instance of Span class (sp1) of integer   | A span instance has been created and has is|
/// |          | const types. Initialize sp1 with the value of cont. | initialized with Container data.           |
/// |          | Check whether the Span value is equal to the        | The Span value is equal to the value of    |
/// |          | Container value.                                    | Container.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConstructFromConstCustomContainer_Success) {
    MyMinimalContainer const cont;

    Span<int const> sp1(cont);
    EXPECT_THAT(sp1, ElementsAre(1, 2, 3, 4));

    // Span<int> sp2(cont);  // shall not compile!
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the functionality of the ``Span`` copy constructor and copy assignment operator.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::Span(Span const& other)``
///
/// ``ara::core::Span& ara::core::Span::operator=(Span const& other)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_CopyConstructAndAssign_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01949` and :need:`SWS_CORE_01952`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two integer arrays (buffer & tmp) of 4       | Two integer array is created & initialized.|
/// |          | elements & assign some values to it.                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int (sp1). Create| Three instances of Span are created (sp1,  |
/// |          | another instance of Span of type int (sp2). Init    | sp2 & sp4).                                |
/// |          | sp2 with value of buffer. Create the 3rd instance of| sp1 is an empty instance.                  |
/// |          | Span class (sp4) and initialize it(copy constructor)| sp2 is initialized with the buffer data.   |
/// |          | with sp2. Check with the expect call whether the    | sp4 is initialized with the same buffer    |
/// |          | value of sp4 is equal to that of sp2.               | as sp2. This is confirmed with the expect  |
/// |          |                                                     | call.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign the value of sp1 to sp4 and check whether it | The assigned value (sp4) is now empty.     |
/// |          | is empty or not using an expect call.               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an instance of Span of type int with 4       | Three instances of Span are created (sp6,  |
/// |          | elements (sp6). Initialize it with buffer value.    | sp7 & sp8).                                |
/// |          | Create another instance of Span of type int with 4  | sp6 is initialized with buffer data.       |
/// |          | elements (sp7).Initialize sp7 with value of tmp.    | sp7 is initialized with the tmp data.      |
/// |          | Create the 3rd instance of Span class (sp8) and     | sp8 is initialized with the same buffer as |
/// |          | initialize it with sp6. Check with the expect call  | sp6. This is confirmed with the expect     |
/// |          | whether the value of sp8 is equal to that of sp6.   | call.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Assign the value of sp7 to sp8 and check whether it | The assigned value (sp8) is now updated    |
/// |          | is updated or not using an expect call.             | with the value of sp7.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create two const integer arrays (cbuffer & ctmp) of | Two const integer array is created &       |
/// |          | 4 elements & assign some values to it.              | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Create an instance of Span of type int const (sp10).| Three instances of Span are created (sp10, |
/// |          | Create another instance of Span of type int const   | sp11 & sp12).                              |
/// |          | (sp11). Initialize sp11 with value of cbuffer.Create| sp10 is an empty instance.                 |
/// |          | the 3rd instance of Span class (sp12) and initialize| sp11 is initialized with the cbuffer data. |
/// |          | it with sp11. Check with the expect call whether the| sp12 is initialized with the same cbuffer  |
/// |          | value of sp12 is equal to that of sp11.             | as sp11. This is confirmed with the expect |
/// |          |                                                     | call.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  8       | Assign the value of sp12 to sp10 and check whether  | The assigned value (sp12) is now empty.    |
/// |          | it is empty or not using an expect call.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  9       | Create an instance of Span of type int with 4       | Three instances of Span are created (sp13, |
/// |          | elements (sp13). Initialize it with cbuffer value.  | sp14 & sp15).                              |
/// |          | Create another instance of Span of type int with 4  | sp13 is initialized with cbuffer data.     |
/// |          | elements (sp14).Initialize sp14 with value of ctmp. | sp14 is initialized with the ctmp data.    |
/// |          | Create the 3rd instance of Span class (sp15) and    | sp15 is initialized with the same cbuffer  |
/// |          | initialize it with sp13. Check with the expect call | as sp13. This is confirmed with the expect |
/// |          | whether the value of sp15 is equal to that of sp13. | call.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  10      | Assign the value of sp14 to sp15 and check whether  | The assigned value (sp15) is now updated   |
/// |          | it is updated or not using an expect call.          | with the value of sp14.                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_CopyConstructAndAssign_Success) {
    // non-const items, dynamic extent

    int buffer[4] = {1, 2, 3, 4};
    int tmp[4] = {5, 6, 7, 8};

    Span<int> sp1;
    Span<int> sp2(buffer);

    Span<int> sp4(sp2);
    EXPECT_THAT(sp4, ElementsAre(1, 2, 3, 4));

    sp4 = sp1;
    EXPECT_THAT(sp4, IsEmpty());

    // non-const items, static extent

    Span<int, 4> sp6(buffer);
    Span<int, 4> sp7(tmp);

    Span<int, 4> sp8(sp6);
    EXPECT_THAT(sp8, ElementsAre(1, 2, 3, 4));

    sp8 = sp7;
    EXPECT_THAT(sp8, ElementsAre(5, 6, 7, 8));

    // const items, dynamic extent

    int const cbuffer[4] = {10, 11, 12, 13};
    int const ctmp[4] = {5, 6, 7, 8};

    Span<int const> sp10;
    Span<int const> sp11(cbuffer);

    Span<int const> sp12(sp11);
    EXPECT_THAT(sp12, ElementsAre(10, 11, 12, 13));

    sp12 = sp10;
    EXPECT_THAT(sp12, IsEmpty());

    // const items, static extent

    Span<int const, 4> sp13(cbuffer);
    Span<int const, 4> sp14(ctmp);

    Span<int const, 4> sp15(sp13);
    EXPECT_THAT(sp15, ElementsAre(10, 11, 12, 13));

    sp15 = sp14;
    EXPECT_THAT(sp15, ElementsAre(5, 6, 7, 8));
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the basic operations on a cv-qualified ``Span`` instance constructed from another ``Span``.
///
/// *Methods under Test:*
///
/// ``template <typename U, std::size_t N> ara::core::Span::Span(Span<U,N> const& other)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_ConvertingConstruct_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01949` and :need:`SWS_CORE_01950`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an integer array (buffer) of 4 elements.     | An integer array is created & initialized. |
/// |          | Assign some values to it.                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of Span of type int(sp1) with 4  | Five instances of Span are created (sp1,sp2|
/// |          | elements & assign buffer to it. Create another      | sp5, sp6 & sp10).                          |
/// |          | instance of Span of type int(sp2).Initialize it with| sp1 is initialized with buffer data.       |
/// |          | the value of buffer. Create the 3rd instance of Span| sp2 is initialized with the buffer data.   |
/// |          | Span class (sp5). Create another instance of Span   | sp5 is an empty span instance.             |
/// |          | class (sp6) with 0 elements.                        | sp6 is also an empty span instance.        |
/// |          | Create the 5th instance of Span class of int type   | sp10 is initialized with the same buffer   |
/// |          | (sp10). Initialize sp10 with sp1. Check with the    | as sp1. This is confirmed with the expect  |
/// |          | expect call whether the value of sp10 is equal to   | call.                                      |
/// |          | that of sp1.                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an instance of Span of type int const (sp11).| An instances of Span is created (sp11) &   |
/// |          | Initialize it with sp2 value. Check with the expect | is equals to sp2.                          |
/// |          | call whether the value of sp11 is equal to sp2.     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create another instance of Span of type int const   | An instances of Span is created (sp11) & is|
/// |          | (sp12) & initialize it with sp1. Check with the     | equals to sp2.                             |
/// |          | expect call whether value of sp12 is equals to sp1. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Create an instance of Span of type int with 4       | An instance of Span is created (sp13) &  is|
/// |          | elements (sp13). Initialize it with sp1. Check with | equals to sp2.                             |
/// |          | the expect call whether the value of sp15 is equal  |                                            |
/// |          | to that of sp1.                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create another instance of Span of type int (sp14)  | An instances of Span is created (sp14) & is|
/// |          | & initialize it with sp6. Check with the expect call| equals empty.                              |
/// |          | whether value of sp14 is empty or not.              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Create another instance of Span of type int const   | An instances of Span is created (sp15) & is|
/// |          | (sp15) & initialize it with sp5. Check with the     | equals empty.                              |
/// |          | expect call whether value of sp14 is empty or not.  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SpanTest, Span_ConvertingConstruct_Success) {
    int buffer[4] = {1, 2, 3, 4};
    Span<int, 4> sp1(buffer);
    Span<int> sp2(buffer);
    Span<int> sp5;
    Span<int, 0> sp6;

    Span<int> sp10(sp1);
    EXPECT_THAT(sp10, ElementsAre(1, 2, 3, 4));

    Span<int const> sp11(sp2);
    EXPECT_THAT(sp11, ElementsAre(1, 2, 3, 4));

    Span<int const> sp12(sp1);
    EXPECT_THAT(sp12, ElementsAre(1, 2, 3, 4));

    Span<int const, 4> sp13(sp1);
    EXPECT_THAT(sp13, ElementsAre(1, 2, 3, 4));

    Span<int> sp14(sp6);
    EXPECT_THAT(sp14, IsEmpty());

    Span<int const> sp15(sp5);
    EXPECT_THAT(sp15, IsEmpty());

    // Span<int, 4> sp14(sp2);  // shall not compile!
    // Span<int const, 4> sp15(sp2);  // shall not compile!
}

/// @page SpanUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of then ``Span`` class Destructor.
///
/// *Methods under Test:*
///
/// ``ara::core::Span::~Span()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_span_ut::TEST(SpanTest, Span_DestructorTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01951`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a structure (DtorTest). Create a static bool | A structure is created. A boolean variable |
/// |          | variable (dtor_was_called) and set it to false by   | is created and initialized to false.       |
/// |          | default.                                            |                                            |
/// |          | In the destructor of the struct, reset the          |                                            |
/// |          | dtor_was_called value to true.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Vector with DtorTest structure.  | A vector instance has been created. A span |
/// |          | Create an ara core Span with Vector.                | instance is created and span is not empty  |
/// |          | Check if the Span class is not empty when called    | when called before destructor, the boolean |
/// |          | before calling destructor.                          | (dtor_was_called) is false at this place.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | When the span object goes out of scope, check for   | The boolean value (dtor_was_called) is true|
/// |          | the boolean value (dtor_was_called) is true which   | when the destructor is called.             |
/// |          | confirms that the destructor has been called        |                                            |
/// |          | successfully.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

struct DtorTest {
    ~DtorTest() {
        dtor_was_called = true;
    }
    static bool dtor_was_called;
};

bool DtorTest::dtor_was_called = false;

TEST(SpanTest, Span_DestructorTest_Success) {
    {
        ara::core::Vector<DtorTest> vector{DtorTest()};
        ara::core::Span<DtorTest> span(vector);
        EXPECT_FALSE(span.empty());
        DtorTest::dtor_was_called = false;
    }
    EXPECT_TRUE(DtorTest::dtor_was_called);
}
}  // namespace core_span_ut

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    signal(SIGABRT, &abort_handler);
    return RUN_ALL_TESTS();
}
