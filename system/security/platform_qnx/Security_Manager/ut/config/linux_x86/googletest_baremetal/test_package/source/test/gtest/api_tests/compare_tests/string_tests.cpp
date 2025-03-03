#include "../api_tests.hpp"

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0022
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertStringEqual.001 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 09.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "ASSERT_STREQ(char* str1, char* str2)", \n
 * which compares two of strings, and returns true for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equal, fail and
abort on unequal of the strings.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard string contents, e.g.
blank, umlauts, capital or small letters, defined variables, and sub-functions).
 * 	- Test function for unequal strings. Use next test case to check this
was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 3 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertStringEqual, 001F) {
  TP_counter = 0;
  char String_Equal_a[] = {"hallo"};
  char String_Equal_b[] = {"hallo"};
  ASSERT_STREQ("ab", "ab"); // Test result PASSED
  TP_counter++;
  ASSERT_STREQ(String_Equal_a, String_Equal_b); // Test result PASSED
  TP_counter++;
  ASSERT_STREQ(test_string(), test_string()); // Test result PASSED
  TP_counter++;
  ASSERT_STREQ("Max_Mustermann",
               "Max_Mustermann."); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0022
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertStringEqual.002 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 09.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "ASSERT_STREQ(char* str1, char* str2)", \n
 * which compares two of strings, and returns true for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertStringEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_STREQ from
AssertStringEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 3 (NOT 4, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertStringEqual, 002P) {
  EXPECT_EQ(TP_counter, 3); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author nud4hc
 * \Status done
 * \Req __________pass
 * \Req SysRS_0022
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | StringAssertionTest.AssertStrEq |
| :---------- | :------------------------------ |
| Author      | Nguyen Hoang Duy                |
| Last Change | 07.07.2021                      |
| Review      | HTR1HC, 10.08.2021              |

 * Tests the function "ASSERT_STREQ(char* str1, char* str2)", \n
 * which compares two of strings, and returns true for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equal, fail and
abort on unequal of the strings.
 * - <b>Test-Steps:</b>
 * 	- Test function for same values but different case.
 * 	- Test function for non-null values.
 * 	- Test function for equal strings.
 * 	- Test function for unequal strings.
 * 	- Test function for nullptr and normal string values.
 * - <b>Expected Result:</b>
 *  - Passed for call ASSERT_STREQ directly.
 *  - Failed for call ASSERT_STREQ inside the EXPECT_FATAL_FAILURE
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringAssertionTest, AssertStrEqP) {
  EXPECT_FATAL_FAILURE(ASSERT_STREQ("abc", "aBc"), "\"abc\"\n  \"aBc\"");

  // Tests ASSERT_STREQ with non-NULL arguments.
  const char *const p1 = "good";
  ASSERT_STREQ(p1, p1);

  // Let p2 have the same content as p1, but be at a different address.
  const char p2[] = "good";
  ASSERT_STREQ(p1, p2);

  EXPECT_FATAL_FAILURE(ASSERT_STREQ("bad", "good"), "\"bad\"\n  \"good\"");

  // Tests ASSERT_STREQ with NULL arguments.
  ASSERT_STREQ(static_cast<const char *>(nullptr), nullptr);
  EXPECT_FATAL_FAILURE(ASSERT_STREQ(nullptr, "non-null"), "non-null");

  // Tests ASSERT_STREQ with NULL arguments.
  EXPECT_FATAL_FAILURE(ASSERT_STREQ("non-null", nullptr), "non-null");
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0023
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectStringEqual.001 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 10.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "EXPECT_STREQ(char* str1, char* str2)", \n
 * which compares two of strings, and returns true for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equal, fail on
unequal of the strings and proceed with only a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard string contents, e.g.
blank, umlauts, capital or small letters, defined variables, and sub-functions).
 * 	- Test function for unequal strings. Use next test case to check this
was not aborted and only a warning is issued.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectStringEqual, 001F) {
  TP_counter = 0;
  char String_Equal_a[] = {"hallo"};
  char String_Equal_b[] = {"hallo"};
  EXPECT_STREQ("ab", "ab"); // Test result PASSED
  TP_counter++;
  EXPECT_STREQ(String_Equal_a, String_Equal_b); // Test result PASSED
  TP_counter++;
  EXPECT_STREQ(test_string(), test_string()); // Test result PASSED
  TP_counter++;
  EXPECT_STREQ("DefVal", "Defval"); // Test result PASSED
  TP_counter++;
  EXPECT_STREQ("Max_Mustermann",
               "Max_Mustermann."); // Test result FAILED, test case proceeds and
                                   // only a warning is issued.
  TP_counter++;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0023
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | ExpectStringEqual.003 |
| :---------- | :-------------------- |
| Author      | Ho Tuan Linh          |
| Last Change | 10.08.2018            |
| Review      | HTR1HC, 10.08.2021    |

 * Tests the function "EXPECT_STREQ(char* str1, char* str2)", \n
 * which compares two of strings, and returns true for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equal, fail on
unequal of the strings and proceed with only a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values: null string, empty string, non-null
vs null, strings containing wide characters, the streaming variation.
 * - <b>Expected Result:</b>
 * 	- PASSED.
 *  - Passed for the first 2 test case. Failed test case is caught by
EXPECT_NONFATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectStringEqual, 003P) {
  // NULL strings.
  EXPECT_STREQ(static_cast<const wchar_t *>(nullptr), nullptr);
  // Empty strings.
  EXPECT_STREQ(L"", L"");
  // Non-null vs NULL.
  EXPECT_NONFATAL_FAILURE(EXPECT_STREQ(L"non-null", nullptr), "non-null");
  // Unequal strings.
  EXPECT_NONFATAL_FAILURE(EXPECT_STREQ(L"abc", L"Abc"), "Abc");
  // Strings containing wide characters.
  EXPECT_NONFATAL_FAILURE(EXPECT_STREQ(L"abc\x8119", L"abc\x8120"), "abc");
  // The streaming variation.
  EXPECT_NONFATAL_FAILURE(
      { // NOLINT
        EXPECT_STREQ(L"abc\x8119", L"abc\x8121") << "Expected failure";
      },
      "Expected failure");
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0023
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectStringEqual.002 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 10.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "EXPECT_STREQ(char* str1, char* str2)", \n
 * which compares two of strings, and returns true for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectStringEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_STREQ from
ExpectStringEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case ExpectStringEqual.001 was
not aborted on FAIL and only a warning was issued).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectStringEqual, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0024
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertStringNotEqual.001 |
| :---------- | :----------------------- |
| Author      | J. Ning                  |
| Last Change | 10.08.2018               |
| Review      | RBR, 28.08.18            |

 * Tests the function "ASSERT_STRINE(char* str1, char* str2)", \n
 * which compares two of strings and returns true for string1 !== string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on inequality, fail on
