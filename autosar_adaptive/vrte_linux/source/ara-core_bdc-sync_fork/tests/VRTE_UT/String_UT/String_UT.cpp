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

// TODO: Work package 1: reduce code duplication, using lambdas
// TODO: Work package 2: rethink expectations, and not only compare with std::string
// TODO: Work package 3: test failures and corner cases

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <ara/core/string_view.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cerrno>
#include <cmath>  // for roundf
#include <scoped_allocator>
EXCLUDE_COVERAGE_END

#include <ara/core/string.h>

using ::testing::Eq;
using ::testing::Lt;
using ::testing::Ne;
using ::testing::Not;
using ::testing::StrEq;
// using ::testing::IsEmpty;

#define DISABLED_TESTS  // Work package 3: comment this line and have tons of [F.U.N.]

#define STR_DECL                       \
    std::string strExemplary(testStr); \
    ara::core::String strDest(testStr);

#define STR_DECL_CONST                       \
    const std::string strExemplary(testStr); \
    const ara::core::String strDest(testStr);

#define STR_DECL_EMPTY        \
    std::string strExemplary; \
    ara::core::String strDest;

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

/// @brief Unit Test of class String
///
/// @defgroup String_Unit_Test String Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: String_Test
///     :id: TS_UNIT_STRING
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_STRING
///     :tests: SWS_CORE_03000, SWS_CORE_03001, SWS_CORE_03302, SWS_CORE_03303, SWS_CORE_03304, SWS_CORE_03308,
///             SWS_CORE_03309, SWS_CORE_03305, SWS_CORE_03306, SWS_CORE_03310, SWS_CORE_03311, SWS_CORE_03312,
///             SWS_CORE_03313, SWS_CORE_03314, SWS_CORE_03315, SWS_CORE_03301, SWS_CORE_03317, SWS_CORE_03318,
///             SWS_CORE_03319, SWS_CORE_03320, SWS_CORE_03296, SWS_CORE_03316, SWS_CORE_03323, SWS_CORE_03321,
///             SWS_CORE_03322, SWS_CORE_03307, SC_ARA_CORE_String
///
///     **Test Scope**
///
///     Verify the behaviour of basic_string<> class. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: String_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

class String_Test : public testing::Test {
   public:
    String_Test();

    using FunStr = std::function<void(ara::core::String&)>;
    using FunStrPositional = std::function<void(ara::core::String&, size_t, size_t)>;
    using FunStrPositional3 = std::function<void(ara::core::String&, size_t, size_t, size_t)>;
    using FunStrPositional4 = std::function<void(ara::core::String&, size_t, size_t, size_t, size_t)>;

    void TestFillTwice() const;
    void TestStringCopiedOnceLoopValid(FunStrPositional funFillStringPositional) const;
    void TestStringCopiedOnce(FunStr funFillString) const;
    void TestStringCopiedTwice(FunStr funFillString) const;
    void TestStringCopiedOncePositional(FunStrPositional funFillStringPositional) const;
    void TestStringCopiedTwicePositional(FunStrPositional funFillStringPositional) const;
    void TestStringOutsideBoundsPos(FunStrPositional funFillStringPositional) const;
    void TestStringOutsideBoundsPosThrows(FunStrPositional funFillStringPositional) const;
    void TestStringOutsideBoundsSize(FunStrPositional funFillStringPositional) const;

    void IsStringEqual(const ara::core::String& strDest, const std::string& exemplary) const;
    void IsStringCopiedOK(const ara::core::String& strDest) const;
    void IsStringViewCopiedOK(const ara::core::StringView& strDest) const;
    void IsStringCopiedOKTwice(const ara::core::String& strDest) const;
    void IsStringEmpty(const ara::core::String& str) const;

   protected:
    static const char testChar;
    static const char testDelim;
    static const char* testStr;
    static const char* testStr2;
    static const size_t testStrLen;
    static const std::string testStrStr;

    const std::string inputStrStd;
    const std::string inputCharStd;
    const ara::core::String inputStrAra;
    const ara::core::String inputCharAra;

    FunStr funConstructor;
    FunStrPositional funConstructorPositional;
    FunStr funAppendOperator;
    FunStr funAppendMethod;
    FunStrPositional funAppendMethodPositional;
    FunStrPositional funAssignMethodPositional;
    FunStrPositional funInsertMethodPositional;
    FunStrPositional3 funInsertMethodPositional3;
    FunStr funAssignOperatorBasicView;
    FunStr funAssignOperatorStringView;
    FunStr funAssignOperatorString;
    FunStr funAssignMethodStringView;
    FunStr funInsertMethodShortened;
    FunStr funReplaceMethodShortened3;
    FunStr funReplaceMethodShortened5;
    FunStr funReplaceMethodIterators;

   private:
};
class CustomAllocator : public std::allocator<char> {};

const char String_Test::testChar = 'c';
const char String_Test::testDelim = '_';
const char* String_Test::testStr = "Test_str";
const char* String_Test::testStr2 = "tESt_stR2";
const size_t String_Test::testStrLen = strlen(testStr);
const std::string String_Test::testStrStr = testStr;  // NOLINT (runtime/string)

String_Test::String_Test()
    : inputStrStd(testStr),
      inputCharStd{testChar},
      inputStrAra(testStr),
      inputCharAra{testChar},
      funConstructor([](ara::core::String& strDest) { strDest = ara::core::String(testStr); }),
      funConstructorPositional(
          [](ara::core::String& strDest, size_t pos, size_t size) { strDest = ara::core::String(testStr, pos, size); }),
      funAppendOperator([](ara::core::String& strDest) {
          const ara::core::StringView strView(testStr);
          strDest += strView;
      }),
      funAppendMethod([](ara::core::String& strDest) {
          const ara::core::StringView strView(testStr);
          strDest.append(strView);
      }),
      funAppendMethodPositional(
          [](ara::core::String& strDest, size_t pos, size_t size) { strDest.append(testStr, pos, size); }),
      funAssignMethodPositional([](ara::core::String& strDest, size_t pos, size_t size) {
          /*
          // This behaves properly:
          std::string a;
          a.assign(testStr, pos, size);
          strDest = a;
          */
          // This fails tests:
          strDest.assign(testStr, pos, size);
      }),
      funInsertMethodPositional([](ara::core::String& strDest, size_t pos, size_t size) {
          (void)size;
          const ara::core::StringView strView(testStr);
          strDest.insert(pos, strView);
      }),
      funInsertMethodPositional3([](ara::core::String& strDest, size_t pos1, size_t pos2, size_t size) {
          const ara::core::StringView strView(testStr);
          strDest.insert(pos1, strView, pos2, size);
      }),
      funAssignOperatorBasicView([](ara::core::String& strDest) {
          const ara::core::internal::basic_string_view<char> strView(testStr);
          strDest = strView;
      }),
      funAssignOperatorStringView([](ara::core::String& strDest) {
          const ara::core::StringView strView(testStr);
          strDest = strView;
      }),
      funAssignOperatorString([](ara::core::String& strDest) {
          const ara::core::String str(testStr);
          strDest = str;
      }),
      funAssignMethodStringView([](ara::core::String& strDest) {
          const ara::core::StringView strView(testStr);
          strDest.assign(strView);
      }),
      funInsertMethodShortened([](ara::core::String& strDest) {
          const ara::core::StringView strView(testStr);
          strDest.insert(0, strView, 0);
      }),
      funReplaceMethodShortened3([](ara::core::String& strDest) {
          const ara::core::StringView strView(testStr);
          strDest.replace(0, testStrLen, strView);
      }),
      funReplaceMethodShortened5([](ara::core::String& strDest) {
          const ara::core::StringView strView(testStr);
          strDest.replace(0, testStrLen, strView, 0, testStrLen);
      }),
      funReplaceMethodIterators([](ara::core::String& strDest) {
          const ara::core::StringView strView(testStr);
          strDest.replace(strDest.begin(), strDest.begin(), strView);
      })

{
}

void String_Test::TestFillTwice() const {
}

void String_Test::TestStringCopiedOnceLoopValid(FunStrPositional funFillString) const {
    for (size_t pos = 0; pos < testStrLen; ++pos) {
        for (size_t size = 0; size + pos <= testStrLen; ++size) {
            ara::core::String strDest;
            funFillString(strDest, pos, size);
            EXPECT_NO_THROW();
            EXPECT_EQ(strDest, testStrStr.substr(pos, size));
            if (size > 0) {
                EXPECT_FALSE(strDest.empty());
            } else {
                EXPECT_TRUE(strDest.empty());
            }
        }
    }
}

void String_Test::TestStringCopiedOnce(FunStr funFillString) const {
    ara::core::String strDest;
    funFillString(strDest);
    IsStringCopiedOK(strDest);
}

void String_Test::TestStringCopiedTwice(FunStr funFillString) const {
    const int NTIMES = 2;
    ara::core::String strDest;
    for (int i = 0; i < NTIMES; ++i) {
        funFillString(strDest);
    }
    IsStringCopiedOKTwice(strDest);
}

void String_Test::TestStringCopiedOncePositional(FunStrPositional funFillStringPositional) const {
    ara::core::String strDest;
    funFillStringPositional(strDest, 0, testStrLen);
    IsStringCopiedOK(strDest);
}

