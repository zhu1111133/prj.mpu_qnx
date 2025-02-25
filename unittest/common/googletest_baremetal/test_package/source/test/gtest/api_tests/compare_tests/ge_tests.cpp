#include "../api_tests.hpp"

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0010
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertGreaterEqual.001 |
| :---------- | :--------------------- |
| Author      | J. Ning                |
| Last Change | 08.08.2018             |
| Review      | RBR, 28.08.18          |

 * Tests the function "ASSERT_GE(val1, val2)", \n
 * which compares two values and returns true for value1 >= value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on greater or equal,
fail on less and then abort.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for greater or equal value. Use next test case to check
this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertGreaterEqual, 001F) {
  TP_counter = 0;
  ASSERT_GE(1, 0); // Test result PASSED
  TP_counter++;
  ASSERT_GE(1, -1); // Test result PASSED
  TP_counter++;
  ASSERT_GE((int)API_TFct_CC(43), (int)API_TFct_CC(33)); // Test result PASSED
  TP_counter++;
  ASSERT_GE(DefVal, DefVal); // Test result PASSED
  TP_counter++;
  ASSERT_GE(3, 4); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0010
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertGreaterEqual.003 |
| :---------- | :--------------------- |
| Author      | Ho Tuan Linh           |
| Last Change | 14.07.2021             |
| Review      | HTR1HC, 10.08.2021     |

 * Tests the function "ASSERT_GE(val1, val2)", \n
 * which compares two values and returns true for value1 >= value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on greater or equal,
fail on less and then abort.
 * - <b>Test-Steps:</b>
 * 	- Test function for pointer.
 * 	- Test function for float values.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 test case. Failed test case is caught by
EXPECT_FATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertGreaterEqual, 003P) {
  ASSERT_GE(2.002, 2.002);     // Test result PASSED
  ASSERT_GE(-2.002, -2.002);   // Test result PASSED
  ASSERT_GE(2.002, -2.002);    // Test result PASSED
  ASSERT_GE(nullptr, nullptr); // Test result PASSED
  EXPECT_FATAL_FAILURE(ASSERT_GE(2.001, 3.01),
                       "(2.001) >= (3.01)"); // Test result PASSED
  EXPECT_FATAL_FAILURE(ASSERT_GE(-2.01, -1.01),
                       "(-2.01) >= (-1.01)"); // Test result PASSED
}
/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0010
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertGreaterEqual.002 |
| :---------- | :--------------------- |
| Author      | J. Ning                |
| Last Change | 08.08.2018             |
| Review      | RBR, 28.08.18          |

 * Tests the function "ASSERT_GE(val1, val2)", \n
 * which compares two values and returns true for value1 >= value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertGreaterEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after FAIL of ASSERT_GE from
AssertGreaterEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case AssertGreaterEqual.001 was
aborted on FAIL).
 *  - Test Case AssertGreaterEqual.002 returns PASS.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertGreaterEqual, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0011
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectGreaterEqual.001 |
| :---------- | :--------------------- |
| Author      | J. Ning                |
| Last Change | 08.08.2018             |
| Review      | RBR, 28.08.18          |

 * Tests the function "EXPECT_GE(val1, val2)", \n
 * which compares two values and returns true for value1 >= value2; proceed and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on greater or equal,
fail on less and proceed with a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for greater or equal value. Use next test case to check
this was not aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectGreaterEqual, 001F) {
  TP_counter = 0;
  EXPECT_GE(1, 0); // Test result PASSED
  TP_counter++;
  EXPECT_GE(1, -1); // Test result PASSED
  TP_counter++;
  EXPECT_GE((int)API_TFct_CC(55), (int)API_TFct_CC(45)); // Test result PASSED
  TP_counter++;
  EXPECT_GE(DefVal, DefVal); // Test result PASSED
  TP_counter++;
  EXPECT_GE(
      4, 5); // Test result FAILED, test case proceeds, only a warning is issued
  TP_counter++;
}
/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0011
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectGreaterEqual.002 |
| :---------- | :--------------------- |
| Author      | J. Ning                |
| Last Change | 08.08.2018             |
| Review      | RBR, 28.08.18          |

 * Tests the function "EXPECT_GE(val1, val2)", \n
 * which compares two values and returns true for value1 >= value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectGreaterEqual`.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_GE from
ExpectGreaterEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case ExpectGreaterEqual.001 was
not aborted on FAIL and only a warning was issued).
 *  - Test Case ExpectGreaterEqual.002 returns PASS.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectGreaterEqual, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0011
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectGreaterEqual.003 |
| :---------- | :--------------------- |
| Author      | Nguyen Hoang Duy       |
| Last Change | 13.07.2021             |
| Review      | HTR1HC, 10.08.2021     |

 * Tests the function "EXPECT_GE(val1, val2)", \n
 * which compares two values and returns true for value1 >= value2; proceed and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on greater or equal,
fail on less and proceed with a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for float values.
 * 	- Test function for pointer.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectGreaterEqual, 003P) {
  EXPECT_GE(-0.0, 0.0);
  EXPECT_GE(1.002, 1.001);
  EXPECT_GE(1.001, 1.001);
  EXPECT_GE(nullptr, nullptr);
  EXPECT_NONFATAL_FAILURE(EXPECT_GE(0.9, 1.1), "(0.9) >= (1.1)");
}