equality of strings.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard string contents, e.g.
blank, umlauts, capital or small letters, defined variables, and sub-functions).
 * 	- Test function for equal strings. Use next test case to check this was
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed fo the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertStringNotEqual, 001F) {
  TP_counter = 0;
  char String_NotEqual_a[] = {"hallo!"};
  char String_NotEqual_b[] = {"hallo"};
  ASSERT_STRNE(" ab", "ab"); // Test result PASSED
  TP_counter++;
  ASSERT_STRNE("value_A", "value_a"); // Test result PASSED
  TP_counter++;
  ASSERT_STRNE(String_NotEqual_a, String_NotEqual_b); // Test result PASSED
  TP_counter++;
  ASSERT_STRNE("DefVal#+()Âµ", " DefVal#+)(Âµ"); // Test result PASSED
  TP_counter++;
  ASSERT_STRNE(test_string(),
               test_string()); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0024
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertStringNotEqual.002 |
| :---------- | :----------------------- |
| Author      | J. Ning                  |
| Last Change | 10.08.2018               |
| Review      | RBR, 28.08.18            |

 * Tests the function "ASSERT_STRNE(char* str1, char* str2)", \n
 * which compares two strings and returns true for string1 !== string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertStringNotEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after FAIL of ASSERT_STRNE from
AssertStringNotEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case AssertStringNotEqual.001
was aborted on FAIL).
 *  - Test Case AssertStringNotEqual.002 returns PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertStringNotEqual, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0024
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | StringAssertionTest.AssertStrNe |
| :---------- | :------------------------------ |
| Author      | Nguyen Hoang Duy                |
| Last Change | 08.07.2021                      |
| Review      | HTR1HC, 10.08.2021              |

 * Tests the function "ASSERT_STRNE(char* str1, char* str2)", \n
 * which compares two of strings and returns true for string1 !== string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on inequality, fail on