void String_Test::TestStringCopiedTwicePositional(FunStrPositional funFillStringPositional) const {
    const int NTIMES = 2;
    ara::core::String strDest;
    for (int i = 0; i < NTIMES; ++i) {
        funFillStringPositional(strDest, 0, testStrLen);
    }
    IsStringCopiedOKTwice(strDest);
}

void String_Test::TestStringOutsideBoundsPos(FunStrPositional funFillStringPositional) const {
    const size_t pos = testStrLen;
    const size_t size = 1;
    static_assert(size > 0, "Size must be > 0");

    ara::core::String strDest;
    funFillStringPositional(strDest, pos, size);
    const std::string& exemplary = testStrStr.substr(pos, size);
    const std::string& fromAra = strDest.c_str();
    EXPECT_EQ(exemplary, fromAra);
    EXPECT_EQ(exemplary.empty(), strDest.empty());
}

void String_Test::TestStringOutsideBoundsPosThrows(FunStrPositional funFillStringPositional) const {
    const size_t pos = testStrLen;
    const size_t size = 1;
    static_assert(size > 0, "Size must be > 0");

    ara::core::String strDest;
    EXPECT_ANY_THROW(funFillStringPositional(strDest, pos, size));
}

void String_Test::TestStringOutsideBoundsSize(FunStrPositional funFillStringPositional) const {
    const size_t pos = 0;
    const size_t size = testStrLen + 1;

    ara::core::String strDest;
    funFillStringPositional(strDest, pos, size);
    EXPECT_EQ(std::string(strDest.c_str()), testStrStr.substr(pos, size));
    IsStringCopiedOK(strDest);
}

void String_Test::IsStringEqual(const ara::core::String& strDest, const std::string& strExemplary) const {
    EXPECT_STREQ(strDest.c_str(), strExemplary.c_str());
    EXPECT_STREQ(strDest.data(), strExemplary.data());
    EXPECT_EQ(strDest.size(), strExemplary.size());
    EXPECT_EQ(strDest.empty(), strExemplary.empty());
    EXPECT_EQ(strDest.length(), strExemplary.length());
    EXPECT_EQ(strDest.max_size(), strExemplary.max_size());
}

void String_Test::IsStringCopiedOK(const ara::core::String& strDest) const {
    EXPECT_STREQ(strDest.c_str(), testStr);
    EXPECT_EQ(std::string(strDest.c_str()).size(), testStrLen);
    EXPECT_EQ(strDest.size(), testStrLen);
}

void String_Test::IsStringViewCopiedOK(const ara::core::StringView& strDest) const {
    EXPECT_STREQ(strDest.data(), testStr);
    EXPECT_EQ(strDest.size(), testStrLen);
}

void String_Test::IsStringCopiedOKTwice(const ara::core::String& strDest) const {
    EXPECT_EQ(strDest, testStrStr + testStrStr);
    EXPECT_EQ(strDest.size(), testStrLen * 2);
}

void String_Test::IsStringEmpty(const ara::core::String& str) const {
    EXPECT_TRUE(str.empty());
    EXPECT_EQ(str.size(), 0);       // Don't laugh! The implementation might still return a wrong result.
    EXPECT_STREQ(str.c_str(), "");  // And now the final, low level confirmations.
    EXPECT_STREQ(str.data(), "");
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_empty) {
    const ara::core::String str;
    EXPECT_NO_THROW();
    IsStringEmpty(str);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_copy_me) {
    const ara::core::String strSrc(testStr);
    // (ens3hi): The constructor std::basic_string(std::basic_string const& s) is being executed,
    // not ara::basic_string(ara::basic_string const& s). Beware of slicing!
    const ara::core::String strDest(strSrc);
    EXPECT_NO_THROW();
    IsStringCopiedOK(strSrc);
    IsStringCopiedOK(strDest);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_copy_basic) {
    std::basic_string<char> strBasic(testStr);
    const ara::core::String strDest(strBasic);
    IsStringCopiedOK(strDest);
    EXPECT_NO_THROW();
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_count_char) {
    const size_t count = 5;

    const ara::core::String strDest(count, testChar);
    const std::string strExemplary(count, testChar);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_count_ref) {
    const ara::core::String strAra(testStr);
    const std::string strStd(testStr);

    const ara::core::String strDest(strAra, testStrLen);
    const std::string strExemplary(strStd, testStrLen);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_count_ref2) {
    const ara::core::String strDest(testStr, testStrLen);
    const std::string strExemplary(testStr, testStrLen);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_count_constChar) {
    const ara::core::String strDest(testStr, testStrLen);
    const std::string strExemplary(testStr, testStrLen);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_iterators) {
    const std::string strExemplary(testStr, testStrLen);
    const ara::core::String strDest(strExemplary.begin(), strExemplary.end());

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_iniList) {
    const std::initializer_list<char> ilist{testChar};
    const std::string strExemplary(ilist);
    const ara::core::String strDest(ilist);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, assigOP_baseType_move) {
    STR_DECL_EMPTY

    strExemplary = std::basic_string<char>{testStr};
    strDest = std::basic_string<char>{testStr};

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, assigOP_charArray) {
    STR_DECL_EMPTY

    strExemplary = testStr;
    strDest = testStr;

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, assigOP_char) {
    STR_DECL_EMPTY

    strExemplary = testChar;
    strDest = testChar;

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, assigOP_iniList) {
    const std::initializer_list<char> input{testChar};
    STR_DECL_EMPTY

    strExemplary = input;
    strDest = input;

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, appendOP_basicString) {
    // const std::basic_string<char> input{ testChar };
    STR_DECL_EMPTY

    strExemplary += inputCharStd;
    strDest += inputCharAra;

    IsStringEqual(strDest, strExemplary);
}

// ===============================================
//  BUGGY
// ===============================================

#ifndef DISABLED_TESTS
TEST_F(String_Test, appendOP_internalType) {
    const std::basic_string<char> input{testStr};
    STR_DECL_EMPTY

    strExemplary += input;
    strDest += input;  // TODO: (ens3hi) This doesn't even compile

    IsStringEqual(strDest, strExemplary);
}
#endif  // DISABLED_TESTS

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, appendOP_charArray) {
    STR_DECL_EMPTY

    strExemplary += testStr;
    strDest += testStr;

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, appendOP_iniList) {
    const std::initializer_list<char> input{testChar};
    STR_DECL_EMPTY

    strExemplary += input;
    strDest += input;

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, appendFun_count_char) {
    const size_t count = 5;
    STR_DECL_EMPTY

    strExemplary.append(count, testChar);
    strDest.append(count, testChar);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, appendFun_base_pos_count) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    STR_DECL_EMPTY

    strExemplary.append(inputCharStd, pos, count);
    strDest.append(inputCharAra, pos, count);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, appendFun_internalType) {
    const std::basic_string<char> input{testStr};
    STR_DECL_EMPTY

    strExemplary.append(input);
    strDest.append(input);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, appendFun_internalType_pos_count) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const std::basic_string<char> input{testStr};
    STR_DECL_EMPTY

    strExemplary.append(input, pos, count);
    strDest.append(input, pos, count);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, appendFun_charArray_count) {
    const size_t count = testStrLen;
    STR_DECL_EMPTY

    strExemplary.append(testStr, count);
    strDest.append(testStr, count);

    IsStringEqual(strDest, strExemplary);
}

#ifndef DISABLED_TESTS
TEST_F(String_Test, appendFun_char_count) {
    const size_t count = testStrLen;
    STR_DECL_EMPTY

    strExemplary.append(testChar, count);
    strDest.append(testChar, count);  // TODO: (ens3hi) doesn't compile

    IsStringEqual(strDest, strExemplary);
}
#endif  // DISABLED_TESTS

#ifndef DISABLED_TESTS
TEST_F(String_Test, appendFun_char) {
    const size_t count = testStrLen;
    STR_DECL_EMPTY

    strExemplary.append(testChar);  // TODO: (ens3hi) doesn't compile
    strDest.append(testChar);

    IsStringEqual(strDest, strExemplary);
}
#endif  // DISABLED_TESTS

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, appendFun_iterator) {
    const std::string input(testStr);
    STR_DECL_EMPTY

    strExemplary.append(input.begin(), input.end());
    strDest.append(input.begin(), input.end());

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, appendFun_T) {
    const std::basic_string<char> input{testStr};
    const size_t count = testStrLen;
    STR_DECL_EMPTY

    // strExemplary.append(input, count);   // TODO: (ens3hi) doesn't compile
    strDest.append(input, count);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, insertFun_pos_count_char) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    STR_DECL_EMPTY

    strExemplary.insert(pos, count, testChar);
    strDest.insert(pos, count, testChar);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, insertFun_pos_count_charArray) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    STR_DECL_EMPTY

    strExemplary.insert(pos, testStr, count);
    strDest.insert(pos, testStr, count);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, insertFun_pos_basic) {
    const size_t pos = 0;
    STR_DECL_EMPTY

    strExemplary.insert(pos, inputStrStd);
    strDest.insert(pos, inputStrAra);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, insertFun_iterator_char) {
    STR_DECL_EMPTY

    strExemplary.insert(strExemplary.begin(), testChar);
    strDest.insert(strDest.begin(), testChar);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, insertFun_iterator_count_char) {
    const size_t countArbitrary = 5;
    STR_DECL_EMPTY

    strExemplary.insert(strExemplary.begin(), countArbitrary, testChar);
    strDest.insert(strDest.begin(), countArbitrary, testChar);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, insertFun_iterator_it_it) {
    std::string input(testStr);
    STR_DECL_EMPTY

    strExemplary.insert(strExemplary.begin(), input.cbegin(), input.cend());
    strDest.insert(strDest.begin(), input.cbegin(), input.cend());

    IsStringEqual(strDest, strExemplary);
}

