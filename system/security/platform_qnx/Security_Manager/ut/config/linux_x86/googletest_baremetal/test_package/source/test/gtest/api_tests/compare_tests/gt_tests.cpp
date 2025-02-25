#include "../api_tests.hpp"

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0008
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertGreaterthan.001 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 08.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "ASSERT_GT(val1, val2)", \n
 * which compares two values and returns true for value1 > value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on greater, fail on
less and equal and then abort.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for greater value. Use next test case to check this was
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertGreaterthan, 001F) {
  TP_counter = 0;
  ASSERT_GT(1, 0); // Test result PASSED
  TP_counter++;
  ASSERT_GT(1, -1); // Test result PASSED
  TP_counter++;
  ASSERT_GT((int)API_TFct_CC(43), (int)API_TFct_CC(33)); // Test result PASSED
  TP_counter++;
  ASSERT_GT(DefVal + 1, DefVal); // Test result PASSED
  TP_counter++;
  ASSERT_GT(3, 3); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0008
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertGreaterthan.003 |
| :---------- | :-------------------- |
| Author      | Ho Tuan Linh          |
| Last Change | 14.07.2021            |
| Review      | HTR1HC, 10.08.2021    |

 * Tests the function "ASSERT_GT(val1, val2)", \n
 * which compares two values and returns true for value1 > value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on greater, fail on
less and equal and then abort.
 * - <b>Test-Steps:</b>
 * 	- Test function for float values.
 * 	- Test function for pointer.
 * - <b>Expected Result:</b>
 * 	- PASSED.
 *  - Passed for the first 2 test case. Failed test case is caught by
EXPECT_FATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertGreaterthan, 003P) {
  ASSERT_GT(1.002, 1.001);
  ASSERT_GT(-1.001, -1.002);
  EXPECT_FATAL_FAILURE(ASSERT_GT(2.001, 2.001), "(2.001) > (2.001)");
  EXPECT_FATAL_FAILURE(ASSERT_GT(2.1, 2.3), "(2.1) > (2.3)");
  EXPECT_FATAL_FAILURE(ASSERT_GT(-2.002, 2.002), "(-2.002) > (2.002)");
  EXPECT_FATAL_FAILURE(ASSERT_GT(nullptr, nullptr), "(nullptr) > (nullptr)");
}
/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0008
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertGreaterthan.002 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 08.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "ASSERT_GT(val1, val2)", \n
 * which compares two values and returns true for value1 > value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertGreaterthan.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after FAIL of ASSERT_GT from
AssertGreaterthan.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case AssertGreaterthan.001 was
aborted on FAIL).
 *  - Test Case AssertGreaterthan.002 returns PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertGreaterthan, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0009
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectGreaterthan.001 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 08.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "EXPECT_GT(val1, val2)", \n
 * which compares two values and returns true for value1 > value2; proceed and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on greater, fail on
less or equal and proceed with a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for greater value. Use next test case to check this was
not aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectGreaterthan, 001F) {
  TP_counter = 0;
  EXPECT_GT(1, 0); // Test result PASSED
  TP_counter++;
  EXPECT_GT(1, -1); // Test result PASSED
  TP_counter++;
  EXPECT_GT((int)API_TFct_CC(55), (int)API_TFct_CC(45)); // Test result PASSED
  TP_counter++;
  EXPECT_GT(DefVal + 1, DefVal); // Test result PASSED
  TP_counter++;
  EXPECT_GT(
      5, 5); // Test result FAILED, test case proceeds, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0009
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectGreaterthan.002 |
| :---------- | :-------------------- |
| Author      | J. Ning               |
| Last Change | 08.08.2018            |
| Review      | RBR, 28.08.18         |

 * Tests the function "EXPECT_GT(val1, val2)", \n
 * which compares two values and returns true for value1 > value2.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectGreaterthan.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_GT from
ExpectGreaterthan.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case ExpectGreaterthan.001 was
not aborted on FAIL and only a warning was issued).
 *  - Test Case ExpectGreaterthan.002 returns PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectGreaterthan, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0009
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectGreaterthan.003 |
| :---------- | :-------------------- |
| Author      | Nguyen Hoang Duy      |
| Last Change | 13.07.2021            |
| Review      | HTR1HC, 10.08.2021    |

 * Tests the function "EXPECT_GT(val1, val2)", \n
 * which compares two values and returns true for value1 > value2; proceed and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on greater, fail on
less or equal and proceed with a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for float values.
 * 	- Test function for pointer.
 * - <b>Expected Result:</b>
 *  - Passed for the first test case.
 *  - Failed test case is caught by EXPECT_NONFATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectGreaterthan, 003P) {
  EXPECT_GT(1.002, 1.001);
  EXPECT_NONFATAL_FAILURE(EXPECT_GT(0.0, -0.0), "(0.0) > (-0.0)");
  EXPECT_NONFATAL_FAILURE(EXPECT_GT(1.001, 1.001), "(1.001) > (1.001)");
  EXPECT_NONFATAL_FAILURE(EXPECT_GT(0.9, 1.1), "(0.9) > (1.1)");
  EXPECT_NONFATAL_FAILURE(EXPECT_GT(nullptr, nullptr), "(nullptr) > (nullptr)");
}