equality of strings.
 * - <b>Test-Steps:</b>
 * 	- Test function for null-pointer and normal string values.
 * 	- Test function for null-pointer and empty string values.
 * 	- Test function for normal string and empty string values.
 * 	- Test function for string values which differ in string case.
 * - <b>Expected Result:</b>
 *  - Passed for the call ASSERT_STRNE directly.
 *  - Failed for the call ASSERT_STRNE inside EXPECT_FATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringAssertionTest, AssertStrNeP) {
  ASSERT_STRNE("Hi", nullptr); // Test result PASSED
  ASSERT_STRNE(nullptr, "Hi"); // Test result PASSED
  ASSERT_STRNE("", nullptr);   // Test result PASSED
  ASSERT_STRNE(nullptr, "");   // Test result PASSED
  ASSERT_STRNE("Hi", "");      // Test result PASSED
  ASSERT_STRNE("", "Hi");      // Test result PASSED
  EXPECT_FATAL_FAILURE(ASSERT_STRNE("Hi", "Hi"), "\"Hi\" vs \"Hi\"");
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0025
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectStringNotEqual.001 |
| :---------- | :----------------------- |
| Author      | J. Ning                  |
| Last Change | 10.08.2018               |
| Review      | RBR, 28.08.18            |

 * Tests the function "EXPECT_STRNE(char* str1, char* str2)", \n
 * which compares two strings and returns true for string1 !== string2, and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on inequality of
strings, fail on equality of strings and proceed the Test Case with a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard string contents, e.g.
blank, umlauts, capital or small letters, defined variables, and sub-functions).
 * 	- Test function for equal strings. Use next test case to check this was
not aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectStringNotEqual, 001F) {
  TP_counter = 0;
  char String_NotEqual_a[] = {"hallo!"};
  char String_NotEqual_b[] = {"hallo"};
  EXPECT_STRNE(" ab", "ab"); // Test result PASSED
  TP_counter++;
  EXPECT_STRNE("value_A", "value_a"); // Test result PASSED
  TP_counter++;
  EXPECT_STRNE(String_NotEqual_a, String_NotEqual_b); // Test result PASSED
  TP_counter++;
  EXPECT_STRNE("DefVal#+()Âµ", "DefVal#+)(Âµ"); // Test result PASSED
  TP_counter++;
  EXPECT_STRNE(test_string(),
               test_string()); // Test result FAILED, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0025
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 * \hideinitializer

| Testobject  | ExpectStringNotEqual.003 |
| :---------- | :----------------------- |
| Author      | Ho Tuan Linh             |
| Last Change | 12.07.2021               |
| Review      | HTR1HC, 10.08.2021       |

 * Tests the function "EXPECT_STRNE(char* str1, char* str2)", \n
 * which compares two strings and returns true for string1 !== string2, and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on inequality of
strings, fail on equality of strings and proceed the Test Case with a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values: null string, empty string, non-null
vs null, strings containing wide characters, the streaming variation.
 * - <b>Expected Result:</b>
 * 	- PASSED.
 *  - Passed for the first 2 test case. Failed test case is caught by
EXPECT_NONFATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectStringNotEqual, 003P) {
  // Non-null vs NULL.
  EXPECT_STRNE(L"non-null", nullptr); // Test result PASSED
                                      // The streaming variation.
  EXPECT_STRNE(L"abc\x8119", L"abc\x8120")
      << "This shouldn't happen"; // Test result PASSED
  // NULL strings.
  EXPECT_NONFATAL_FAILURE(
      { // NOLINT
        EXPECT_STRNE(static_cast<const wchar_t *>(nullptr), nullptr);
      },
      ""); // Test result PASSED
  // Empty strings.
  EXPECT_NONFATAL_FAILURE(EXPECT_STRNE(L"", L""),
                          "L\"\""); // Test result PASSED
  // Equal strings.
  EXPECT_NONFATAL_FAILURE(EXPECT_STRNE(L"Hi", L"Hi"),
                          "L\"Hi\""); // Test result PASSED
  // Strings containing wide characters.
  EXPECT_NONFATAL_FAILURE(EXPECT_STRNE(L"abc\x8119", L"abc\x8119"),
                          "abc"); // Test result PASSED
}
/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0025
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectStringNotEqual.002 |
| :---------- | :----------------------- |
| Author      | J. Ning                  |
| Last Change | 10.08.2018               |
| Review      | RBR, 28.08.18            |

 * Tests the function "EXPECT_STRNE(char* str1, char* str2)", \n
 * which compares two strings and returns true for string1 !== string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectStringNotEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_STRNE from
ExpectStringNotEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case ExpectStringNotEqual.001
was not aborted on FAIL and only a warning was issued).
 *  - Test Case ExpectStringNotEqual.002 returns PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectStringNotEqual, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0026
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertWideStringEqual.001 |
| :---------- | :------------------------ |
| Author      | J. Ning                   |
| Last Change | 14.08.2018                |
| Review      | RBR, 28.08.18             |

 * Tests the function "ASSERT_STREQ(wchar_t* str1, wchar_t* str2)", \n
 * which compares two of strings, and returns true for wchar_t string1 ==
wchar_t string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equal, fail and
abort on unequal of the strings.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard string contents, e.g.
blank, umlauts, capital or small letters, defined variables, and sub-functions).
 * 	- Test function for unequal strings. Use next test case to check this
was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertWideStringEqual, 001F) {
  TP_counter = 0;
  char String_Equal_a[] = {"hallo"};
  char String_Equal_b[] = {"hallo"};
  ASSERT_STREQ("ab", "ab"); // Test result PASSED
  TP_counter++;
  ASSERT_STREQ(String_Equal_a, String_Equal_b); // Test result PASSED
  TP_counter++;
  ASSERT_STREQ(test_string(), test_string()); // Test result PASSED
  TP_counter++;
  ASSERT_STREQ("MÃ¼ller", "MÃ¼ller"); // Test result PASSED
  TP_counter++;
  ASSERT_STREQ("Max_Mustermann",
               " Max_Mustermann"); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0026
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertWideStringEqual.002 |
| :---------- | :------------------------ |
| Author      | J. Ning                   |
| Last Change | 14.08.2018                |
| Review      | RBR, 28.08.18             |

 * Tests the function "ASSERT_STREQ(wchar_t* str1, wchar_t* str2)", \n
 * which compares two of strings, and returns true for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertWideStringEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_STREQ from
AssertWideStringEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertWideStringEqual, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0027
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectWideStringEqual.001 |
| :---------- | :------------------------ |
| Author      | J. Ning                   |
| Last Change | 14.08.2018                |
| Review      | RBR, 28.08.18             |

 * Tests the function "EXPECT_STREQ(wchar_t* str1, wchar_t* str2)", \n
 * which compares two of strings, and returns true for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equal, fail on
unequal of the strings and proceed with only a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard string contents, e.g.
blank, umlauts, capital or small letters, defined variables, and sub-functions).
 * 	- Test function for unequal strings. Use next test case to check this
