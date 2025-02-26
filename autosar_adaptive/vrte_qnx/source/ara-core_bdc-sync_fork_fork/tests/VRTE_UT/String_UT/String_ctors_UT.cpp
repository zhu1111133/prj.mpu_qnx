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

#include "String_UT_common.h"

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

namespace core_string_ut {
const char String_Test::testChar = 'c';
const char String_Test::testDelim = '_';
const char* String_Test::testStr = "Test_str";
const char* String_Test::testStr2 = "tESt_stR2";
const size_t String_Test::testStrLen = strlen(testStr);
const std::string String_Test::testStrStr = testStr;  // NOLINT (runtime/string)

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
    EXPECT_EQ(str.size(), 0);       // NOTE: The implementation might still return a wrong result
    EXPECT_STREQ(str.c_str(), "");  // And now the final, low level confirmations
    EXPECT_STREQ(str.data(), "");
}

String_Test::String_Test()
    : std_str{testStr},
      core_str{testStr},
      const_std_str{testStr},
      const_core_str{testStr},
      inputStrStd(testStr),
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
          strDest.replace(strDest.begin(), strDest.end(), strView);
      })

{
}

/// @brief Unit/Component/Binary Tests of the String data-type implementation
///
/// @page StringUnitComponentBinaryTests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: String_Test
///     :id: TS_UT_TS_CT_TS_BT_STRING
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_STRING
///     :tests: SWS_CORE_03000, SWS_CORE_03001, SWS_CORE_03302, SWS_CORE_03303, SWS_CORE_03304, SWS_CORE_03308,
///             SWS_CORE_03309, SWS_CORE_03305, SWS_CORE_03306, SWS_CORE_03310, SWS_CORE_03311, SWS_CORE_03312,
///             SWS_CORE_03313, SWS_CORE_03314, SWS_CORE_03315, SWS_CORE_03301, SWS_CORE_03317, SWS_CORE_03318,
///             SWS_CORE_03319, SWS_CORE_03320, SWS_CORE_03296, SWS_CORE_03316, SWS_CORE_03323, SWS_CORE_03321,
///             SWS_CORE_03322, SWS_CORE_03307, SWS_AUTOSAR_CORETYPES_EXT_222467, SWS_AUTOSAR_CORETYPES_EXT_222471,
///             SWS_AUTOSAR_CORETYPES_EXT_222472, SC_ARA_CORE_CONTAINERS, SB_CORETYPES, PUB_CORE_STRING_INTERFACE
///     :tags: test_req_based, test_interface, test_boundary, test_equi_class, test_fault_inj
///
///     **Test Goal:**
///
///         - Verify the behaviour of :cpp:class:`ara::core::internal::basic_string` class implementation. All members and methods
///           of the class are tested
///         - Additionally, the non-member public APIs in the string header file within the ``ara::core`` namespace are validated
///         - Finally, the existence of public type-aliases :cpp:type:`ara::core::BasicString` and :cpp:type:`ara::core::String` is verified
///
///     .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///        :project: ara-core
///
///     **Test Cases:**
///
///         .. doxygenpage:: StringUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that an instance of the string class created via the default constructor is empty.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::basic_string`
///
/// :cpp:func:`ara::core::internal::basic_string::empty`
///
/// :cpp:func:`ara::core::internal::basic_string::size`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_DefaultCtorEmpty_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a default constructed String instance.       | A String object is created.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if the String created is empty or not using   | The String variable created is empty, its  |
/// |          | various techniques (size, empty data)               | size is 0 and its contents are null.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_DefaultCtorEmpty_Success) {
    const ara::core::String str;
    EXPECT_NO_THROW();
    IsStringEmpty(str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Invoke the copy-constructor of the string class and verify if the copy operation is successful.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(basic_string const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CopyCtor_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Copy construct a core::String instance from another | Both core::String variables are created,   |
/// |          | test core::String created from a const char* type.  | and initialized with 'testStr'.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if the String objects created are initialized | The String variables are initialized       |
/// |          | correctly with the contents of the test strings.    | correctly with the test string values      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CopyCtor_Success) {
    const ara::core::String strSrc(testStr);
    const ara::core::String strDest(strSrc);
    EXPECT_NO_THROW();

    IsStringCopiedOK(strSrc);
    IsStringCopiedOK(strDest);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the string constructor accepting a pointer when a ``nullptr`` is passed.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(CharT const*, Allocator const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_BasicStringConstrNullptrCheck_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Fault Injection, Requirements and Interface-based test for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Attempt to create a core::String object using       | ara::core::Abort() should be triggered.    |
/// |          | a nullptr.                                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_BasicStringConstrNullptrCheck_Success) {
    signal(SIGABRT, &abort_handler);
    EXPECT_DEATH(ara::core::internal::basic_string<char>(nullptr),
                 "\\[core-types\\]\\[String<T>\\]\\[FATAL\\] nullptr passed to String constructor");
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the String constructor accepting a pointer and a size parameter when ``nullptr`` is passed.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(CharT const*, size_type, Allocator const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_BasicStringConstrNullptrCheckWithSize_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Fault Injection, Requirements and Interface-based test for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Attempt to create a core::String object using       | ara::core::Abort() should be triggered.    |
/// |          | a nullptr and a size value.                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_BasicStringConstrNullptrCheckWithSize_Success) {
    signal(SIGABRT, &abort_handler);
    EXPECT_DEATH(ara::core::internal::basic_string<char>(nullptr, 1),
                 "\\[core-types\\]\\[String<T>\\]\\[FATAL\\] nullptr passed to String constructor");
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the copy-constructor of the String class accepting a ``std::basic_string<>`` instance.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(internal_type const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CopyCtorInputBasicStr_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Copy construct a core::String instance from a       | Both string variables are created,         |
/// |          | std::string created from a const char* type.        | and initialized with 'testStr'.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if the String objects created are initialized | The String variables are initialized       |
/// |          | correctly with the contents of the test strings.    | correctly with the test string values      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CopyCtorInputBasicStr_Success) {
    std::basic_string<char> strBasic(testStr);
    const ara::core::String strDest(strBasic);
    IsStringCopiedOK(strDest);
    EXPECT_NO_THROW();
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that 2 ``core::String`` & ``std::string`` instances created with the a count and a char argument are equal in their contents.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(size_type, CharT)`
///
/// :cpp:func:`ara::core::internal::basic_string::data`
///
/// :cpp:func:`ara::core::internal::basic_string::length`
///
/// :cpp:func:`ara::core::internal::basic_string::max_size`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CtorInputWithSizeTestChar_CompareStdStr)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara::core::String variable (strDest)      | A String variable is created, which is     |
/// |          | initialized with a character (testChar) populated   | initialized with 'testChar', count times.  |
/// |          | count (5) times.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std::string variable (strExemplary)        | Another String variable is created, which  |
/// |          | initialized with a character (testChar) populated.  | is initialized with 'testChar', count      |
/// |          | count (5) times.                                    | times.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are created & are equal or not.      | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CtorInputWithSizeTestChar_CompareStdStr) {
    const size_t count = 5;

    const ara::core::String strDest(count, testChar);
    const std::string strExemplary(count, testChar);

    IsStringEqual(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a ``core::String`` & ``std::string`` created using test instances of their own type with the same contents are equal.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(CharT const*, Allocator const&)`
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(basic_string const&, size_type, size_type, Allocator const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CtorInputSelfTypeWithSize_CompareStdStr)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a String variable (strAra) of ara core types | A String variable is created & initialized |
/// |          | initialized with testStr ("Test_str").              | with 'testStr'.                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std::string variable (strStd) initialized  | Another String variable is created & is    |
/// |          | with a testStr ("Test_str").                        | initialized with 'Test_str'.               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a 3rd String variable (strDest) of ara core  | A String variable is created, which is     |
/// |          | types initialized with the sub String of 'strAra' of| initialized with the sub String of 'strAra'|
/// |          | length 'testStrLen'.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create a std::string variable (strExemplary)        | A String variable is created, which is     |
/// |          | initialized with the sub String of 'strStd' of      | initialized with the sub String of 'strStd'|
/// |          | 'testStrLen'.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CtorInputSelfTypeWithSize_CompareStdStr) {
    const ara::core::String strAra(testStr);
    const std::string strStd(testStr);

    const ara::core::String strDest(strAra, testStrLen);
    const std::string strExemplary(strStd, testStrLen);

    IsStringEqual(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a ``core::String`` & ``std::string`` created using the same test character input and size values are equal.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(CharT const*, size_type, Allocator const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CtorInputTestCharWithSize_CompareStdStr)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara::core::String variable (strDest)      | A String variable is created, which is     |
/// |          | initialized with the sub String of 'testStr' of     | initialized with the sub String of testStr.|
/// |          | length 'testStrLen'.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std::string variable (strExemplary)        | The String variable is created, which is   |
/// |          | initialized with the sub String of 'testStr' of     | initialized with the sub String of testStr.|
/// |          | 'testStrLen'.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CtorInputTestCharWithSize_CompareStdStr) {
    const ara::core::String strDest(testStr, testStrLen);
    const std::string strExemplary(testStr, testStrLen);

    IsStringEqual(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a ``core::String`` constructed by passing iterators to the beginning and end of a test ``std::string`` is equal to it.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::basic_string::basic_string(InputIt first, InputIt last, Allocator const& a = Allocator())
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CtorInputIterators_CompareStdStr)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary)         | A String variable is created, which is     |
/// |          | initialized with the sub String of 'testStr' of     | initialized with the sub String of testStr.|
/// |          | length 'testStrLen'.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest)      | The String variable is created, which is   |
/// |          | initialized with the sub String of 'strExemplary'   | initialized with the sub String of         |
/// |          | using String.begin() & String.end().                | strExemplary.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The string variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CtorInputIterators_CompareStdStr) {
    const std::string strExemplary(testStr, testStrLen);
    const ara::core::String strDest(strExemplary.begin(), strExemplary.end());

    IsStringEqual(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a ``core::String`` & ``std::string`` created using the same ``std::initializer_list`` are equal.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(std::initializer_list<CharT>, Allocator const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CtorInputCharInitializerList_CompareStdStr)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an initializer list for char type (ilist)    | An initializer list is created, which is   |
/// |          | initialized with a single character (testChar).     | initialized with a single character.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std::string variable (strExemplary)        | A String variable is created, which is     |
/// |          | initialized with the above created initializer list.| initialized with the initializer list.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara::core::String variable (strDest)      | The String variable is created, which is   |
/// |          | initialized with the initializer list (ilist).      | initialized with the initializer list.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CtorInputCharInitializerList_CompareStdStr) {
    const std::initializer_list<char> ilist{testChar};
    const std::string strExemplary(ilist);
    const ara::core::String strDest(ilist);

    IsStringEqual(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the creation of a default-initialized empty String instance is successful.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::basic_string`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_DefaultCtorEmptyInitialized_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and a regression test for AZB #19514.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Default construct an ara core String object (str).  | The ara core String variable is created.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if the object is created and String(str) is   | An ara core String is created and it is    |
/// |          | empty.                                              | Empty.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_DefaultCtorEmptyInitialized_Success) {
    ara::core::String str{};

    EXPECT_TRUE(str.empty());
    EXPECT_EQ(str.size(), 0);
    EXPECT_STREQ(str.c_str(), "");
    EXPECT_STREQ(str.data(), "");
}

class Example final {
   public:
    explicit Example() noexcept = default;

    Example(Example&&) noexcept = default;
    Example(const Example&) = delete;

    Example& operator=(Example&&) = delete;
    Example& operator=(const Example&) = delete;

    ~Example() = default;

   private:
    ara::core::String str_{};
};

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Default String constructor is non-throwing.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::basic_string`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_DefaultCtorIsNoExcept_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222471` and a regression test for AZB #66789.
///
/// ========= =============================================================== =========================================
/// Test Step Description                                                      Expected Result
/// ========= =============================================================== =========================================
///     1     Check if the ara::core::String and std::string default          The default constructors are noexcept.
///           constructors are non-throwing using a type-trait check.
///
///     2     Create an ``Example`` class object which default constructs a   The Example object is created with no
///           String as its data-member and has a noexcept default ctor.      compilation errors.
/// ========= =============================================================== =========================================
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_DefaultCtorIsNoExcept_Success) {
    EXPECT_TRUE(std::is_nothrow_default_constructible<ara::core::String>::value);
    EXPECT_TRUE(std::is_nothrow_default_constructible<std::string>::value);
    Example ex{};
    static_cast<void>(ex);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``BasicString`` type-alias exists within the ``ara::core`` namespace for both standard & implementation-defined allocators.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(Allocator const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_RequirementAllocatorInstanceTypeCheck_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_03000` and :need:`SWS_CORE_03001`.
///
/// ========= ============================================ ========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ========================================
///     1     Instantiate 2 instances of the BasicString   Both BasicString instances are created
///           type using both the std::allocator & custom  successfully, proving that the type is
///           std::scoped_allocator_adaptor allocators.    offered from the ara::core namespace.
///     2     Instantiate 2 instances of type              Both instances are successfully created
///           ara::core::String and                        and are of the same type.
///           type ara::core::BasicString.
/// ========= ============================================ ========================================
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_RequirementAllocatorInstanceTypeCheck_Success) {
    ara::core::BasicString<std::allocator<char>> test1;
    ara::core::BasicString<std::scoped_allocator_adaptor<std::allocator<char>, std::allocator<int>>> test2;

    EXPECT_TRUE((std::is_same<decltype(test1), ara::core::BasicString<std::allocator<char>>>::value));
    EXPECT_TRUE(
        (std::is_same<
            decltype(test2),
            ara::core::BasicString<std::scoped_allocator_adaptor<std::allocator<char>, std::allocator<int>>>>::value));

    EXPECT_TRUE((std::is_same<ara::core::String, ara::core::BasicString<std::allocator<char>>>::value));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the creation of a ``core::String`` object with a custom Allocator.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(Allocator const&)`
///
/// :cpp:func:`ara::core::internal::basic_string::size`
///
/// *Test Method:*
///-
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ConstructorWithCustomAllocatorCreateEmptyString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Custom Allocator(alloc).                   | A Custom Allocator(alloc) has been created.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String(empty). Initialize this   | An ara core String is created & memory has |
/// |          | String to allocate memory using the above allocator | been allocated with the custom allocator.  |
/// |          | (alloc).                                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the size of the String is 0.               | The size of the String is 0 which confirms |
/// |          |                                                     | that the memory has been allocated.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ConstructorWithCustomAllocatorCreateEmptyString_Success) {
    CustomAllocator const alloc;
    ara::core::String const empty(alloc);
    EXPECT_EQ(0, empty.size());
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the copy constructor initializes a ``std::string`` with custom allocator successfully.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(basic_string const&, Allocator const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CustomAllocatorString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an std String(strIn1). Initialize this String| A std String(strIn1) is created.           |
/// |          | with another String(testStr).                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an std String(strExe). Initialize this String| A std String(strExe) is created. Custom    |
/// |          | with the first String(strIn1), use custom allocator | (alloc) allocator is used for memory alloc |
/// |          | instead of default allocator for memory allocation. | & dealloc.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String(strIn2). Initialize this  | A core String is created.                  |
/// |          | String with another String(testStr).                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an ara core String(strExe). Initialize this  | A std String(strExe) is created. Custom    |
/// |          | String with the first String(strIn2), use custom    | (alloc) allocator is used for memory alloc |
/// |          | allocator instead of default allocator for memory   | & dealloc.                                 |
/// |          | allocation.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the strings(strIn1 & strIn2) are equal| Both the String values are equal.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CustomAllocatorString_Success) {
    const CustomAllocator alloc;

    const std::string strIn1(testStr);
    const std::string strExe(strIn1, alloc);

    const ara::core::String strIn2(testStr);
    const ara::core::String strDest(strIn2, alloc);

    IsStringEqual(strDest, strExe);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the move constructor initializes a ``core::String`` & ``std::string`` with a custom allocator successfully.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(basic_string&&, Allocator const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CustomAllocatorMoveString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an CustomAllocator(alloc).                   | A CustomAllocator is created.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an std String(strExe). Initialize this String| A std String(strExe) is created. Custom    |
/// |          | with std::String(testStr), use custom allocator     | (alloc) allocator is used for memory alloc |
/// |          | instead of default allocator for memory allocation. | & dealloc.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String(strDest). Initialize this | A core String is created.                  |
/// |          | String with another String(testStr).                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an ara core String(strDest). Initialize this | A std String(strDest) is created. Custom   |
/// |          | String std::String(testStr), use custom allocator   | (alloc) allocator is used for memory alloc |
/// |          | instead of default allocator for memory allocation. | & dealloc.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the String(strExe & strDest) are equal| Both the String values are equal.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CustomAllocatorMoveString_Success) {
    const CustomAllocator alloc;

    const std::string strExe(std::string(testStr), alloc);
    const ara::core::String strDest(ara::core::String(testStr), alloc);

    IsStringEqual(strDest, strExe);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the initialization of a ``core::String`` variable with a ``core::StringView``.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(basic_string_view\<CharT, Traits>, Allocator const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ConstructorStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03302`, :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core StringView variable(strView).    | A core StringView variable (strView) is    |
/// |          | Initialize this String with String(testStr),        | created & initialized.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String(strDest). Initialize this | A core String(strDest) is created &        |
/// |          | String with the first StringView variable(strView). | initialized with StringView(strView).      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the String(strExe) is copied correctly.    | ara core String is copied correctly.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ConstructorStringView_Success) {
    const ara::core::StringView strView(testStr);
    const ara::core::String strDest(strView);
    EXPECT_NO_THROW();
    IsStringCopiedOK(strDest);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the initialization of a ``core::String`` variable with a ``char`` array, a start position and a length.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::basic_string::basic_string(T const& t, size_type pos, size_type n, Allocator const& a = Allocator())
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ConstructorCharArrayParameterized_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03303` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String(strDest). Initialize this | A core String(strDest) is created &        |
/// |          | String with the substring of another String(testStr)| initialized with a substring of 'testStr'. |
/// |          | starting from 0 till the 'testStrLen'.              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if the String(strDest) is copied correctly.   | ara core String is copied correctly.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ConstructorCharArrayParameterized_Success) {
    const ara::core::String strDest(testStr, 0, testStrLen);
    EXPECT_NO_THROW();
    IsStringCopiedOK(strDest);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the initialization of a ``core::String`` with another string, a start position and a length.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(basic_string const&, size_type, size_type, Allocator const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CtorCharArraySizeCheckParametrized_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use nested for loop to iterate over all the possible| All the possible values of testStr has been|
/// |          | values of 'testStr', check if each value has been   | iterated and checked. The values has been  |
/// |          | copied correctly and is equal to the strDest.       | copied correctly & is equal to strDest.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if it is not throwing any exception.          | It does not throw any exception.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CtorCharArraySizeCheckParametrized_Success) {
    TestStringCopiedOnceLoopValid(funConstructorPositional);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the copy constructor taking pos and size as arguments
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(basic_string const&, size_type, size_type, Allocator const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CtorCharArrayParametrizedOutsideBound_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std String 'exemplary' and assign the sub  | A String variable is created and assigned  |
/// |          | String of testStrStr.                               | with substring of testStrStr.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another std String 'fromAra' and assign the  | A String variable is created and assigned  |
/// |          | substring of 'strDest'.                             | with substring of strDest.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the substrings (exemplary & fromAra)  | Both the substrings are equal.             |
/// |          | are equal or not.                                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CtorCharArrayParametrizedOutsideBound_Success) {
    TestStringOutsideBoundsPos(funConstructorPositional);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the copy constructor taking pos and size when passing a size larger than the string length.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(basic_string const&, size_type, size_type, Allocator const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CtorCharArrayParametrizedOutsideBoundSize_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Boundary value & Interface-based test, for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create two size type variables(pos & size) & assign | pos & size is created & initialized.       |
/// |          | pos = 0 & size = pos + length of String.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the substrings of strDest & testStrStr| Both the substrings are equal.             |
/// |          | are equal or not.                                   |                                            |
/// |          | Check if the String is copied correctly.            | String is copied correctly.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CtorCharArrayParametrizedOutsideBoundSize_Success) {
    TestStringOutsideBoundsSize(funConstructorPositional);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the Constructor called by ``core::String`` is initialized with a ``char`` array.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(CharT const*, Allocator const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ConstructFromTypeConvertibleToStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character Array(text). Initialize it with  | A character Array(text) is created & is    |
/// |          | String "my array".                                  | initialized it with String "my array".     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable(s). Initialize it| A String object(s) is created & initialized|
/// |          | with the character Array(text).                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the ara core String (s) is equal to the    | Both the String and character Array are    |
/// |          | ("my array").                                       | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ConstructFromTypeConvertibleToStringView_Success) {
    char const text[] = "my array";

    ara::core::String const s(text);

    ASSERT_THAT(s, Eq("my array"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify constructing a ``core::String`` from a ``char`` taking a position and a length argument.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::basic_string::basic_string(T const& t, size_type pos, size_type n, Allocator const& a = Allocator())
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ConstructFromTypeConvertibleToStringViewPart_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character Array(text). Initialize it with  | A character Array(text) is created & is    |
/// |          | String "my array".                                  | initialized it with String "my array".     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable(s). Initialize it| A String object(s) is created & initialized|
/// |          | with the character Array(text) from index 3 to index| with "array".                              |
/// |          | 5 i.e. "array".                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the ara core String (s) is equal to the    | Both the String and character Array("array"|
/// |          | ("array").                                          | ) are equal.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ConstructFromTypeConvertibleToStringViewPart_Success) {
    char const text[] = "my array";

    ara::core::String const s(text, 3, 5);

    ASSERT_THAT(s, Eq("array"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify constructing a ``core::String`` from a ``std::string``.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(internal_type const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ConstructFromStdString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String(std). Initialize it with String | A String(std) is created & is initialized  |
/// |          |  "my String".                                       | with String "my String".                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable(s). Initialize it| A String object(s) is created & initialized|
/// |          | with the String(std).                               | with "my String".                          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the ara core String (s) is equal to the    | Both the Strings are equal.                |
/// |          | ("my String").                                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ConstructFromStdString_Success) {
    std::string const std = "my string";

    ara::core::String const s(std);

    ASSERT_THAT(s, Eq("my string"));
}

}  // namespace core_string_ut
