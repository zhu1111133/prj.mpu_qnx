/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <limits>
#include <type_traits>

#include "ara/core/array.h"
#include "ara/core/vector.h"
#include "gmock/gmock-matchers.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

//#define constexpr Workaround not possible due to SWS_CORE_01901
#include "ara/core/span.h"
//#undef constexpr

using ::testing::ElementsAre;
using ::testing::Eq;
using ::testing::Ge;
using ::testing::Gt;
using ::testing::IsEmpty;
using ::testing::IsNull;
using ::testing::Le;
using ::testing::Lt;
using ::testing::Not;
using ::testing::NotNull;
using ::testing::SizeIs;
using ::testing::StartsWith;

using ara::core::dynamic_extent;
using ara::core::Span;

#ifndef NDEBUG
#define NDEBUG
#endif  // NDEBUG

// TODO: already tested and worked with ara::core::abort. Reenable it next time when ara::core::Abort is used in span
// // NOTE: linker stub for ara::core::Abort
// namespace ara {
//     namespace core {
//         void Abort(char const* /*text*/) noexcept {
//             std::abort();
//         }
//     }
// }

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

/// @brief Unit Test of class Span
///
/// @defgroup Span_Unit_Test Span Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: SpanTest
///     :id: TS_UNIT_SPAN
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_SPAN
///     :tests: SWS_CORE_01970, SWS_CORE_01959, SWS_CORE_01960, SWS_CORE_01941, SWS_CORE_01969, SWS_CORE_01971, SWS_CORE_01942, SWS_CORE_01967, SWS_CORE_01969, SWS_CORE_01943,
///             SWS_CORE_01944, SWS_CORE_01945, SWS_CORE_01946, SWS_CORE_01953, SWS_CORE_01954, SWS_CORE_01947, SWS_CORE_01948, SWS_CORE_01949, SWS_CORE_01952, SWS_CORE_01950,
///             SWS_CORE_01961, SWS_CORE_01962, SWS_CORE_01963, SWS_CORE_01964, SWS_CORE_01965, SWS_CORE_01966, SWS_CORE_01990, SWS_CORE_01991, SWS_CORE_01992, SWS_CORE_01993,
///             SWS_CORE_01994, SWS_CORE_01980, SWS_CORE_01981, SWS_CORE_01914, SWS_CORE_01915, SWS_CORE_01916, SWS_CORE_01917, SWS_CORE_01918, SWS_CORE_01919, SWS_CORE_01920,
///             SWS_CORE_01921, SWS_CORE_01922, SWS_CORE_01923, SWS_CORE_01931, SWS_CORE_01901, SWS_CORE_01911, SWS_CORE_01912, SWS_CORE_01951, SWS_CORE_01968, SWS_CORE_01972,
///             SWS_CORE_01973, SWS_CORE_01974, SWS_CORE_01975, SWS_CORE_01976, SWS_CORE_01977, SWS_CORE_01978, SWS_CORE_01979, SWS_CORE_01900, SC_ARA_CORE_Span
///
///     **Test Scope**
///
///     Verify the behaviour of Span class. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: Span_UT_Test_Cases
///         :project: ara-core

/// @endverbatim

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of array index operator to retrieve the Span elements.
///
/// @endverbatim