was not aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectWideStringEqual, 001F) {
  TP_counter = 0;
  char String_Equal_a[] = {"hallo"};
  char String_Equal_b[] = {"hallo"};
  EXPECT_STREQ("ab", "ab"); // Test result PASSED
  TP_counter++;
  EXPECT_STREQ(String_Equal_a, String_Equal_b); // Test result PASSED
  TP_counter++;
  EXPECT_STREQ(test_string(), test_string()); // Test result PASSED
  TP_counter++;
  EXPECT_STREQ("MÃ¼ller", "MÃ¼ller"); // Test result PASSED
  TP_counter++;
  EXPECT_STREQ("Equal", "equal"); // Test result FAILED, only a warning is
                                  // issued
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0027
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectWideStringEqual.002 |
| :---------- | :------------------------ |
| Author      | J. Ning                   |
| Last Change | 14.08.2018                |
| Review      | RBR, 28.08.18             |

 * Tests the function "EXPECT_STREQ(wchar_t* str1, wchar_t* str2)", \n
 * which compares two of strings, and returns true for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectWideStringEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_STREQ from
ExpectWideStringEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case ExpectWideStringEqual.001
was not aborted on FAIL and only a warning was issued).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectWideStringEqual, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
                            // Test result PASSED
}


/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0034
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertEqualMytext.001 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 27.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "ASSERT_EQ(val1, val2)<<myText", \n
 * which compares two values and returns true for value1 == value2. If not, it
aborts the test case and gives a text(myText) as output.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equality, fail and
abort on inequality of parameters and give a text.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for unequal value. Use next test case to check this was
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertEqualMytext, 001F) {
  TP_counter = 0;
  char myText[] = {
      "Text logged when ASSERT_EQ() fails."}; // Defines the Text when the test
                                              // case fails.
  ASSERT_EQ(1, 1) << myText;                  // Test result PASSED
  TP_counter++;
  ASSERT_EQ(3, 5) << myText; // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0034
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertEqualMytext.002 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 27.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "ASSERT_EQ(val1, val2)<<myText", \n
 * which compares two values and returns true for value1 == value2. If not, it
aborts the test case and gives a text(myText) as output.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertEqualMytext.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increesed after fail of ASSERT_EQ()<<myText
from AssertEqualMytext.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertEqualMytext, 002P) {
  char myText[] = {"Text for ASSERT_EQ test case 002 fails."};
  EXPECT_EQ(TP_counter, 1) << myText; // Test result PASSED
                                      // Check belongs to prev. test case.
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0035
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectEqualMytext.001 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 27.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "EXPECT_EQ(val1, val2)<<myText", \n
 * which compares two values, returns true for value1 == value2, and issue a
text(myText) if not, the test case is not aborted.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equality of
parameters, fail on inequality of parameters and proceed the test case with a
text(myText).
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for unequal value. Use next test case to check this was
not aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectEqualMytext, 001F) {
  TP_counter = 0;
  char myText[] = {"Text logged when EXPECT_EQ() fails."};
  EXPECT_EQ(1, 1) << myText; // Test result PASSED
  TP_counter++;
  EXPECT_EQ(3, 5) << myText; // Test result FAILED
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0035
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectEqualMytext.002 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 27.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "EXPECT_EQ(val1, val2)<<myText", \n
 * which compares two values and returns true for value1 == value2. If not, it
only issues a text(myText).
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectEqualMytext.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort test
case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_EQ()<<myText from
ExpectEqualMytext.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because test case ExpectEqualMytext.001 was
not aborted on fail and only a text(myText) was issued).
 *  - Test case T_ASSERT_EQUAL_MYTEXT.002 returns PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectEqualMytext, 002P) {
  char myText[] = {"Text logged when EXPECT_EQ() test case 002 fails."};
  EXPECT_EQ(TP_counter, 2) << myText; // Test result PASSED
                                      // Check belongs to prev. test case.
}


/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0074
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertStringcaseEqual.001 |
| :---------- | :------------------------ |
| Author      | J. Ning                   |
| Last Change | 17.08.2018                |
| Review      | RBR, 28.08.18             |

 * Tests the function "ASSERT_STRCASEEQ(char* str1, char* str2)", \n
 * which compares two of strings, and ignore the case for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass and ignore the case on
