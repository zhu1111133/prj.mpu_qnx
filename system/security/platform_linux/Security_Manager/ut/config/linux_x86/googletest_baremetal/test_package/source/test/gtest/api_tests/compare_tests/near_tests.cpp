#include "../api_tests.hpp"

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0020
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertNear.001 |
| :---------- | :------------- |
| Author      | J. Ning        |
| Last Change | 09.08.2018     |
| Review      | RBR, 28.08.18  |

 * Tests the function "ASSERT_NEAR(val1, val2, abs_error)", \n
 * which compares the difference of two values with abs_error, and returns true
for value1 - value2 <= abs_error.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on less and equal,
fail and abort on greater than abs_error.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (3.4E +/- 38 (7 digits), defined
values).
 * 	- Test function for greater value. Use next test case to check this was
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertNear, 001F) {
  TP_counter = 0;
  abs_error = 0.0000011f;
  ASSERT_NEAR(0.000002, 0.000001, abs_error); // Test result PASSED
  TP_counter++;
  abs_error = 0.0000005f;
  ASSERT_NEAR(-1.0000002, -1.0000001, abs_error); // Test result PASSED
  TP_counter++;
  abs_error = 0.00005f;
  ASSERT_NEAR(API_TFct_CC_Float(3.141592f), API_TFct_CC_Float(3.141593f),
              abs_error); // Test result PASSED
  TP_counter++;
  ASSERT_NEAR(DefVal, DefVal, abs_error); // Test result PASSED
  TP_counter++;
  ASSERT_NEAR(30.0004, 30.0003,
              abs_error); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0020
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | AssertNear.003     |
| :---------- | :----------------- |
| Author      | Ho Tuan Linh       |
| Last Change | 13.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Tests the function "ASSERT_NEAR(val1, val2, abs_error)", \n
 * which compares the difference of two values with abs_error, and returns true
for value1 - value2 <= abs_error.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on less and equal,
fail and abort on greater than abs_error.
 * - <b>Test-Steps:</b>
 *  - Test function for integer values.
 * 	- Test function for float values.
 *  - Test function for double values.
 *  - Test function for big number.
 * - <b>Expected Result:</b>
 *  - Passed for the all test case. Failed test case is caught by
EXPECT_FATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertNear, 003P) {
  // integer test
  ASSERT_NEAR(1, 2, 1);
  ASSERT_NEAR(1, 2, 2);
  EXPECT_FATAL_FAILURE(
      ASSERT_NEAR(1, 2, 0.9),
      "The difference between 1 and 2 is 1, which exceeds 0.9");

  // float test
  ASSERT_NEAR(-1.0f, -1.1f, 0.2f);
  ASSERT_NEAR(2.0f, 3.0f, 1.0f);
  EXPECT_FATAL_FAILURE(ASSERT_NEAR(1.0f, 1.5f, 0.25f), // NOLINT
                       "The difference between 1.0f and 1.5f is 0.5, "
                       "which exceeds 0.25f");
  // Double test
  EXPECT_FATAL_FAILURE(ASSERT_NEAR(1.0, 1.5, 0.25), // NOLINT
                       "The difference between 1.0 and 1.5 is 0.5, "
                       "which exceeds 0.25");
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0020
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertNear.002 |
| :---------- | :------------- |
| Author      | J. Ning        |
| Last Change | 09.08.2018     |
| Review      | RBR, 28.08.18  |

 * Tests the function "ASSERT_NEAR(val1, val2, abs_error)", \n
 * which compares the difference of two values with abs_error, and returns true
for value1 - value2 <= abs_error.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertNear.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_NEAR from
AssertNear.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertNear, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0021
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectNear.001 |
| :---------- | :------------- |
| Author      | J. Ning        |
| Last Change | 09.08.2018     |
| Review      | RBR, 28.08.18  |

 * Tests the function "EXPECT_NEAR(val1, val2, abs_error)", \n
 * which compares the difference of two values with abs_error, and returns true
for value1 - value2 <= abs_error.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on less and equal,
fail on greater than abs_error and proceeds only with a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (3.4E +/- 38 (7 digits), defined
values).
 * 	- Test function for greater value. Use next test case to check this was
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectNear, 001F) {
  TP_counter = 0;
  abs_error = 0.0000011f;
  EXPECT_NEAR(0.000002, 0.000001, abs_error); // Test result PASSED
  TP_counter++;
  abs_error = 0.0000005f;
  EXPECT_NEAR(-1.0000002, -1.0000001, abs_error); // Test result PASSED
  TP_counter++;
  abs_error = 0.00005f;
  EXPECT_NEAR(API_TFct_CC_Float(3.141592f), API_TFct_CC_Float(3.141593f),
              abs_error); // Test result PASSED
  TP_counter++;
  EXPECT_NEAR(DefVal, DefVal, abs_error); // Test result PASSED
  TP_counter++;
  EXPECT_NEAR(30.0004, 30.0003,
              abs_error); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0021
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectNear.002 |
| :---------- | :------------- |
| Author      | J. Ning        |
| Last Change | 09.08.2018     |
| Review      | RBR, 28.08.18  |

 * Tests the function "EXPECT_NEAR(val1, val2, abs_error)", \n
 * which compares the difference of two values with abs_error, and returns true
for value1 - value2 <= abs_error.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectNear.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will not abort
Test Case, only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of EXPECT_NEAR from
ExpectNear.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case 001 was not aborted).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectNear, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
  // Test result PASSED
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0021
 * \Reviewer HTR1HC
 * \Origin Modified_google
 *
 * \hideinitializer

| Testobject  | ExpectNear.003     |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 22.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Tests the function "EXPECT_NEAR(val1, val2, abs_error)", \n
 * which compares the difference of two values with abs_error, and returns true
for value1 - value2 <= abs_error.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on less and equal,
fail on greater than abs_error and proceeds only with a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for integer value.
 * 	- Test function for float value.
 * 	- Test function for big double value.
 * - <b>Expected Result:</b>
 *  - Passed for 4 Tests, failed for 4 tests which called in
EXPECT_NONFATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectNear, 003P) {
  // integer test
  EXPECT_NEAR(1, 2, 1);
  EXPECT_NEAR(1, 2, 2);
  EXPECT_NONFATAL_FAILURE(
      EXPECT_NEAR(1, 2, 0.9),
      "The difference between 1 and 2 is 1, which exceeds 0.9");

  // float test
  EXPECT_NEAR(-1.0f, -1.1f, 0.2f);
  EXPECT_NEAR(2.0f, 3.0f, 1.0f);
  EXPECT_NONFATAL_FAILURE(EXPECT_NEAR(1.0f, 1.5f, 0.25f), // NOLINT
                          "The difference between 1.0f and 1.5f is 0.5, "
                          "which exceeds 0.25f");
  // Double test
  EXPECT_NONFATAL_FAILURE(EXPECT_NEAR(1.0, 1.5, 0.25), // NOLINT
                          "The difference between 1.0 and 1.5 is 0.5, "
                          "which exceeds 0.25");
}
