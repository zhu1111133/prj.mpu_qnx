#include "../api_tests.hpp"

static ::testing::AssertionResult ResultIsEven(int n) {
  if ((n % 2) == 0)
    return ::testing::AssertionSuccess() << n << " is even";
  else
    return ::testing::AssertionFailure() << n << " is odd";
}

static ::testing::AssertionResult ResultIsEvenNoExplanation(int n) {
  if ((n % 2) == 0)
    return ::testing::AssertionSuccess();
  else
    return ::testing::AssertionFailure() << n << " is odd";
}



/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0012
 * \Reviewer NUD4HC
 *
 * \hideinitializer

| Testobject  | AssertTrue.001   |
| :---------- | :--------------- |
| Author      | J. Ning          |
| Last Change | 16.08.2018       |
| Review      | NUD4HC, 13.07.21 |

 * Tests the function "ASSERT_TRUE(bool condition)", \n
 * which compares actual value and returns true for actual value == true.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on true, fail and
abort on false of actual value.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for false value. Use next test case to check this was
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertTrue, 001F) {
  TP_counter = 0;
  Actual_true = 5;
  ASSERT_TRUE(Actual_true > 4); // Test result PASSED
  TP_counter++;
  ASSERT_TRUE(Actual_true <= 5); // Test result PASSED
  TP_counter++;
  ASSERT_TRUE(Actual_true > (int)API_TFct_CC(3)); // Test result PASSED
  TP_counter++;
  ASSERT_TRUE((1 == 1) && (2 != 1) && (2 >= 2)); // Test result PASSED
  TP_counter++;
  ASSERT_TRUE(Actual_true > 6); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0012
 * \Reviewer NUD4HC
 *
 * \hideinitializer

| Testobject  | AssertTrue.002   |
| :---------- | :--------------- |
| Author      | J. Ning          |
| Last Change | 16.08.2018       |
| Review      | NUD4HC, 13.07.21 |

 * Tests the function "ASSERT_TRUE(bool condition)", \n
 * which compares actual value and returns true for actual value == true.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertTrue.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_TRUE from
AssertTrue.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertTrue, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
                            // Test result PASSED
}


/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0013
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectTrue.001 |
| :---------- | :------------- |
| Author      | J. Ning        |
| Last Change | 16.08.2018     |
| Review      | RBR, 28.08.18  |

 * Tests the function "EXPECT_TRUE(bool condition)", \n
 * which compares actual value and returns true for actual value == true, and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on true of actual
value, fail on false of actual value  and proceed the Test Case with a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for false value. Use next test case to check this was
not aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectTrue, 001F) {
  TP_counter = 0;
  Actual_true = 5;
  EXPECT_TRUE(Actual_true > 4); // Test result PASSED
  TP_counter++;
  EXPECT_TRUE(Actual_true <= 5); // Test result PASSED
  TP_counter++;
  EXPECT_TRUE(Actual_true > (int)API_TFct_CC(3)); // Test result PASSED
  TP_counter++;
  EXPECT_TRUE((1 == 1) && (2 != 1) && (2 >= 2)); // Test result PASSED
  TP_counter++;
  EXPECT_TRUE(Actual_true > 6); // Test result FAILED, test case proceeds and
                                // only a warning is issued.
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0013
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectTrue.002 |
| :---------- | :------------- |
| Author      | J. Ning        |
| Last Change | 16.08.2018     |
| Review      | RBR, 28.08.18  |

 * Tests the function "EXPECT_TRUE(bool condition)", \n
 * which compares actual value and returns true for actual value == true.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectTrue.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_TRUE from
ExpectTrue.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case ExpectTrue.001 was not
aborted on FAIL and only a warning was issued).
 *  - Test Case ExpectTrue.002 returns PASS.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectTrue, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0014
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertFalse.001 |
| :---------- | :-------------- |
| Author      | J. Ning         |
| Last Change | 16.08.2018      |
| Review      | RBR, 28.08.18   |

 * Tests the function "ASSERT_FALSE(bool condition)", \n
 * which compares actual value and returns false for actual value == true.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on false, fail and