#ifndef DISABLED_TESTS

TEST_F(String_Test, insertFun_iterator_iniList) {
    const size_t pos = 0;

    const std::initializer_list<char> input{testChar};
    STR_DECL_EMPTY

    strExemplary.insert(strExemplary.begin(), input);
    strDest.insert(strDest.begin(), input);  // TODO: (ens3hi) doesn't compile

    IsStringEqual(strDest, strExemplary);
}

TEST_F(String_Test, insertFun_pos1_T_pos2) {
    const size_t pos = 0;

    const ara::core::StringView input2{testStr};
    STR_DECL_EMPTY

    strExemplary.insert(pos, inputCharStd, pos);  // TODO: (ens3hi) doesn't compile
    strDest.insert(pos, input2, pos);

    IsStringEqual(strDest, strExemplary);
    EXPECT_FALSE(strDest.empty());
}
#endif  // DISABLED_TESTS

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, eraseFun_pos) {
    const size_t pos = 0;
    STR_DECL

    strExemplary.erase(pos);
    strDest.erase(pos);

    IsStringEqual(strDest, strExemplary);
    IsStringEmpty(strDest);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, eraseFun_it) {
    STR_DECL

    strExemplary.erase(strExemplary.begin());
    strDest.erase(strDest.begin());

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, eraseFun_it_it) {
    STR_DECL

    strExemplary.erase(strExemplary.begin(), strExemplary.end());
    strDest.erase(strDest.begin(), strDest.end());

    IsStringEqual(strDest, strExemplary);
    IsStringEmpty(strDest);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, replaceFun_pos_count_basic) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    STR_DECL

    strExemplary.replace(pos, count, inputStrStd);
    strDest.replace(pos, count, inputStrAra);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, replaceFun_it_it_basic) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    STR_DECL

    strExemplary.replace(strExemplary.begin() + pos, strExemplary.begin() + count, inputStrStd);
    strDest.replace(strDest.begin() + pos, strDest.begin() + count, inputStrAra);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, replaceFun_it_it_it_it) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const std::string input(testStr);
    STR_DECL

    strExemplary.replace(strExemplary.begin() + pos, strExemplary.begin() + count, input.begin(), input.end());
    strDest.replace(strDest.begin() + pos, strDest.begin() + count, input.begin(), input.end());

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, replaceFun_pos_count_charArr_count) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t count2 = testStrLen;
    STR_DECL

    strExemplary.replace(pos, count, testStr, count2);
    strDest.replace(pos, count, testStr, count2);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, replaceFun_it_it_charArr_count) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t count2 = testStrLen;
    STR_DECL

    strExemplary.replace(strExemplary.begin() + pos, strExemplary.begin() + count, testStr, count2);
    strDest.replace(strDest.begin() + pos, strDest.begin() + count, testStr, count2);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, replaceFun_it_it_charArr) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    STR_DECL

    strExemplary.replace(strExemplary.begin() + pos, strExemplary.begin() + count, testStr);
    strDest.replace(strDest.begin() + pos, strDest.begin() + count, testStr);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, replaceFun_pos_count_count_char) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t count2 = testStrLen;
    STR_DECL

    strExemplary.replace(pos, count, count2, testChar);
    strDest.replace(pos, count, count2, testChar);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, replaceFun_it_it_count_char) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t count2 = testStrLen;
    STR_DECL

    strExemplary.replace(strExemplary.begin() + pos, strExemplary.begin() + count, count2, testChar);
    strDest.replace(strDest.begin() + pos, strDest.begin() + count, count2, testChar);

    IsStringEqual(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, replaceFun_it_it_iniList) {
    const size_t pos = 0;
    const size_t count = 1;
    STR_DECL
    const std::initializer_list<char> input{testChar};

    strExemplary.replace(strExemplary.begin() + pos, strExemplary.begin() + count, input);
    strDest.replace(strDest.begin() + pos, strDest.begin() + count, input);

    IsStringEqual(strDest, strExemplary);
}

/*
====================
    FINDERS
====================
*/
#define FIND_CHAR_ARR(method)                               \
    {                                                       \
        STR_DECL_CONST                                      \
        const size_t found1 = strExemplary.method(testStr); \
        const size_t found2 = strDest.method(testStr);      \
                                                            \
        EXPECT_EQ(found1, found2);                          \
    }

#define FIND_STR(method)                                        \
    {                                                           \
        STR_DECL_CONST                                          \
        const size_t found1 = strExemplary.method(inputStrStd); \
        const size_t found2 = strDest.method(inputStrAra);      \
                                                                \
        EXPECT_EQ(found1, found2);                              \
    }

#define FIND_CHAR_ARR_POS_COUNT(method)                                 \
    {                                                                   \
        STR_DECL_CONST                                                  \
        const size_t pos = 0;                                           \
        const size_t count = testStrLen;                                \
        const size_t found1 = strExemplary.method(testStr, pos, count); \
        const size_t found2 = strDest.method(testStr, pos, count);      \
                                                                        \
        EXPECT_EQ(found1, found2);                                      \
    }

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, findFun_charArr_pos_count){FIND_CHAR_ARR_POS_COUNT(find)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, findFun_charArr){FIND_CHAR_ARR(find)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, rfindFun_basic){FIND_STR(rfind)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, rfindFun_charArr_pos_count){FIND_CHAR_ARR_POS_COUNT(rfind)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, rfindFun_charArr){FIND_CHAR_ARR(rfind)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, find1stOfFun_charArr_pos_count){FIND_CHAR_ARR_POS_COUNT(find_first_of)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, find1stOfFun_charArr){FIND_CHAR_ARR(find_first_of)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, find1stOfFun_basic){FIND_STR(find_first_of)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, findLastOfFun_charArr_pos_count){FIND_CHAR_ARR_POS_COUNT(find_last_of)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, findLastOfFun_charArr){FIND_CHAR_ARR(find_last_of)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, findLastOfFun_basic){FIND_STR(find_last_of)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, find1stNotOfFun_charArr_pos_count){FIND_CHAR_ARR_POS_COUNT(find_first_not_of)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, find1stNotOfFun_charArr){FIND_CHAR_ARR(find_first_not_of)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, find1stNotOfFun_basic){FIND_STR(find_first_not_of)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, findLastNotOfFun_charArr_pos_count){FIND_CHAR_ARR_POS_COUNT(find_last_not_of)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, findLastNotOfFun_charArr){FIND_CHAR_ARR(find_last_not_of)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, findLastNotOfFun_basic){FIND_STR(find_last_not_of)}

// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, findFun_basic_pos) {
    const size_t pos = 0;
    STR_DECL_CONST

    const size_t found1 = strExemplary.find(inputStrStd, pos);
    const size_t found2 = strDest.find(inputStrAra, pos);

    EXPECT_EQ(found1, found2);
}

// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, find1stOfFun_char) {
    STR_DECL_CONST

    const size_t found1 = strExemplary.find_first_of(testChar);
    const size_t found2 = strDest.find_first_of(testChar);

    EXPECT_EQ(found1, found2);
}

/*
====================
    COMPARATORS
====================
*/
// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, compare_pos_count_basic) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    STR_DECL_CONST

    const int found1 = strExemplary.compare(pos, count, inputStrStd);
    const int found2 = strDest.compare(pos, count, inputStrAra);

    EXPECT_EQ(found1, found2);
}

// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, compare_pos_count_basic_pos2_count2) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t pos2 = 0;
    const size_t count2 = testStrLen;
    STR_DECL_CONST

    const int found1 = strExemplary.compare(pos, count, inputStrStd, pos2, count2);
    const int found2 = strDest.compare(pos, count, inputStrAra, pos2, count2);

    EXPECT_EQ(found1, found2);
}

// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, compare_pos_count_internalType) {
    const size_t pos = 0;
    const size_t count = testStrLen;

    const std::basic_string<char> input{testStr};
    STR_DECL_CONST

    const int found1 = strExemplary.compare(pos, count, input);
    const int found2 = strDest.compare(pos, count, input);

    EXPECT_EQ(found1, found2);
}

// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, compare_pos_count_internalType_pos2_count2) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t pos2 = 0;
    const size_t count2 = testStrLen;

    const std::basic_string<char> input{testStr};
    STR_DECL_CONST

    const int found1 = strExemplary.compare(pos, count, input, pos2, count2);
    const int found2 = strDest.compare(pos, count, input, pos2, count2);

    EXPECT_EQ(found1, found2);
}

// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, compare_pos_count_charArr) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    STR_DECL_CONST

    const int found1 = strExemplary.compare(pos, count, testStr);
    const int found2 = strDest.compare(pos, count, testStr);

    EXPECT_EQ(found1, found2);
}

// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, compare_pos_count_charArr_count2) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t count2 = testStrLen;
    STR_DECL_CONST

    const int found1 = strExemplary.compare(pos, count, testStr, count2);
    const int found2 = strDest.compare(pos, count, testStr, count2);

    EXPECT_EQ(found1, found2);
}

