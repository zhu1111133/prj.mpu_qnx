#include "../api_tests.hpp"

/** @brief
 *
 * \Author MRU
 * \Status done
 * \Req __________fail
 * \Req SysRS_0039 \Req SysRS_0050 \Req SysRS_0038 \Req SysRS_0102
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertEqual.001 |
| :---------- | :-------------- |
| Author      | M. Ruebesam     |
| Last Change | 24.07.2018      |
| Review      | RBR, 28.08.18   |

 * Tests the function "ASSERT_EQ(val1, val2)", \n
 * which compares two values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equality, fail and
abort on inequality of parameters.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for unequal value. Use next test case to check this was
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one as 3 != 5.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertEqual, 001F) {
  TP_counter = 0;
  ASSERT_EQ(1, 1); // Test result PASSED
  TP_counter++;
  ASSERT_EQ(-1, -1); // Test result PASSED
  TP_counter++;
  ASSERT_EQ((int)API_TFct_CC(33), (int)API_TFct_CC(33)); // Test result PASSED
  TP_counter++;
  ASSERT_EQ(DefVal, DefVal); // Test result PASSED
  TP_counter++;
  ASSERT_EQ(3, 5); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0039 \Req SysRS_0050 \Req SysRS_0038 \Req SysRS_0102
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | AssertEqual.003    |
| :---------- | :----------------- |
| Author      | Ho Tuan Linh       |
| Last Change | 16.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Tests the function "ASSERT_EQ(val1, val2)", \n
 * which compares two values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equality, fail and
abort on inequality of parameters.
 * - <b>Test-Steps:</b>
 * 	- Test function for float values.
 * 	- Test function for double values.
 * 	- Test function for char values.
 *  - Test function for string values: test case is caught by
EXPECT_FATAL_FAILURE.
 * 	- Test function for boolean values.
 * 	- Test function for infinity values.
 * 	- Test function for pointer values.
 * - <b>Expected Result:</b>
 * 	- PASSED.
 *  - Passed for the all test case.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertEqual, 003P) {
  ASSERT_EQ(0, static_cast<void *>(nullptr));    // NOLINT
  ASSERT_EQ(NULL, static_cast<void *>(nullptr)); // NOLINT
  ASSERT_EQ(nullptr, static_cast<void *>(nullptr));

  const int *const p = nullptr;
  ASSERT_EQ(0, p);    // NOLINT
  ASSERT_EQ(NULL, p); // NOLINT
  ASSERT_EQ(nullptr, p);

  static int n = 0;
  EXPECT_FATAL_FAILURE(ASSERT_EQ(nullptr, &n), "  &n\n    Which is:");

  EXPECT_FATAL_FAILURE(ASSERT_EQ(0, 5.6), "  0\n  5.6");
  ASSERT_EQ(1.00001, 1.00001);
  ASSERT_EQ(-1.00001, -1.00001);
  ASSERT_EQ(1.00001, 1.00001000);
  double inf = std::numeric_limits<double>::infinity();
  ASSERT_DOUBLE_EQ(inf, inf);
  ASSERT_DOUBLE_EQ(-inf, -inf);

  ASSERT_EQ('A', 'A');
  ASSERT_EQ(nullptr, nullptr);
  EXPECT_FATAL_FAILURE(ASSERT_EQ("Hi", "hi"), "hi");

  ASSERT_EQ(1 < 2, true);
  ASSERT_EQ(1 < 0, false);
  bool false_value = false;
  ASSERT_EQ(true && false_value, false);
  
#if __cplusplus >= 201402L
  // Binary Literals is supported from C++14
  // http://www.open-std.org/jtc1/sc22/wg21/docs/papers/2012/n3472.pdf
  ASSERT_EQ(0b101011, 0b000101011);
  ASSERT_EQ(0B101011, 0B000101011);
  ASSERT_EQ(0b101011, 43);
  ASSERT_EQ(0b101011, 0x2B);
  EXPECT_FATAL_FAILURE(ASSERT_EQ(0b101011, 0b101010), "0b101010");
  EXPECT_FATAL_FAILURE(ASSERT_EQ(0b101011, 0x2A), "0b101011");
  EXPECT_FATAL_FAILURE(ASSERT_EQ(0b101011, 42), "42");
#endif
  // Note:
  // No test compare string and string, if use on two string, it tests if they
  // are in the same memory location, not if they have the same value. So should
  // use `ASSERT_STREQ` to compare strings(e.g: `const char*` by value.)
}

/** @brief
 *
 * \Author MRU
 * \Status done
 * \Req __________pass
 * \Req SysRS_0039
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertEqual.002 |
| :---------- | :-------------- |
| Author      | M. Ruebesam     |
| Last Change | 30.07.2018      |
| Review      | RBR, 28.08.18   |

 * Tests the function "ASSERT_EQ(val1, val2)", \n
 * which compares two values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increesed after fail of ASSERT_EQ from
AssertEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertEqual, 002P) {
  EXPECT_EQ(TP_counter, 4); // Test result PASSED
                            // Check belongs to prev. test case.
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0002
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectEqual.001 |
| :---------- | :-------------- |
| Author      | J. Ning         |
| Last Change | 03.08.2018      |
| Review      | RBR, 28.08.18   |

 * Tests the function "EXPECT_EQ(val1, val2)", \n
 * which compares two values, returns true for value1 == value2, and issue a
warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equality of
parameters, fail on inequality of parameters and proceed the test case with a
warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for unequal value. Use next test case to check this was
not aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectEqual, 001F) {
  TP_counter = 0;
  EXPECT_EQ(1, 1); // Test result PASSED
  TP_counter++;
  EXPECT_EQ(-1, -1); // Test result PASSED
  TP_counter++;
  EXPECT_EQ((int)API_TFct_CC(55), (int)API_TFct_CC(55)); // Test result PASSED
  TP_counter++;
  EXPECT_EQ(DefVal, DefVal); // Test result PASSED
  TP_counter++;
  EXPECT_EQ(
      3, 5); // Test result FAILED, test case proceeds, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0002
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectEqual.002 |
| :---------- | :-------------- |
| Author      | J. Ning         |
| Last Change | 03.08.2018      |
| Review      | RBR, 28.08.18   |

 * Tests the function "EXPECT_EQ(val1, val2)", \n
 * which compares two values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort test
case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_EQ from
ExpectEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because test case ExpectEqual.001 was not
aborted on fail and only a warning was issued).
 *  - Test case ExpectEqual.002 returns PASS.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectEqual, 002P) {
  EXPECT_EQ(TP_counter, 5); // Test result PASSED
                            // Check belongs to prev. test case.
#if __cplusplus >= 201402L
  // Binary Literals is supported from C++14
  // http://www.open-std.org/jtc1/sc22/wg21/docs/papers/2012/n3472.pdf
  EXPECT_EQ(0b101011, 0b101011);
  EXPECT_EQ(0B101011, 0B101011);
  EXPECT_EQ(0b101011, 0b000101011);
  EXPECT_EQ(0b101011, 43);
  EXPECT_EQ(0b101011, 0x2B);
  EXPECT_NONFATAL_FAILURE(EXPECT_EQ(0b101011, 0b101010), "0b101010");
  EXPECT_NONFATAL_FAILURE(EXPECT_EQ(0b101011, 0x2A), "0b101011");
  EXPECT_NONFATAL_FAILURE(EXPECT_EQ(0b101011, 42), "42");
#endif
}


/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0016
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertFloatEqual.001 |
| :---------- | :------------------- |
| Author      | J. Ning              |
| Last Change | 08.08.2018           |
| Review      | RBR, 28.08.18        |

 * Tests the function "ASSERT_FLOAT_EQUAL(val1, val2)", \n
 * which compares two float values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equality, fail and
abort on inequality of parameters.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (3.4E +/- 38 and 7 digits, defined
values).
 * 	- Test function for unequal value. Use next test case to check this was
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertFloatEqual, 001F) {
  TP_counter = 0;
  ASSERT_FLOAT_EQ(0.0000001f, 0.0000001f); // Test result PASSED
  TP_counter++;
  ASSERT_FLOAT_EQ(-1.00002f, -1.00002f); // Test result PASSED
  TP_counter++;
  ASSERT_FLOAT_EQ(API_TFct_CC_Float(3.14159f),
                  API_TFct_CC_Float(3.14159f)); // Test result PASSED
  TP_counter++;
  ASSERT_FLOAT_EQ(DefVal, DefVal); // Test result PASSED
  TP_counter++;
  ASSERT_FLOAT_EQ(30.00004f, 30.00005f); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0016
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertFloatEqual.003 |
| :---------- | :------------------- |
| Author      | Ho Tuan Linh         |
| Last Change | 15.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "ASSERT_FLOAT_EQUAL(val1, val2)", \n
 * which compares two float values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Steps:</b>
 * 	- Test function for infinity value.
 * 	- Test function for float values (ex: 1.001 and 1.001000).
 * - <b>Expected Result:</b>
 *  - PASSED.
 *  - Passed for 4 test case. Failed test case is caught by
EXPECT_FATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertFloatEqual, 003P) {
  float inf = std::numeric_limits<float>::infinity();
  ASSERT_FLOAT_EQ(inf, inf);
  ASSERT_FLOAT_EQ(-inf, -inf);
  ASSERT_FLOAT_EQ(0.000001f, 0.000001000f);
  ASSERT_FLOAT_EQ(-0.000001f, -0.000001000f);
  EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(-0.000001f, 0.000001f), "0.000001");
}
/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0016
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertFloatEqual.002 |
| :---------- | :------------------- |
| Author      | J. Ning              |
| Last Change | 08.08.2018           |
| Review      | RBR, 28.08.18        |

 * Tests the function "ASSERT_FLOAT_EQUAL(val1, val2)", \n
 * which compares two float values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertFloatEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_EQ from
AssertFloatEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertFloatEqual, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0017
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectFloatEqual.001 |
| :---------- | :------------------- |
| Author      | J. Ning              |
| Last Change | 08.08.2018           |
| Review      | RBR, 28.08.18        |

 * Tests the function "EXPECT_FLOAT_EQ(val1, val2)", \n
 * which compares two float values and returns true for value1 == value2, and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equality of
parameters, fail on inequality of parameters and proceed the Test Case with a
warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (3.4E +/- 38 (7 digits), defined
values).
 * 	- Test function for unequal value. Use next test case to check this was
abort).
 * 	- Test function for unequal value. Use next test case to check this was
not aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectFloatEqual, 001F) {
  TP_counter = 0;
  EXPECT_FLOAT_EQ(0.0000001f, 0.0000001f); // Test result PASSED
  TP_counter++;
  EXPECT_FLOAT_EQ(-1.00002f, -1.00002f); // Test result PASSED
  TP_counter++;
  EXPECT_FLOAT_EQ(API_TFct_CC_Float(3.14159f),
                  API_TFct_CC_Float(3.14159f)); // Test result PASSED
  TP_counter++;
  EXPECT_FLOAT_EQ(DefVal, DefVal); // Test result PASSED
  TP_counter++;
  EXPECT_FLOAT_EQ(30.00004f,
                  30.00005f); // Test result FAILED, test case proceed
                              // and only a warning is issued.
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0017
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectFloatEqual.002 |
| :---------- | :------------------- |
| Author      | J. Ning              |
| Last Change | 08.08.2018           |
| Review      | RBR, 28.08.18        |

 * Tests the function "EXPECT_FLOAT_EQ(val1, val2)", \n
 * which compares two float values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectFloatEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_FLOAT_EQ from
ExpectFloatEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case ExpectFloatEqual.001 was
not aborted on FAIL and only a warning was issued).
 *  - Test Case ExpectFloatEqual.002 returns PASS.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectFloatEqual, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
  // Test result PASSED
}

/*
 */
