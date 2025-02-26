//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "mockins/pipc/utils/ErrorHandler.hpp"

// Unit Under Test
#define private public
#include "pipc/utils/FixedString.hpp"
#undef private

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <sstream>

using namespace testing;
using namespace pipc;
using namespace utils;

namespace test
{
namespace utils_ut
{
/// @defgroup FixedString_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FixedString_UT
///     :id: TS_UT_FixedString
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_interface, test_equi_class, test_boundary
///
///     **Test Scope**
///
///         Testing of FixedString.
///
///     **Test Design**
///
///         Construct a new FixedString instance, call its methods, and check the results.
///
///     .. doxygengroup:: FixedString_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class FixedString_UT : public testing::Test
{
public:
    FixedString_UT()
    {
        pipc::utils::mock::ErrorHandler            = &errorHandler;
        pipc::utils::mock::CallExitInCriticalError = false;
    }
    ~FixedString_UT()
    {
        // reset back global variables
        pipc::utils::mock::ErrorHandler            = nullptr;
        pipc::utils::mock::CallExitInCriticalError = true;
    }

protected:
    pipc::utils::mock::Mock_ErrorHandler errorHandler;
};

/// @addtogroup FixedString_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check Constructor.**
///
/// **Test Steps**
///  1. Construct FixedString.
///  2. Check underlying data.
///
/// **Expected Result:**
///  1. Underlying data is as expected.
///
/// @endverbatim
TEST_F(FixedString_UT, Constructor)
{
    // Default constructor
    utils::FixedString<16> s1{};
    EXPECT_EQ(s1.size(), 0);
    EXPECT_EQ(s1, "");

    // Const char* constructor
    const char* str = "SomeString";
    utils::FixedString<16> s2{str};
    EXPECT_EQ(s2.size(), 10);
    EXPECT_EQ(s2, "SomeString");

    // Constexpr constructor
    constexpr char str2[] = "AAAAAA";
    utils::FixedString<16> s3{str2};
    EXPECT_EQ(s3.size(), 6);
    EXPECT_EQ(s3, "AAAAAA");

    // Char constructor
    utils::FixedString<16> s4{'x'};
    EXPECT_EQ(s4.size(), 1);
    EXPECT_EQ(s4, "x");

    // String view constructor
    utils::StringView sw{str};
    utils::FixedString<16> s5{sw};
    EXPECT_EQ(s5.size(), 10);
    EXPECT_EQ(s5, "SomeString");

    // FixedString constructor
    utils::FixedString<32> s6{s4};
    EXPECT_EQ(s6.size(), 1);
    EXPECT_EQ(s6, "x");
}

/// @addtogroup FixedString_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check Constructor limits.**
///
/// **Test Steps**
///  1. Construct FixedString.
///  2. Check underlying data.
///
/// **Expected Result:**
///  1. Underlying data is as expected.
///
/// @endverbatim
TEST_F(FixedString_UT, ConstructorLimits)
{
    // Test limits of char constructor
    {
        utils::FixedString<1> s1{'x'};
        EXPECT_EQ(s1.size(), 1);
        EXPECT_EQ(s1, "x");

        EXPECT_CALL(errorHandler, CriticalError).Times(1);
        utils::FixedString<0> s2{'x'};
    }

    // Test limits of char* constructor
    {
        utils::FixedString<6> s1{"abcdef"};
        EXPECT_EQ(s1.size(), 6);
        EXPECT_EQ(s1, "abcdef");

        EXPECT_CALL(errorHandler, CriticalError).Times(1);
        utils::FixedString<6> s2{"abcdefg"};
    }

    // Test limits of StringView constructor
    {
        utils::FixedString<6> s1 = utils::StringView{"abcdef"};
        EXPECT_EQ(s1.size(), 6);
        EXPECT_EQ(s1, "abcdef");

        EXPECT_CALL(errorHandler, CriticalError).Times(1);
        utils::FixedString<6> s2 = utils::StringView{"abcdefg"};
    }

    // Test limits of FixedString constructor
    {
        utils::FixedString<6> s1 = utils::FixedString<6>{"abcdef"};
        EXPECT_EQ(s1.size(), 6);
        EXPECT_EQ(s1, "abcdef");

        EXPECT_CALL(errorHandler, CriticalError).Times(1);
        utils::FixedString<6> s2 = utils::FixedString<7>{"abcdefg"};
    }
}

/// @addtogroup FixedString_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check operator =.**
///
/// **Test Steps**
///  1. Construct FixedString.
///  2. Call operator =.
///
/// **Expected Result:**
///  1. Underlying data is as expected.
///
/// @endverbatim
TEST_F(FixedString_UT, OperatorAssign)
{
    const char* str       = "SomeString";
    constexpr char str2[] = "ZXCVB";
    utils::StringView sw{str};
    FixedString<16> s1{};
    FixedString<16> s2{"QWERTY"};

    s1 = str;
    EXPECT_EQ(s1.size(), 10);
    EXPECT_EQ(s1, "SomeString");

    s1 = 'Y';
    EXPECT_EQ(s1.size(), 1);
    EXPECT_EQ(s1, "Y");

    s1 = str2;
    EXPECT_EQ(s1.size(), 5);
    EXPECT_EQ(s1, "ZXCVB");

    s1 = "";
    EXPECT_EQ(s1.size(), 0);
    EXPECT_EQ(s1, "");

    s1 = s2;
    EXPECT_EQ(s1.size(), 6);
    EXPECT_EQ(s1, "QWERTY");

    s1 = sw;
    EXPECT_EQ(s1.size(), 10);
    EXPECT_EQ(s1, "SomeString");
}

/// @addtogroup FixedString_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check operator = limits.**
///
/// **Test Steps**
///  1. Construct FixedString.
///  2. Call operator =.
///
/// **Expected Result:**
///  1. Critical error is called if limit is passed.
///
/// @endverbatim
TEST_F(FixedString_UT, OperatorAssignLimits)
{
    const char* str       = "SomeString";
    constexpr char str2[] = "ABCDEF";
    constexpr char str3[] = "ABCDEFG";
    FixedString<10> s1{};
    s1 = str;
    EXPECT_EQ(s1.size(), 10);
    EXPECT_EQ(s1, "SomeString");

    EXPECT_CALL(errorHandler, CriticalError).Times(1);
    FixedString<9> s2{};
    s2 = str;

    FixedString<0> s3{};
    EXPECT_EQ(s3.size(), 0);
    EXPECT_CALL(errorHandler, CriticalError).Times(1);
    s3 = 'A';

    FixedString<10> s4{};
    s4 = s1;
    EXPECT_EQ(s4.size(), 10);
    EXPECT_EQ(s4, "SomeString");
    FixedString<9> s5{};
    EXPECT_CALL(errorHandler, CriticalError).Times(1);
    s5 = s1;

    FixedString<6> s6{};
    s6 = str2;
    EXPECT_EQ(s6.size(), 6);
    EXPECT_EQ(s6, "ABCDEF");
    EXPECT_CALL(errorHandler, CriticalError).Times(1);
    s6 = str3;
}

/// @addtogroup FixedString_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check operator +=.**
///
/// **Test Steps**
///  1. Construct FixedString.
///  2. Call operator +=.
///
/// **Expected Result:**
///  1. Underlying data is as expected.
///
/// @endverbatim
TEST_F(FixedString_UT, OperatorConcatenation)
{
    const char* str = "SomeString";
    StringView sw{"_"};
    FixedString<44> s1{};
    EXPECT_EQ(s1.size(), 0);
    EXPECT_EQ(s1, "");
    s1 += str;
    EXPECT_EQ(s1.size(), 10);
    EXPECT_EQ(s1, "SomeString");
    s1 += '_';
    EXPECT_EQ(s1.size(), 11);
    EXPECT_EQ(s1, "SomeString_");

    uint64_t val1 = 0xABCDEF0011223344;
    uint32_t val2 = 0x12345678;
    uint16_t val3 = 0xFFEE;
    uint8_t val4  = 0xAD;

    s1.appendHex(val1);
    EXPECT_EQ(s1.size(), 27);
    EXPECT_EQ(s1, "SomeString_abcdef0011223344");
    s1 += sw;
    EXPECT_EQ(s1.size(), 28);
    EXPECT_EQ(s1, "SomeString_abcdef0011223344_");
    s1.appendHex(val2);
    EXPECT_EQ(s1.size(), 36);
    EXPECT_EQ(s1, "SomeString_abcdef0011223344_12345678");
    s1 += sw;
    EXPECT_EQ(s1.size(), 37);
    EXPECT_EQ(s1, "SomeString_abcdef0011223344_12345678_");
    s1.appendHex(val3);
    EXPECT_EQ(s1.size(), 41);
    EXPECT_EQ(s1, "SomeString_abcdef0011223344_12345678_ffee");
    s1 += sw;
    EXPECT_EQ(s1.size(), 42);
    EXPECT_EQ(s1, "SomeString_abcdef0011223344_12345678_ffee_");
    s1.appendHex(val4);
    EXPECT_EQ(s1.size(), 44);
    EXPECT_EQ(s1, "SomeString_abcdef0011223344_12345678_ffee_ad");

    FixedString<0> s2{};
    s1 = s2;
    EXPECT_EQ(s1.size(), 0);
    EXPECT_EQ(s1, "");
}

/// @addtogroup FixedString_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check operator +=.**
///
/// **Test Steps**
///  1. Construct FixedString.
///  2. Call setHexAt
///
/// **Expected Result:**
///  1. Underlying data is as expected.
///
/// @endverbatim
TEST_F(FixedString_UT, SetHexAt)
{
    {
        // Good case at beginning of string
        FixedString<8> s8{};

        uint8_t u8{0x34};
        s8.setHexAt<0>(u8);
        EXPECT_EQ(s8, "34");

        uint16_t u16{0x5678};
        s8.setHexAt<0>(u16);
        EXPECT_EQ(s8, "5678");

        uint32_t u32{0x56789ABC};
        s8.setHexAt<0>(u32);
        EXPECT_EQ(s8, "56789abc");
    }
    {
        // Good case at arbitrary position
        FixedString<16> s16{"ABCDEFGHIJKLMNOP"};

        uint8_t u8{0x34};
        s16.setHexAt<4>(u8);
        EXPECT_EQ(s16, "ABCD34GHIJKLMNOP");

        uint16_t u16{0x5678};
        s16.setHexAt<6>(u16);
        EXPECT_EQ(s16, "ABCD345678KLMNOP");

        uint32_t u32{0x56789ABC};
        s16.setHexAt<8>(u32);
        EXPECT_EQ(s16, "ABCD345656789abc");
    }
    {
        // Good case with fill characters
        FixedString<16> s16{};
        uint8_t u8{0x34};
        s16.setHexAt<2>(u8);
        EXPECT_EQ(s16, "  34");

        s16 = "";
        s16.setHexAt<2>(u8, 'x');
        EXPECT_EQ(s16, "xx34");

        s16 = "KLMNOP";
        s16.setHexAt<2>(u8, 'x');
        EXPECT_EQ(s16, "KL34OP");

        s16 = "KLMN";
        s16.setHexAt<8>(u8, 'x');
        EXPECT_EQ(s16, "KLMNxxxx34");
    }
    {
        // Overflow
        // FixedString<16> s16{"ABCDEFGHIJKLMNOP"};

        // uint8_t u8{0x34};
        // s16.setHexAt<15>(u8);
        // s16.setHexAt<16>(u8);

        // uint16_t u16{0x5678};
        // s16.setHexAt<13>(u16);
        // s16.setHexAt<16>(u16);

        // uint32_t u32{0x56789ABC};
        // s16.setHexAt<9>(u32);
        // s16.setHexAt<16>(u32);

        // uint64_t u64{0x0};
        // s16.setHexAt<1>(u64);

        // FixedString<15> s15{};
        // s15.setHexAt<0>(u64);
    }
}

/// @addtogroup FixedString_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check operator += limits.**
///
/// **Test Steps**
///  1. Construct FixedString.
///  2. Call operator +=.
///
/// **Expected Result:**
///  1. Critical error is called if limit is passed.
///
/// @endverbatim
TEST_F(FixedString_UT, OperatorConcatenationLimits)
{
    uint64_t val1   = 0xABCDEF0011223344;
    const char* str = "B";
    StringView sw{"F"};
    FixedString<44> s1{"SomeString_abcdef0011223344_12345678_ffee_ad"};
    EXPECT_EQ(s1.size(), 44);
    EXPECT_EQ(s1, "SomeString_abcdef0011223344_12345678_ffee_ad");

    EXPECT_CALL(errorHandler, CriticalError).Times(1);
    s1 += str;

    EXPECT_CALL(errorHandler, CriticalError).Times(1);
    s1 += 'C';

    EXPECT_CALL(errorHandler, CriticalError).Times(1);
    s1 += FixedString<16>{"A"};

    EXPECT_CALL(errorHandler, CriticalError).Times(1);
    s1.appendHex(val1);

    EXPECT_CALL(errorHandler, CriticalError).Times(1);
    s1 += sw;

    EXPECT_EQ(s1.size(), 44);
    EXPECT_EQ(s1, "SomeString_abcdef0011223344_12345678_ffee_ad");

    s1 += FixedString<16>{""};

    EXPECT_EQ(s1.size(), 44);
    EXPECT_EQ(s1, "SomeString_abcdef0011223344_12345678_ffee_ad");

    s1 += FixedString<0>{""};

    EXPECT_EQ(s1.size(), 44);
    EXPECT_EQ(s1, "SomeString_abcdef0011223344_12345678_ffee_ad");
}

/// @addtogroup FixedString_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check compare operators.**
///
/// **Test Steps**
///  1. Construct FixedString.
///  2. Use FixedString operator == and !=.
///
/// **Expected Result:**
///  1. Compare operators behave correctly.
///
/// @endverbatim
TEST_F(FixedString_UT, OperatorCompare)
{
    EXPECT_EQ(utils::FixedString<16>{"abcd"}, utils::FixedString<32>{"abcd"});
    EXPECT_NE(utils::FixedString<16>{"abcd"}, utils::FixedString<32>{"abcde"});
    EXPECT_NE(utils::FixedString<16>{"abcd"}, utils::FixedString<32>{"abcD"});

    constexpr char str1[] = "abcd";
    constexpr char str2[] = "abcde";
    constexpr char str3[] = "abcD";
    EXPECT_EQ(utils::FixedString<16>{"abcd"}, str1);
    EXPECT_NE(utils::FixedString<16>{"abcd"}, str2);
    EXPECT_NE(utils::FixedString<16>{"abcd"}, str3);

    const char* str4 = "abcd";
    const char* str5 = "abcde";
    const char* str6 = "abcD";

    EXPECT_EQ(utils::FixedString<16>{"abcd"}, str4);
    EXPECT_NE(utils::FixedString<16>{"abcd"}, str5);
    EXPECT_NE(utils::FixedString<16>{"abcd"}, str6);

    EXPECT_EQ(utils::FixedString<16>{"abcd"}, utils::StringView{"abcd"});
    EXPECT_NE(utils::FixedString<16>{"abcd"}, utils::StringView{"abcde"});
    EXPECT_NE(utils::FixedString<16>{"abcd"}, utils::StringView{"abcD"});

    EXPECT_EQ(utils::StringView{"abcd"}, utils::FixedString<16>{"abcd"});
    EXPECT_NE(utils::StringView{"abcde"}, utils::FixedString<16>{"abcd"});
    EXPECT_NE(utils::StringView{"abcD"}, utils::FixedString<16>{"abcd"});
}

/// @addtogroup FixedString_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check conversion operator from StringView.**
///
/// **Test Steps**
///  1. Construct FixedString.
///  2. Convert FixedString to StringView by passing it to a function which
///     expects a StringView
///  3. Check underlying data.
///  4. Check that FixedString has not changed.
///
/// **Expected Result:**
///  1. Underlying data is as expected.
///
/// @endverbatim
TEST_F(FixedString_UT, ConversionStringView)
{
    // Construct FixedString
    utils::FixedString<16> s1{"abc"};
    EXPECT_EQ(s1.size(), 3);
    EXPECT_EQ(s1, "abc");

    // Convert FixedString to StringView by passing it to a function which
    // expects a StringView
    auto f = [](StringView v) {
        EXPECT_EQ(v, pipc::utils::StringView("abc"));
        EXPECT_NE(v, pipc::utils::StringView("abcd"));
    };

    f(static_cast<pipc::utils::StringView>(s1));

    // Check that FixedString has not changed
    EXPECT_EQ(s1.size(), 3);
    EXPECT_EQ(s1, static_cast<pipc::utils::StringView>("abc"));
}

} // namespace utils_ut
} // namespace test