// ===============================================
//  Modificators
// ===============================================
// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, reserve) {
    const size_t count = testStrLen;
    STR_DECL

    strExemplary.reserve(count);
    strDest.reserve(count);

    IsStringEqual(strDest, strExemplary);
    auto found1 = strExemplary.capacity();
    auto found2 = strDest.capacity();

    EXPECT_GT(found2, 0);
    EXPECT_GE(found2, count);  // (ens3hi) could be equal, using the most conservative allocators.
    EXPECT_EQ(found1, found2);
}

// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, resize) {
    const size_t count = 0;
    STR_DECL

    strExemplary.resize(count);
    strDest.resize(count);

    IsStringEqual(strDest, strExemplary);
    auto found1 = strExemplary.size();
    auto found2 = strDest.size();

    EXPECT_EQ(found1, found2);
    EXPECT_EQ(found2, count);
}

// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, resize_char) {
    const size_t count = 0;
    STR_DECL

    strExemplary.resize(count, testChar);
    strDest.resize(count, testChar);

    IsStringEqual(strDest, strExemplary);
    auto found1 = strExemplary.size();
    auto found2 = strDest.size();

    EXPECT_EQ(found1, found2);
    EXPECT_EQ(found2, count);
}

// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, shrink2fit) {
    const size_t count = testStrLen;

    STR_DECL {
        auto found1 = strExemplary.capacity();
        auto found2 = strDest.capacity();

        EXPECT_EQ(found1, found2);
        EXPECT_GT(found2, count);
    }

    strExemplary.shrink_to_fit();
    strDest.shrink_to_fit();

    IsStringEqual(strDest, strExemplary);
    auto found1 = strExemplary.size();
    auto found2 = strDest.size();

    EXPECT_EQ(found1, found2);
    EXPECT_EQ(found2, count);
}

// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, clear) {
    STR_DECL

    strExemplary.clear();
    strDest.clear();

    IsStringEqual(strDest, strExemplary);
}
// ===============================================
//  Iterators
// ===============================================
// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, push_back) {
    STR_DECL

    strExemplary.push_back(testChar);
    strDest.push_back(testChar);

    IsStringEqual(strDest, strExemplary);
}

// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, pop_back) {
    STR_DECL

    strExemplary.pop_back();
    strDest.pop_back();

    IsStringEqual(strDest, strExemplary);
}

// There's no point in writing macros for these outliers
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, substr) {
    STR_DECL_CONST

    const std::string& substr1 = strExemplary.substr();
    const ara::core::String& substr2 = strDest.substr();

    IsStringEqual(substr1.c_str(), substr2.c_str());
}

#define ITER_CHECK(strDest, strExemplary, arg1, arg2) \
    {                                                 \
        IsStringEqual(strDest, strExemplary);         \
        EXPECT_EQ(arg1, arg2);                        \
    }

#define ITER_BEGIN_BASE_CHAR(iter, strExemplary, strDest) \
    {                                                     \
        const char char1 = strExemplary.iter();           \
        const char char2 = strDest.iter();                \
        ITER_CHECK(strDest, strExemplary, char1, char2)   \
    }

#define ITER_BEGIN_BASE(iter, strExemplary, strDest)    \
    {                                                   \
        const auto& cit1 = strExemplary.iter();         \
        const auto& cit2 = strDest.iter();              \
        ITER_CHECK(strDest, strExemplary, *cit1, *cit2) \
    }

#define ITER_END_BASE(iter, strExemplary, strDest)      \
    {                                                   \
        const auto& cit1 = strExemplary.iter() - 1;     \
        const auto& cit2 = strDest.iter() - 1;          \
        ITER_CHECK(strDest, strExemplary, *cit1, *cit2) \
    }

#define ITER_CHAR(iter)                                   \
    {                                                     \
        STR_DECL                                          \
        ITER_BEGIN_BASE_CHAR(iter, strExemplary, strDest) \
    }

#define ITER_CONST_CHAR(iter)                             \
    {                                                     \
        STR_DECL_CONST                                    \
        ITER_BEGIN_BASE_CHAR(iter, strExemplary, strDest) \
    }

#define ITER_BEGIN(iter)                             \
    {                                                \
        STR_DECL                                     \
        ITER_BEGIN_BASE(iter, strExemplary, strDest) \
    }

#define ITER_CONST_BEGIN(iter)                       \
    {                                                \
        STR_DECL_CONST                               \
        ITER_BEGIN_BASE(iter, strExemplary, strDest) \
    }

#define ITER_END(iter)                             \
    {                                              \
        STR_DECL                                   \
        ITER_END_BASE(iter, strExemplary, strDest) \
    }

#define ITER_CONST_END(iter)                       \
    {                                              \
        STR_DECL_CONST                             \
        ITER_END_BASE(iter, strExemplary, strDest) \
    }

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, front) {
    ITER_CHAR(front);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, front_const){ITER_CONST_CHAR(front)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, back){ITER_CHAR(back)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, back_const){ITER_CONST_CHAR(back)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, cbegin){ITER_CONST_BEGIN(cbegin)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, cend){ITER_CONST_END(cend)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, rbegin){ITER_BEGIN(rbegin)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, rbegin_const){ITER_CONST_BEGIN(rbegin)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, crbegin_const){ITER_CONST_BEGIN(crbegin)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, rend){ITER_END(rend)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, rend_const){ITER_CONST_END(rend)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, crend_const){ITER_CONST_END(crend)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, get_allocator) {
    STR_DECL_CONST

    const auto& allo1 = strExemplary.get_allocator();
    const auto& allo2 = strDest.get_allocator();

    EXPECT_EQ(allo1, allo2);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_str_str) {
    const std::string strStd(testStr);
    const std::string strExemplary = strStd + strStd;

    const ara::core::String str(testStr);
    const ara::core::String strDest = str + str;

    IsStringEqual(strDest, strExemplary);
}

#define OP_APPEND_RIGHT(object)                           \
    {                                                     \
        const std::string strStd(testStr);                \
        const std::string strExemplary = strStd + object; \
                                                          \
        const ara::core::String str(testStr);             \
        const ara::core::String strDest = str + object;   \
                                                          \
        EXPECT_EQ(strDest, strExemplary);                 \
    }

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_str_charArr){OP_APPEND_RIGHT(testStr)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_str_stdStr){OP_APPEND_RIGHT(strStd)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_str_char) {
    OP_APPEND_RIGHT(testChar)
}