equal, fail and abort on unequal of the strings.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard string contents, defined
values).
 * 	- Test function for unequal strings. Use next test case to check this
was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertStringcaseEqual, 001F) {
  TP_counter = 0;
  char String_Equal_a[] = {"hallo"};
  char String_Equal_b[] = {"hallo"};
  ASSERT_STRCASEEQ("ab", "Ab"); // Test result PASSED
  TP_counter++;
  ASSERT_STRCASEEQ(String_Equal_a, String_Equal_b); // Test result PASSED
  TP_counter++;
  ASSERT_STRCASEEQ(test_string(), test_string()); // Test result PASSED
  TP_counter++;
  ASSERT_STRCASEEQ("DefVal", "defval"); // Test result PASSED
  TP_counter++;
  ASSERT_STRCASEEQ("Max_Mustermann",
                   "Max_Mustermann."); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0074
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertStringcaseEqual.002 |
| :---------- | :------------------------ |
| Author      | J. Ning                   |
| Last Change | 17.08.2018                |
| Review      | RBR, 28.08.18             |

 * Tests the function "ASSERT_STRCASEEQ(char* str1, char* str2)", \n
 * which compares two of strings, and ignore the case for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertStringcaseEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_STRCASEEQ from
AssertStringcaseEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertStringcaseEqual, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0074
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | StringAssertionTest.AssertStrCaseEq |
| :---------- | :---------------------------------- |
| Author      | Nguyen Hoang Duy                    |
| Last Change | 07.07.2021                          |
| Review      | HTR1HC, 10.08.2021                  |

 * Tests the function "ASSERT_STRCASEEQ(char* str1, char* str2)", \n
 * which compares two of strings, and ignore the case for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass and ignore the case on
equal, fail and abort on unequal of the strings.
 * - <b>Test-Steps:</b>
 * 	- Test function for null pointer values.
 * 	- Test function for empty strings.
 * - <b>Expected Result:</b>
 *  - Passed for the all Tests.
 *
 *  \latexonly \newpage \endlatexonly
 */
/*

*/
TEST(StringAssertionTest, AssertStrCaseEqP) {
  ASSERT_STRCASEEQ(static_cast<const char *>(nullptr),
                   nullptr); // Test result PASSED
  ASSERT_STRCASEEQ("", "");  // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0075
 * \Reviewer RBR
 * \Origin Seneo
 *
 * \hideinitializer

| Testobject  | ExpectStringcaseEqual.001 |
| :---------- | :------------------------ |
| Author      | J. Ning                   |
| Last Change | 17.08.2018                |
| Review      | RBR, 28.08.18             |

 * Tests the function "EXPECT_STRCASEEQ(char* str1, char* str2)", \n
 * which compares two of strings, and ignore the case for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass and ignore the case on
equal, fail on unequal of the strings and proceed with only a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard string contents, defined
values).
 * 	- Test function for unequal strings. Use next test case to check this
was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectStringcaseEqual, 001F) {
  TP_counter = 0;
  char String_Equal_a[] = {"hallo"};
  char String_Equal_b[] = {"hallo"};
  EXPECT_STRCASEEQ("ab", "Ab"); // Test result PASSED
  TP_counter++;
  EXPECT_STRCASEEQ(String_Equal_a, String_Equal_b); // Test result PASSED
  TP_counter++;
  EXPECT_STRCASEEQ(test_string(), test_string()); // Test result PASSED
  TP_counter++;
  EXPECT_STRCASEEQ("DefVal", "defval"); // Test result PASSED
  TP_counter++;
  EXPECT_STRCASEEQ("Max_Mustermann",
                   "Max_Mustermann."); // Test result FAILED, test case proceeds
                                       // and only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0075
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectStringcaseEqual.003 |
| :---------- | :------------------------ |
| Author      | Ho Tuan Linh              |
| Last Change | 08.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "EXPECT_STRCASEEQ(char* str1, char* str2)", \n
 * which compares two of strings, and ignore the case for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass and ignore the case on
equal, fail on unequal of the strings and proceed with only a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for null pointer values.
 * 	- Test function for empty values.
 * 	- Test function for special characters.
 * - <b>Expected Result:</b>
 * 	- PASSED.
 *  - Passed for the first 3 test case. Failed test case is caught by
EXPECT_NONFATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectStringcaseEqual, 003P) {
  EXPECT_STRCASEEQ(static_cast<const char *>(nullptr),
                   nullptr); // Test result PASSED
  EXPECT_STRCASEEQ("", "");
  EXPECT_STRCASEEQ("@@@", "@@@"); // Test result PASSED
  EXPECT_NONFATAL_FAILURE(EXPECT_STRCASEEQ("foo", "bar") << "expected failure",
                          "expected failure"); // Test result PASSED
  EXPECT_NONFATAL_FAILURE(EXPECT_STRCASEEQ("!@#bc", "12*^%")
                              << "expected failure",
                          "expected failure"); // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0075
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectStringcaseEqual.002 |
| :---------- | :------------------------ |
| Author      | J. Ning                   |
| Last Change | 17.08.2018                |
| Review      | RBR, 28.08.18             |

 * Tests the function "EXPECT_STRCASEEQ(char* str1, char* str2)", \n
 * which compares two of strings, and ignore the case for string1 == string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectStringcaseEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_STRCASEEQ from
ExpectStringcaseEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case 001 was not aborted on
fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectStringcaseEqual, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0076
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertStringcaseNotEqual.001 |
| :---------- | :--------------------------- |
| Author      | J. Ning                      |
| Last Change | 17.08.2018                   |
| Review      | RBR, 28.08.18                |

 * Tests the function "ASSERT_STRCASENE(char* str1, char* str2)", \n
 * which compares two of strings and ignore the case for string1 !== string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass and ignore the case on
inequality, fail and abort on equality of strings.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard string contents,defined
values).
 * 	- Test function for equal strings. Use next test case to check this was
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed fo the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertStringcaseNotEqual, 001F) {
  TP_counter = 0;
  ASSERT_STRCASENE("abc", ".Abc"); // Test result PASSED
  TP_counter++;
  ASSERT_STRCASENE("value_a", "value_b"); // Test result PASSED
  TP_counter++;
  ASSERT_STRCASENE("50=25x2", "50=25x3"); // Test result PASSED
  TP_counter++;
  ASSERT_STRCASENE("DefVal0", "defval00"); // Test result PASSED
  TP_counter++;
  ASSERT_STRCASENE("bestpractice",
                   "Bestpractice"); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0076
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertStringcaseNotEqual.002 |
| :---------- | :--------------------------- |
| Author      | J. Ning                      |
| Last Change | 17.08.2018                   |
| Review      | RBR, 28.08.18                |

 * Tests the function "ASSERT_STRCASENE(char* str1, char* str2)", \n
 * which compares two strings and ignore the case for string1 !== string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertStringcaseNotEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after FAIL of ASSERT_STRCASENE from
AssertStringcaseNotEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case
AssertStringcaseNotEqual.001 was aborted on FAIL).
 *  - Test Case AssertStringcaseNotEqual.002 returns PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertStringcaseNotEqual, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author nud4hc
 * \Status done
 * \Req __________pass
 * \Req SysRS_0076
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | StringAssertionTest.AssertStrCaseNe |
| :---------- | :---------------------------------- |
| Author      | Nguyen Hoang Duy                    |
| Last Change | 07.07.2021                          |
| Review      | HTR1HC, 10.08.2021                  |

 * Tests the function "ASSERT_STRCASENE(char* str1, char* str2)", \n
 * which compares two of strings and ignore the case for string1 !== string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass and ignore the case on
