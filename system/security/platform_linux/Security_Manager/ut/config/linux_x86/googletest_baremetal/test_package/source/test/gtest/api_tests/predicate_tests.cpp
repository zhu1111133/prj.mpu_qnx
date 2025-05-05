//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
// Maintainer(s): Hua Minh Tri (RBVH/EDA1)
//-----------------------------------------------------------------------------

// clang-format off
/** @file gtest_validation_tests.cpp
 * /brief
 * Validationtests for tool qualification of Googletest framwork.
 *
 * | Version | Date       | Description                                          | Author         |
 * | :----:  | :--------  | :----------------------------------------------------| :------------- |
 * | 0.1     | 22.05.2019 | Initial Version of Test Source File                  | M. Ruebesam    |
 * | 1.0     | 10.08.2021 | Update qualification test for Google test 1.11       | HTR1HC         |
 *
 */
// clang-format on

#include "api_tests.hpp"

namespace testing {

// Returns an AssertionResult object to indicate that an assertion has
// succeeded.
AssertionResult AssertionSuccess();

// Returns an AssertionResult object to indicate that an assertion has
// failed.
AssertionResult AssertionFailure();

} // namespace testing

::testing::AssertionResult IsEven(int n) {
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
 * \Req SysRS_0082
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertPredicate1.001 |
| :---------- | :------------------- |
| Author      | J. Ning              |
| Last Change | 20.08.2018           |
| Review      | RBR, 28.08.18        |

 * Tests the function "ASSERT_PRED1(pred1, val1)", \n
 * which verifies pred1(val1). It returns true if the predicate pred1(val1)
returns true when applied to the given arguments, and fails otherwise.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when pred1(val1)
returns true, fail and abort when pred1(val1) returns false, and aborts.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred1(val1). Use next test case
to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicate1, 001F) {

  TP_counter = 0;
  ASSERT_PRED1(IsEven, 2); // Test result PASSED
  TP_counter++;
  ASSERT_PRED1(IsEven, 9); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0082
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertPredicate1.002 |
| :---------- | :------------------- |
| Author      | J. Ning              |
| Last Change | 20.08.2018           |
| Review      | RBR, 28.08.18        |

 * Tests the function "ASSERT_PRED1(pred1, val1)", \n
 * which verifies pred1(val1). It returns true if the predicate pred1(val1)
returns true when applied to the given arguments, and fails and aborts
otherwise.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertPredicate1.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_PRED1 from
AssertPredicate1.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicate1, 002P) {
  EXPECT_EQ(TP_counter, 1); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0083
 * \Reviewer RBR
 * \Origin Seneo
 *
 * \hideinitializer

| Testobject  | ExpectPredicate1.001 |
| :---------- | :------------------- |
| Author      | J. Ning              |
| Last Change | 20.08.2018           |
| Review      | RBR, 28.08.18        |

 * Tests the function "EXPECT_PRED1(pred1, val1)", \n
 * which verifies pred1(val1). It returns true if the predicate pred1(val1)
returns true when applied to the given arguments, and fails otherwise with only
a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when pred1(val1)
returns true, fail but does not abort when pred1(val1) returns false, and only a
warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred1(val1). Use next test case
to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicate1, 001F) {

  TP_counter = 0;
  EXPECT_PRED1(IsEven, 2); // Test result PASSED
  TP_counter++;
  EXPECT_PRED1(
      IsEven,
      9); // Test result FAILED, test case proceeds, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0083
 * \Reviewer RBR
 * \Origin Seneo
 *
 * \hideinitializer

| Testobject  | ExpectPredicate1.002 |
| :---------- | :------------------- |
| Author      | J. Ning              |
| Last Change | 20.08.2018           |
| Review      | RBR, 28.08.18        |

 * Tests the function "EXPECT_PRED1(pred1, val1)", \n
 * which verifies pred1(val1). It returns true if the predicate pred1(val1)
returns true when applied to the given arguments, and fails otherwise with only
a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectPredicate1.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT fail will not abort
Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_PRED1 from
ExpectPredicate1.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 2 (NOT 1, because Test Case 001 was not aborted on
fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicate1, 002P) {
  EXPECT_EQ(TP_counter, 2); // Check belongs to prev. test case.
                            // Test result PASSED
}

::testing::AssertionResult DivisorPrime(int m, int n) {
  if ((m % n) == 0)
    return ::testing::AssertionSuccess();
  else
    return ::testing::AssertionFailure() << n << " is not divisor of " << m;
}

::testing::AssertionResult ExpectSumIsEven3(int m, int n, int k) {
  const int sum = m + n + k;
  if ((sum % 2) == 0)
    return ::testing::AssertionSuccess();
  else
    return ::testing::AssertionFailure();
}

::testing::AssertionResult ExpectSumIsEven4(int m, int n, int k, int h) {
  const int sum = m + n + k + h;
  if ((sum % 2) == 0)
    return ::testing::AssertionSuccess();
  else
    return ::testing::AssertionFailure();
}

::testing::AssertionResult ExpectSumIsEven5(int m, int n, int k, int h, int l) {
  const int sum = m + n + k + h + l;
  if ((sum % 2) == 0)
    return ::testing::AssertionSuccess();
  else
    return ::testing::AssertionFailure();
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0084
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertPredicate2.001 |
| :---------- | :------------------- |
| Author      | J. Ning              |
| Last Change | 20.08.2018           |
| Review      | RBR, 28.08.18        |

 * Tests the function "ASSERT_PRED2(pred2, val1, val2)", \n
 * which verifies pred2(val1, val2). It returns true if the predicate
pred2(val1, val2) returns true when applied to the given arguments, and fails
and aborts otherwise.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when pred2(val1,
val2) returns true, fail and abort when pred2(val1, val2) returns false, and
aborts.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred2(val1, val2). Use next test
case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicate2, 001F) {
  TP_counter = 0;
  ASSERT_PRED2(DivisorPrime, 4, 2); // Test result PASSED
  TP_counter++;
  ASSERT_PRED2(DivisorPrime, 8, 4); // Test result PASSED
  TP_counter++;
  ASSERT_PRED2(DivisorPrime, (int)API_TFct_CC(16),
               (int)API_TFct_CC(8)); // Test result PASSED
  TP_counter++;
  int value_1 = 32;
  int value_2 = 16;
  ASSERT_PRED2(DivisorPrime, value_1, value_2); // Test result PASSED
  TP_counter++;
  ASSERT_PRED2(DivisorPrime, 9, 18); // Test result FAILED, test case aborts
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0084
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertPredicate2.002 |
| :---------- | :------------------- |
| Author      | J. Ning              |
| Last Change | 20.08.2018           |
| Review      | RBR, 28.08.18        |

 * Tests the function "ASSERT_PRED2(pred2, val1, val2)", \n
 * which verifies pred2(val1, val2). It returns true if the predicate
pred2(val1, val2) returns true when applied to the given arguments, and fails
and aborts otherwise.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertPredicate2.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_PRED2 from
AssertPredicate2.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 5, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicate2, 002P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0085
 * \Reviewer RBR
 * \Origin Seneo
 *
 * \hideinitializer

| Testobject  | ExpectPredicate2.001 |
| :---------- | :------------------- |
| Author      | J. Ning              |
| Last Change | 20.08.2018           |
| Review      | RBR, 28.08.18        |

 * Tests the function "EXPECT_PRED2(pred2, val1, val2)", \n
 * which verifies pred2(val1,val2). It returns true if the predicate pred2(val1,
val2) returns true when applied to the given arguments, and fails otherwise with
only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when pred2(val1,
val2) returns true, fail and does not abort when pred2(val1, val2) returns
false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred2(val1, val2). Use next test
case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicate2, 001F) {

  TP_counter = 0;
  EXPECT_PRED2(DivisorPrime, 4, 2); // Test result PASSED
  TP_counter++;
  EXPECT_PRED2(DivisorPrime, 8, 4); // Test result PASSED
  TP_counter++;
  EXPECT_PRED2(DivisorPrime, (int)API_TFct_CC(16),
               (int)API_TFct_CC(8)); // Test result PASSED
  TP_counter++;
  int value_1 = 32;
  int value_2 = 16;
  EXPECT_PRED2(DivisorPrime, value_1, value_2); // Test result PASSED
  TP_counter++;
  EXPECT_PRED2(
      DivisorPrime, 9,
      18); // Test result FAILED, test case proceeds, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0085
 * \Reviewer RBR
 * \Origin Seneo
 *
 * \hideinitializer

| Testobject  | ExpectPredicate2.002 |
| :---------- | :------------------- |
| Author      | J. Ning              |
| Last Change | 20.08.2018           |
| Review      | RBR, 28.08.18        |

 * Tests the function "EXPECT_PRED2(pred2, val1, val2)", \n
 * which verifies pred2(val1, val2). It returns true if the predicate
pred2(val1, val2) returns true when applied to the given arguments, and fails
otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectPredicate2.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT fail will not abort
Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_PRED2 from
ExpectPredicate2.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 5 (NOT 4, because Test Case 001 was not aborted on
fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicate2, 002P) {
  EXPECT_EQ(TP_counter, 5); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1179
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicate3.001 |
| :---------- | :------------------- |
| Author      | OD81HC               |
| Last Change | 09.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "EXPECT_PRED3(pred3, val1, val2, val3)", \n
 * which verifies pred3(val1,val2,val3). It returns true if the predicate
pred3(val1, val2, val3) returns true when applied to the given arguments, and
fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when pred3(val1,
val2, val3) returns true, fail and does not abort when pred3(val1, val2, val3)
returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred3(val1, val2, val3). Use next
test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicate3, 001F) {

  TP_counter = 0;
  EXPECT_PRED3(ExpectSumIsEven3, 1, 1, 2); // Test result PASSED
  TP_counter++;
  EXPECT_PRED3(
      ExpectSumIsEven3, 1, 1,
      1); // Test result FAILED, test case proceeds, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1179
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicate3.002 |
| :---------- | :------------------- |
| Author      | OD81HC               |
| Last Change | 09.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "EXPECT_PRED3(pred3, val1, val2, val3)", \n
 * which verifies pred3(val1, val2, val3). It returns true if the predicate
pred3(val1, val2, val3) returns true when applied to the given arguments, and
fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectPredicate3.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT fail will not abort
Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_PRED3 from
ExpectPredicate3.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 2 (NOT 1, because Test Case 001 was not aborted on
fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicate3, 002P) {
  EXPECT_EQ(TP_counter, 2); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1180
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicate4.001 |
| :---------- | :------------------- |
| Author      | OD81HC               |
| Last Change | 12.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "EXPECT_PRED4(pred4, val1, val2, val3, val4)", \n
 * which verifies pred4(val1,val2,val3,val4). It returns true if the predicate
pred4(val1, val2, val3, val4) returns true when applied to the given arguments,
and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when pred4(val1,
val2, val3, val4) returns true, fail and does not abort when pred4(val1, val2,
val3, val4) returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred4(val1, val2, val3, val4).
Use next test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicate4, 001F) {

  TP_counter = 0;
  EXPECT_PRED4(ExpectSumIsEven4, 1, 1, 1, 1); // Test result PASSED
  TP_counter++;
  EXPECT_PRED4(
      ExpectSumIsEven4, 1, 1, 1,
      2); // Test result FAILED, test case proceeds, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1180
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicate4.002 |
| :---------- | :------------------- |
| Author      | OD81HC               |
| Last Change | 12.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "EXPECT_PRED4(pred4, val1, val2, val3, val4)", \n
 * which verifies pred4(val1, val2, val3, val4). It returns true if the
predicate pred4(val1, val2, val3, val4) returns true when applied to the given
arguments, and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectPredicate4.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT fail will not abort
Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_PRED4 from
ExpectPredicate4.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 2 (NOT 1, because Test Case 001 was not aborted on
fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicate4, 002P) {
  EXPECT_EQ(TP_counter, 2); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1181
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicate5.001 |
| :---------- | :------------------- |
| Author      | OD81HC               |
| Last Change | 12.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "EXPECT_PRED5(pred5, val1, val2, val3, val4, val5)", \n
 * which verifies pred5(val1,val2,val3,val4,val5). It returns true if the
predicate pred5(val1, val2, val3, val4, val5) returns true when applied to the
given arguments, and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when pred5(val1,
val2, val3, val4, val5) returns true, fail and does not abort when pred5(val1,
val2, val3, val4, val5) returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred5(val1, val2, val3, val4,
val5). Use next test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicate5, 001F) {

  TP_counter = 0;
  EXPECT_PRED5(ExpectSumIsEven5, 1, 1, 1, 1, 2); // Test result PASSED
  TP_counter++;
  EXPECT_PRED5(
      ExpectSumIsEven5, 1, 1, 1, 1,
      1); // Test result FAILED, test case proceeds, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1181
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicate5.002 |
| :---------- | :------------------- |
| Author      | OD81HC               |
| Last Change | 12.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "EXPECT_PRED5(pred5, val1, val2, val3, val4, val5)", \n
 * which verifies pred5(val1, val2, val3, val4, val5). It returns true if the
predicate pred5(val1, val2, val3, val4, val5) returns true when applied to the
given arguments, and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectPredicate5.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT fail will not abort
Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_PRED5 from
ExpectPredicate5.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 2 (NOT 1, because Test Case 001 was not aborted on
fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicate5, 002P) {
  EXPECT_EQ(TP_counter, 2); // Check belongs to prev. test case.
                            // Test result PASSED
}


::testing::AssertionResult SumIsEven(int m, int n, int t) {
  return IsEven(m + n + t);
}

/** @brief
 *
 * \Author NUD4HC
 * \Status doing
 * \Req __________fail
 * \Req SysRS_1198
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicate3.001 |
| :---------- | :------------------- |
| Author      | Nguyen Hoang Duy     |
| Last Change | 05.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "ASSERT_PRED3(pred3, val1, val2, val3)", \n
 * which verifies pred3(val1, val2, val3). It returns true if the predicate
pred3(val1, val2, val3) returns true when applied to the given arguments, and
fails and aborts otherwise.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when pred3(val1,
val2, val3) returns true, fail and abort when pred3(val1, val2, val3) returns
false, and aborts.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred3(val1, val2, val3). Use next
test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 2 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(AssertPredicate3, 001F) {
  TP_counter = 0;
  ASSERT_PRED3(SumIsEven, 2, 2, 4); // Test result PASSED
  TP_counter++;
  ASSERT_PRED3(SumIsEven, 2, 1, 5); // Test result PASSED
  TP_counter++;
  ASSERT_PRED3(SumIsEven, 2, 2, 1); // Test result FAILED
  TP_counter++;
}

/** @brief
 *
 * \Author NUD4HC
 * \Status doing
 * \Req __________pass
 * \Req SysRS_1198
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicate3.002 |
| :---------- | :------------------- |
| Author      | Nguyen Hoang Duy     |
| Last Change | 05.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "ASSERT_PRED3(pred3, val1, val2, val3)", \n
 * which verifies pred3(val1, val2, val3). It returns true if the predicate
pred3(val1, val2, val3) returns true when applied to the given arguments, and
fails and aborts otherwise.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertPredicate3.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test the TP_counter value was not increased after fail of ASSERT_PRED3
from AssertPredicate3.001.
 * - <b>Expected Result:</b>
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicate3, 002P) {
  EXPECT_EQ(TP_counter, 2); // Check belongs to prev. test case.
                            // Test result PASSED
}

::testing::AssertionResult PredFunction4Int(int v1, int v2, int v3, int v4) {
  int sum = v1 + v2 + v3 + v4;
  if (sum > 0)
    return ::testing::AssertionSuccess();
  else
    return ::testing::AssertionFailure() << sum << " is negative";
}

/** @brief
 *
 * \Author NUD4HC
 * \Status doing
 * \Req __________fail
 * \Req SysRS_1199
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicate4.001 |
| :---------- | :------------------- |
| Author      | Nguyen Hoang Duy     |
| Last Change | 06.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "ASSERT_PRED4(pred3, val1, val2, val3, val4)", \n
 * which verifies pred4(val1, val2, val3, val4). It returns true if the
predicate pred4(val1, val2, val3, val4) returns true when applied to the given
arguments, and fails and aborts otherwise.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when pred4(val1,
val2, val3, val4) returns true, fail and abort when pred4(val1, val2, val3,
val4) returns false, and aborts.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred4(val1, val2, val3, val4).
Use next test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(AssertPredicate4, 001F) {
  TP_counter = 0;
  ASSERT_PRED4(PredFunction4Int, 1, 2, 3, 4); // Test result PASSED
  TP_counter++;
  ASSERT_PRED4(PredFunction4Int, 0, 0, 0, 0); // Test result FAILED
  TP_counter++;
}

/** @brief
 *
 * \Author NUD4HC
 * \Status doing
 * \Req __________pass
 * \Req SysRS_1199
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicate4.002 |
| :---------- | :------------------- |
| Author      | Nguyen Hoang Duy     |
| Last Change | 06.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "ASSERT_PRED4(pred3, val1, val2, val3, val4)", \n
 * which verifies pred4(val1, val2, val3, val4). It returns true if the
predicate pred4(val1, val2, val3, val4) returns true when applied to the given
arguments, and fails and aborts otherwise.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertPredicate4.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Check the TP_counter value was not increased after fail of
ASSERT_PRED4 from AssertPredicate4.001.
 * - <b>Expected Result:</b>
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicate4, 002P) {
  EXPECT_EQ(TP_counter, 1); // Check belongs to prev. test case.
                            // Test result PASSED
}

::testing::AssertionResult PredFunction5Int(int v1, int v2, int v3, int v4,
                                            int v5) {
  int sum = v1 + v2 + v3 + v4 + v5;
  if (sum > 0)
    return ::testing::AssertionSuccess();
  else
    return ::testing::AssertionFailure() << sum << " is negative";
}

/** @brief
 *
 * \Author NUD4HC
 * \Status doing
 * \Req __________fail
 * \Req SysRS_1200
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicate5.001 |
| :---------- | :------------------- |
| Author      | Nguyen Hoang Duy     |
| Last Change | 06.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "ASSERT_PRED5(pred3, val1, val2, val3, val4, val5)", \n
 * which verifies pred5(val1, val2, val3, val4, val5). It returns true if the
predicate pred5(val1, val2, val3, val4, val5) returns true when applied to the
given arguments, and fails and aborts otherwise.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when pred5(val1,
val2, val3, val4, val5) returns true, fail and abort when pred5(val1, val2,
val3, val4, val5) returns false, and aborts.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred5(val1, val2, val3, val4,
val5). Use next test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(AssertPredicate5, 001F) {
  TP_counter = 0;
  ASSERT_PRED5(PredFunction5Int, 1, 2, 3, 4, 5); // Test result PASSED
  TP_counter++;
  ASSERT_PRED5(PredFunction5Int, 0, 0, 0, 0, 0); // Test result FAILED
  TP_counter++;
}

/** @brief
 *
 * \Author NUD4HC
 * \Status doing
 * \Req __________pass
 * \Req SysRS_1200
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicate5.002 |
| :---------- | :------------------- |
| Author      | Nguyen Hoang Duy     |
| Last Change | 06.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "ASSERT_PRED5(pred3, val1, val2, val3, val4, val5)", \n
 * which verifies pred5(val1, val2, val3, val4, val5). It returns true if the
predicate pred5(val1, val2, val3, val4, val5) returns true when applied to the
given arguments, and fails and aborts otherwise.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertPredicate5.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Check the TP_counter value was not increased after fail of
ASSERT_PRED5 from AssertPredicate5.001.
 * - <b>Expected Result:</b>
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicate5, 002P) {
  EXPECT_EQ(TP_counter, 1); // Check belongs to prev. test case.
                            // Test result PASSED
}