#define OP_APPEND_LEFT(object)                            \
    {                                                     \
        const std::string strStd(testStr);                \
        const std::string strExemplary = object + strStd; \
                                                          \
        const ara::core::String str(testStr);             \
        const ara::core::String strDest = object + str;   \
                                                          \
        EXPECT_EQ(strDest, strExemplary);                 \
    }

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_charArr_str){OP_APPEND_LEFT(testStr)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_stdStr_str){OP_APPEND_LEFT(strStd)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_rvaluestr_str) {
    const std::string strStd(testStr);
    const std::string strExemplary = std::string("test ") + strStd;

    const ara::core::String str(testStr);
    const ara::core::String strDest = ara::core::String("test ") + str;

    EXPECT_EQ(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_str_rvaluestr) {
    const std::string strStd(testStr);
    const std::string strExemplary = strStd + std::string(" test");

    const ara::core::String str(testStr);
    const ara::core::String strDest = str + ara::core::String(" test");

    EXPECT_EQ(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_rvaluestr_rvaluestr) {
    const std::string strExemplary = std::string("test1 ") + std::string(" test2");

    const ara::core::String strDest = ara::core::String("test1 ") + ara::core::String(" test2");

    EXPECT_EQ(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_charArr_rvaluestr) {
    const std::string strExemplary = testStr + std::string(" test");

    const ara::core::String strDest = testStr + ara::core::String(" test");

    EXPECT_EQ(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_char_str) {
    const std::string strStd(testStr);
    const std::string strExemplary = testChar + strStd;

    const ara::core::String str(testStr);
    const ara::core::String strDest = testChar + str;

    EXPECT_EQ(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_char_rvaluestr) {
    const std::string strExemplary = testChar + std::string(" test");

    const ara::core::String strDest = testChar + ara::core::String(" test");

    EXPECT_EQ(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_rvaluestr_charArr) {
    const std::string strExemplary = std::string(" test") + testStr;

    const ara::core::String strDest = ara::core::String(" test") + testStr;

    EXPECT_EQ(strDest, strExemplary);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_rvaluestr_char) {
    const std::string strExemplary = std::string("test ") + testChar;

    const ara::core::String strDest = ara::core::String("test ") + testChar;

    EXPECT_EQ(strDest, strExemplary);
}

#ifndef DISABLED_TESTS
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorAppend_char_str) {
    OP_APPEND_LEFT(testChar)
}  // TODO: (ens3hi) Doesn't compile
#endif  // DISABLED_TESTS

#define OP_COMPARE_STR_STR(operator)                      \
    {                                                     \
        const std::string strExe(testStr);                \
        const bool retExemplary = strExe operator strExe; \
                                                          \
        const ara::core::String str(testStr);             \
        const bool retTested = str operator str;          \
                                                          \
        EXPECT_EQ(retExemplary, retTested);               \
    }

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorEQ_str_str){OP_COMPARE_STR_STR(==)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorNEQ_str_str){OP_COMPARE_STR_STR(!=)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorLT_str_str){OP_COMPARE_STR_STR(<)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorLTE_str_str){OP_COMPARE_STR_STR(<=)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorGT_str_str){OP_COMPARE_STR_STR(>)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorGTE_str_str) {
    OP_COMPARE_STR_STR(>=)
}

#define OP_COMPARE_STR_STDSTR(operator)                   \
    {                                                     \
        const std::string strStd(testStr);                \
        const std::string strExe(testStr);                \
        const bool retExemplary = strExe operator strStd; \
                                                          \
        const ara::core::String str(testStr);             \
        const bool retTested = str operator strStd;       \
                                                          \
        EXPECT_EQ(retExemplary, retTested);               \
    }

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorEQ_str_stdStr){OP_COMPARE_STR_STDSTR(==)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorNEQ_str_stdStr){OP_COMPARE_STR_STDSTR(!=)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorLT_str_stdStr){OP_COMPARE_STR_STDSTR(<)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorLTE_str_stdStr){OP_COMPARE_STR_STDSTR(<=)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorGT_str_stdStr){OP_COMPARE_STR_STDSTR(>)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorGTE_str_stdStr) {
    OP_COMPARE_STR_STDSTR(>=)
}

#define OP_COMPARE_STDSTR_STR(operator)                   \
    {                                                     \
        const std::string strStd(testStr);                \
        const std::string strExe(testStr);                \
        const bool retExemplary = strStd operator strExe; \
                                                          \
        const ara::core::String str(testStr);             \
        const bool retTested = strStd operator str;       \
                                                          \
        EXPECT_EQ(retExemplary, retTested);               \
    }

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorEQ_stdStr_str){OP_COMPARE_STDSTR_STR(==)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorNEQ_stdStr_str){OP_COMPARE_STDSTR_STR(!=)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorLT_stdStr_str){OP_COMPARE_STDSTR_STR(<)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorLTE_stdStr_str){OP_COMPARE_STDSTR_STR(<=)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorGT_stdStr_str){OP_COMPARE_STDSTR_STR(>)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorGTE_stdStr_str) {
    OP_COMPARE_STDSTR_STR(>=)
}

#define OP_COMPARE_CHARARR_STR(operator)                   \
    {                                                      \
        const std::string strExe(testStr);                 \
        const bool retExemplary = testStr operator strExe; \
                                                           \
        const ara::core::String str(testStr);              \
        const bool retTested = testStr operator str;       \
                                                           \
        EXPECT_EQ(retExemplary, retTested);                \
    }

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorEQ_charArr_str){OP_COMPARE_CHARARR_STR(==)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorNEQ_charArr_str){OP_COMPARE_CHARARR_STR(!=)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorLT_charArr_str){OP_COMPARE_CHARARR_STR(<)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorLTE_charArr_str){OP_COMPARE_CHARARR_STR(<=)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorGT_charArr_str){OP_COMPARE_CHARARR_STR(>)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorGTE_charArr_str) {
    OP_COMPARE_CHARARR_STR(>=)
}

#define OP_COMPARE_STR_CHARARR(operator)                   \
    {                                                      \
        const std::string strExe(testStr);                 \
        const bool retExemplary = strExe operator testStr; \
                                                           \
        const ara::core::String str(testStr);              \
        const bool retTested = str operator testStr;       \
                                                           \
        EXPECT_EQ(retExemplary, retTested);                \
    }

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorEQ_str_charArr){OP_COMPARE_STR_CHARARR(==)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorNEQ_str_charArr){OP_COMPARE_STR_CHARARR(!=)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorLT_str_charArr){OP_COMPARE_STR_CHARARR(<)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorLTE_str_charArr){OP_COMPARE_STR_CHARARR(<=)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorGT_str_charArr){OP_COMPARE_STR_CHARARR(>)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorGTE_str_charArr){OP_COMPARE_STR_CHARARR(>=)}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorInput_stream_str_empty) {
    std::string strExe(testStr);
    ara::core::String str(testStr);
    {
        std::istringstream iss;
        iss >> strExe;
    }
    {
        std::istringstream iss;
        iss >> str;
    }
    IsStringEqual(str, strExe);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorInput_stream_str_nonempty) {
    std::string strExe;
    ara::core::String str;
    {
        std::istringstream iss(testStr);
        iss >> strExe;
    }
    {
        std::istringstream iss(testStr);
        iss >> str;
    }
    IsStringEqual(str, strExe);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globOperatorInput_stream_str2) {
    std::istringstream iss1(testStr);
    std::string strExe;
    iss1 >> strExe;

    std::istringstream iss2(testStr);
    ara::core::String str;
    iss2 >> str;

    IsStringEqual(str, strExe);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globFunGetline_stream_internalStr_delim) {
    std::string strExe;
    std::istringstream iss1(testStr);
    std::getline(iss1, strExe, testDelim);

    ara::core::internal::basic_string<char> str;
    std::istringstream iss2(testStr);
    ara::core::getline(iss2, str, testDelim);

    IsStringEqual(str, strExe);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globFunGetline_streamMove_internalStr_delim) {
    std::string strExe;
    std::getline(std::istringstream(testStr), strExe, testDelim);

    ara::core::internal::basic_string<char> str;
    ara::core::getline(std::istringstream(testStr), str, testDelim);

    IsStringEqual(str, strExe);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globFunGetline_stream_internalStr) {
    std::string strExe;
    std::istringstream iss1(testStr);
    std::getline(iss1, strExe);

    ara::core::internal::basic_string<char> str;
    std::istringstream iss2(testStr);
    ara::core::getline(iss2, str);

    IsStringEqual(str, strExe);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, globFunGetline_streamMove_internalStr) {
    std::string strExe;
    std::getline(std::istringstream(testStr), strExe);

    ara::core::internal::basic_string<char> str;
    ara::core::getline(std::istringstream(testStr), str);

    IsStringEqual(str, strExe);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim
TEST_F(String_Test, globFunHash) {
    const std::string strExe(testStr);
    const auto res1 = std::hash<std::string>{}(strExe);

    const ara::core::String str(testStr);
    const auto res2 = std::hash<ara::core::String>{}(str);

    EXPECT_EQ(res1, res2);
}

TEST_F(String_Test, stdHashSpecialization_default) {
    ara::core::String test = "lol";
    EXPECT_TRUE(std::hash<decltype(test)>{}(test));
}

TEST_F(String_Test, stdHashSpecialization_std_allocator) {
    ara::core::BasicString<std::allocator<char>> test2 = "lol";
    EXPECT_TRUE(std::hash<decltype(test2)>{}(test2));
}

TEST_F(String_Test, stdHashSpecialization_std_scoped_allocator) {
    ara::core::BasicString<std::scoped_allocator_adaptor<std::allocator<char>, std::allocator<int>>> test3 = "lol";
    EXPECT_TRUE(std::hash<decltype(test3)>{}(test3));
}

template <typename T>
struct AllocatorWrapper {
    typedef T value_type;
    std::allocator<T> inner;

    T* allocate(std::size_t n) {
        return inner.allocate(n);
    }

    void deallocate(T* p, std::size_t n) noexcept {
        inner.deallocate(p, n);
    }
};

TEST_F(String_Test, Constructor_WithCustomAllocator_CreateEmptyString) {
    CustomAllocator const alloc;
    ara::core::String const empty(alloc);
    EXPECT_EQ(0,empty.size());
}

TEST_F(String_Test, stdHashSpecialization_custom_allocator) {
    ara::core::BasicString<AllocatorWrapper<char>> test4 = "lol";
    EXPECT_TRUE(std::hash<decltype(test4)>{}(test4));
}

TEST_F(String_Test, stdHashSpecialization_custom_allocator_equal) {
    ara::core::BasicString<AllocatorWrapper<char>> fst = "Some text goes here";
    ara::core::BasicString<AllocatorWrapper<char>> snd = "Some text goes here";

    std::hash<decltype(fst)> hasher{};
    EXPECT_EQ(hasher(fst), hasher(snd));
}

TEST_F(String_Test, stdHashSpecialization_custom_allocator_not_equal) {
    ara::core::BasicString<AllocatorWrapper<char>> fst = "Some text goes here";
    ara::core::BasicString<AllocatorWrapper<char>> snd = "Another text goes here";

    std::hash<decltype(fst)> hasher{};
    EXPECT_NE(hasher(fst), hasher(snd));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, constr_str_alloc) {
    const CustomAllocator alloc;

    const std::string strIn1(testStr);
    const std::string strExe(strIn1, alloc);

    const ara::core::String strIn2(testStr);
    const ara::core::String strDest(strIn2, alloc);

    IsStringEqual(strDest, strExe);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, constr_strMove_alloc) {
    const CustomAllocator alloc;

    const std::string strExe(std::string(testStr), alloc);
    const ara::core::String strDest(ara::core::String(testStr), alloc);

    IsStringEqual(strDest, strExe);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, assign_OP) {
    TestStringCopiedOnce(funAssignOperatorString);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_string_view) {
    const ara::core::StringView strView(testStr);
    const ara::core::String strDest(strView);
    EXPECT_NO_THROW();
    IsStringCopiedOK(strDest);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_char_array_parametrized) {
    const ara::core::String strDest(testStr, 0, testStrLen);
    EXPECT_NO_THROW();
    IsStringCopiedOK(strDest);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_char_array_parametrized_correct) {
    TestStringCopiedOnceLoopValid(funConstructorPositional);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_char_array_parametrized_outside_bounds_pos) {
    TestStringOutsideBoundsPos(funConstructorPositional);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, Ctor_char_array_parametrized_outside_bounds_size) {
    TestStringOutsideBoundsSize(funConstructorPositional);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, assign_OP_basic_view) {
    TestStringCopiedOnce(funAssignOperatorBasicView);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, assign_OP_view) {
    TestStringCopiedOnce(funAssignOperatorStringView);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, append_OP_view) {
    TestStringCopiedOnce(funAppendOperator);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, append_OP_view_double) {
    TestStringCopiedTwice(funAppendOperator);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, append_view) {
    TestStringCopiedOnce(funAppendMethod);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, append_char_array_parametrized) {
    TestStringCopiedOncePositional(funAppendMethodPositional);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, append_char_array_double) {
    TestStringCopiedTwicePositional(funAppendMethodPositional);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, append_char_array_correct) {
    TestStringCopiedOnceLoopValid(funAppendMethodPositional);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, append_char_array_parametrized_outside_bounds_pos) {
    TestStringOutsideBoundsPos(funAppendMethodPositional);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, append_char_array_parametrized_outside_bounds_size) {
    TestStringOutsideBoundsSize(funAppendMethodPositional);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, assign_view) {
    TestStringCopiedOnce(funAssignMethodStringView);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, assign_char_array_correct) {
    /// See the details of funAssignMethodPositional
    TestStringCopiedOnceLoopValid(funAssignMethodPositional);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, assign_char_array_parametrized_outside_bounds_pos) {
    /// TODO (ens3hi): uncomment. Faulty production code? It doesn't behave like the std::string
    /// See the details of funAssignMethodPositional
    TestStringOutsideBoundsPos(funAssignMethodPositional);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, assign_char_array_parametrized_outside_bounds_size) {
    /// TODO (ens3hi): uncomment. Faulty production code? It doesn't behave like the std::string
    /// See the details of funAssignMethodPositional
    TestStringOutsideBoundsSize(funAssignMethodPositional);
}

// TODO: Test if 2nd assigmnent has only one copy

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, insert_char_array_parametrized_outside_bounds_pos) {
    TestStringOutsideBoundsPosThrows(funInsertMethodPositional);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, insert_char_array_parametrized_outside_bounds_size) {
    TestStringOutsideBoundsSize(funInsertMethodPositional);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, insert_char_array_from_beginning) {
    TestStringCopiedOnce(funInsertMethodShortened);
}
// TODO: Simulate faults

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, replace_char_array3) {
    TestStringCopiedOnce(funReplaceMethodShortened3);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, replace_char_array5) {
    TestStringCopiedOnce(funReplaceMethodShortened5);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, replace_char_array_iterators) {
    TestStringCopiedOnce(funReplaceMethodIterators);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, operator_parenthesis_char_array) {
    // (ens3hi) Call the following operator explicitly:
    // operator basic_string_view<CharT, Traits>() const noexcept
    // It's called somewhere implicitly.
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      A search for a sub-string is possible. Value returned is the first occurrence.
///
/// @endverbatim

TEST_F(String_Test, find_first_of_view) {
    const char* cmp_str = "Test";
    ara::core::StringView sv(cmp_str);
    ara::core::String str = "Testing";
    ara::core::String::size_type pos = str.find(sv);
    ASSERT_EQ(0, pos);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///       A search for a sub-string is possible. Value returned is the last occurrence.
///
/// @endverbatim

TEST_F(String_Test, find_last_of_view) {
    const char* cmp_str = "ting";
    ara::core::StringView sv(cmp_str);
    ara::core::String str = "__Testing";
    ara::core::String::size_type pos = str.rfind(sv);
    ASSERT_EQ(5, pos);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, find_first_not_of_view) {
    const int idxOfChar = 1;
    ara::core::StringView view({testStrStr.at(idxOfChar)});
    ara::core::String str(testStr);

    str.find_first_not_of(view);
    /// TODO: Add proper expectation
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, find_last_not_of_view) {
    const int idxOfChar = 1;
    ara::core::StringView view({testStrStr.at(idxOfChar)});
    ara::core::String str(testStr);

    str.find_last_not_of(view);
    /// TODO: Add proper expectation
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String and StringView can be compared, return true if same content
///
/// @endverbatim

TEST_F(String_Test, compare_view) {
    const char* testing = "Testing";
    ara::core::StringView view(testing);
    ara::core::String str(testing);
    EXPECT_EQ(str.compare(view), 0);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      Subset of String and a full StringView can be compared. Returns true if equal.
///
/// @endverbatim

TEST_F(String_Test, compare_pos) {
    const int idxOfChar = 1;
    const size_t pos = 0;
    const size_t count = testStrLen;
    ara::core::StringView view({testStrStr.at(idxOfChar)});
    ara::core::String str(testStr);
    EXPECT_TRUE(str.compare(pos, count, view));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      Subset of String and a subset of StringView can be compared. Returns true if equal.
///
/// @endverbatim

TEST_F(String_Test, compare_t) {
    const char* testing = "Testing";
    ara::core::StringView view(testing);
    ara::core::String str(testing);
    EXPECT_EQ(str.compare(4, 3, view, 4, 3), 0);
    EXPECT_EQ(str.compare(4, 3, testing, 4, 3), 0);
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object String_Test
///
/// @endverbatim

TEST_F(String_Test, swap_2_strings) {
    ara::core::String str1(testStr);
    ara::core::String str2(testStr2);

    ara::core::swap(str1, str2);
    EXPECT_STREQ(str1.c_str(), testStr2);
    EXPECT_STREQ(str2.c_str(), testStr);
}

/*
============================================
The tests below come from the Demonstrator
============================================
*/

// A simple string class that implicitly converts to ara::core::StringView
namespace {
class MyText {
    char* mText;

   public:
    explicit MyText(char const* text) : mText(strdup(text)) {
    }

    ~MyText() {
        free(mText);
    }

    MyText(MyText const&) = delete;
    MyText(MyText&&) = delete;
    MyText& operator=(MyText const&) = delete;
    MyText& operator=(MyText&&) = delete;

    operator ara::core::StringView() const noexcept {
        return mText;
    }
};

}  // namespace

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, TypeIsAvailableAndCompilable) {
    ara::core::String s;

    SUCCEED();
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, DefaultConstructor) {
    ara::core::String s;

    EXPECT_TRUE(s.empty());
    ASSERT_THAT(s, Eq(""));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ConstructFromStringView) {
    ara::core::StringView const sv = "my stringview";

    ara::core::String const s(sv);

    ASSERT_THAT(s, Eq("my stringview"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ConstructFromTypeConvertibleToStringView) {
    char const text[] = "my array";

    ara::core::String const s(text);

    ASSERT_THAT(s, Eq("my array"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ConstructFromTypeConvertibleToStringViewPart) {
    char const text[] = "my array";

    ara::core::String const s(text, 3, 5);

    ASSERT_THAT(s, Eq("array"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ConstructFromStdString) {
    std::string const std = "my string";

    ara::core::String const s(std);

    ASSERT_THAT(s, Eq("my string"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, AssignStandard) {
    ara::core::String s;
    s.assign("my text", 7);

    ASSERT_THAT(s, Eq("my text"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, AssignFromStringView) {
    ara::core::StringView const sv = "my stringview";

    ara::core::String s;
    s.assign(sv);

    ASSERT_THAT(s, Eq("my stringview"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, AssignFromStringViewPart) {
    ara::core::StringView const sv = "my stringview";

    ara::core::String s;
    s.assign(sv, 3, 6);

    ASSERT_THAT(s, Eq("string"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, Assign_EmptyString_CopyPartOfAraCoreString) {
    ara::core::String const sv = "my string";

    ara::core::String s;
    s.assign(sv, 3, 6);

    ASSERT_THAT(s, Eq("string"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, Assign_EmptyString_CopyPartOfStdString) {
    std::string const sv = "my string";

    ara::core::String s;
    s.assign(sv, 3, 6);

    ASSERT_THAT(s, Eq("string"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, Assign_EmptyString_CopyStringBetweenIterators) {
    ara::core::String const sv = "my string";

    ara::core::String s;
    s.assign(sv.begin(), sv.end());

    ASSERT_THAT(s, Eq("my string"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, AppendStandard) {
    ara::core::String s = "test ";
    s.append("my text");

    ASSERT_THAT(s, Eq("test my text"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, AppendStringView) {
    ara::core::StringView const sv = "my stringview";

    ara::core::String s = "test ";
    s.append(sv);

    ASSERT_THAT(s, Eq("test my stringview"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, AppendStringViewPart) {
    char const text[] = "my char array";

    ara::core::String s = "test ";
    s.append(text, 3, 4);

    ASSERT_THAT(s, Eq("test char"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, CopyAssignStdString) {
    std::string const std = "my string";

    ara::core::String s;
    s = std;

    ASSERT_THAT(s, Eq("my string"));
}

// TEST_F(String_Test, MoveAssignStdString)

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, CopyAssignStringView) {
    ara::core::StringView const sv = "my stringview";

    ara::core::String s;
    s = sv;

    ASSERT_THAT(s, Eq("my stringview"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, AppendOperatorChar) {
    ara::core::String s = "test ";
    s += 'x';

    ASSERT_THAT(s, Eq("test x"));
}

// enable with closing WI 44350
// TEST_F(String_Test, AppendOperator_AraCoreString_ConcatenateStdStringToEnd) {
//     ara::core::String s = "test ";
//     std::string const c = "c";

//     s += c;

//     ASSERT_THAT(s, Eq("test c"));
// }

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, AppendOperatorStringView) {
    ara::core::StringView const sv = "my stringview";

    ara::core::String s = "test ";
    s += sv;

    ASSERT_THAT(s, Eq("test my stringview"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ImplicitConversionToStringView) {
    ara::core::String s = "my string";

    ara::core::StringView sv = s;

    ASSERT_THAT(sv, Eq("my string"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, InsertStandard) {
    ara::core::String s = "test !";
    s.insert(5, "text");

    ASSERT_THAT(s, Eq("test text!"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, Insert_IntoAraCoreString_AddCharsFromInitializerListAtBeginning) {
    ara::core::String s = " test!";
    s.insert(s.begin(), {'t', 'e', 'x', 't'});

    ASSERT_THAT(s, Eq("text test!"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, Insert_StringViewIntoString_AbortDueToOutOfBoundary) {
    ara::core::String s = " test!";
    ara::core::StringView const sv = "test";

    signal(SIGABRT, &abort_handler);

    EXPECT_EXIT(s.insert(10, sv, 1), testing::KilledBySignal(SIGABRT), ".*String::insert - Index pos1 out of range.*");
    EXPECT_EXIT(s.insert(1, sv, 10), testing::KilledBySignal(SIGABRT), ".*String::insert - Index pos2 out of range.*");
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, InsertStringView) {
    ara::core::StringView const sv = "stringview";

    ara::core::String s = "test !";
    s.insert(5, sv);

    ASSERT_THAT(s, Eq("test stringview!"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, InsertStringViewPart) {
    char const text[] = "a char array";

    ara::core::String s = "test !";
    s.insert(5, text, 2, 4);

    ASSERT_THAT(s, Eq("test char!"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ReplaceStandard) {
    ara::core::String s = "test stuff!";
    s.replace(5, 5, "code");

    ASSERT_THAT(s, Eq("test code!"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ReplaceStringView) {
    ara::core::StringView const sv = "stringview";

    ara::core::String s = "test stuff!";
    s.replace(5, 5, sv);

    ASSERT_THAT(s, Eq("test stringview!"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ReplaceStringViewPart) {
    char const text[] = "a char array";

    ara::core::String s = "test stuff!";
    s.replace(5, 5, text, 2, 4);

    ASSERT_THAT(s, Eq("test char!"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ReplaceViaIterators) {
    ara::core::StringView const sv = "stringview";

    ara::core::String s = "test stuff!";
    ara::core::String::const_iterator i1 = s.begin() + 5;
    ara::core::String::const_iterator i2 = s.begin() + 10;
    s.replace(i1, i2, sv);

    ASSERT_THAT(s, Eq("test stringview!"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, CompareStandard) {
    ara::core::String s1 = "string";
    ASSERT_THAT(s1.compare("string"), Eq(0));

    ASSERT_THAT(s1.compare(1, 3, "trip", 0, 3), Eq(0));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, Compare_WithStringView_NotEqual) {
    ara::core::StringView const sv = "stringview";

    ara::core::String const s1 = "string";
    ASSERT_THAT(s1.compare(sv), Lt(0));

    ara::core::String const s2 = "tring";
    ASSERT_THAT(s2.compare(sv), Eq(1));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ComparePartWithStringView) {
    ara::core::StringView const sv = "string";

    ara::core::String s1 = "a string var";
    ASSERT_THAT(s1.compare(2, 6, sv), Eq(0));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ComparePartWithStringViewPart) {
    MyText text("text with string seq");

    ara::core::String s1 = "a string var";
    ASSERT_THAT(s1.compare(2, 6, text, 10, 6), Eq(0));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, FindStandard) {
    ara::core::String const s = "some string value";

    ASSERT_THAT(s.find('t'), Eq(6));
    ASSERT_THAT(s.rfind('t'), Eq(6));
    ASSERT_THAT(s.find_first_of('t'), Eq(6));
    ASSERT_THAT(s.find_first_not_of('t'), Eq(0));
    ASSERT_THAT(s.find_last_of('t'), Eq(6));
    ASSERT_THAT(s.find_last_not_of('t'), Eq(16));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, FindStringView) {
    ara::core::StringView const sv = "string";

    ara::core::String const s = "some string value";

    ASSERT_THAT(s.find(sv), Eq(5));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, RFindStringView) {
    ara::core::StringView const sv = "string";

    ara::core::String const s = "some string value";

    ASSERT_THAT(s.rfind(sv), Eq(5));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, FindFirstOfStringView) {
    ara::core::StringView const sv = "tv";

    ara::core::String const s = "some string value";

    ASSERT_THAT(s.find_first_of(sv), Eq(6));
    ASSERT_THAT(s.find_first_of(sv, 6), Eq(6));
    ASSERT_THAT(s.find_first_of(sv, 7), Eq(12));
    ASSERT_THAT(s.find_first_of(sv, 13), Eq(ara::core::String::npos));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, FindLastOfStringView) {
    ara::core::StringView const sv = "tv";

    ara::core::String const s = "some string value";

    ASSERT_THAT(s.find_last_of(sv), Eq(12));
    ASSERT_THAT(s.find_last_of(sv, 11), Eq(6));
    ASSERT_THAT(s.find_last_of(sv, 5), Eq(ara::core::String::npos));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, FindFirstNotOfStringView) {
    ara::core::StringView const sv = "some ring alu";

    ara::core::String const s = "some string value";

    ASSERT_THAT(s.find_first_not_of(sv), Eq(6));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, FindLastNotOfStringView) {
    ara::core::StringView const sv = "some ring alu";

    ara::core::String const s = "some string value";

    ASSERT_THAT(s.find_last_not_of(sv), Eq(12));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, GlobalComparisonOperatorsWork) {
    ara::core::String s1;
    ara::core::String s2;
    ASSERT_THAT(s1, Eq(s2));

    ara::core::String s3 = "hello";
    ASSERT_THAT(s1, Ne(s3));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ToStreamWorks) {
    ara::core::String s = "The Quick Brown Fox";

    std::ostringstream out;
    out << s;
    std::string result = out.str();

    ASSERT_THAT(result, Eq("The Quick Brown Fox"));
}

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, SwapOverloadWorks) {
    ara::core::String s1 = "The Quick Brown Fox";
    ara::core::String s2 = "Jumps Over the Lazy Dog";

    using std::swap;
    swap(s1, s2);

    ASSERT_THAT(s1, Eq("Jumps Over the Lazy Dog"));
    ASSERT_THAT(s2, Eq("The Quick Brown Fox"));
}

// test the at() method

/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, AtMethodWorks) {
    ara::core::String s1 = "Hello World!";
    char firstWordLetter = s1.at(0);
    char secondWordLetter = s1.at(6);
    char finalChar = s1.at(s1.length() - 1);

    ASSERT_THAT(firstWordLetter, Eq('H'));
    ASSERT_THAT(secondWordLetter, Eq('W'));
    ASSERT_THAT(finalChar, Eq('!'));

    EXPECT_ANY_THROW(s1.at(s1.length()));

    // tests for const variant of at()
    const ara::core::String s2 = "Hello!";
    firstWordLetter = s2.at(0);
    finalChar = s2.at(s2.length() - 1);

    ASSERT_THAT(firstWordLetter, Eq('H'));
    ASSERT_THAT(finalChar, Eq('!'));

    EXPECT_ANY_THROW(s2.at(s2.length()));
}

// test the copy() method
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, CopyMethodWorks) {
    ara::core::String s1 = "Hello World!";
    char arr1[5];
    s1.copy(arr1, 5);
    ASSERT_THAT(0, memcmp(arr1, "Hello", sizeof(arr1)));

    char arr2[6];
    s1.copy(arr2, 6, 6);
    ASSERT_THAT(0, memcmp(arr2, "World!", sizeof(arr2)));

    char arr3[4];
    EXPECT_ANY_THROW(s1.copy(arr3, 4, s1.length() + 1));
}

// test the access operator[]
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, AccessOperatorWorks) {
    ara::core::String s1 = "Hello!";
    char firstLetter = s1[0];
    ASSERT_THAT(firstLetter, Eq('H'));

    char lastChar = s1[s1.length() - 1];
    ASSERT_THAT(lastChar, Eq('!'));
    EXPECT_NO_THROW(s1[s1.length()]);
    EXPECT_NO_THROW(s1[s1.length() + 2]);

    // tests for const variant of operator []
    const ara::core::String s2 = "World!";
    firstLetter = s2[0];
    ASSERT_THAT(firstLetter, Eq('W'));

    lastChar = s2[s2.length() - 2];
    ASSERT_THAT(lastChar, Eq('d'));
    EXPECT_NO_THROW(s2[s2.length()]);
    EXPECT_NO_THROW(s2[s2.length() + 5]);
}

#define TO_STRING_INTEGER_TYPE_ZERO_WORKS(T)             \
    const ara::core::String s = ara::core::to_string(0); \
    ASSERT_THAT(s.size(), Eq(1));                        \
    ASSERT_THAT(s, Eq("0"));

#define TO_STRING_INTEGER_TYPE_POS_NO_WORKS(T)                  \
    const ara::core::String spos = ara::core::to_string(12345); \
    ASSERT_THAT(spos.size(), Eq(5));                            \
    ASSERT_THAT(spos, Eq("12345"));

#define TO_STRING_INTEGER_TYPE_NEG_NO_WORKS(T)                   \
    const ara::core::String sneg = ara::core::to_string(-12345); \
    ASSERT_THAT(sneg.size(), Eq(6));                             \
    ASSERT_THAT(sneg, Eq("-12345"));

#define TO_STRING_FLOATING_POINT_TYPE_WORKS(T)                      \
    const ara::core::String s = ara::core::to_string(T(0));         \
    ASSERT_THAT(s.size(), Eq(8));                                   \
    ASSERT_THAT(s, Eq("0.000000"));                                 \
                                                                    \
    const ara::core::String spos = ara::core::to_string(T(12345));  \
    ASSERT_THAT(spos.size(), Eq(12));                               \
    ASSERT_THAT(spos, Eq("12345.000000"));                          \
                                                                    \
    const ara::core::String sneg = ara::core::to_string(T(-12345)); \
    ASSERT_THAT(sneg.size(), Eq(13));                               \
    ASSERT_THAT(sneg, Eq("-12345.000000"));

// ara::core::to_string int
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ToString_Int_Works) {
    TO_STRING_INTEGER_TYPE_ZERO_WORKS(int);
    TO_STRING_INTEGER_TYPE_POS_NO_WORKS(int);
    TO_STRING_INTEGER_TYPE_NEG_NO_WORKS(int);
}

// ara::core::to_string long
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ToString_Long_Works) {
    TO_STRING_INTEGER_TYPE_ZERO_WORKS(long);
    TO_STRING_INTEGER_TYPE_POS_NO_WORKS(long);
    TO_STRING_INTEGER_TYPE_NEG_NO_WORKS(long);
}

// ara::core::to_string long long
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ToString_LongLong_Works) {
    TO_STRING_INTEGER_TYPE_ZERO_WORKS(long long);
    TO_STRING_INTEGER_TYPE_POS_NO_WORKS(long long);
    TO_STRING_INTEGER_TYPE_NEG_NO_WORKS(long long);
}

// ara::core::to_sting unsigned
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ToString_Unsigned_Works) {
    TO_STRING_INTEGER_TYPE_ZERO_WORKS(unsigned);
    TO_STRING_INTEGER_TYPE_POS_NO_WORKS(unsigned);
}

// ara::core::to_sting unsigned long
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ToString_Unsigned_Long_Works) {
    TO_STRING_INTEGER_TYPE_ZERO_WORKS(unsigned long);
    TO_STRING_INTEGER_TYPE_POS_NO_WORKS(unsigned long);
}

// ara::core::to_sting unsigned long long
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ToString_Unsigned_Long_Long_Works) {
    TO_STRING_INTEGER_TYPE_ZERO_WORKS(unsigned long long);
    TO_STRING_INTEGER_TYPE_POS_NO_WORKS(unsigned long long);
}

// ara::core::to_sting float
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ToString_Float_Works) {
    using T = float;
    TO_STRING_FLOATING_POINT_TYPE_WORKS(T)
}

// ara::core::to_sting double
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ToString_Double_Works) {
    using T = double;
    TO_STRING_FLOATING_POINT_TYPE_WORKS(T)
}

// ara::core::to_sting long double
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      String object StringTest
///
/// @endverbatim

TEST_F(String_Test, ToString_LongDouble_Works) {
    using T = long double;
    TO_STRING_FLOATING_POINT_TYPE_WORKS(T)
}

// Test Case added to validate fix for AZB #19514
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      Default empty String object creation must be successful.
///
/// @endverbatim

TEST_F(String_Test, default_ctor) {
    ara::core::String str{};

    EXPECT_TRUE(str.empty());
    EXPECT_EQ(str.size(), 0);
    EXPECT_STREQ(str.c_str(), "");
    EXPECT_STREQ(str.data(), "");
}

// tests numeric conversion functions
// ara::core::stoi
// ara::core::stol
// ara::core::stoll
// ara::core::stoul
// ara::core::stoull
// ara::core::stof
// ara::core::stod
// ara::core.:stold
/// @addtogroup String_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      The conversion from string representation of a number to the desired type works.
///
/// @endverbatim

template <typename T>
T numConversion(ara::core::String const& str, size_t* pos = 0, int base = 10);

template <>
int numConversion<int>(ara::core::String const& str, size_t* pos, int base) {
    return ara::core::stoi(str, pos, base);
}

template <>
long numConversion<long>(ara::core::String const& str, size_t* pos, int base) {
    return ara::core::stol(str, pos, base);
}

template <>
long long numConversion<long long>(ara::core::String const& str, size_t* pos, int base) {
    return ara::core::stoll(str, pos, base);
}

template <>
unsigned long numConversion<unsigned long>(ara::core::String const& str, size_t* pos, int base) {
    return ara::core::stoul(str, pos, base);
}

template <>
unsigned long long numConversion<unsigned long long>(ara::core::String const& str, size_t* pos, int base) {
    return ara::core::stoull(str, pos, base);
}

template <>
float numConversion<float>(ara::core::String const& str, size_t* pos, int base) {
    std::ignore = base;
    return ara::core::stof(str, pos);
}

template <>
double numConversion<double>(ara::core::String const& str, size_t* pos, int base) {
    std::ignore = base;
    return ara::core::stod(str, pos);
}

template <>
long double numConversion<long double>(ara::core::String const& str, size_t* pos, int base) {
    std::ignore = base;
    return ara::core::stold(str, pos);
}

template <typename T>
class NumConversionFixture : public ::testing::Test {};

using NumConversionTypes =
    testing::Types<int, long, long long, unsigned long, unsigned long long, float, double, long double>;

TYPED_TEST_CASE(NumConversionFixture, NumConversionTypes);

TYPED_TEST(NumConversionFixture, numericConversion_ConvertedEqualToExpected_Success) {
    // Arrange
    size_t pos{};
    int base = 10;
    const TypeParam number = static_cast<TypeParam>(1);
    const ara::core::String numberStrRep = ara::core::to_string(number);

    // Act
    TypeParam converted = numConversion<TypeParam>(numberStrRep, &pos, base);

    // Assert
    ASSERT_EQ(converted, number);
}

TYPED_TEST(NumConversionFixture, numericConversion_ErrnoIsPreservedOnSuccess_Success) {
    // Arrange
    size_t pos{};
    int base = 10;
    int errCode = 1234;
    errno = errCode;
    const TypeParam number = static_cast<TypeParam>(4532);
    const ara::core::String numberStrRep = ara::core::to_string(number);

    // Act
    numConversion<TypeParam>(numberStrRep, &pos, base);

    // Assert
    ASSERT_EQ(errno, errCode);
}

TYPED_TEST(NumConversionFixture, NumericConversion_throwsException_InvalidArg) {
    // Arrange
    size_t pos{};
    int base = 10;
    ara::core::String justWordsAnd2("Just words 2");

    // Act & Assert
    ASSERT_THROW(numConversion<TypeParam>(justWordsAnd2, &pos, base), std::invalid_argument);
}

TYPED_TEST(NumConversionFixture, numericConversion_throwsException_OutOfRangeUpperBoundary) {
    // Arrange
    size_t pos{};
    int base = 10;
    TypeParam upperLimit = std::numeric_limits<TypeParam>::max();
    ara::core::String boundaryViolation("1" + ara::core::to_string(upperLimit));

    // Act & Assert
    ASSERT_THROW(numConversion<TypeParam>(boundaryViolation, &pos, base), std::out_of_range);
}

TYPED_TEST(NumConversionFixture, NumericConversion_PosIsNullptr_ConvertStringToNumber) {
    // Arrange
    int base = 10;
    const TypeParam number = static_cast<TypeParam>(1);
    const ara::core::String numberStrRep = ara::core::to_string(number);

    // Act & Assert
    ASSERT_EQ(numConversion<TypeParam>(numberStrRep, nullptr, base), number);
}

template <typename T>
class NumConversionSignedIntFixture : public ::testing::Test {};

using NumConversionSingedIntTypes = testing::Types<int, long, long long>;

TYPED_TEST_CASE(NumConversionSignedIntFixture, NumConversionSingedIntTypes);

TYPED_TEST(NumConversionSignedIntFixture, numericConversion_throwsException_OutOfRangeLowerBoundarySingedInt) {
    // Arrange
    size_t pos{};
    int base = 10;
    ara::core::String boundaryViolation(ara::core::to_string(std::numeric_limits<TypeParam>::min()) + "1");

    // Act & Assert
    ASSERT_THROW(numConversion<TypeParam>(boundaryViolation, &pos, base), std::out_of_range);
}

template <typename T>
class NumConversionFloatingPointFixture : public ::testing::Test {};

using NumConversionFloatingPointTypes = testing::Types<float, double, long double>;

TYPED_TEST_CASE(NumConversionFloatingPointFixture, NumConversionFloatingPointTypes);

TYPED_TEST(NumConversionFloatingPointFixture, numericConversion_throwsException_OutOfRangeLowerBoundaryFloatingPoint) {
    // Arrange
    size_t pos{};
    int base = 10;
    ara::core::String boundaryViolation(ara::core::String("1e-999999"));

    // Act & Assert
    ASSERT_THROW(numConversion<TypeParam>(boundaryViolation, &pos, base), std::out_of_range);
}