TEST(SpanTest, createVectorSpan) {
    std::size_t this_blocksize = 5;
    std::vector<char> block_data(this_blocksize);
    ara::core::Span<char> writeSpan(&block_data[0], this_blocksize);

    writeSpan[0] = 'y';
    writeSpan[1] = 'o';

    EXPECT_EQ(block_data[0], 'y');
    EXPECT_EQ(block_data[1], 'o');
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of front and back to retrieve the Span elements.
///
/// @endverbatim

TEST(SpanTest, accessValueSpan) {
    int buffer[4] = {1, 2, 3, 4};
    Span<int> sp1(&buffer[0], &buffer[4]);
    EXPECT_EQ(sp1.front(), 1);
    EXPECT_EQ(sp1.back(), 4);
    Span<int> sp2;  // empty span should terminated
    EXPECT_DEATH(sp2.front(), "");
    EXPECT_DEATH(sp2.back(), "");
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the static type-trait property extent of the Span class.
///
/// @endverbatim

TEST(SpanTest, StaticTypeProperties) {
    std::ptrdiff_t ex1 = Span<int>::extent;
    EXPECT_THAT(ex1, Eq(dynamic_extent));

    std::ptrdiff_t ex2 = Span<int, dynamic_extent>::extent;
    EXPECT_THAT(ex2, Eq(dynamic_extent));

    std::ptrdiff_t ex3 = Span<int, 0>::extent;
    EXPECT_THAT(ex3, Eq(0));

    std::ptrdiff_t ex4 = Span<int, 42>::extent;
    EXPECT_THAT(ex4, Eq(42));
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the basic operations on default constructed Span instance.
///
/// @endverbatim

TEST(SpanTest, DefaultConstructor) {
    Span<int> sp1;
    EXPECT_THAT(sp1, IsEmpty());
    ASSERT_TRUE(sp1.empty());
    EXPECT_THAT(sp1.size(), Eq(0));
    EXPECT_THAT(sp1.data(), IsNull());

    Span<int, 0> sp2;
    EXPECT_THAT(sp2, IsEmpty());
    EXPECT_THAT(sp2.size(), Eq(0));
    EXPECT_THAT(sp2.data(), IsNull());

    Span<int, dynamic_extent> sp3;
    EXPECT_THAT(sp3, IsEmpty());
    EXPECT_THAT(sp3.size(), Eq(0));
    EXPECT_THAT(sp3.data(), IsNull());

    // Span<int, 1> sp4;  // shall not compile! (disabled via SFINAE)
    // Span<int, -2> sp5;  // shall not compile! (disabled via SFINAE)
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the basic operations on Span instance constructed from pointer & size.
///
/// @endverbatim

TEST(SpanTest, ConstructFromPointerWithSize) {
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

#ifndef NDEBUG
    // Helper function for calling a multi-argument constructor that assert()s.
    // The EXPECT_DEATH() macro cannot cope with the ctor call we need here
    // because of the commas contained therein.
    auto f = [&buffer] { Span<int, 4> sp(&buffer[0], 3); };
    EXPECT_DEATH(f(), "inconsistent extent");
#endif

    Span<int const, 3> sp4(&cbuffer[1], 3);
    EXPECT_THAT(sp4, ElementsAre(11, 12, 13));

    // Span<int, 3> sp5(&cbuffer[1], 3);  // shall not compile!
}

TEST(SpanTest, Constructor_PointerAndSize_AbortDueToInconsistentExtent) {
    signal(SIGABRT, &abort_handler);

    auto failing_constructor = []() {
        int buffer[4] = {1, 2, 3, 4};
        Span<int, 7> sp1(&buffer[0], 4);
    };

    EXPECT_EXIT(failing_constructor(), testing::KilledBySignal(SIGABRT),
                ".*Span constructor - Extent inconsistent with count.*");
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the basic operations on Span instance constructed from start & end pointer.
///
/// @endverbatim

TEST(SpanTest, ConstructFromStartEndPointer) {
    int buffer[4] = {1, 2, 3, 4};
    int const cbuffer[4] = {10, 11, 12, 13};

    Span<int> sp1(&buffer[0], &buffer[4]);
    EXPECT_THAT(sp1, ElementsAre(1, 2, 3, 4));

    Span<int> sp2(&buffer[0], &buffer[3]);
    EXPECT_THAT(sp2, ElementsAre(1, 2, 3));

    Span<int, 3> sp3(&buffer[1], &buffer[4]);
    EXPECT_THAT(sp3, ElementsAre(2, 3, 4));

#ifndef NDEBUG
    auto f = [&buffer] { Span<int, 4> sp(&buffer[0], &buffer[3]); };
    EXPECT_DEATH(f(), "inconsistent extent");
#endif  // NDEBUG

    Span<int const, 3> sp4(&cbuffer[1], &cbuffer[4]);
    EXPECT_THAT(sp4, ElementsAre(11, 12, 13));

    // Span<int, 3> sp5(&cbuffer[1], &cbuffer[4]);  // shall not compile!
}

TEST(SpanTest, Constructor_StartEndPointer_AbortDueToNegativeDifference) {
    signal(SIGABRT, &abort_handler);

    auto failing_constructor = []() {
        int buffer[4] = {1, 2, 3, 4};
        Span<int> sp1(&buffer[4], &buffer[0]);
    };

    EXPECT_EXIT(failing_constructor(), testing::KilledBySignal(SIGABRT),
                ".*Span constructor - Second pointer smaller than first pointer.*");
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the basic operations on Span instance constructed from a raw array.
///
/// @endverbatim

TEST(SpanTest, ConstructFromRawArray) {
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

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the basic operations on Span instance constructed from an ara::core::Array class.
///
/// @endverbatim

TEST(SpanTest, ConstructFromArrayClass) {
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

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the basic operations on Span instance constructed from an ara::core::Array class.
///
/// @endverbatim

TEST(SpanTest, ConstructFromStdArrayClass) {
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

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the basic operations on Span instance constructed from a Container type.
///
/// @endverbatim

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

#ifndef NDEBUG
    auto f = [&vec] { Span<int, 5> sp(vec); };
    EXPECT_DEATH(f(), "inconsistent extent");
#endif  // NDEBUG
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

TEST(SpanTest, ConstructFromCustomContainer) {
    MyMinimalContainer cont;

    Span<int> sp1(cont);
    EXPECT_THAT(sp1, ElementsAre(1, 2, 3, 4));
}

TEST(SpanTest, ConstructFromConstCustomContainer) {
    MyMinimalContainer const cont;

    Span<int const> sp1(cont);
    EXPECT_THAT(sp1, ElementsAre(1, 2, 3, 4));

    // Span<int> sp2(cont);  // shall not compile!
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the copy constructor and copy assignment operation a Span instance.
///
/// @endverbatim

TEST(SpanTest, CopyConstructAndAssign) {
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

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the basic operations on a cv-qualified Span instance constructed from a normal Span.
///
/// @endverbatim

TEST(SpanTest, ConvertingConstruct) {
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

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the elements in a subspan returned by first().
///
/// @endverbatim

TEST(SpanTest, First) {
    int buffer[4] = {1, 2, 3, 4};
    Span<int, 4> sp1(buffer);
    Span<int> sp2(buffer);

    Span<int, 2> sp10 = sp1.first<2>();
    EXPECT_THAT(sp10, ElementsAre(1, 2));

    Span<int, 0> sp11 = sp1.first<0>();
    EXPECT_THAT(sp11, IsEmpty());

#ifndef NDEBUG
    EXPECT_DEATH(sp1.first<5>(), "Count <= size()");
#endif  // NDEBUG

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

#ifndef NDEBUG
    EXPECT_DEATH(sp2.first<5>(), "Count <= size()");
#endif  // NDEBUG
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the elements in a subspan returned by last().
///
/// @endverbatim

TEST(SpanTest, Last) {
    int buffer[4] = {1, 2, 3, 4};
    Span<int, 4> sp1(buffer);
    Span<int> sp2(buffer);

    Span<int, 2> sp10 = sp1.last<2>();
    EXPECT_THAT(sp10, ElementsAre(3, 4));

    Span<int, 0> sp11 = sp1.last<0>();
    EXPECT_THAT(sp11, IsEmpty());

#ifndef NDEBUG
    EXPECT_DEATH(sp1.last<5>(), "Count <= size()");
#endif  // NDEBUG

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

#ifndef NDEBUG
    EXPECT_DEATH(sp2.last<5>(), "Count <= size()");
#endif  // NDEBUG
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the elements in a subspan returned by subspan().
///
/// @endverbatim

TEST(SpanTest, Subspan) {
    int buffer[5] = {1, 2, 3, 4, 5};
    Span<int, 5> sp1(buffer);
    Span<int> sp2(buffer);

    Span<int> sp3 = sp1.subspan(1, 2);
    EXPECT_THAT(sp3, ElementsAre(2, 3));

    Span<int> sp4 = sp1.subspan(1);
    EXPECT_THAT(sp4, ElementsAre(2, 3, 4, 5));

#ifndef NDEBUG
    EXPECT_DEATH(sp1.subspan(6, 2), "offset <= size()");
    EXPECT_DEATH(sp1.subspan(4, 2), "count == dynamic_extent || (offset + count <= size())");
#endif  // NDEBUG

    Span<int, 2> sp10 = sp1.subspan<1, 2>();
    EXPECT_THAT(sp10, ElementsAre(2, 3));

    Span<int, 4> sp11 = sp1.subspan<1>();
    EXPECT_THAT(sp11, ElementsAre(2, 3, 4, 5));

#ifndef NDEBUG
    auto f = [&sp1] { sp1.subspan<1, 5>(); };
    EXPECT_DEATH(f(), "Count == dynamic_extent || (Offset + Count <= size())");
    EXPECT_DEATH(sp1.subspan<1000>(), "Offset <= size()");
#endif  // NDEBUG

    Span<int, 2> sp20 = sp2.subspan<1, 2>();
    EXPECT_THAT(sp20, ElementsAre(2, 3));

    Span<int, 4> sp21 = sp2.subspan<1, 4>();
    EXPECT_THAT(sp21, ElementsAre(2, 3, 4, 5));

    Span<int> sp22 = sp2.subspan<1>();
    EXPECT_THAT(sp22, ElementsAre(2, 3, 4, 5));
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the correctness of elements in a Span constructed using MakeSpan() method.
///
/// @endverbatim

TEST(SpanTest, MakeSpan) {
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

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the elements in a read-only Span<Byte> converted from Span<T>.
///
/// @endverbatim

TEST(SpanTest, as_bytes) {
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

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the elements in a writable Span<Byte> converted from Span<T>.
///
/// @endverbatim

TEST(SpanTest, as_writable_bytes) {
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

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Comparison of difference_type to ptrdiff_t type must show equality.
///
/// @endverbatim

TEST(SpanTest, DiffTypeTest) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::difference_type, ptrdiff_t>::value));
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Check that this is a pointer and that the type is equal to element_type.
///
/// @endverbatim

TEST(SpanTest, PointerSetToElementTypeTest) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::pointer, span_inst::element_type*>::value));
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Check that this is a reference and that the type is equal to element_type.
///
/// @endverbatim

TEST(SpanTest, ReferenceElementTypeTest) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::reference, span_inst::element_type&>::value));
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | check that the iterator type is defined.
///
/// @endverbatim

TEST(SpanTest, IteratorTypeTest) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::iterator, span_inst::element_type*>::value));
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Check that the const_iterator type is defined.
///
/// @endverbatim

TEST(SpanTest, ConstElementTypeTest) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::const_iterator, span_inst::element_type const*>::value));
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Check that the reverse_iterator type is defined.
///
/// @endverbatim

TEST(SpanTest, ReverseIteratorTest) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::reverse_iterator, std::reverse_iterator<span_inst::iterator>>::value));
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Check that the const reverse iterator is defined.
///
/// @endverbatim

TEST(SpanTest, ConstReverseIteratorTest) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE(
        (std::is_same<span_inst::const_reverse_iterator, std::reverse_iterator<span_inst::const_iterator>>::value));
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Comparison of size_type to std::size_t must show equality.
///
/// @endverbatim

TEST(SpanTest, SizeIndexTypeTest) {
    using span_inst = ara::core::Span<int, 2>;
    EXPECT_TRUE((std::is_same<span_inst::size_type, std::size_t>::value));
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Comparison of const_pointer to const type pointer must show equality.
///
/// @endverbatim

TEST(SpanTest, ConstPointerTypeTest) {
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

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Comparison of const_reference to const type reference must show equality.
///
/// @endverbatim

TEST(SpanTest, ConstReferenceTypeTest) {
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

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Check equality of extent.
///
/// @endverbatim

TEST(SpanTest, ExtentTest) {
    constexpr std::size_t extent = 2;
    auto cp_extent = ara::core::Span<int, extent>::extent;
    EXPECT_EQ(cp_extent, 2);
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that dynamic_extent is always equal to maximum value of size_t.
///
/// @endverbatim

TEST(SpanTest, DynamicExtentTest) {
    auto size_t_maximum_value = ara::core::Span<int>::extent;
    EXPECT_EQ(size_t_maximum_value, dynamic_extent);
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that element_type is set to type of element in Span.
///
/// @endverbatim

TEST(SpanTest, ElementTypeTest) {
    using T = int;
    using span_int_t = ara::core::Span<T>::element_type;
    EXPECT_TRUE((std::is_same<span_int_t, T>::value));
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that value_type is set to type of element in Span.
///
/// @endverbatim

TEST(SpanTest, ValueTypeTest) {
    using span_const_int_t = const int;
    using span_int_t = ara::core::Span<span_const_int_t>::value_type;
    EXPECT_TRUE((std::is_same<span_int_t, int>::value));
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Span class Destructor.
///
/// @endverbatim

struct DtorTest {
    ~DtorTest() {
        dtor_was_called = true;
    }
    static bool dtor_was_called;
};

bool DtorTest::dtor_was_called = false;

TEST(SpanTest, Dtor) {
    {
        ara::core::Vector<DtorTest> vector{DtorTest()};
        ara::core::Span<DtorTest> span(vector);
        EXPECT_FALSE(span.empty());
        DtorTest::dtor_was_called = false;
    }
    EXPECT_TRUE(DtorTest::dtor_was_called);
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that size_bytes() returns the size of Span in bytes.
///
/// @endverbatim

TEST(SpanTest, SizeBytesTest) {
    using T = int;
    ara::core::Vector<T> vector{1, 2, 3, 4};
    ara::core::Span<T> span(vector);
    auto span_size_bytes = vector.size() * sizeof(T);
    EXPECT_EQ(span.size_bytes(), span_size_bytes);
}

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Span iterators pointing to first and past the last element of Span.
///
/// @endverbatim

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

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of constant iterators for Span class
///
/// @endverbatim

TEST(SpanTest, ConstIteratorsTest) {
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

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Span class reverse iterators.
///
/// @endverbatim

TEST(SpanTest, ReverseIteratorsTest) {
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

/// @addtogroup Span_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Span class const reverse iterators.
///
/// @endverbatim

TEST(SpanTest, ConstReverseIteratorsTest) {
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

#ifdef NDEBUG
#undef NDEBUG
#endif  // NDEBUG
