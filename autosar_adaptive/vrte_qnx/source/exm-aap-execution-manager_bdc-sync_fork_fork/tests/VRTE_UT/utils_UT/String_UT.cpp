//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      String_UT.cpp
/// @brief     Unit tests for the String class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include <limits.h>

#define private public
#include "utils/String.hpp"
#undef private

namespace exm
{
namespace testing
{

constexpr size_t const MAX_LEN = 10u;

/// @page String_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  String_UT
///      :id: TS_UT_String
///      :status: accepted
///      :tests: SC_EXM_UTILS
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of String class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for String class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+----------------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                             |
///         +=====================+==============+=====================================+======================================================================+
///         | text                | Valid        | [any string]                        | | multi-char string: `EqWithLiteralsReturnsFalseWhenPassingNullptr`_ |
///         |                     |              |                                     | | empty string: `EqWithLiteralsReturnsFalseWhenPassingNullptr`_      |
///         |                     +--------------+-------------------------------------+----------------------------------------------------------------------+
///         |                     | Invalid      | [nullptr]                           | | nullptr: `TrySetStrFailsAndPreservesOldStringWhenPassingNullptr`_  |
///         +---------------------+--------------+-------------------------------------+----------------------------------------------------------------------+
///         | start               | Valid        | [ULONG_MAX + 1 <= 0 <= ULONG_MAX]   | | ULONG_MAX + 1: `TryGetSubstring_BoundaryMIN`_                      |
///         |                     |              |                                     | | 0: `TryGetSubstringWorks`_                                         |
///         |                     |              |                                     | | ULONG_MAX: `TryGetSubstring_BoundaryMAX`_                          |
///         +---------------------+--------------+-------------------------------------+----------------------------------------------------------------------+
///         | end                 | Valid        | [ULONG_MAX + 1 <= 2 <= ULONG_MAX]   | | ULONG_MAX + 1: `TryGetSubstring_BoundaryMIN`_                      |
///         |                     |              |                                     | | 2: `TryGetSubstringWorks`_                                         |
///         |                     |              |                                     | | ULONG_MAX: `TryGetSubstring_BoundaryMAX`_                          |
///         +---------------------+--------------+-------------------------------------+----------------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: String_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    String_UT
/// @brief    Fixture for unit testing of String
struct String_UT : public ::testing::Test
{
    utils::String<MAX_LEN> text;
    utils::String<MAX_LEN> substr;
    size_t bufferOverflowCheck{~0u};

    virtual void SetUp() override
    {
        // Kill most of the nul-terminators in the string to make it easier to
        // detect cases where the string is not properly nul-terminated after
        // modification. Only the nul-terminators required by the invariants of
        // the string are kept (the byte at len and the last byte). The byte we
        // set them to can not be 0xFF as we use that for the buffer overflow
        // check.
        memset(&text.buf[1u], 0xaa, MAX_LEN - 2u);

        CheckInvariants();
    }

    virtual void TearDown() override
    {
        CheckInvariants();
    }

    void CheckInvariants()
    {
        // Invariant 1
        EXPECT_LE(text.len, MAX_LEN);
        // Invariant 2
        EXPECT_EQ(text.Capacity(), MAX_LEN + 1u);
        // Invariant 1, 10
        EXPECT_EQ(text.AsStr()[MAX_LEN], '\0');
        // Invariant 4, 5, 6
        ASSERT_EQ(text.AsStr()[text.len], '\0');
        // Invariant 3, 4, 5, 6, 7
        EXPECT_EQ(strlen(text.AsStr()), text.len);

        // Check for a potential buffer overflow of the string into the integer
        // we set up.
        ASSERT_EQ(bufferOverflowCheck, ~0u);
    }

    StdReturnType TryPrintIntoWithVaList(char const* const format, ...)
    {
        va_list argp;
        va_start(argp, format);
        StdReturnType ret = text.TryPrintIntoWithVaList(format, argp);
        va_end(argp);
        return ret;
    }

