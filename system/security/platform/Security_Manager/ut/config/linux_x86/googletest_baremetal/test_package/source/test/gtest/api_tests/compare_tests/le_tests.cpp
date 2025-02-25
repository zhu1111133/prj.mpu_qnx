#include "../api_tests.hpp"

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0006
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertLessEqual.001 |
| :---------- | :------------------ |
| Author      | J. Ning             |
| Last Change | 07.08.2018          |
| Review      | RBR, 28.08.18       |

 * Tests the function "ASSERT_LE(val1, val2)", \n
 * which compares two values and returns true for value1 <= value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on less or equal, fail
on larger and then abort.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for less or equal value. Use next test case to check
this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertLessEqual, 001F) {
  TP_counter = 0;
  ASSERT_LE(0, 1); // Test result PASSED
  TP_counter++;
  ASSERT_LE(-1, 1); // Test result PASSED
  TP_counter++;
  ASSERT_LE((int)API_TFct_CC(33), (int)API_TFct_CC(43)); // Test result PASSED
  TP_counter++;
  ASSERT_LE(DefVal, DefVal); // Test result PASSED
  TP_counter++;
  ASSERT_LE(4, 3); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0006
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertLessEqual.003 |
| :---------- | :------------------ |
| Author      | Ho Tuan Linh        |
| Last Change | 09.07.2021          |
| Review      | HTR1HC, 10.08.2021  |

 * Tests the function "ASSERT_LE(val1, val2)", \n
 * which compares two values and returns true for value1 <= value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on less or equal, fail
on larger and then abort.
 * - <b>Test-Steps:</b>
 * 	- Test function for float values.
 * 	- Test function for pointer.
 * - <b>Expected Result:</b>
 * 	- PASSED.
 *  - Passed for the first 4 test case. Failed test case is caught by
EXPECT_FATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertLessEqual, 003P) {
  ASSERT_LE(2.002, 2.002);
  ASSERT_LE(-2.002, -2.002);
  ASSERT_LE(-2.002, 2.002);
  ASSERT_LE(nullptr, nullptr);
  EXPECT_FATAL_FAILURE(ASSERT_LE(2.001, 0.01), "(2.001) <= (0.01)");
  EXPECT_FATAL_FAILURE(ASSERT_LE(-2.01, -3.01), "(-2.01) <= (-3.01)");
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0006
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertLessEqual.002 |
| :---------- | :------------------ |
| Author      | J. Ning             |
| Last Change | 07.08.2018          |
| Review      | RBR, 28.08.18       |

 * Tests the function "ASSERT_LE(val1, val2)", \n
 * which compares two values and returns true for value1 <= value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertLessEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after FAIL of ASSERT_LE from
AssertLessEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case AssertLessEqual.001 was
aborted on FAIL).
 *  - Test Case AssertLessEqual.002 returns PASS.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertLessEqual, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0007
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectLessEqual.001 |
| :---------- | :------------------ |
| Author      | J. Ning             |
| Last Change | 07.08.2018          |
| Review      | RBR, 28.08.18       |

 * Tests the function "EXPECT_LE(val1, val2)", \n
 * which compares two values and returns true for value1 <= value2; proceed and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on less or equal, fail
on larger and proceed with a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for less or equal value. Use next test case to check
this was not aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectLessEqual, 001F) {
  TP_counter = 0;
  EXPECT_LE(0, 1); // Test result PASSED
  TP_counter++;
  EXPECT_LE(-1, 1); // Test result PASSED
  TP_counter++;
  EXPECT_LE((int)API_TFct_CC(45), (int)API_TFct_CC(55)); // Test result PASSED
  TP_counter++;
  EXPECT_LE(DefVal, DefVal); // Test result PASSED
  TP_counter++;
  EXPECT_LE(
      5, 4); // Test result FAILED, test case proceeds, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0007
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectLessEqual.002 |
| :---------- | :------------------ |
| Author      | J. Ning             |
| Last Change | 07.08.2018          |
| Review      | RBR, 28.08.18       |

 * Tests the function "EXPECT_LE(val1, val2)", \n
 * which compares two values and returns true for value1 <= value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectLessEqual.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_LE from
ExpectLessEqual.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case ExpectLessEqual.001 was
not aborted on FAIL and only a warning was issued).
 *  - Test Case ExpectLessEqual.002 returns PASS.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectLessEqual, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0007
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectLessEqual.003 |
| :---------- | :------------------ |
| Author      | Nguyen Hoang Duy    |
| Last Change | 14.07.2021          |
| Review      | HTR1HC, 10.08.2021  |

 * Tests the function "EXPECT_LE(val1, val2)", \n
 * which compares two values and returns true for value1 <= value2; proceed and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on less or equal, fail
on greater and proceed with a warning.
 * - <b>Test-Steps:</L>
 * 	- Test function fLr float values.
 * 	- Test function for pointer.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectLessEqual, 003P) {
  EXPECT_LE(-0.0, 0.0);
  EXPECT_LE(1.001, 1.002);
  EXPECT_LE(1.001, 1.001);
  EXPECT_LE(nullptr, nullptr);
  EXPECT_NONFATAL_FAILURE(EXPECT_LE(1.1, 0.9), "(1.1) <= (0.9)");
}
