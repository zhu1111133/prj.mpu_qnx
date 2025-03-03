/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 * its contents to others without explicit authorization is prohibited. Offenders will be held liable
 * for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 * model or design.
 *
 **********************************************************************************************************************
 */

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <algorithm>
#include <climits>
#include <functional>
#include <iostream>
#include <iterator>
#include <new>
#include <random>
#include <type_traits>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#define constexpr
#define static
#include "ara/core/utility.h"
#undef static
#undef constexpr

using ara::core::Byte;

using ::testing::Eq;
using ::testing::Ne;

uint8_t RandomUint8t() {
    return static_cast<uint8_t>(std::rand() % UINT8_MAX);
}

/// @brief Unit Test of class Byte
///
/// @defgroup Byte_Unit_Test Byte Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ByteTest
///     :id: TS_UNIT_BYTE
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_BYTE
///     :tests: SWS_CORE_04200, SWS_CORE_10100, SWS_CORE_10101, SWS_CORE_10105, SWS_CORE_10107, SWS_CORE_10108, SWS_CORE_10103, SWS_CORE_10106, SWS_CORE_10104,
///             SWS_CORE_10109, SWS_CORE_10110, SC_ARA_CORE_Byte
///
///     **Test Scope**
///
///     | Verify the behaviour of Byte. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: Byte_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

/// @addtogroup Byte_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the type-traits/properties of the Byte class.
///
/// @endverbatim

TEST(ByteTest, StaticTypeProperties) {
    // "is not an integral type"
    EXPECT_FALSE(std::is_integral<Byte>::value);

    // "is not a character type"
    bool isChar = std::is_same<Byte, char>::value;
    EXPECT_FALSE(isChar);
    bool isSignedChar = std::is_same<Byte, signed char>::value;
    EXPECT_FALSE(isSignedChar);
    bool isUnsignedChar = std::is_same<Byte, uint8_t>::value;
    EXPECT_FALSE(isUnsignedChar);
    bool isWchar = std::is_same<Byte, wchar_t>::value;
    EXPECT_FALSE(isWchar);
#ifdef __cpp_unicode_characters
    bool isChar32 = std::is_same<Byte, char32_t>::value;
    EXPECT_FALSE(isChar32);
    bool isChar16 = std::is_same<Byte, char16_t>::value;
    EXPECT_FALSE(isChar16);
#endif
#ifdef __cpp_char8_t
    bool isChar8 = std::is_same<Byte, char8_t>::value;
    EXPECT_FALSE(isChar8);
#endif

    // "not implicitly convertible from any other type, including uint8_t"
    bool isConvertibleFromChar = std::is_convertible<char, Byte>::value;
    EXPECT_FALSE(isConvertibleFromChar);
    bool isConvertibleFromUnsignedChar = std::is_convertible<uint8_t, Byte>::value;
    EXPECT_FALSE(isConvertibleFromUnsignedChar);
    bool isConvertibleFromSignedChar = std::is_convertible<signed char, Byte>::value;
    EXPECT_FALSE(isConvertibleFromSignedChar);
    bool isConvertibleFromInt = std::is_convertible<int, Byte>::value;
    EXPECT_FALSE(isConvertibleFromInt);
    bool isConvertibleFromUnsignedInt = std::is_convertible<unsigned, Byte>::value;
    EXPECT_FALSE(isConvertibleFromUnsignedInt);

    EXPECT_TRUE(std::is_trivial<Byte>::value);
    EXPECT_TRUE(std::is_trivially_default_constructible<Byte>::value);
    EXPECT_TRUE(std::is_trivially_copy_constructible<Byte>::value);
    EXPECT_TRUE(std::is_trivially_move_constructible<Byte>::value);
    EXPECT_TRUE(std::is_trivially_copy_assignable<Byte>::value);
    EXPECT_TRUE(std::is_trivially_move_assignable<Byte>::value);

    EXPECT_TRUE(std::is_trivially_copyable<Byte>::value);  // with memcpy() etc.
    EXPECT_TRUE(std::is_standard_layout<Byte>::value);     // fully compatible with C

    EXPECT_TRUE(std::is_nothrow_default_constructible<Byte>::value);
    EXPECT_TRUE(std::is_nothrow_copy_constructible<Byte>::value);
    EXPECT_TRUE(std::is_nothrow_move_constructible<Byte>::value);
    EXPECT_TRUE(std::is_nothrow_copy_assignable<Byte>::value);
    EXPECT_TRUE(std::is_nothrow_move_assignable<Byte>::value);
    EXPECT_TRUE(std::is_nothrow_destructible<Byte>::value);
#if __cplusplus >= 201703L
    EXPECT_TRUE(std::is_nothrow_swappable<Byte>::value);
#endif

    // "destructor is trivial"
    EXPECT_TRUE(std::is_trivially_destructible<Byte>::value);

    // "is not implicitly convertible to any other type, including bool"
    // Obviously, we cannot check this for "any" type, so we only check for some obvious candidates.
    bool isConvertibleToBool = std::is_convertible<Byte, bool>::value;
    EXPECT_FALSE(isConvertibleToBool);
    bool isConvertibleToChar = std::is_convertible<Byte, char>::value;
    EXPECT_FALSE(isConvertibleToChar);
    bool isConvertibleToUnsignedChar = std::is_convertible<Byte, uint8_t>::value;
    EXPECT_FALSE(isConvertibleToUnsignedChar);
    bool isConvertibleToSignedChar = std::is_convertible<Byte, signed char>::value;
    EXPECT_FALSE(isConvertibleToSignedChar);
    bool isConvertibleToInt = std::is_convertible<Byte, int>::value;
    EXPECT_FALSE(isConvertibleToInt);
    bool isConvertibleToUnsignedInt = std::is_convertible<Byte, unsigned>::value;
    EXPECT_FALSE(isConvertibleToUnsignedInt);

    // "size of an instance shall be 1"
    EXPECT_TRUE(sizeof(Byte) == 1);
}