inequality, fail and abort on equality of strings.
 * - <b>Test-Steps:</b>
 * 	- Test function for null-pointer and normal string values.
 * 	- Test function for null-pointer and empty string values.
 * 	- Test function for normal string and empty string values.
 * 	- Test function for string values which differ in string case.
 * - <b>Expected Result:</b>
 *  - Passed for the first 6 Tests.
 *  - Failed fo the last one but is expected by EXPECT_FATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringAssertionTest, AssertStrCaseNeP) {
  ASSERT_STRCASENE("Hi", nullptr); // Test result PASSED
  ASSERT_STRCASENE(nullptr, "Hi"); // Test result PASSED
  ASSERT_STRCASENE("", nullptr);   // Test result PASSED
  ASSERT_STRCASENE(nullptr, "");   // Test result PASSED
  ASSERT_STRCASENE("Hi", "");      // Test result PASSED
  ASSERT_STRCASENE("", "Hi");      // Test result PASSED
  EXPECT_FATAL_FAILURE(ASSERT_STRCASENE("Hi", "hi"), "(ignoring case)");
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0077
 * \Reviewer RBR
 * \Origin Seneo
 *
 * \hideinitializer

| Testobject  | ExpectStringcaseNotEqual.001 |
| :---------- | :--------------------------- |
| Author      | J. Ning                      |
| Last Change | 17.08.2018                   |
| Review      | RBR, 28.08.18                |

 * Tests the function "EXPECT_STRCASENE(char* str1, char* str2)", \n
 * which compares two strings and ignore the case for string1 !== string2, and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass and ignore the case on
inequality of strings, fail on equality of strings and proceed the Test Case
with a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard string contents, defined
values).
 * 	- Test function for equal strings. Use next test case to check this was
not aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectStringcaseNotEqual, 001F) {
  TP_counter = 0;
  EXPECT_STRCASENE("abc", ".Abc"); // Test result PASSED
  TP_counter++;
  EXPECT_STRCASENE("value_a", "value_b"); // Test result PASSED
  TP_counter++;
  EXPECT_STRCASENE("50=25x2", "50=25x3"); // Test result PASSED
  TP_counter++;
  EXPECT_STRCASENE("DefVal0", "defval00"); // Test result PASSED
  TP_counter++;
  EXPECT_STRCASENE("bestpractice",
                   "Bestpractice"); // Test result FAILED, test case proceeds,
                                    // only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0077
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectStringcaseNotEqual.003 |
| :---------- | :--------------------------- |
| Author      | Ho Tuan Linh                 |
| Last Change | 08.07.2021                   |
| Review      | HTR1HC, 10.08.2021           |

 * Tests the function "EXPECT_STRCASENE(char* str1, char* str2)", \n
 * which compares two strings and ignore the case for string1 !== string2, and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass and ignore the case on
inequality of strings, fail on equality of strings and proceed the Test Case
with a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for null-pointer.
 * 	- Test function for empty string.
 * - <b>Expected Result:</b>
 * 	-PASSED.
 *  - Passed for the first 6 test case. Failed test case is caught by
EXPECT_NONFATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectStringcaseNotEqual, 003P) {
  EXPECT_STRCASENE("Hi", nullptr); // Test result PASSED
  EXPECT_STRCASENE(nullptr, "Hi"); // Test result PASSED
  EXPECT_STRCASENE("", nullptr);   // Test result PASSED
  EXPECT_STRCASENE(nullptr, "");   // Test result PASSED
  EXPECT_STRCASENE("", "Hi");      // Test result PASSED
  EXPECT_STRCASENE("Hi", "");      // Test result PASSED
  EXPECT_NONFATAL_FAILURE(EXPECT_STRCASENE("a", "A") << "Expected failure.",
                          "Expected failure."); // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0077
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectStringcaseNotEqual.002 |
| :---------- | :--------------------------- |
| Author      | J. Ning                      |
| Last Change | 17.08.2018                   |
| Review      | RBR, 28.08.18                |

 * Tests the function "EXPECT_STRCASENE(char* str1, char* str2)", \n
 * which compares two strings and ignore the case for string1 !== string2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectStringcaseNotEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_STRCASENE from
ExpectStringcaseNotEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case
ExpectStringcaseNotEqual.001 was not aborted on FAIL and only a warning was
issued).
 *  - Test Case ExpectStringcaseNotEqual.002 returns PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectStringcaseNotEqual, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
                            // Test result PASSED
}