    StdReturnType TryPrintIntoAsFarAsPossibleWithVaList(char const* const format, ...)
    {
        va_list argp;
        va_start(argp, format);
        StdReturnType ret = text.TryPrintIntoAsFarAsPossibleWithVaList(format, argp);
        va_end(argp);
        return ret;
    }
};

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Capacity returns MAX_LEN + 1u.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, CapacityReturnsMaxLenPlusOne)
{
    EXPECT_EQ(text.Capacity(), MAX_LEN + 1u);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: MaxLen returns MAX_LEN**
///
/// @endverbatim
/// @}
TEST_F(String_UT, MaxLenReturnsMaxLen)
{
    EXPECT_EQ(text.MaxLen(), MAX_LEN);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: IsFull returns false when string is empty.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, IsFullReturnsFalseWhenStringIsEmpty)
{
    EXPECT_FALSE(text.IsFull());
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: IsFull returns false when string is half full.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, IsFullReturnsFalseWhenStringIsHalfFull)
{
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_FALSE(text.IsFull());
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: IsFull returns true when string is full.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, IsFullReturnsTrueWhenStringIsFull)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));
    EXPECT_TRUE(text.IsFull());
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryAppendChar succeeds when string is not full.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryAppendCharSucceedsWhenStringIsNotFull)
{
    EXPECT_FALSE(text.IsFull());
    EXPECT_EQ(text.Len(), 0u);

    EXPECT_OK(text.TryAppendChar('H'));
    CheckInvariants();
    EXPECT_FALSE(text.IsFull());
    EXPECT_EQ(text.Len(), 1u);
    EXPECT_STREQ(text.AsStr(), "H");

    EXPECT_OK(text.TryAppendChar('e'));
    CheckInvariants();
    EXPECT_FALSE(text.IsFull());
    EXPECT_EQ(text.Len(), 2u);
    EXPECT_STREQ(text.AsStr(), "He");

    EXPECT_OK(text.TryAppendChar('l'));
    EXPECT_FALSE(text.IsFull());
    EXPECT_EQ(text.Len(), 3u);
    EXPECT_STREQ(text.AsStr(), "Hel");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryAppendChar fails when pushing nul-terminator.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryAppendCharFailsWhenPushingNulTerminator)
{
    EXPECT_FALSE(text.IsFull());
    EXPECT_EQ(text.Len(), 0u);

    EXPECT_ERR(text.TryAppendChar('\0'));
    CheckInvariants();

    EXPECT_STREQ(text.AsStr(), "");
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_FALSE(text.IsFull());

    // Check if we can still push properly into it.
    EXPECT_OK(text.TryAppendChar('H'));
    CheckInvariants();
    EXPECT_EQ(text.Len(), 1u);
    EXPECT_FALSE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "H");

    EXPECT_ERR(text.TryAppendChar('\0'));

    EXPECT_EQ(text.Len(), 1u);
    EXPECT_FALSE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "H");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryGetCharIndex works when char is present in string**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryGetCharIndexWhenCharIsPresent)
{
    size_t pos;

    EXPECT_OK(text.TrySetStr("HelloWorld"));
    EXPECT_OK(text.TryGetCharIndex('e', pos));
    EXPECT_EQ(pos, 1);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryGetCharIndex fails when char not in string.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryGetCharIndexFailsWhenCharIsNotPresent)
{
    size_t pos = -1;

    EXPECT_OK(text.TrySetStr("HelloWorld"));
    EXPECT_ERR(text.TryGetCharIndex('a', pos));
    EXPECT_EQ(pos, -1);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryGetSubString works with proper params**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryGetSubstringWorks)
{
    EXPECT_OK(substr.TrySetStr("World"));
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_OK(text.TryGetSubString(0, 2, substr));
    EXPECT_TRUE(substr.Eq("He"));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryGetSubString returns an empty string when left = right.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryGetSubStringReturnsEmpty)
{
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_OK(substr.TrySetStr("World"));
    EXPECT_OK(text.TryGetSubString(1, 1, substr));
    EXPECT_EQ(substr.Len(), 0u);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryGetSubString fails when called on invalid intervals**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryGetSubStringFails)
{
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_OK(substr.TrySetStr("World"));
    EXPECT_ERR(text.TryGetSubString(-1, 1, substr));
    EXPECT_ERR(text.TryGetSubString(0, 30, substr));
    EXPECT_ERR(text.TryGetSubString(1, -1, substr));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryGetSubString fails when text contains a null terminator.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryGetSubStringFailsWithNullTerminator)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));
    text.buf[3] = '\0';
    EXPECT_ERR(text.TryGetSubString(0, 5, substr));
    text.buf[3] = 'l';
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryGetSubString testing MAX boundaries**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryGetSubstring_BoundaryMAX)
{
    EXPECT_OK(substr.TrySetStr("World"));
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_ERR(text.TryGetSubString(ULONG_MAX, 0, substr));
    EXPECT_ERR(text.TryGetSubString(0, ULONG_MAX, substr));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryGetSubString testing MAX boundaries**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryGetSubstring_BoundaryMIN)
{
    EXPECT_OK(substr.TrySetStr("World"));
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_OK(text.TryGetSubString(ULONG_MAX + 1, 1, substr));
    EXPECT_OK(text.TryGetSubString(0, ULONG_MAX + 1, substr));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryAppendChar fails when string is full.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryAppendCharFailsWhenStringIsFull)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));
    EXPECT_TRUE(text.IsFull());

    EXPECT_ERR(text.TryAppendChar('!'));
    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetStr fails and preserves old string when passing nullptr.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetStrFailsAndPreservesOldStringWhenPassingNullptr)
{
    EXPECT_OK(text.TrySetStr("Hello"));

    EXPECT_ERR(text.TrySetStr(nullptr));

    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "Hello");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetStr fails and preserves old string when new string doesn't fit.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetStrFailsAndPreservesOldStringWhenNewStringDoesntFit)
{
    EXPECT_OK(text.TrySetStr("Hello"));

    EXPECT_ERR(text.TrySetStr("Foo, Bar World!"));

    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "Hello");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetStr succeeds when new string barely fits.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetStrSucceedsWhenNewStringBarelyFits)
{
    EXPECT_OK(text.TrySetStr("Foo"));

    EXPECT_OK(text.TrySetStr("HelloWorld"));

    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetStr succeeds when new string fits.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetStrSucceedsWhenNewStringFits)
{
    EXPECT_OK(text.TrySetStr("Foo"));

    EXPECT_OK(text.TrySetStr("Hello!"));

    EXPECT_FALSE(text.IsFull());
    EXPECT_EQ(text.Len(), 6u);
    EXPECT_STREQ(text.AsStr(), "Hello!");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetStr succeeds when setting text to itself.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetStrSucceedsWhenSettingTextToItself)
{
    EXPECT_OK(text.TrySetStr("Hello!"));

    EXPECT_OK(text.TrySetStr(text.AsStr()));
    EXPECT_EQ(text.Len(), 6u);
    EXPECT_STREQ(text.AsStr(), "Hello!");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetStr succeeds when setting text to a subset of itself.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetStrSucceedsWhenSettingTextToASubsetOfItself)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));

    EXPECT_OK(text.TrySetStr(&text.AsStr()[5]));
    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "World");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetStr fails and preserves old string when other string instance doesn't fit.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetStrFailsAndPreservesOldStringWhenOtherStringInstanceDoesntFit)
{
    EXPECT_OK(text.TrySetStr("Hello"));

    utils::String<2u * MAX_LEN> other;
    EXPECT_OK(other.TrySetStr("Foo, Bar World!"));
    EXPECT_ERR(text.TrySetStr(other));

    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "Hello");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetStr succeeds when other string instance barely fits.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetStrSucceedsWhenOtherStringInstanceBarelyFits)
{
    EXPECT_OK(text.TrySetStr("Foo"));

    utils::String<MAX_LEN> other;
    EXPECT_OK(other.TrySetStr("HelloWorld"));
    EXPECT_OK(text.TrySetStr(other));

    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetStr succeeds when other string instance fits.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetStrSucceedsWhenOtherStringInstanceFits)
{
    EXPECT_OK(text.TrySetStr("Foo"));

    utils::String<MAX_LEN> other;
    EXPECT_OK(other.TrySetStr("Hello!"));
    EXPECT_OK(text.TrySetStr(other));

    EXPECT_FALSE(text.IsFull());
    EXPECT_EQ(text.Len(), 6u);
    EXPECT_STREQ(text.AsStr(), "Hello!");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetStr succeeds when setting text to its own instance.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetStrSucceedsWhenSettingTextToItsOwnInstance)
{
    EXPECT_OK(text.TrySetStr("Hello!"));

    EXPECT_OK(text.TrySetStr(text));
    EXPECT_EQ(text.Len(), 6u);
    EXPECT_STREQ(text.AsStr(), "Hello!");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr fails and preserves old string when passing nullptr.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrFailsAndPreservesOldStringWhenPassingNullptr)
{
    EXPECT_OK(text.TrySetStr("Hello"));

    EXPECT_ERR(text.TrySetNonEmptyStr(nullptr));

    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "Hello");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr fails and preserves old string when passing empty string.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrFailsAndPreservesOldStringWhenPassingEmptyString)
{
    EXPECT_OK(text.TrySetStr("Hello"));

    EXPECT_ERR(text.TrySetNonEmptyStr(""));

    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "Hello");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr fails and preserves old string when new string doesn't fit.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrFailsAndPreservesOldStringWhenNewStringDoesntFit)
{
    EXPECT_OK(text.TrySetStr("Hello"));

    EXPECT_ERR(text.TrySetNonEmptyStr("Foo, Bar World!"));

    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "Hello");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr succeeds when new string barely fits.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrSucceedsWhenNewStringBarelyFits)
{
    EXPECT_OK(text.TrySetStr("Foo"));

    EXPECT_OK(text.TrySetNonEmptyStr("HelloWorld"));

    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr succeeds when new string fits.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrSucceedsWhenNewStringFits)
{
    EXPECT_OK(text.TrySetStr("Foo"));

    EXPECT_OK(text.TrySetNonEmptyStr("Hello!"));

    EXPECT_FALSE(text.IsFull());
    EXPECT_EQ(text.Len(), 6u);
    EXPECT_STREQ(text.AsStr(), "Hello!");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr succeeds when setting text to itself, if it's not empty.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrSucceedsWhenSettingTextToItselfIfItsNotEmpty)
{
    EXPECT_OK(text.TrySetStr("Hello!"));

    EXPECT_OK(text.TrySetNonEmptyStr(text.AsStr()));
    EXPECT_EQ(text.Len(), 6u);
    EXPECT_STREQ(text.AsStr(), "Hello!");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr fails when setting text to itself, if it's empty.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrFailsWhenSettingTextToItselfIfItsEmpty)
{
    EXPECT_ERR(text.TrySetNonEmptyStr(text.AsStr()));
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr succeeds when setting text to a subset of itself, if it's not empty.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrSucceedsWhenSettingTextToASubsetOfItselfIfItsNotEmpty)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));

    EXPECT_OK(text.TrySetNonEmptyStr(&text.AsStr()[5]));
    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "World");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr fails when setting text to a subset of itself, if it's empty.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrFailsWhenSettingTextToASubsetOfItselfIfItsEmpty)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));

    EXPECT_ERR(text.TrySetNonEmptyStr(&text.AsStr()[MAX_LEN]));
    EXPECT_TRUE(text.IsFull());
    EXPECT_EQ(text.Len(), 10u);
    EXPECT_STREQ(text.AsStr(), "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr fails and preserves old string when passing empty string instance.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrFailsAndPreservesOldStringWhenPassingEmptyStringInstance)
{
    EXPECT_OK(text.TrySetStr("Hello"));

    utils::String<MAX_LEN> other;
    EXPECT_TRUE(other.IsEmpty());

    EXPECT_ERR(text.TrySetNonEmptyStr(other));

    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "Hello");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr fails and preserves old string when other string instance doesn't fit.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrFailsAndPreservesOldStringWhenOtherStringInstanceDoesntFit)
{
    EXPECT_OK(text.TrySetStr("Hello"));

    utils::String<2u * MAX_LEN> other;
    EXPECT_OK(other.TrySetStr("Foo, Bar World!"));
    EXPECT_ERR(text.TrySetNonEmptyStr(other));

    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "Hello");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr succeeds when other string instance barely fits.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrSucceedsWhenOtherStringInstanceBarelyFits)
{
    EXPECT_OK(text.TrySetStr("Foo"));

    utils::String<MAX_LEN> other;
    EXPECT_OK(other.TrySetStr("HelloWorld"));
    EXPECT_OK(text.TrySetNonEmptyStr(other));

    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr succeeds when other string instance fits.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrSucceedsWhenOtherStringInstanceFits)
{
    EXPECT_OK(text.TrySetStr("Foo"));

    utils::String<MAX_LEN> other;
    EXPECT_OK(other.TrySetStr("Hello!"));
    EXPECT_OK(text.TrySetNonEmptyStr(other));

    EXPECT_FALSE(text.IsFull());
    EXPECT_EQ(text.Len(), 6u);
    EXPECT_STREQ(text.AsStr(), "Hello!");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr succeeds when setting text to its own instance, if it's not empty.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrSucceedsWhenSettingTextToItsOwnInstanceIfItsNotEmpty)
{
    EXPECT_OK(text.TrySetStr("Hello!"));

    EXPECT_OK(text.TrySetNonEmptyStr(text));
    EXPECT_EQ(text.Len(), 6u);
    EXPECT_STREQ(text.AsStr(), "Hello!");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TrySetNonEmptyStr fails when setting text to its own instance, if it's empty.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TrySetNonEmptyStrFailsWhenSettingTextToItsOwnInstanceIfItsEmpty)
{
    EXPECT_ERR(text.TrySetNonEmptyStr(text));
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryAppendStr fails when passing nullptr.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryAppendStrFailsWhenPassingNullptr)
{
    EXPECT_OK(text.TrySetStr("Hello"));

    EXPECT_ERR(text.TryAppendStr(nullptr));

    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "Hello");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryAppendStr fails when new string doesn't fit.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryAppendStrFailsWhenNewStringDoesntFit)
{
    EXPECT_OK(text.TrySetStr("Hello"));

    EXPECT_ERR(text.TryAppendStr("World!"));

    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "Hello");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryAppendStr succeeds when new string barely fits.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryAppendStrSucceedsWhenNewStringBarelyFits)
{
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_FALSE(text.IsFull());

    EXPECT_OK(text.TryAppendStr("World"));

    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryAppendStr succeeds when new string fits.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryAppendStrSucceedsWhenNewStringFits)
{
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_FALSE(text.IsFull());

    EXPECT_OK(text.TryAppendStr("!"));

    EXPECT_FALSE(text.IsFull());
    EXPECT_EQ(text.Len(), 6u);
    EXPECT_STREQ(text.AsStr(), "Hello!");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryAppendStr succeeds when appending itself.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryAppendStrSucceedsWhenAppendingItself)
{
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_OK(text.TryAppendStr(text.AsStr()));

    EXPECT_TRUE(text.IsFull());
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_STREQ(text.AsStr(), "HelloHello");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryAppendStr succeeds when appending a subset of itself.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryAppendStrSucceedsWhenAppendingASubsetOfItself)
{
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_OK(text.TryAppendStr(&text.AsStr()[3]));

    EXPECT_EQ(text.Len(), 7u);
    EXPECT_STREQ(text.AsStr(), "Hellolo");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryAppendStr fails when other string instance doesn't fit.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryAppendStrFailsWhenOtherStringInstanceDoesntFit)
{
    EXPECT_OK(text.TrySetStr("Hello"));

    utils::String<MAX_LEN> other;
    EXPECT_OK(other.TryAppendStr("World!"));

    EXPECT_ERR(text.TryAppendStr(other));

    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "Hello");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryAppendStr succeeds when other string instance barely fits.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryAppendStrSucceedsWhenOtherStringInstanceBarelyFits)
{
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_FALSE(text.IsFull());

    utils::String<MAX_LEN> other;
    EXPECT_OK(other.TryAppendStr("World"));

    EXPECT_OK(text.TryAppendStr(other));

    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryAppendStr succeeds when other string instance fits.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryAppendStrSucceedsWhenOtherStringInstanceFits)
{
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_FALSE(text.IsFull());

    utils::String<MAX_LEN> other;
    EXPECT_OK(other.TryAppendStr("!"));

    EXPECT_OK(text.TryAppendStr(other));

    EXPECT_FALSE(text.IsFull());
    EXPECT_EQ(text.Len(), 6u);
    EXPECT_STREQ(text.AsStr(), "Hello!");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryAppendStr succeeds when appending its own instance.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryAppendStrSucceedsWhenAppendingItsOwnInstance)
{
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_OK(text.TryAppendStr(text));

    EXPECT_TRUE(text.IsFull());
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_STREQ(text.AsStr(), "HelloHello");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryPopChar fails when string is empty.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPopCharFailsWhenStringIsEmpty)
{
    char popped = 'c';
    EXPECT_TRUE(text.IsEmpty());

    EXPECT_ERR(text.TryPopChar(popped));

    EXPECT_TRUE(text.IsEmpty());
    EXPECT_EQ(popped, '\0');
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryPopChar succeeds when string is not empty.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPopCharSucceedsWhenStringIsNotEmpty)
{
    char popped = 'c';
    EXPECT_OK(text.TryAppendStr("Hello"));
    EXPECT_FALSE(text.IsEmpty());

    EXPECT_OK(text.TryPopChar(popped));
    EXPECT_EQ(popped, 'o');

    EXPECT_FALSE(text.IsEmpty());
    EXPECT_EQ(text.Len(), 4u);
    EXPECT_STREQ(text.AsStr(), "Hell");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryPopChar succeeds when string is full.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPopCharSucceedsWhenStringIsFull)
{
    char popped = 'c';
    EXPECT_OK(text.TrySetStr("HelloWorld"));
    EXPECT_TRUE(text.IsFull());

    EXPECT_OK(text.TryPopChar(popped));
    EXPECT_EQ(popped, 'd');

    EXPECT_FALSE(text.IsFull());
    EXPECT_EQ(text.Len(), MAX_LEN - 1u);
    EXPECT_STREQ(text.AsStr(), "HelloWorl");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryTruncate fails when passing out of bounds index to empty string.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryTruncateFailsWhenPassingOutOfBoundsIndexToEmptyString)
{
    EXPECT_ERR(text.TryTruncate(5u));
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");

    EXPECT_ERR(text.TryTruncate(MAX_LEN));
    CheckInvariants();
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");

    EXPECT_ERR(text.TryTruncate(MAX_LEN + 1u));
    CheckInvariants();
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");

    EXPECT_ERR(text.TryTruncate(100u));
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryTruncate fails when passing out of bounds index to full string.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryTruncateFailsWhenPassingOutOfBoundsIndexToFullString)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());

    EXPECT_ERR(text.TryTruncate(MAX_LEN + 1u));
    CheckInvariants();
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");

    EXPECT_ERR(text.TryTruncate(100u));
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryTruncate succeeds when passing inbounds index.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryTruncateSucceedsWhenPassingInboundsIndex)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());

    EXPECT_OK(text.TryTruncate(MAX_LEN));
    CheckInvariants();
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");

    EXPECT_OK(text.TryTruncate(MAX_LEN - 1));
    CheckInvariants();
    EXPECT_EQ(text.Len(), MAX_LEN - 1);
    EXPECT_FALSE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorl");

    EXPECT_OK(text.TryTruncate(MAX_LEN - 1));
    CheckInvariants();
    EXPECT_EQ(text.Len(), MAX_LEN - 1);
    EXPECT_FALSE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorl");

    EXPECT_OK(text.TryTruncate(5u));
    CheckInvariants();
    EXPECT_EQ(text.Len(), 5u);
    EXPECT_FALSE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "Hello");

    EXPECT_OK(text.TryTruncate(5u));
    CheckInvariants();
    EXPECT_EQ(text.Len(), 5u);
    EXPECT_FALSE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "Hello");

    EXPECT_OK(text.TryTruncate(1u));
    CheckInvariants();
    EXPECT_EQ(text.Len(), 1u);
    EXPECT_FALSE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "H");

    EXPECT_OK(text.TryTruncate(0u));
    CheckInvariants();
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");

    EXPECT_OK(text.TryTruncate(0u));
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryRemove fails when passing out of bounds index to empty string.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryRemoveFailsWhenPassingOutOfBoundsIndexToEmptyString)
{
    char removed = 'c';

    EXPECT_ERR(text.TryRemove(removed, 0u));
    CheckInvariants();
    EXPECT_EQ(removed, '\0');
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");

    EXPECT_ERR(text.TryRemove(removed, 5u));
    CheckInvariants();
    EXPECT_EQ(removed, '\0');
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");

    EXPECT_ERR(text.TryRemove(removed, MAX_LEN));
    CheckInvariants();
    EXPECT_EQ(removed, '\0');
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");

    EXPECT_ERR(text.TryRemove(removed, MAX_LEN + 1u));
    CheckInvariants();
    EXPECT_EQ(removed, '\0');
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");

    EXPECT_ERR(text.TryRemove(removed, 100u));
    EXPECT_EQ(removed, '\0');
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryRemove fails when passing out of bounds index to full string.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryRemoveFailsWhenPassingOutOfBoundsIndexToFullString)
{
    char removed = 'c';

    EXPECT_OK(text.TrySetStr("HelloWorld"));
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());

    EXPECT_ERR(text.TryRemove(removed, MAX_LEN));
    CheckInvariants();
    EXPECT_EQ(removed, '\0');
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");

    EXPECT_ERR(text.TryRemove(removed, MAX_LEN + 1u));
    CheckInvariants();
    EXPECT_EQ(removed, '\0');
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");

    EXPECT_ERR(text.TryRemove(removed, 100u));
    EXPECT_EQ(removed, '\0');
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryRemove succeeds when passing inbounds index.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryRemoveSucceedsWhenPassingInboundsIndex)
{
    char removed = 'c';

    EXPECT_OK(text.TrySetStr("HelloWorld"));
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_TRUE(text.IsFull());

    EXPECT_OK(text.TryRemove(removed, MAX_LEN - 1));
    CheckInvariants();
    EXPECT_EQ(removed, 'd');
    EXPECT_EQ(text.Len(), MAX_LEN - 1);
    EXPECT_FALSE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorl");

    EXPECT_OK(text.TryRemove(removed, 5u));
    CheckInvariants();
    EXPECT_EQ(removed, 'W');
    EXPECT_EQ(text.Len(), MAX_LEN - 2);
    EXPECT_FALSE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "Helloorl");

    EXPECT_OK(text.TryRemove(removed, 1u));
    CheckInvariants();
    EXPECT_EQ(removed, 'e');
    EXPECT_EQ(text.Len(), MAX_LEN - 3);
    EXPECT_FALSE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "Hlloorl");

    EXPECT_OK(text.TryRemove(removed, 0u));
    CheckInvariants();
    EXPECT_EQ(removed, 'H');
    EXPECT_EQ(text.Len(), MAX_LEN - 4);
    EXPECT_FALSE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "lloorl");

    text.Clear();
    EXPECT_OK(text.TryAppendChar('H'));
    EXPECT_STREQ(text.AsStr(), "H");

    EXPECT_OK(text.TryRemove(removed, 0u));
    EXPECT_EQ(removed, 'H');
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Clear always succeeds.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, ClearAlwaysSucceeds)
{
    text.Clear();
    CheckInvariants();
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");

    EXPECT_OK(text.TryAppendStr("Hello"));

    text.Clear();
    CheckInvariants();
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");

    EXPECT_OK(text.TrySetStr("HelloWorld"));

    text.Clear();
    EXPECT_EQ(text.Len(), 0u);
    EXPECT_TRUE(text.IsEmpty());
    EXPECT_STREQ(text.AsStr(), "");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryPrintIntoAsFarAsPossible called**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPrintIntoAsFarAsPossiblecCalled)
{
    EXPECT_OK(text.TryPrintIntoAsFarAsPossible("test\n", StdReturnType::OK));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryPrintIntoAsFarAsPossible fails on nullptr format**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPrintIntoAsFarAsPossibleFailsOnNullptrFormat)
{
    EXPECT_ERR(text.TryPrintIntoAsFarAsPossible(nullptr, StdReturnType::OK));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Called TryPrintInto fails on nullptr format**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPrintIntoFailsOnNullptrFormat)
{
    EXPECT_ERR(text.TryPrintInto(nullptr, StdReturnType::OK));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryPrintIntoWithVaList fails on nullptr format.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPrintIntoWithVaListFailsOnNullptrFormat)
{
    EXPECT_ERR(TryPrintIntoWithVaList(nullptr));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryPrintIntoWithVaList fails when formatted text is too long.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPrintIntoWithVaListFailsWhenFormattedTextIsTooLong)
{
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_ERR(TryPrintIntoWithVaList(", %s!", "World"));
    EXPECT_EQ(text.Len(), 5u);
    EXPECT_STREQ(text.AsStr(), "Hello");

    EXPECT_OK(text.TryAppendStr("World"));
    EXPECT_TRUE(text.IsFull());

    EXPECT_ERR(TryPrintIntoWithVaList("!"));
    EXPECT_TRUE(text.IsFull());
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_STREQ(text.AsStr(), "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryPrintIntoWithVaList fails when the formatted text contains a nul-terminator.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPrintIntoWithVaListFailsWhenFormattedTextContainsANulTerminator)
{
    EXPECT_OK(text.TrySetStr("Foo"));

    EXPECT_ERR(TryPrintIntoWithVaList("Hel%clo", '\0'));
    CheckInvariants();
    EXPECT_EQ(text.Len(), 3u);
    EXPECT_STREQ(text.AsStr(), "Foo");

    EXPECT_ERR(TryPrintIntoWithVaList("%c", '\0'));
    EXPECT_EQ(text.Len(), 3u);
    EXPECT_STREQ(text.AsStr(), "Foo");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryPrintIntoWithVaList succeeds otherwise.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPrintIntoWithVaListSucceedsOtherwise)
{
    EXPECT_OK(TryPrintIntoWithVaList("%s%s", "Hello", "World"));
    CheckInvariants();
    EXPECT_TRUE(text.IsFull());
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_STREQ(text.AsStr(), "HelloWorld");

    text.Clear();

    EXPECT_OK(TryPrintIntoWithVaList("Hello"));
    CheckInvariants();
    EXPECT_STREQ(text.AsStr(), "Hello");

    EXPECT_OK(TryPrintIntoWithVaList("!"));
    EXPECT_STREQ(text.AsStr(), "Hello!");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryPrintIntoAsFarAsPossibleWithVaList fails on nullptr format.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPrintIntoAsFarAsPossibleWithVaListFailsOnNullptrFormat)
{
    EXPECT_ERR(TryPrintIntoAsFarAsPossibleWithVaList(nullptr));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryPrintIntoAsFarAsPossibleWithVaList succeeds when formatted text is too long.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPrintIntoAsFarAsPossibleWithVaListFailsWhenFormattedTextIsTooLong)
{
    EXPECT_OK(text.TrySetStr("Hello"));
    EXPECT_OK(TryPrintIntoAsFarAsPossibleWithVaList(", %s!", "World"));
    CheckInvariants();
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_STREQ(text.AsStr(), "Hello, Wor");

    EXPECT_OK(text.TryTruncate(5));
    EXPECT_OK(text.TryAppendStr("World"));
    EXPECT_TRUE(text.IsFull());
    EXPECT_STREQ(text.AsStr(), "HelloWorld");

    EXPECT_OK(TryPrintIntoAsFarAsPossibleWithVaList("!"));
    EXPECT_TRUE(text.IsFull());
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_STREQ(text.AsStr(), "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryPrintIntoAsFarAsPossibleWithVaList fails when the formatted text contains a nul-terminator.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPrintIntoAsFarAsPossibleWithVaListFailsWhenFormattedTextContainsANulTerminator)
{
    EXPECT_OK(text.TrySetStr("Foo"));

    EXPECT_ERR(TryPrintIntoAsFarAsPossibleWithVaList("Hel%clo", '\0'));
    CheckInvariants();
    EXPECT_EQ(text.Len(), 3u);
    EXPECT_STREQ(text.AsStr(), "Foo");

    EXPECT_ERR(TryPrintIntoAsFarAsPossibleWithVaList("%c", '\0'));
    EXPECT_EQ(text.Len(), 3u);
    EXPECT_STREQ(text.AsStr(), "Foo");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryPrintIntoAsFarAsPossibleWithVaList succeeds otherwise.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryPrintIntoAsFarAsPossibleWithVaListSucceedsOtherwise)
{
    EXPECT_OK(TryPrintIntoAsFarAsPossibleWithVaList("%s%s", "Hello", "World"));
    CheckInvariants();
    EXPECT_TRUE(text.IsFull());
    EXPECT_EQ(text.Len(), MAX_LEN);
    EXPECT_STREQ(text.AsStr(), "HelloWorld");

    text.Clear();

    EXPECT_OK(TryPrintIntoAsFarAsPossibleWithVaList("Hello"));
    CheckInvariants();
    EXPECT_STREQ(text.AsStr(), "Hello");

    EXPECT_OK(TryPrintIntoAsFarAsPossibleWithVaList("!"));
    EXPECT_STREQ(text.AsStr(), "Hello!");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AsStr always returns a pointer to the string.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, AsStrAlwaysReturnsAPointerToTheString)
{
    EXPECT_STREQ(text.AsStr(), "");
    CheckInvariants();
    EXPECT_OK(text.TryAppendStr("Hello"));
    EXPECT_STREQ(text.AsStr(), "Hello");
    CheckInvariants();
    EXPECT_OK(text.TryAppendStr("World"));
    EXPECT_STREQ(text.AsStr(), "HelloWorld");
    CheckInvariants();
    EXPECT_OK(text.TryTruncate(4u));
    EXPECT_STREQ(text.AsStr(), "Hell");
    CheckInvariants();
    text.Clear();
    EXPECT_STREQ(text.AsStr(), "");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: IsEmpty only returns true on empty strings.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, IsEmptyOnlyReturnsTrueOnEmptyStrings)
{
    EXPECT_STREQ(text.AsStr(), "");
    EXPECT_TRUE(text.IsEmpty());
    CheckInvariants();
    EXPECT_OK(text.TryAppendStr("Hello"));
    EXPECT_FALSE(text.IsEmpty());
    CheckInvariants();
    EXPECT_OK(text.TryAppendStr("World"));
    EXPECT_FALSE(text.IsEmpty());
    CheckInvariants();
    EXPECT_OK(text.TryTruncate(4u));
    EXPECT_FALSE(text.IsEmpty());
    CheckInvariants();
    text.Clear();
    EXPECT_STREQ(text.AsStr(), "");
    EXPECT_TRUE(text.IsEmpty());
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Len always returns the length of the string.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, LenAlwaysReturnsTheLengthOfTheString)
{
    EXPECT_STREQ(text.AsStr(), "");
    EXPECT_EQ(text.Len(), 0u);
    CheckInvariants();
    EXPECT_OK(text.TryAppendStr("Hello"));
    EXPECT_EQ(text.Len(), 5u);
    CheckInvariants();
    EXPECT_OK(text.TryAppendStr("World"));
    EXPECT_EQ(text.Len(), MAX_LEN);
    CheckInvariants();
    EXPECT_OK(text.TryTruncate(4u));
    EXPECT_EQ(text.Len(), 4u);
    CheckInvariants();
    text.Clear();
    EXPECT_EQ(text.Len(), 0u);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryFind returns nullptr when character is not in the string.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryFindReturnsNullptrWhenCharacterIsNotInTheString)
{
    EXPECT_OK(text.TrySetStr("Hello!"));
    EXPECT_EQ(nullptr, text.TryFind('c'));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryFind returns nullptr when searching a nul-terminator.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryFindReturnsNullptrWhenSearchingANulTerminator)
{
    EXPECT_OK(text.TrySetStr("Hello!"));
    EXPECT_EQ(nullptr, text.TryFind('\0'));
    CheckInvariants();

    text.Clear();
    EXPECT_EQ(nullptr, text.TryFind('\0'));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryFind finds first occuring character.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryFindFindsFirstOccuringCharacter)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));
    EXPECT_STREQ("lloWorld", text.TryFind('l'));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryFindReverse returns nullptr when character is not in the string.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryFindReverseReturnsNullptrWhenCharacterIsNotInTheString)
{
    EXPECT_OK(text.TrySetStr("Hello!"));
    EXPECT_EQ(nullptr, text.TryFindReverse('c'));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryFindReverse returns nullptr when searching a nul-terminator.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryFindReverseReturnsNullptrWhenSearchingANulTerminator)
{
    EXPECT_OK(text.TrySetStr("Hello!"));
    EXPECT_EQ(nullptr, text.TryFindReverse('\0'));
    CheckInvariants();

    text.Clear();
    EXPECT_EQ(nullptr, text.TryFindReverse('\0'));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryFindReverse finds last occurring character.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryFindReverseFindsLastOccuringCharacter)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));
    EXPECT_STREQ("ld", text.TryFindReverse('l'));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Contains returns false when character is not in the string.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, ContainsReturnsFalseWhenCharacterIsNotInTheString)
{
    EXPECT_OK(text.TrySetStr("Hello!"));
    EXPECT_FALSE(text.Contains('k'));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Contains returns false when nul-terminator is given.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, ContainsReturnsFalseWhenNulTerminaterIsGiven)
{
    EXPECT_OK(text.TrySetStr("Hello!"));
    EXPECT_FALSE(text.Contains('\0'));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Contains returns true when character is in the string.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, ContainsReturnsTrueWhenCharacterIsInTheString)
{
    EXPECT_OK(text.TrySetStr("Hello!"));
    EXPECT_TRUE(text.Contains('e'));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Eq returns true when two strings are equal.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, EqReturnsTrueWhenTwoStringsAreEqual)
{
    utils::String<MAX_LEN> s1;
    utils::String<MAX_LEN> s2;
    utils::String<2u * MAX_LEN> s3;
    utils::String<MAX_LEN> s4;
    utils::String<MAX_LEN> s5;
    EXPECT_OK(s1.TrySetStr("Hello"));
    EXPECT_OK(s2.TrySetStr("Hello"));
    EXPECT_OK(s3.TrySetStr("Hello"));
    EXPECT_OK(s4.TrySetStr(""));
    EXPECT_OK(s5.TrySetStr(""));

    EXPECT_TRUE(s1.Eq(s1));
    CheckInvariants();
    EXPECT_TRUE(s1.Eq(s2));
    CheckInvariants();
    EXPECT_TRUE(s1.Eq(s3));
    CheckInvariants();
    EXPECT_TRUE(s4.Eq(s5));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Eq returns false when two strings are not equal.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, EqReturnsFalseWhenTwoStringsAreNotEqual)
{
    utils::String<MAX_LEN> s1;
    utils::String<MAX_LEN> s2;
    utils::String<2u * MAX_LEN> s3;
    EXPECT_OK(s1.TrySetStr("Hello"));
    EXPECT_OK(s2.TrySetStr("World"));
    EXPECT_OK(s3.TrySetStr(""));

    EXPECT_FALSE(s1.Eq(s2));
    CheckInvariants();
    EXPECT_FALSE(s2.Eq(s3));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Eq with literals returns true when two strings are equal.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, EqWithLiteralsReturnsTrueWhenTwoStringsAreEqual)
{
    utils::String<MAX_LEN> s1;
    utils::String<MAX_LEN> s2;

    EXPECT_OK(s1.TrySetStr("Hello"));
    EXPECT_OK(s2.TrySetStr(""));

    EXPECT_TRUE(s1.Eq("Hello"));
    CheckInvariants();
    EXPECT_TRUE(s2.Eq(""));
    CheckInvariants();
    EXPECT_TRUE(s2.Eq("\0"));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Eq wit literals returns false when two strings are not equal.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, EqWithLiteralsReturnsFalseWhenTwoStringsAreNotEqual)
{
    utils::String<MAX_LEN> s1;
    utils::String<MAX_LEN> s2;
    utils::String<MAX_LEN> s3;

    EXPECT_OK(s1.TrySetStr("Hello"));
    EXPECT_OK(s2.TrySetStr(""));

    EXPECT_FALSE(s1.Eq("World"));
    CheckInvariants();
    EXPECT_FALSE(s2.Eq("Hello"));
    CheckInvariants();
    EXPECT_FALSE(s1.Eq("HelloWorld"));
    CheckInvariants();
    EXPECT_FALSE(s1.Eq("\0"));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Eq wit literals returns false when passing nullptr.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, EqWithLiteralsReturnsFalseWhenPassingNullptr)
{
    utils::String<MAX_LEN> s1;
    utils::String<MAX_LEN> s2;
    utils::String<MAX_LEN> s3;

    EXPECT_OK(s1.TrySetStr("Hello"));
    EXPECT_OK(s2.TrySetStr(""));

    EXPECT_FALSE(s1.Eq(nullptr));
    CheckInvariants();
    EXPECT_FALSE(s2.Eq(nullptr));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Compare returns less than zero when the first not matching character is lower than the other**
///
/// @endverbatim
/// @}
TEST_F(String_UT, CompareReturnsLessThanZeroWhenTheFirstNotMatchingCharacterIsLowerThanTheOther)
{
    utils::String<MAX_LEN> s1;
    utils::String<MAX_LEN> s2;
    EXPECT_OK(s1.TrySetStr("Hello"));
    EXPECT_OK(s2.TrySetStr("World"));

    EXPECT_LT(s1.Compare(s2), 0);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Compare returns zero when content of both string instances are equal.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, CompareReturnsZeroWhenContentOfBothStringInstancesAreEqual)
{
    utils::String<MAX_LEN> s1;
    utils::String<MAX_LEN> s2;
    utils::String<MAX_LEN> s3;
    utils::String<MAX_LEN> s4;
    EXPECT_OK(s1.TrySetStr("Hello"));
    EXPECT_OK(s2.TrySetStr("Hello"));
    EXPECT_OK(s3.TrySetStr(""));
    EXPECT_OK(s4.TrySetStr(""));

    EXPECT_EQ(s1.Compare(s2), 0);
    CheckInvariants();
    EXPECT_EQ(s3.Compare(s4), 0);
    CheckInvariants();
    EXPECT_EQ(s1.Compare(s1), 0);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Compare returns greater than zero when the first not matching character is lower than the other**
///
/// @endverbatim
/// @}
TEST_F(String_UT, CompareReturnsGreaterThanZeroWhenTheFirstNotMatchingCharacterIsLowerThanTheOther)
{
    utils::String<MAX_LEN> s1;
    utils::String<MAX_LEN> s2;
    EXPECT_OK(s1.TrySetStr("World"));
    EXPECT_OK(s2.TrySetStr("Hello"));

    EXPECT_GT(s1.Compare(s2), 0);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryCompare with literal returns less than zero when the first not matching character is lower than the other.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryCompareWithLiteralReturnsLessThanZeroWhenTheFirstNotMatchingCharacterIsLowerThanTheOther)
{
    utils::String<MAX_LEN> s1;
    utils::String<MAX_LEN> s2;
    EXPECT_OK(s1.TrySetStr("Hello"));

    int diff = 0;
    EXPECT_OK(s1.TryCompare(diff, "World"));
    CheckInvariants();
    EXPECT_LT(diff, 0);

    diff = 0;
    EXPECT_OK(s1.TryCompare(diff, "HelloWorld"));
    EXPECT_LT(diff, 0);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryCompare with literals returns zero when content of both string instances are equal.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryCompareWithLiteralsReturnsZeroWhenContentOfBothStringInstancesAreEqual)
{
    utils::String<MAX_LEN> s1;
    utils::String<MAX_LEN> s2;
    EXPECT_OK(s1.TrySetStr("Hello"));
    EXPECT_OK(s2.TrySetStr(""));

    int diff = 5;
    EXPECT_OK(s1.TryCompare(diff, "Hello"));
    CheckInvariants();
    EXPECT_EQ(diff, 0);

    diff = 5;
    EXPECT_OK(s2.TryCompare(diff, ""));
    EXPECT_EQ(diff, 0);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryCompare with literals returns greater than zero when the first not matching character is lower than the other.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryCompareWithLiteralsReturnsGreaterThanZeroWhenTheFirstNotMatchingCharacterIsLowerThanTheOther)
{
    utils::String<MAX_LEN> s1;
    utils::String<MAX_LEN> s2;
    EXPECT_OK(s1.TrySetStr("World"));

    int diff = 0;
    EXPECT_OK(s1.TryCompare(diff, "Hello"));
    EXPECT_GT(diff, 0);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TryCompare fails when passing nullptr.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, TryCompareFailsWhenPasssingNullptr)
{
    EXPECT_OK(text.TrySetStr("Hello"));

    int diff = 5;
    EXPECT_ERR(text.TryCompare(diff, nullptr));
    CheckInvariants();
    EXPECT_EQ(diff, 0);

    text.Clear();

    diff = 5;
    EXPECT_ERR(text.TryCompare(diff, nullptr));
    EXPECT_EQ(diff, 0);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: JustSetLenAndDontNulTerminate sets the length.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, JustSetLenAndDontNulTerminateSetsTheLength)
{

    // Tests for private methods. Don't necessarily verify the invariants for these,
    // as they are building blocks to ensure that the invariants are upheld in the
    // public methods.
    text.JustSetLenAndDontNulTerminate(0u);
    EXPECT_EQ(text.len, 0u);

    text.JustSetLenAndDontNulTerminate(5u);
    EXPECT_EQ(text.len, 5u);

    text.JustSetLenAndDontNulTerminate(25u);
    EXPECT_EQ(text.len, 25u);

    text.JustSetLenAndDontNulTerminate(10u);
    EXPECT_EQ(text.len, 10u);

    text.JustSetLenAndDontNulTerminate(0u);
    EXPECT_EQ(text.len, 0u);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: JustSetLenAndDontNulTerminate does not nul-terminate.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, JustSetLenAndDontNulTerminateDoesNotNulTerminate)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));
    text.JustSetLenAndDontNulTerminate(5u);
    EXPECT_STREQ(text.buf, "HelloWorld");
    text.JustSetLenAndDontNulTerminate(0u);
    EXPECT_STREQ(text.buf, "HelloWorld");
    text.JustSetLenAndDontNulTerminate(10u);
    EXPECT_STREQ(text.buf, "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ReNulTerminate places the nul-terminator at len.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, ReNulTerminatePlacesTheNulTerminatorAtLen)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));

    text.ReNulTerminate();
    CheckInvariants();
    EXPECT_STREQ(text.buf, "HelloWorld");

    text.len = 5u;
    text.ReNulTerminate();
    CheckInvariants();
    EXPECT_STREQ(text.buf, "Hello");

    text.len = 0u;
    text.ReNulTerminate();
    EXPECT_STREQ(text.buf, "");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetLenAndNulTerminate sets the length.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, SetLenAndNulTerminateSetsTheLength)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));

    text.SetLenAndNulTerminate(10u);
    CheckInvariants();
    EXPECT_EQ(text.len, 10u);

    text.SetLenAndNulTerminate(5u);
    CheckInvariants();
    EXPECT_EQ(text.len, 5u);

    text.SetLenAndNulTerminate(0u);
    EXPECT_EQ(text.len, 0u);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetLenAndNulTerminate places the nul-terminator at len.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, SetLenAndNulTerminatePlacesTheNulTerminatorAtLen)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));

    text.SetLenAndNulTerminate(10u);
    CheckInvariants();
    EXPECT_STREQ(text.buf, "HelloWorld");

    text.SetLenAndNulTerminate(5u);
    CheckInvariants();
    EXPECT_STREQ(text.buf, "Hello");

    text.SetLenAndNulTerminate(0u);
    EXPECT_STREQ(text.buf, "");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: JustBoundsCheckNewLen fails when the new length is out of bounds.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, JustBoundsCheckNewLenFailsWhenTheNewLengthIsOutOfBounds)
{
    // Explicitly don't use the text instance because we also want to ensure
    // that the instance can not be modified by the method.
    EXPECT_ERR(utils::String<MAX_LEN>::JustBoundsCheckNewLen(MAX_LEN + 1u));
    EXPECT_ERR(utils::String<MAX_LEN>::JustBoundsCheckNewLen(MAX_LEN + 2u));
    EXPECT_ERR(utils::String<MAX_LEN>::JustBoundsCheckNewLen(100u));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: JustBoundsCheckNewLen succeeds when the new length is inbounds.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, JustBoundsCheckNewLenSucceedshenTheNewLengthIsInbounds)
{
    EXPECT_OK(utils::String<MAX_LEN>::JustBoundsCheckNewLen(0u));
    EXPECT_OK(utils::String<MAX_LEN>::JustBoundsCheckNewLen(1u));
    EXPECT_OK(utils::String<MAX_LEN>::JustBoundsCheckNewLen(MAX_LEN));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: BoundsCheckNewLenOrReNulTerminate fails when the new length is out of bounds**
///
/// @endverbatim
/// @}
TEST_F(String_UT, BoundsCheckNewLenOrReNulTerminateFailsWhenTheNewLengthIsOutOfBounds)
{
    EXPECT_ERR(text.BoundsCheckNewLenOrReNulTerminate(MAX_LEN + 1u));
    CheckInvariants();
    EXPECT_ERR(text.BoundsCheckNewLenOrReNulTerminate(MAX_LEN + 2u));
    CheckInvariants();
    EXPECT_ERR(text.BoundsCheckNewLenOrReNulTerminate(100u));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: BoundsCheckNewLenOrReNulTerminate succeeds when the new length is inbounds.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, BoundsCheckNewLenOrReNulTerminateSucceedsWhenTheNewLengthIsInbounds)
{
    EXPECT_OK(text.JustBoundsCheckNewLen(0u));
    CheckInvariants();
    EXPECT_OK(text.JustBoundsCheckNewLen(1u));
    CheckInvariants();
    EXPECT_OK(text.JustBoundsCheckNewLen(MAX_LEN));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: BoundsCheckNewLenOrReNulTerminate places a nul-terminator at the old len when it fails.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, BoundsCheckNewLenOrReNulTerminatePlacesANulTerminatorAtTheOldLenWhenItFails)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));

    text.len = 5u;
    EXPECT_ERR(text.BoundsCheckNewLenOrReNulTerminate(MAX_LEN + 1u));
    CheckInvariants();
    EXPECT_STREQ(text.buf, "Hello");

    text.len = 0u;
    EXPECT_ERR(text.BoundsCheckNewLenOrReNulTerminate(MAX_LEN + 2u));
    EXPECT_STREQ(text.buf, "");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: BoundsCheckNewLenOrReNulTerminate does not place a nul-terminator at the old len when it succeeds.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, BoundsCheckNewLenOrReNulTerminateDoesNotPlaceANulTerminatorAtTheOldLenWhenItSucceeds)
{
    EXPECT_OK(text.TrySetStr("HelloWorld"));

    EXPECT_OK(text.JustBoundsCheckNewLen(0u));
    CheckInvariants();
    EXPECT_STREQ(text.buf, "HelloWorld");

    EXPECT_OK(text.JustBoundsCheckNewLen(1u));
    CheckInvariants();
    EXPECT_STREQ(text.buf, "HelloWorld");

    EXPECT_OK(text.JustBoundsCheckNewLen(MAX_LEN));
    EXPECT_STREQ(text.buf, "HelloWorld");
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: EnsureNotNullptr fails when passing a nullptr.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, EnsureNotNullptrFailsWhenPassingANullptr)
{
    // Don't use the text instance to verify that the method is static.
    EXPECT_ERR(utils::String<MAX_LEN>::EnsureNotNullptr(nullptr));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: EnsureNotNullptr succeeds when passing a non-nullptr string.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, EnsureNotNullptrSucceedsWhenPassingANonNullptrString)
{
    char const foo[] = "Hello";
    EXPECT_OK(utils::String<MAX_LEN>::EnsureNotNullptr("World"));
    EXPECT_OK(utils::String<MAX_LEN>::EnsureNotNullptr(foo));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SaturateNewLen returns the maximum length when passing a length that is larger than the maximum length.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, SaturateNewLenReturnsTheMaximumLengthWhenPassingALengthThatIsLargerThanTheMaximumLength)
{
    // Explicitly don't use the text instance because we also want to ensure
    // that the instance can not be modified by the method.
    EXPECT_EQ(MAX_LEN, utils::String<MAX_LEN>::SaturateNewLen(MAX_LEN + 1u));
    EXPECT_EQ(MAX_LEN, utils::String<MAX_LEN>::SaturateNewLen(MAX_LEN + 2u));
    EXPECT_EQ(MAX_LEN, utils::String<MAX_LEN>::SaturateNewLen(100u));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SaturateNewLen returns the value passed in when passing a length that is shorter than or equal to the maximum length.**
///
/// @endverbatim
/// @}
TEST_F(String_UT, SaturateNewLenReturnsTheValuePassedInWhenPassingALengthThatIsShorterThanOrEqualToTheMaximumLength)
{
    EXPECT_EQ(utils::String<MAX_LEN>::SaturateNewLen(0u), 0u);
    EXPECT_EQ(utils::String<MAX_LEN>::SaturateNewLen(1u), 1u);
    EXPECT_EQ(utils::String<MAX_LEN>::SaturateNewLen(MAX_LEN - 1u), MAX_LEN - 1u);
    EXPECT_EQ(utils::String<MAX_LEN>::SaturateNewLen(MAX_LEN), MAX_LEN);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Encoding error in snprintf occurs when trying to use '%ls' as format**
///
/// @endverbatim
/// @}
TEST_F(String_UT, EnsureTheresNoEncodingErrorOrReNulTerminate_Fails)
{
    EXPECT_EQ(text.EnsureTheresNoEncodingErrorOrReNulTerminate(-1), StdReturnType::INVALID_STATE);
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for ToInt**
///
/// @endverbatim
/// @}
TEST_F(String_UT, ToInt)
{
    int val = -1;
    utils::String<100> str;

    EXPECT_OK(str.TrySetNonEmptyStr("1"));
    EXPECT_OK(str.ToInt(val));
    ASSERT_EQ(val, 1);

    EXPECT_OK(str.TrySetNonEmptyStr("-1"));
    EXPECT_OK(str.ToInt(val));
    ASSERT_EQ(val, -1);

    EXPECT_OK(str.TrySetNonEmptyStr("0"));
    EXPECT_OK(str.ToInt(val));
    ASSERT_EQ(val, 0);

    EXPECT_OK(str.TrySetNonEmptyStr("0x123"));
    EXPECT_ERR(str.ToInt(val));

    EXPECT_OK(str.TrySetNonEmptyStr("abc123"));
    EXPECT_ERR(str.ToInt(val));

    long max = static_cast<long>(INT_MAX) + static_cast<long>(1);
    EXPECT_OK(str.TrySetNonEmptyStr(std::to_string(max).c_str()));
    EXPECT_ERR(str.ToInt(val));

    long min = static_cast<long>(INT_MIN) - static_cast<long>(1);
    EXPECT_OK(str.TrySetNonEmptyStr(std::to_string(min).c_str()));
    EXPECT_ERR(str.ToInt(val));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for ToLong**
///
/// @endverbatim
/// @}
TEST_F(String_UT, ToLong)
{
    long val = -1;
    utils::String<100> str;

    EXPECT_OK(str.TrySetNonEmptyStr("1"));
    EXPECT_OK(str.ToLong(val));
    ASSERT_EQ(val, 1);

    EXPECT_OK(str.TrySetNonEmptyStr("-1"));
    EXPECT_OK(str.ToLong(val));
    ASSERT_EQ(val, -1);

    EXPECT_OK(str.TrySetNonEmptyStr("0"));
    EXPECT_OK(str.ToLong(val));
    ASSERT_EQ(val, 0);

    EXPECT_OK(str.TrySetNonEmptyStr("0x123"));
    EXPECT_ERR(str.ToLong(val));

    EXPECT_OK(str.TrySetNonEmptyStr("abc123"));
    EXPECT_ERR(str.ToLong(val));
}

/// @page String_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case to verify maximum string length functions correctly**
///
/// @endverbatim
/// @}
TEST_F(String_UT, VerifyStringMaxLen)
{
    utils::String<1024> ShortName;

    ASSERT_EQ(ShortName.MaxLen(), 1024); // Verify if the proper maximum length value is set.
    EXPECT_OK(ShortName.TrySetNonEmptyStr("Testtttttttttttttttttttttttttttttt"));
    ASSERT_EQ(ShortName.Len(), 34); // Verify name with mimimum length

    EXPECT_OK(
            ShortName.TrySetNonEmptyStr("Testtttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
                                        "tttttttttttttttttttttttttttttt"));
    ASSERT_EQ(ShortName.Len(), 128); // Verifying name with exactly 128 characters

    EXPECT_OK(ShortName.TrySetNonEmptyStr(
            "Testtttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "ttttttttttttttttttttTesttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttt"));
    ASSERT_EQ(ShortName.Len(), 1024); // Verifying name with maximum limit

    EXPECT_ERR(ShortName.TrySetNonEmptyStr(
            "Testtttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "ttttttttttttttttttttttttttTesttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt"
            "tttttttttttttttttttttt"));
    ASSERT_EQ(ShortName.Len(), 1024); // Now name is 1030 characters and test should throw the erroe and trim the name to 1024 character as
                                      // per the maximum value set.
}

} // namespace testing
} // namespace exm