abort on true of actual value.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for true value. Use next test case to check this was
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertFalse, 001F) {
  TP_counter = 0;
  Actual_false = 5;
  ASSERT_FALSE(Actual_false < 4); // Test result PASSED
  TP_counter++;
  ASSERT_FALSE(Actual_false != 5); // Test result PASSED
  TP_counter++;
  ASSERT_FALSE(Actual_false < (int)API_TFct_CC(3)); // Test result PASSED
  TP_counter++;
  ASSERT_FALSE((1 == 1) && (2 != 1) && (2 >= 3)); // Test result PASSED
  TP_counter++;
  ASSERT_FALSE(Actual_false < 6); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0014
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertFalse.002 |
| :---------- | :-------------- |
| Author      | J. Ning         |
| Last Change | 16.08.2018      |
| Review      | RBR, 28.08.18   |

 * Tests the function "ASSERT_FALSE(bool condition)", \n
 * which compares actual value and returns false for actual value == true.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertFalse.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_FALSE from
AssertFalse.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case 001 was aborted on fail).
 *  - AssertFalse.002 returns PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertFalse, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0014
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | AssertFalse.003    |
| :---------- | :----------------- |
| Author      | Ho Tuan Linh       |
| Last Change | 16.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Tests the function "ASSERT_FALSE(bool condition)", \n
 * which compares actual value and returns false for actual value == true.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on false, fail and
abort on true of actual value.
 * - <b>Test-Steps:</b>
 * 	- Tests ASSERT_FALSE(predicate) for predicates returning
AssertionResult.
 * 	- Tests using ASSERT_FALSE with a streamed message.
 * - <b>Expected Result:</b>
 *  - Passed for the all Tests. Failed test case is caught by
EXPECT_FATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertFalse, 003P) {
  ASSERT_FALSE(ResultIsEven(3));
  //\cond
#ifndef __BORLANDC__
  //\endcond
  // ICE's in C++Builder.
  EXPECT_FATAL_FAILURE(ASSERT_FALSE(ResultIsEven(2)),
                       "Value of: ResultIsEven(2)\n"
                       "  Actual: true (2 is even)\n"
                       "Expected: false");
//\cond
#endif
  //\endcond
  ASSERT_FALSE(ResultIsEvenNoExplanation(3));
  EXPECT_FATAL_FAILURE(ASSERT_FALSE(ResultIsEvenNoExplanation(2)),
                       "Value of: ResultIsEvenNoExplanation(2)\n"
                       "  Actual: true\n"
                       "Expected: false");
  ASSERT_FALSE(false) << "This shouldn't fail.";
  EXPECT_FATAL_FAILURE(
      { // NOLINT
        ASSERT_FALSE(true) << "Expected failure: " << 2 << " > " << 1
                           << " evaluates to " << true;
      },
      "Expected failure");
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0015
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectFalse.001 |
| :---------- | :-------------- |
| Author      | J. Ning         |
| Last Change | 16.08.2018      |
| Review      | RBR, 28.08.18   |

 * Tests the function "EXPECT_FALSE(bool condition)", \n
 * which compares actual value and returns false for actual value == true, and
issue a warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on false of actual
value, fail on true of actual value  and proceed the Test Case with a warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (1,-1,2^32,defined values).
 * 	- Test function for true value. Use next test case to check this was not
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectFalse, 001F) {
  TP_counter = 0;
  Actual_false = 5;
  EXPECT_FALSE(Actual_false < 4); // Test result PASSED
  TP_counter++;
  EXPECT_FALSE(Actual_false != 5); // Test result PASSED
  TP_counter++;
  EXPECT_FALSE(Actual_false < (int)API_TFct_CC(3)); // Test result PASSED
  TP_counter++;
  EXPECT_FALSE((1 == 1) && (2 != 1) && (2 >= 3)); // Test result PASSED
  TP_counter++;
  EXPECT_FALSE(Actual_false < 6); // Test result FAILED, test case proceeds and
                                  // only a warning is issued.
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0015
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectFalse.002 |
| :---------- | :-------------- |
| Author      | J. Ning         |
| Last Change | 16.08.2018      |
| Review      | RBR, 28.08.18   |

 * Tests the function "EXPECT_FALSE(bool condition)", \n
 * which compares actual value and returns false for actual value == true.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectFalse.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_TRUE from
ExpectFalse.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case ExpectFalse.001 was not
aborted on FAIL and only a warning was issued).
 *  - Test Case ExpectFalse.002 returns PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectFalse, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
                            // Test result PASSED
}
