#include "../api_tests.hpp"

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0001
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertNotEqual.001 |
| :---------- | :----------------- |
| Author      | J. Ning            |
| Last Change | 03.08.2018         |
| Review      | RBR, 28.08.18      |

 * Tests the function "ASSERT_NE(val1, val2)", \n
 * which compares two values and returns true for value1 !== value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on inequality, fail on
equality of parameters.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for equal value. Use next test case to check this was
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed fo the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertNotEqual, 001F) {
  TP_counter = 0;
  ASSERT_NE(0, 1); // Test result PASSED
  TP_counter++;
  ASSERT_NE(-1, 1); // Test result PASSED
  TP_counter++;
  ASSERT_NE((int)API_TFct_CC(33), (int)API_TFct_CC(43)); // Test result PASSED
  TP_counter++;
  ASSERT_NE(DefVal, DefVal + 1); // Test result PASSED
  TP_counter++;
  ASSERT_NE(3, 3); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0001
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertNotEqual.003 |
| :---------- | :----------------- |
| Author      | Ho Tuan Linh       |
| Last Change | 13.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Tests the function "ASSERT_NE(val1, val2)", \n
 * which compares two values and returns true for value1 !== value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on inequality, fail on
equality of parameters.
 * - <b>Test-Steps:</b>
 * 	- Test function for float values.
 * 	- Test function for empty values.
 * 	- Test function for pointer.
 * 	- Test function for char values.
 * - <b>Expected Result:</b>
 * 	- PASSED.
 *  - Passed for the all test case. Failed test case is caught by
EXPECT_FATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertNotEqual, 003P) {
  ASSERT_NE(1.001, 1.002);  // Test result PASSED
  ASSERT_NE(-1.001, 1.001); // Test result PASSED
  ASSERT_NE("A", "B");      // Test result PASSED
  ASSERT_NE("", "Hi");      // Test result PASSED
  ASSERT_NE(nullptr, "");   // Test result PASSED
  ASSERT_NE(nullptr, "Hi"); // Test result PASSED
  EXPECT_FATAL_FAILURE(
      ASSERT_NE('a', 'a'),
      "Expected: ('a') != ('a'), "
      "actual: 'a' (97, 0x61) vs 'a' (97, 0x61)"); // Test result PASSED
}
/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0001
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertNotEqual.002 |
| :---------- | :----------------- |
| Author      | J. Ning            |
| Last Change | 03.08.2018         |
| Review      | RBR, 28.08.18      |

 * Tests the function "ASSERT_NE(val1, val2)", \n
 * which compares two values and returns true for value1 !== value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertNotEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_NE from
AssertNotEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case AssertNotEqual.001 was
aborted on FAIL).
 *  - Test Case AssertNotEqual.002 returns PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertNotEqual, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0003
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectNotEqual.001 |
| :---------- | :----------------- |
| Author      | J. Ning            |
| Last Change | 03.08.2018         |
| Review      | RBR, 28.08.18      |

 * Tests the function "EXPECT_NE(val1, val2)", \n
 * which compares two values and returns true for value1 !== value2, and issue a
warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on inequality of
parameters, Fail on equality of parameters and proceed the test case with a
warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for equal value. Use next test case to check this was
not aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectNotEqual, 001F) {
  TP_counter = 0;
  EXPECT_NE(0, 1); // Test result PASSED
  TP_counter++;
  EXPECT_NE(-1, 1); // Test result PASSED
  TP_counter++;
  EXPECT_NE((int)API_TFct_CC(45), (int)API_TFct_CC(55)); // Test result PASSED
  TP_counter++;
  EXPECT_NE(DefVal, DefVal - 1); // Test result PASSED
  TP_counter++;
  EXPECT_NE(
      5, 5); // Test result FAILED, test case proceeds, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0003
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectNotEqual.002 |
| :---------- | :----------------- |
| Author      | J. Ning            |
| Last Change | 03.08.2018         |
| Review      | RBR, 28.08.18      |

 * Tests the function "EXPECT_NE(val1, val2)", \n
 * which compares two values and returns true for value1 !== value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectNotEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_NE from
ExpectNotEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case ExpectNotEqual.001 was not
aborted on FAIL and only a warning was issued).
 *  - Test Case ExpectNotEqual.002 returns PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectNotEqual, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
  // Test result PASSED
}