/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0017
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | ExpectFloatEqual.003 |
| :---------- | :------------------- |
| Author      | Nguyen Hoang Duy     |
| Last Change | 08.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "EXPECT_FLOAT_EQ(val1, val2)", \n
 * which compares two float values and returns true for value1 == value2, and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equality of
parameters, fail on inequality of parameters and proceed the Test Case with a
warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for  0.0 and -0.0.
 * 	- Test function for infinity value.
 * - <b>Expected Result:</b>
 *  - Passed for the all tests.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectFloatEqual, 003P) {
  EXPECT_FLOAT_EQ(0.0, -0.0); // Test result PASSED

  typedef typename testing::internal::FloatingPoint<float> Floating;
  float infinity = Floating::Infinity();
  EXPECT_NONFATAL_FAILURE(EXPECT_FLOAT_EQ(infinity, -infinity), "-infinity");
  EXPECT_NONFATAL_FAILURE(EXPECT_FLOAT_EQ(-infinity, infinity), "infinity");
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0018
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertDoubleEqual.001 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 08.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "ASSERT_DOUBLE_EQUAL(val1, val2)", \n
 * which compares two double values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equality, fail and
abort on inequality of parameters.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1.7E +/- 308 (15 digits), defined
values).
 * 	- Test function for unequal value. Use next test case to check this was
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertDoubleEqual, 001F) {
  TP_counter = 0;
  ASSERT_DOUBLE_EQ(0.000000000000001, 0.000000000000001); // Test result PASSED
  TP_counter++;
  ASSERT_DOUBLE_EQ(-1.00000000000002, -1.00000000000002); // Test result PASSED
  TP_counter++;
  ASSERT_DOUBLE_EQ(API_TFct_CC_Double(3.14159265358979),
                   API_TFct_CC_Double(3.14159265358979)); // Test result PASSED
  TP_counter++;
  ASSERT_DOUBLE_EQ(DefVal, DefVal); // Test result PASSED
  TP_counter++;
  ASSERT_DOUBLE_EQ(30.0000000000004,
                   30.0000000000005); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0018
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertDoubleEqual.003 |
| :---------- | :-------------------- |
| Author      | Ho Tuan Linh          |
| Last Change | 14.07.2021            |
| Review      | HTR1HC, 10.08.2021    |

 * Tests the function "ASSERT_DOUBLE_EQUAL(val1, val2)", \n
 * which compares two double values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equality, fail and
abort on inequality of parameters.
 * - <b>Test-Steps:</b>
 * 	- Test function for infinity value.
 * 	- Test function for double values (ex: 1.001 and 1.001000).
 * - <b>Expected Result:</b>
 *  - PASSED.
 *  - Passed for 4 test case. Failed test case is caught by
EXPECT_FATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertDoubleEqual, 003P) {
  double inf = std::numeric_limits<double>::infinity();
  ASSERT_DOUBLE_EQ(inf, inf);
  ASSERT_DOUBLE_EQ(-inf, -inf);
  ASSERT_DOUBLE_EQ(0.000000000001, 0.000000000001000);
  ASSERT_DOUBLE_EQ(-0.000000000001, -0.000000000001000);
  EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(-0.000000000001, 0.000000000001),
                       "0.000000000001");
}
/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0018
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertDoubleEqual.002 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 08.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "ASSERT_DOUBLE_EQUAL(val1, val2)", \n
 * which compares two float values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertDoubleEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_EQ from
AssertDoubleEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertDoubleEqual, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0019
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectDoubleEqual.001 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 08.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "EXPECT_DOUBLE_EQ(val1, val2)", \n
 * which compares two double values and returns true for value1 == value2, and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on equality of
parameters, fail on inequality of parameters and proceed the Test Case with a
warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1.7E +/- 308 (15 digits), defined
values).
 * 	- Test function for unequal value. Use next test case to check this was
not aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectDoubleEqual, 001F) {
  TP_counter = 0;
  EXPECT_DOUBLE_EQ(0.000000000000001, 0.000000000000001); // Test result PASSED
  TP_counter++;
  EXPECT_DOUBLE_EQ(-1.00000000000002, -1.00000000000002); // Test result PASSED
  TP_counter++;
  EXPECT_DOUBLE_EQ(API_TFct_CC_Double(3.14159265358979),
                   API_TFct_CC_Double(3.14159265358979)); // Test result PASSED
  TP_counter++;
  EXPECT_DOUBLE_EQ(DefVal, DefVal); // Test result PASSED
  TP_counter++;
  EXPECT_DOUBLE_EQ(30.0000000000004,
                   30.0000000000005); // Test result FAILED, test case proceeds
                                      // and only a warning is issued.
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0019
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectDoubleEqual.002 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 08.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "EXPECT_DOUBLE_EQ(val1, val2)", \n
 * which compares two double values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectDoubleEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_DOUBLE_EQ from
ExpectDoubleEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case ExpectDoubleEqual.001 was
not aborted on FAIL and only a warning was issued).
 *  - Test Case ExpectDoubleEqual.002 returns PASS.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectDoubleEqual, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0017
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectFloatEqual.InRangeP |
| ----------- | ------------------------- |
| Author      | Ho Tuan Linh              |
| Last Change | 15.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "EXPECT_FLOAT_EQUAL(val1, val2)", \n
 * which compares two float values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Steps:</b>
 *  - Test function for max range.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectFloatEqual, InRangeP) {
  float testValues[] = {-std::numeric_limits<float>::infinity(),
                        std::numeric_limits<float>::lowest(),
                        std::numeric_limits<float>::lowest() + 1.0f,
                        -std::numeric_limits<float>::min(),
                        -1.0f,
                        -std::numeric_limits<float>::epsilon(),
                        0.0f,
                        std::numeric_limits<float>::epsilon(),
                        1.0f,
                        std::numeric_limits<float>::min(),
                        std::numeric_limits<float>::max() - 1.0f,
                        std::numeric_limits<float>::max(),
                        std::numeric_limits<float>::infinity()};

  for (float value : testValues) {
    EXPECT_FLOAT_EQ(value, value);
  }

  // Zero case
  EXPECT_FLOAT_EQ(0.0, -0.0);
  EXPECT_FLOAT_EQ(-0.0, 0.0);
}