/// @addtogroup Byte_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that assignment to uint8_t via static_cast<> is possible.
///
/// @endverbatim

TEST(ByteTest, ConversionToUnsignedChar) {
    uint8_t val = RandomUint8t();
    Byte b{val};
    uint8_t ch = static_cast<uint8_t>(b);
    EXPECT_THAT(ch, Eq(val));
}

/// @addtogroup Byte_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that a Byte object can be created using brace-initializer values.
///
/// @endverbatim

TEST(ByteTest, BraceInitialize_HasValue) {
    auto val = RandomUint8t();
    Byte b{val};
    EXPECT_THAT(static_cast<uint8_t>(b), Eq(val));
}

/// @addtogroup Byte_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that Byte instance has an indeterminate value upon default construction.
///
/// @endverbatim

TEST(ByteTest, DefaultConstruction_HasIndeterminateValue) {
    uint8_t buf = 0x55;
    Byte* b = new (&buf) Byte;
    static_cast<void>(b);

    EXPECT_THAT(buf, Eq(0x55));
}

/// @addtogroup Byte_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that Byte instance contains zero upon value initialization.
///
/// @endverbatim

TEST(ByteTest, ValueInitialization_IsZero) {
    uint8_t buf = 0x55;
    Byte* b = new (&buf) Byte();
    static_cast<void>(b);

    EXPECT_THAT(buf, Eq(0));
}

/// @addtogroup Byte_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Assignment operators for Byte class.
///
/// @endverbatim

// Return a temporary Byte instance, i.e. an rvalue
Byte getByte() noexcept {
    return Byte{1};
}

TEST(ByteTest, Assignment) {
    Byte b1{0x7f};
    Byte b2{0x01};

    b1 = b2;
    EXPECT_THAT(b1, Eq(b2));
    EXPECT_THAT(b1, Eq(Byte{0x01}));
    EXPECT_THAT(b1, Eq(getByte()));
}

/// @addtogroup Byte_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Comparison operators for Byte class.
///
/// @endverbatim

TEST(ByteTest, Comparison) {
    Byte b1{0};
    Byte b2{1};
    Byte b3{1};
    Byte b4{255};
    Byte b5{255};

    EXPECT_THAT(b1, Ne(b2));
    EXPECT_THAT(b1, Ne(b4));

    EXPECT_THAT(b2, Ne(b1));
    EXPECT_THAT(b2, Eq(b2));
    EXPECT_THAT(b2, Eq(b3));
    EXPECT_THAT(b2, Ne(b4));

    EXPECT_THAT(b4, Eq(b5));
}

/// @addtogroup Byte_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of zero comparison with Byte instance.
///
/// @endverbatim

// This use-case is taken from p0298r3
TEST(ByteTest, CompareWithZero) {
    Byte b1{0};
    Byte b2{1};

    Byte zero_Byte{0};
    bool b1EqualToZero = (b1 == zero_Byte);
    bool b2EqualToZero = (b2 == zero_Byte);
    EXPECT_TRUE(b1EqualToZero);
    EXPECT_FALSE(b2EqualToZero);
}