/** @brief
 *
 * \Author UYU1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0017
 * \Reviewer
 * \Origin Bosch
 *
 * \hideinitializer
| Testobject  | ExpectFloatEqual.Nan |
| ----------- | -------------------- |
| Author      | Nguyen Oanh Tuan     |
| Last Change | 26.07.2021           |
| Review      |                      |
 * Tests the function "EXPECT_FLOAT_EQUAL(val1, val2)", \n
 * which compares value with NaN shall return false.
 *
 * - <b>Assumptions:</b>
 *  - None.
 * - <b>Test-Preconditions:</b>
 *  - None.
 * - <b>Test-Steps:</b>
 *  - Test function for NaN and Non-NaN
 *  - Test function for NaN and NaN
 * - <b>Expected Result:</b>
 *  - PASS - None fatal failure
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectFloatEqual, NanP) {
  static float nanValue = std::numeric_limits<float>::quiet_NaN();
  static float value = 0.0f;
  float testValues[] = {-std::numeric_limits<float>::infinity(),
                        std::numeric_limits<float>::lowest(),
                        std::numeric_limits<float>::lowest() + 1.0f,
                        -std::numeric_limits<float>::min(),
                        -1.0f,
                        -std::numeric_limits<float>::epsilon(),
                        0.0f,
                        std::numeric_limits<float>::epsilon(),
                        1.0f,
                        std::numeric_limits<float>::min(),
                        std::numeric_limits<float>::max() - 1.0f,
                        std::numeric_limits<float>::max(),
                        std::numeric_limits<float>::infinity()};

  for (float item : testValues) {
    value = item;
    EXPECT_NONFATAL_FAILURE(EXPECT_FLOAT_EQ(value, nanValue), "nanValue");
  }
  EXPECT_NONFATAL_FAILURE(EXPECT_FLOAT_EQ(nanValue, nanValue), "nanValue");
}

/** @brief
 *
 * \Author UYU1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0017
 * \Reviewer
 * \Origin Bosch
 *
 * \hideinitializer
| Testobject  | ExpectFloatEqual.UnderULPs |
| ----------- | -------------------------- |
| Author      | Nguyen Oanh Tuan           |
| Last Change | 26.07.2021                 |
| Review      |                            |

 * Tests the function "EXPECT_FLOAT_EQUAL(val1, val2)", \n
 * which compares two float values and returns true in case the different
 * between 2 values less than 4 ULPs.
 *
 * - <b>Assumptions:</b>
 *  - None.
 * - <b>Test-Preconditions:</b>
 *  - None.
 * - <b>Test-Steps:</b>
 *  - Test function for normal cases
 *  - Test function for Zero
 *  - Test function for Infinity
 *  - Test function for Max/Min
 * - <b>Expected Result:</b>
 *  - PASS.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectFloatEqual, UnderULPsP) {
  const int maxULPs = 4;
  float testValues[] = {
      std::numeric_limits<float>::epsilon(), 1.0f,
      std::numeric_limits<float>::min(),
      Float_t(Float_t(std::numeric_limits<float>::max()).i - maxULPs)
          .f}; // Prevent overflow

  // For normal case
  for (float value : testValues) {
    // Value and value upper
    EXPECT_FLOAT_EQ(value, closeTo(Float_t(value), false));

    // Value and value lower
    EXPECT_FLOAT_EQ(value, closeTo(Float_t(value)));

    // Value and value upper
    EXPECT_FLOAT_EQ(-value, closeTo(Float_t(-value), false));

    // Value and value lower
    EXPECT_FLOAT_EQ(-value, closeTo(Float_t(-value)));
  }

  // Zero
  float closeToZero = Float_t(Float_t(0.0f).i + (int)(maxULPs / 2)).f;
  EXPECT_FLOAT_EQ(0.0f, closeTo(Float_t(0.0f)));
  EXPECT_FLOAT_EQ(-0.0f, -closeTo(Float_t(0.0f)));
  EXPECT_FLOAT_EQ(0.0f, -closeTo(Float_t(0.0f)));
  EXPECT_FLOAT_EQ(-0.0f, closeTo(Float_t(0.0f)));
  EXPECT_FLOAT_EQ(closeToZero, -closeToZero);

  // Infinity
  float inf = std::numeric_limits<float>::infinity();
  EXPECT_FLOAT_EQ(inf, closeTo(Float_t(inf), false));
  EXPECT_FLOAT_EQ(-inf, -closeTo(Float_t(inf), false));

  // Max
  float max = std::numeric_limits<float>::max();
  EXPECT_FLOAT_EQ(max, closeTo(Float_t(max), false));
  EXPECT_FLOAT_EQ(-max, -closeTo(Float_t(max), false));
}

/** @brief
 *
 * \Author UYU1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0017
 * \Reviewer
 * \Origin Bosch
 *
 * \hideinitializer
| Testobject  | ExpectFloatEqual.OverULPs |
| ----------- | ------------------------- |
| Author      | Nguyen Oanh Tuan          |
| Last Change | 26.07.2021                |
| Review      |                           |

 * Tests the function "EXPECT_FLOAT_EQUAL(val1, val2)", \n
 * which compares two float values and returns false in case the different
 * between 2 values over 4 ULPs.
 *
 * - <b>Assumptions:</b>
 *  - None.
 * - <b>Test-Preconditions:</b>
 *  - None.
 * - <b>Test-Steps:</b>
 *  - Test function for normal cases
 *  - Test function for Zero
 *  - Test function for Infinity
 *  - Test function for Max/Min
 * - <b>Expected Result:</b>
 *  - PASS - None fatail failure
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectFloatEqual, OverULPsP) {
  const int maxULPs = 4;
  static float value;
  float testValues[] = {
      std::numeric_limits<float>::epsilon(), 1.0f,
      std::numeric_limits<float>::min(),
      Float_t(Float_t(std::numeric_limits<float>::max()).i - maxULPs).f};

  // For normal case
  for (float item : testValues) {
    value = item;
    // Value and value lower
    EXPECT_NONFATAL_FAILURE(
        EXPECT_FLOAT_EQ(value, furtherTo(Float_t(value), false)),
        "furtherTo(Float_t(value), false)");

    // Value and value upper
    EXPECT_NONFATAL_FAILURE(EXPECT_FLOAT_EQ(value, furtherTo(Float_t(value))),
                            "furtherTo(Float_t(value))");

    // Value and value lower
    EXPECT_NONFATAL_FAILURE(
        EXPECT_FLOAT_EQ(-value, furtherTo(Float_t(-value), false)),
        "furtherTo(Float_t(-value), false)");

    // Value and value upper
    EXPECT_NONFATAL_FAILURE(EXPECT_FLOAT_EQ(-value, furtherTo(Float_t(-value))),
                            "furtherTo(Float_t(-value))");
  }

  // Zero
  static float closeToZero =
      Float_t(Float_t(0.0f).i + (int)(maxULPs / 2) + 1).f;
  EXPECT_NONFATAL_FAILURE(EXPECT_FLOAT_EQ(0.0f, furtherTo(Float_t(0.0f))),
                          "furtherTo(Float_t(0.0f))");
  EXPECT_NONFATAL_FAILURE(EXPECT_FLOAT_EQ(-0.0f, -furtherTo(Float_t(0.0f))),
                          "-furtherTo(Float_t(0.0f))");
  EXPECT_NONFATAL_FAILURE(EXPECT_FLOAT_EQ(0.0f, -furtherTo(Float_t(0.0f))),
                          "-furtherTo(Float_t(0.0f))");
  EXPECT_NONFATAL_FAILURE(EXPECT_FLOAT_EQ(-0.0f, furtherTo(Float_t(0.0f))),
                          "furtherTo(Float_t(0.0f))");
  EXPECT_NONFATAL_FAILURE(EXPECT_FLOAT_EQ(closeToZero, -closeToZero),
                          "-closeToZero");

  // Infinity
  float inf = std::numeric_limits<float>::infinity();
  EXPECT_NONFATAL_FAILURE(EXPECT_FLOAT_EQ(inf, furtherTo(Float_t(inf), false)),
                          "furtherTo(Float_t(inf), false)");
  EXPECT_NONFATAL_FAILURE(
      EXPECT_FLOAT_EQ(-inf, -furtherTo(Float_t(inf), false)),
      "-furtherTo(Float_t(inf), false)");

  // Max
  float max = std::numeric_limits<float>::max();
  EXPECT_NONFATAL_FAILURE(EXPECT_FLOAT_EQ(max, furtherTo(Float_t(max), false)),
                          "furtherTo(Float_t(max), false)");
  EXPECT_NONFATAL_FAILURE(
      EXPECT_FLOAT_EQ(-max, -furtherTo(Float_t(max), false)),
      "-furtherTo(Float_t(max), false)");
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0016
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertFloatEqual.InRangeP |
| ----------- | ------------------------- |
| Author      | Ho Tuan Linh              |
| Last Change | 15.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "ASSERT_FLOAT_EQUAL(val1, val2)", \n
 * which compares two float values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Steps:</b>
 *  - Test function for max range.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertFloatEqual, InRangeP) {
  float testValues[] = {-std::numeric_limits<float>::infinity(),
                        std::numeric_limits<float>::lowest(),
                        std::numeric_limits<float>::lowest() + 1.0f,
                        -std::numeric_limits<float>::min(),
                        -1.0f,
                        -std::numeric_limits<float>::epsilon(),
                        0.0f,
                        std::numeric_limits<float>::epsilon(),
                        1.0f,
                        std::numeric_limits<float>::min(),
                        std::numeric_limits<float>::max() - 1.0f,
                        std::numeric_limits<float>::max(),
                        std::numeric_limits<float>::infinity()};

  for (float value : testValues) {
    ASSERT_FLOAT_EQ(value, value);
  }

  // Zero case
  ASSERT_FLOAT_EQ(0.0, -0.0);
  ASSERT_FLOAT_EQ(-0.0, 0.0);
}

/** @brief
 *
 * \Author UYU1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0016
 * \Reviewer
 * \Origin Bosch
 *
 * \hideinitializer
| Testobject  | AssertFloatEqual.Nan |
| ----------- | -------------------- |
| Author      | Nguyen Oanh Tuan     |
| Last Change | 26.07.2021           |
| Review      |                      |
 * Tests the function "ASSERT_FLOAT_EQUAL(val1, val2)", \n
 * which compares value with NaN shall return false.
 *
 * - <b>Assumptions:</b>
 *  - None.
 * - <b>Test-Preconditions:</b>
 *  - None.
 * - <b>Test-Steps:</b>
 *  - Test function for NaN and Non-NaN
 *  - Test function for NaN and NaN
 * - <b>Expected Result:</b>
 *  - PASS - None fatal failure
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertFloatEqual, NanP) {
  static float nanValue = std::numeric_limits<float>::quiet_NaN();
  static float value = 0.0f;
  float testValues[] = {-std::numeric_limits<float>::infinity(),
                        std::numeric_limits<float>::lowest(),
                        std::numeric_limits<float>::lowest() + 1.0f,
                        -std::numeric_limits<float>::min(),
                        -1.0f,
                        -std::numeric_limits<float>::epsilon(),
                        0.0f,
                        std::numeric_limits<float>::epsilon(),
                        1.0f,
                        std::numeric_limits<float>::min(),
                        std::numeric_limits<float>::max() - 1.0f,
                        std::numeric_limits<float>::max(),
                        std::numeric_limits<float>::infinity()};

  for (float item : testValues) {
    value = item;
    EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(value, nanValue), "nanValue");
  }
  EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(nanValue, nanValue), "nanValue");
}

/** @brief
 *
 * \Author UYU1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0016
 * \Reviewer
 * \Origin Bosch
 *
 * \hideinitializer
| Testobject  | AssertFloatEqual.UnderULPs |
| ----------- | -------------------------- |
| Author      | Nguyen Oanh Tuan           |
| Last Change | 26.07.2021                 |
| Review      |                            |

 * Tests the function "ASSERT_FLOAT_EQUAL(val1, val2)", \n
 * which compares two float values and returns true in case the different
 * between 2 values less than 4 ULPs.
 *
 * - <b>Assumptions:</b>
 *  - None.
 * - <b>Test-Preconditions:</b>
 *  - None.
 * - <b>Test-Steps:</b>
 *  - Test function for normal cases
 *  - Test function for Zero
 *  - Test function for Infinity
 *  - Test function for Max/Min
 * - <b>Expected Result:</b>
 *  - PASS.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertFloatEqual, UnderULPsP) {
  const int maxULPs = 4;
  float testValues[] = {
      std::numeric_limits<float>::epsilon(), 1.0f,
      std::numeric_limits<float>::min(),
      Float_t(Float_t(std::numeric_limits<float>::max()).i - maxULPs)
          .f}; // Prevent overflow

  // For normal case
  for (float value : testValues) {
    // Value and value upper
    ASSERT_FLOAT_EQ(value, closeTo(Float_t(value), false));

    // Value and value lower
    ASSERT_FLOAT_EQ(value, closeTo(Float_t(value)));

    // Value and value upper
    ASSERT_FLOAT_EQ(-value, closeTo(Float_t(-value), false));

    // Value and value lower
    ASSERT_FLOAT_EQ(-value, closeTo(Float_t(-value)));
  }

  // Zero
  float closeToZero = Float_t(Float_t(0.0f).i + (int)(maxULPs / 2)).f;
  ASSERT_FLOAT_EQ(0.0f, closeTo(Float_t(0.0f)));
  ASSERT_FLOAT_EQ(-0.0f, -closeTo(Float_t(0.0f)));
  ASSERT_FLOAT_EQ(0.0f, -closeTo(Float_t(0.0f)));
  ASSERT_FLOAT_EQ(-0.0f, closeTo(Float_t(0.0f)));
  ASSERT_FLOAT_EQ(closeToZero, -closeToZero);

  // Infinity
  float inf = std::numeric_limits<float>::infinity();
  ASSERT_FLOAT_EQ(inf, closeTo(Float_t(inf), false));
  ASSERT_FLOAT_EQ(-inf, -closeTo(Float_t(inf), false));

  // Max
  float max = std::numeric_limits<float>::max();
  ASSERT_FLOAT_EQ(max, closeTo(Float_t(max), false));
  ASSERT_FLOAT_EQ(-max, -closeTo(Float_t(max), false));
}

/** @brief
 *
 * \Author UYU1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0016
 * \Reviewer
 * \Origin Bosch
 *
 * \hideinitializer
| Testobject  | AssertFloatEqual.OverULPs |
| ----------- | ------------------------- |
| Author      | Nguyen Oanh Tuan          |
| Last Change | 26.07.2021                |
| Review      |                           |

 * Tests the function "ASSERT_FLOAT_EQUAL(val1, val2)", \n
 * which compares two float values and returns false in case the different
 * between 2 values over 4 ULPs.
 *
 * - <b>Assumptions:</b>
 *  - None.
 * - <b>Test-Preconditions:</b>
 *  - None.
 * - <b>Test-Steps:</b>
 *  - Test function for normal cases
 *  - Test function for Zero
 *  - Test function for Infinity
 *  - Test function for Max/Min
 * - <b>Expected Result:</b>
 *  - PASS - None fatail failure
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertFloatEqual, OverULPsP) {
  const int maxULPs = 4;
  static float value;
  float testValues[] = {
      std::numeric_limits<float>::epsilon(), 1.0f,
      std::numeric_limits<float>::min(),
      Float_t(Float_t(std::numeric_limits<float>::max()).i - maxULPs).f};

  // For normal case
  for (float item : testValues) {
    value = item;
    // Value and value lower
    EXPECT_FATAL_FAILURE(
        ASSERT_FLOAT_EQ(value, furtherTo(Float_t(value), false)),
        "furtherTo(Float_t(value), false)");

    // Value and value upper
    EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(value, furtherTo(Float_t(value))),
                         "furtherTo(Float_t(value))");

    // Value and value lower
    EXPECT_FATAL_FAILURE(
        ASSERT_FLOAT_EQ(-value, furtherTo(Float_t(-value), false)),
        "furtherTo(Float_t(-value), false)");

    // Value and value upper
    EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(-value, furtherTo(Float_t(-value))),
                         "furtherTo(Float_t(-value))");
  }

  // Zero
  static float closeToZero =
      Float_t(Float_t(0.0f).i + (int)(maxULPs / 2) + 1).f;
  EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(0.0f, furtherTo(Float_t(0.0f))),
                       "furtherTo(Float_t(0.0f))");
  EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(-0.0f, -furtherTo(Float_t(0.0f))),
                       "-furtherTo(Float_t(0.0f))");
  EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(0.0f, -furtherTo(Float_t(0.0f))),
                       "-furtherTo(Float_t(0.0f))");
  EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(-0.0f, furtherTo(Float_t(0.0f))),
                       "furtherTo(Float_t(0.0f))");
  EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(closeToZero, -closeToZero),
                       "-closeToZero");

  // Infinity
  static float inf = std::numeric_limits<float>::infinity();
  EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(inf, furtherTo(Float_t(inf), false)),
                       "furtherTo(Float_t(inf), false)");
  EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(-inf, -furtherTo(Float_t(inf), false)),
                       "-furtherTo(Float_t(inf), false)");

  // Max
  static float max = std::numeric_limits<float>::max();
  EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(max, furtherTo(Float_t(max), false)),
                       "furtherTo(Float_t(max), false)");
  EXPECT_FATAL_FAILURE(ASSERT_FLOAT_EQ(-max, -furtherTo(Float_t(max), false)),
                       "-furtherTo(Float_t(max), false)");
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0019
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectDoubleEqual.InRangeP |
| ----------- | -------------------------- |
| Author      | Ho Tuan Linh               |
| Last Change | 15.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "EXPECT_DOUBLE_EQUAL(val1, val2)", \n
 * which compares two double values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Steps:</b>
 *  - Test function for max range.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectDoubleEqual, InRangeP) {
  double testValues[] = {-std::numeric_limits<double>::infinity(),
                         std::numeric_limits<double>::lowest(),
                         std::numeric_limits<double>::lowest() + 1.0f,
                         -std::numeric_limits<double>::min(),
                         -1.0f,
                         -std::numeric_limits<double>::epsilon(),
                         0.0f,
                         std::numeric_limits<double>::epsilon(),
                         1.0f,
                         std::numeric_limits<double>::min(),
                         std::numeric_limits<double>::max() - 1.0f,
                         std::numeric_limits<double>::max(),
                         std::numeric_limits<double>::infinity()};

  for (double value : testValues) {
    EXPECT_DOUBLE_EQ(value, value);
  }

  // Zero case
  EXPECT_DOUBLE_EQ(0.0, -0.0);
  EXPECT_DOUBLE_EQ(-0.0, 0.0);
}

/** @brief
 *
 * \Author UYU1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0019
 * \Reviewer
 * \Origin Bosch
 *
 * \hideinitializer
| Testobject  | ExpectDoubleEqual.Nan |
| ----------- | --------------------- |
| Author      | Nguyen Oanh Tuan      |
| Last Change | 26.07.2021            |
| Review      |                       |
 * Tests the function "EXPECT_DOUBLE_EQUAL(val1, val2)", \n
 * which compares value with NaN shall return false.
 *
 * - <b>Assumptions:</b>
 *  - None.
 * - <b>Test-Preconditions:</b>
 *  - None.
 * - <b>Test-Steps:</b>
 *  - Test function for NaN and Non-NaN
 *  - Test function for NaN and NaN
 * - <b>Expected Result:</b>
 *  - PASS - None fatal failure
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectDoubleEqual, NanP) {
  static double nanValue = std::numeric_limits<double>::quiet_NaN();
  static double value = 0.0f;
  double testValues[] = {-std::numeric_limits<double>::infinity(),
                         std::numeric_limits<double>::lowest(),
                         std::numeric_limits<double>::lowest() + 1.0f,
                         -std::numeric_limits<double>::min(),
                         -1.0f,
                         -std::numeric_limits<double>::epsilon(),
                         0.0f,
                         std::numeric_limits<double>::epsilon(),
                         1.0f,
                         std::numeric_limits<double>::min(),
                         std::numeric_limits<double>::max() - 1.0f,
                         std::numeric_limits<double>::max(),
                         std::numeric_limits<double>::infinity()};

  for (double item : testValues) {
    value = item;
    EXPECT_NONFATAL_FAILURE(EXPECT_DOUBLE_EQ(value, nanValue), "nanValue");
  }
  EXPECT_NONFATAL_FAILURE(EXPECT_DOUBLE_EQ(nanValue, nanValue), "nanValue");
}

/** @brief
 *
 * \Author UYU1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0019
 * \Reviewer
 * \Origin Bosch
 *
 * \hideinitializer
| Testobject  | ExpectDoubleEqual.UnderULPs |
| ----------- | --------------------------- |
| Author      | Nguyen Oanh Tuan            |
| Last Change | 26.07.2021                  |
| Review      |                             |

 * Tests the function "EXPECT_DOUBLE_EQUAL(val1, val2)", \n
 * which compares two double values and returns true in case the different
 * between 2 values less than 4 ULPs.
 *
 * - <b>Assumptions:</b>
 *  - None.
 * - <b>Test-Preconditions:</b>
 *  - None.
 * - <b>Test-Steps:</b>
 *  - Test function for normal cases
 *  - Test function for Zero
 *  - Test function for Infinity
 *  - Test function for Max/Min
 * - <b>Expected Result:</b>
 *  - PASS.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectDoubleEqual, UnderULPsP) {
  const int maxULPs = 4;
  double testValues[] = {
      std::numeric_limits<double>::epsilon(), 1.0f,
      std::numeric_limits<double>::min(),
      Double_t(Double_t(std::numeric_limits<double>::max()).i - maxULPs)
          .f}; // Prevent overflow

  // For normal case
  for (double value : testValues) {
    // Value and value upper
    EXPECT_DOUBLE_EQ(value, closeTo(Double_t(value), false));

    // Value and value lower
    EXPECT_DOUBLE_EQ(value, closeTo(Double_t(value)));

    // Value and value upper
    EXPECT_DOUBLE_EQ(-value, closeTo(Double_t(-value), false));

    // Value and value lower
    EXPECT_DOUBLE_EQ(-value, closeTo(Double_t(-value)));
  }

  // Zero
  double closeToZero = Double_t(Double_t(0.0f).i + (int)(maxULPs / 2)).f;
  EXPECT_DOUBLE_EQ(0.0f, closeTo(Double_t(0.0f)));
  EXPECT_DOUBLE_EQ(-0.0f, -closeTo(Double_t(0.0f)));
  EXPECT_DOUBLE_EQ(0.0f, -closeTo(Double_t(0.0f)));
  EXPECT_DOUBLE_EQ(-0.0f, closeTo(Double_t(0.0f)));
  EXPECT_DOUBLE_EQ(closeToZero, -closeToZero);

  // Infinity
  double inf = std::numeric_limits<double>::infinity();
  EXPECT_DOUBLE_EQ(inf, closeTo(Double_t(inf), false));
  EXPECT_DOUBLE_EQ(-inf, -closeTo(Double_t(inf), false));

  // Max
  double max = std::numeric_limits<double>::max();
  EXPECT_DOUBLE_EQ(max, closeTo(Double_t(max), false));
  EXPECT_DOUBLE_EQ(-max, -closeTo(Double_t(max), false));
}

/** @brief
 *
 * \Author UYU1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0019
 * \Reviewer
 * \Origin Bosch
 *
 * \hideinitializer
| Testobject  | ExpectDoubleEqual.OverULPs |
| ----------- | -------------------------- |
| Author      | Nguyen Oanh Tuan           |
| Last Change | 26.07.2021                 |
| Review      |                            |

 * Tests the function "EXPECT_DOUBLE_EQUAL(val1, val2)", \n
 * which compares two double values and returns false in case the different
 * between 2 values over 4 ULPs.
 *
 * - <b>Assumptions:</b>
 *  - None.
 * - <b>Test-Preconditions:</b>
 *  - None.
 * - <b>Test-Steps:</b>
 *  - Test function for normal cases
 *  - Test function for Zero
 *  - Test function for Infinity
 *  - Test function for Max/Min
 * - <b>Expected Result:</b>
 *  - PASS - None fatail failure
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectDoubleEqual, OverULPsP) {
  const int maxULPs = 4;
  static double value;
  double testValues[] = {
      std::numeric_limits<double>::epsilon(), 1.0f,
      std::numeric_limits<double>::min(),
      Double_t(Double_t(std::numeric_limits<double>::max()).i - maxULPs).f};

  // For normal case
  for (double item : testValues) {
    value = item;
    // Value and value lower
    EXPECT_NONFATAL_FAILURE(
        EXPECT_DOUBLE_EQ(value, furtherTo(Double_t(value), false)),
        "furtherTo(Double_t(value), false)");

    // Value and value upper
    EXPECT_NONFATAL_FAILURE(EXPECT_DOUBLE_EQ(value, furtherTo(Double_t(value))),
                            "furtherTo(Double_t(value))");

    // Value and value lower
    EXPECT_NONFATAL_FAILURE(
        EXPECT_DOUBLE_EQ(-value, furtherTo(Double_t(-value), false)),
        "furtherTo(Double_t(-value), false)");

    // Value and value upper
    EXPECT_NONFATAL_FAILURE(
        EXPECT_DOUBLE_EQ(-value, furtherTo(Double_t(-value))),
        "furtherTo(Double_t(-value))");
  }

  // Zero
  static double closeToZero =
      Double_t(Double_t(0.0f).i + (int)(maxULPs / 2) + 1).f;
  EXPECT_NONFATAL_FAILURE(EXPECT_DOUBLE_EQ(0.0f, furtherTo(Double_t(0.0f))),
                          "furtherTo(Double_t(0.0f))");
  EXPECT_NONFATAL_FAILURE(EXPECT_DOUBLE_EQ(-0.0f, -furtherTo(Double_t(0.0f))),
                          "-furtherTo(Double_t(0.0f))");
  EXPECT_NONFATAL_FAILURE(EXPECT_DOUBLE_EQ(0.0f, -furtherTo(Double_t(0.0f))),
                          "-furtherTo(Double_t(0.0f))");
  EXPECT_NONFATAL_FAILURE(EXPECT_DOUBLE_EQ(-0.0f, furtherTo(Double_t(0.0f))),
                          "furtherTo(Double_t(0.0f))");
  EXPECT_NONFATAL_FAILURE(EXPECT_DOUBLE_EQ(closeToZero, -closeToZero),
                          "-closeToZero");

  // Infinity
  double inf = std::numeric_limits<double>::infinity();
  EXPECT_NONFATAL_FAILURE(
      EXPECT_DOUBLE_EQ(inf, furtherTo(Double_t(inf), false)),
      "furtherTo(Double_t(inf), false)");
  EXPECT_NONFATAL_FAILURE(
      EXPECT_DOUBLE_EQ(-inf, -furtherTo(Double_t(inf), false)),
      "-furtherTo(Double_t(inf), false)");

  // Max
  double max = std::numeric_limits<double>::max();
  EXPECT_NONFATAL_FAILURE(
      EXPECT_DOUBLE_EQ(max, furtherTo(Double_t(max), false)),
      "furtherTo(Double_t(max), false)");
  EXPECT_NONFATAL_FAILURE(
      EXPECT_DOUBLE_EQ(-max, -furtherTo(Double_t(max), false)),
      "-furtherTo(Double_t(max), false)");
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0018
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertDoubleEqual.InRangeP |
| ----------- | -------------------------- |
| Author      | Ho Tuan Linh               |
| Last Change | 15.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "ASSERT_DOUBLE_EQUAL(val1, val2)", \n
 * which compares two double values and returns true for value1 == value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Steps:</b>
 *  - Test function for max range.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertDoubleEqual, InRangeP) {
  double testValues[] = {-std::numeric_limits<double>::infinity(),
                         std::numeric_limits<double>::lowest(),
                         std::numeric_limits<double>::lowest() + 1.0f,
                         -std::numeric_limits<double>::min(),
                         -1.0f,
                         -std::numeric_limits<double>::epsilon(),
                         0.0f,
                         std::numeric_limits<double>::epsilon(),
                         1.0f,
                         std::numeric_limits<double>::min(),
                         std::numeric_limits<double>::max() - 1.0f,
                         std::numeric_limits<double>::max(),
                         std::numeric_limits<double>::infinity()};

  for (double value : testValues) {
    ASSERT_DOUBLE_EQ(value, value);
  }

  // Zero case
  ASSERT_DOUBLE_EQ(0.0, -0.0);
  ASSERT_DOUBLE_EQ(-0.0, 0.0);
}

/** @brief
 *
 * \Author UYU1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0018
 * \Reviewer
 * \Origin Bosch
 *
 * \hideinitializer
| Testobject  | AssertDoubleEqual.Nan |
| ----------- | --------------------- |
| Author      | Nguyen Oanh Tuan      |
| Last Change | 26.07.2021            |
| Review      |                       |
 * Tests the function "ASSERT_DOUBLE_EQUAL(val1, val2)", \n
 * which compares value with NaN shall return false.
 *
 * - <b>Assumptions:</b>
 *  - None.
 * - <b>Test-Preconditions:</b>
 *  - None.
 * - <b>Test-Steps:</b>
 *  - Test function for NaN and Non-NaN
 *  - Test function for NaN and NaN
 * - <b>Expected Result:</b>
 *  - PASS - None fatal failure
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertDoubleEqual, NanP) {
  static double nanValue = std::numeric_limits<double>::quiet_NaN();
  static double value = 0.0f;
  double testValues[] = {-std::numeric_limits<double>::infinity(),
                         std::numeric_limits<double>::lowest(),
                         std::numeric_limits<double>::lowest() + 1.0f,
                         -std::numeric_limits<double>::min(),
                         -1.0f,
                         -std::numeric_limits<double>::epsilon(),
                         0.0f,
                         std::numeric_limits<double>::epsilon(),
                         1.0f,
                         std::numeric_limits<double>::min(),
                         std::numeric_limits<double>::max() - 1.0f,
                         std::numeric_limits<double>::max(),
                         std::numeric_limits<double>::infinity()};

  for (double item : testValues) {
    value = item;
    EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(value, nanValue), "nanValue");
  }
  EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(nanValue, nanValue), "nanValue");
}

/** @brief
 *
 * \Author UYU1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0018
 * \Reviewer
 * \Origin Bosch
 *
 * \hideinitializer
| Testobject  | AssertDoubleEqual.UnderULPs |
| ----------- | --------------------------- |
| Author      | Nguyen Oanh Tuan            |
| Last Change | 26.07.2021                  |
| Review      |                             |

 * Tests the function "ASSERT_DOUBLE_EQUAL(val1, val2)", \n
 * which compares two double values and returns true in case the different
 * between 2 values less than 4 ULPs.
 *
 * - <b>Assumptions:</b>
 *  - None.
 * - <b>Test-Preconditions:</b>
 *  - None.
 * - <b>Test-Steps:</b>
 *  - Test function for normal cases
 *  - Test function for Zero
 *  - Test function for Infinity
 *  - Test function for Max/Min
 * - <b>Expected Result:</b>
 *  - PASS.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertDoubleEqual, UnderULPsP) {
  const int maxULPs = 4;
  double testValues[] = {
      std::numeric_limits<double>::epsilon(), 1.0f,
      std::numeric_limits<double>::min(),
      Double_t(Double_t(std::numeric_limits<double>::max()).i - maxULPs)
          .f}; // Prevent overflow

  // For normal case
  for (double value : testValues) {
    // Value and value upper
    ASSERT_DOUBLE_EQ(value, closeTo(Double_t(value), false));

    // Value and value lower
    ASSERT_DOUBLE_EQ(value, closeTo(Double_t(value)));

    // Value and value upper
    ASSERT_DOUBLE_EQ(-value, closeTo(Double_t(-value), false));

    // Value and value lower
    ASSERT_DOUBLE_EQ(-value, closeTo(Double_t(-value)));
  }

  // Zero
  double closeToZero = Double_t(Double_t(0.0f).i + (int)(maxULPs / 2)).f;
  ASSERT_DOUBLE_EQ(0.0f, closeTo(Double_t(0.0f)));
  ASSERT_DOUBLE_EQ(-0.0f, -closeTo(Double_t(0.0f)));
  ASSERT_DOUBLE_EQ(0.0f, -closeTo(Double_t(0.0f)));
  ASSERT_DOUBLE_EQ(-0.0f, closeTo(Double_t(0.0f)));
  ASSERT_DOUBLE_EQ(closeToZero, -closeToZero);

  // Infinity
  double inf = std::numeric_limits<double>::infinity();
  ASSERT_DOUBLE_EQ(inf, closeTo(Double_t(inf), false));
  ASSERT_DOUBLE_EQ(-inf, -closeTo(Double_t(inf), false));

  // Max
  double max = std::numeric_limits<double>::max();
  ASSERT_DOUBLE_EQ(max, closeTo(Double_t(max), false));
  ASSERT_DOUBLE_EQ(-max, -closeTo(Double_t(max), false));
}

/** @brief
 *
 * \Author UYU1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0018
 * \Reviewer
 * \Origin Bosch
 *
 * \hideinitializer
| Testobject  | AssertDoubleEqual.OverULPs |
| ----------- | -------------------------- |
| Author      | Nguyen Oanh Tuan           |
| Last Change | 26.07.2021                 |
| Review      |                            |

 * Tests the function "ASSERT_DOUBLE_EQUAL(val1, val2)", \n
 * which compares two double values and returns false in case the different
 * between 2 values over 4 ULPs.
 *
 * - <b>Assumptions:</b>
 *  - None.
 * - <b>Test-Preconditions:</b>
 *  - None.
 * - <b>Test-Steps:</b>
 *  - Test function for normal cases
 *  - Test function for Zero
 *  - Test function for Infinity
 *  - Test function for Max/Min
 * - <b>Expected Result:</b>
 *  - PASS - None fatail failure
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertDoubleEqual, OverULPsP) {
  const int maxULPs = 4;
  static double value;
  double testValues[] = {
      std::numeric_limits<double>::epsilon(), 1.0f,
      std::numeric_limits<double>::min(),
      Double_t(Double_t(std::numeric_limits<double>::max()).i - maxULPs).f};

  // For normal case
  for (double item : testValues) {
    value = item;
    // Value and value lower
    EXPECT_FATAL_FAILURE(
        ASSERT_DOUBLE_EQ(value, furtherTo(Double_t(value), false)),
        "furtherTo(Double_t(value), false)");

    // Value and value upper
    EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(value, furtherTo(Double_t(value))),
                         "furtherTo(Double_t(value))");

    // Value and value lower
    EXPECT_FATAL_FAILURE(
        ASSERT_DOUBLE_EQ(-value, furtherTo(Double_t(-value), false)),
        "furtherTo(Double_t(-value), false)");

    // Value and value upper
    EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(-value, furtherTo(Double_t(-value))),
                         "furtherTo(Double_t(-value))");
  }

  // Zero
  static double closeToZero =
      Double_t(Double_t(0.0f).i + (int)(maxULPs / 2) + 1).f;
  EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(0.0f, furtherTo(Double_t(0.0f))),
                       "furtherTo(Double_t(0.0f))");
  EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(-0.0f, -furtherTo(Double_t(0.0f))),
                       "-furtherTo(Double_t(0.0f))");
  EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(0.0f, -furtherTo(Double_t(0.0f))),
                       "-furtherTo(Double_t(0.0f))");
  EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(-0.0f, furtherTo(Double_t(0.0f))),
                       "furtherTo(Double_t(0.0f))");
  EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(closeToZero, -closeToZero),
                       "-closeToZero");

  // Infinity
  static double inf = std::numeric_limits<double>::infinity();
  EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(inf, furtherTo(Double_t(inf), false)),
                       "furtherTo(Double_t(inf), false)");
  EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(-inf, -furtherTo(Double_t(inf), false)),
                       "-furtherTo(Double_t(inf), false)");

  // Max
  static double max = std::numeric_limits<double>::max();
  EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(max, furtherTo(Double_t(max), false)),
                       "furtherTo(Double_t(max), false)");
  EXPECT_FATAL_FAILURE(ASSERT_DOUBLE_EQ(-max, -furtherTo(Double_t(max), false)),
                       "-furtherTo(Double_t(max), false)");
}
