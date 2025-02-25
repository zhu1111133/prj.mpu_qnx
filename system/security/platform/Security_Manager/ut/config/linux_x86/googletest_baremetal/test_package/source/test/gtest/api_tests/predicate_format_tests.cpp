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

::testing::AssertionResult IsOdd(const char *m_expr, int m) {
  if ((m % 2) != 0)
    return ::testing::AssertionSuccess();
  else
    return ::testing::AssertionFailure()
           << m_expr << "(" << m << ")"
           << " is even, " << m_expr << "(" << m << ")"
           << " is not odd.";
}

::testing::AssertionResult IsEqual(const char *m_expr, const char *n_expr,
                                   int m, int n) {
  if (m == n)
    return ::testing::AssertionSuccess();
  else
    return ::testing::AssertionFailure()
           << m_expr << "(" << m << ")"
           << " is not equal to " << n_expr << "(" << n << ")";
}

::testing::AssertionResult AssertSumIsEven3(const char *m_expr,
                                            const char *n_expr,
                                            const char *k_expr, int m, int n,
                                            int k) {
  const int sum = m + n + k;
  if ((sum % 2) == 0)
    return ::testing::AssertionSuccess();
  else
    return ::testing::AssertionFailure()
           << "Sum of " << m_expr << "(" << m << "), " << n_expr << "(" << n
           << "), and " << k_expr << "(" << k << ")"
           << " is not even, sum of them is odd (it's " << sum << ").";
}

::testing::AssertionResult
AssertSumIsEven4(const char *m_expr, const char *n_expr, const char *k_expr,
                 const char *h_expr, int m, int n, int k, int h) {
  const int sum = m + n + k + h;
  if ((sum % 2) == 0)
    return ::testing::AssertionSuccess();
  else
    return ::testing::AssertionFailure()
           << "Sum of " << m_expr << "(" << m << "), " << n_expr << "(" << n
           << "), " << k_expr << "(" << k << "), and " << h_expr << "(" << h
           << ")"
           << " is not even, sum of them is odd (it's " << sum << ").";
}

::testing::AssertionResult
AssertSumIsEven5(const char *m_expr, const char *n_expr, const char *k_expr,
                 const char *h_expr, const char *l_expr, int m, int n, int k,
                 int h, int l) {
  const int sum = m + n + k + h + l;
  if ((sum % 2) == 0)
    return ::testing::AssertionSuccess();
  else
    return ::testing::AssertionFailure()
           << "Sum of " << m_expr << "(" << m << "), " << n_expr << "(" << n
           << "), " << k_expr << "(" << k << "), " << h_expr << "(" << h
           << ") and " << l_expr << "(" << l << ")"
           << " is not even, sum of them is odd (it's " << sum << ").";
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0086
 * \Reviewer RBR
 * \Origin Seneo
 *
 * \hideinitializer

| Testobject  | AssertPredicateFormat1.001 |
| :---------- | :------------------------- |
| Author      | J. Ning                    |
| Last Change | 20.08.2018                 |
| Review      | RBR, 28.08.18              |

 * Tests the function "ASSERT_PRED_FORMAT1(pred_format1, val1)", \n
 * which verifies pred_format1(val1). It returns true if the predicate
pred_format1(val1) returns true when applied to the given arguments, and fails
otherwise, either step will be using a predicate formatter.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when
pred_format1(val1) returns true, fail and abort when pred_format1(val1) returns
false, and aborts.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred_format1(val1). Use next test
case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicateFormat1, 001F) {
  TP_counter = 0;
  ASSERT_PRED_FORMAT1(IsOdd, 81); // Test result PASSED
  TP_counter++;
  ASSERT_PRED_FORMAT1(IsOdd, 256978); // Test result FAILED
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0086
 * \Reviewer RBR
 * \Origin Seneo
 *
 * \hideinitializer

| Testobject  | AssertPredicateFormat1.002 |
| :---------- | :------------------------- |
| Author      | J. Ning                    |
| Last Change | 20.08.2018                 |
| Review      | RBR, 28.08.18              |

 * Tests the function "ASSERT_PRED_FORMAT1(pred_format1, val1)", \n
 * which verifies pred_format1(val1). It returns true if the predicate
pred_format1(val1) returns true when applied to the given arguments, and fails
and aborts otherwise, either step will be using formatter.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertPredicateFormat1.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_PRED_FORMAT1
from AssertPredicateFormat1.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 1 (NOT 2, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicateFormat1, 002P) {
  EXPECT_EQ(TP_counter, 1); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1171
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicateFormat2.001 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 05.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "ASSERT_PRED_FORMAT2(pred_format2, val1, val2)", \n
 * which verifies pred_format2(val1, val2). It returns true if the predicate
pred_format2(val1, val2) returns true when applied to the given arguments, and
fails otherwise, either step will be using a predicate formatter.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when
pred_format2(val1, val2) returns true, fail and abort when pred_format2(val1,
val2) returns false, and aborts.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred_format2(val1, val2). Use
next test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicateFormat2, 001F) {
  TP_counter = 0;
  ASSERT_PRED_FORMAT2(IsEqual, 1, 1); // Test result PASSED
  TP_counter++;
  ASSERT_PRED_FORMAT2(IsEqual, 1, 2); // Test result FAILED
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1171
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicateFormat2.002 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 05.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "ASSERT_PRED_FORMAT2(pred_format2, val1, val2)", \n
 * which verifies pred_format2(val1, val2). It returns true if the predicate
pred_format2(val1, val2) returns true when applied to the given arguments, and
fails and aborts otherwise, either step will be using formatter.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertPredicateFormat2.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_PRED_FORMAT2
from AssertPredicateFormat2.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 1 (NOT 2, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicateFormat2, 002P) {
  EXPECT_EQ(TP_counter, 1); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1172
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicateFormat3.001 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 06.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "ASSERT_PRED_FORMAT3(pred_format3, val1, val2, val3)", \n
 * which verifies pred_format3(val1, val2, val3). It returns true if the
predicate pred_format3(val1, val2, val3) returns true when applied to the given
arguments, and fails otherwise, either step will be using a predicate formatter.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when
pred_format3(val1, val2, val3) returns true, fail and abort when
pred_format3(val1, val2, val3) returns false, and aborts.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred_format3(val1, val2, val3).
Use next test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicateFormat3, 001F) {
  TP_counter = 0;
  ASSERT_PRED_FORMAT3(AssertSumIsEven3, 1, 1, 2); // Test result PASSED
  TP_counter++;
  ASSERT_PRED_FORMAT3(AssertSumIsEven3, 1, 2, 2); // Test result FAILED
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1172
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicateFormat3.002 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 06.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "ASSERT_PRED_FORMAT3(pred_format3, val1, val2, val3)", \n
 * which verifies pred_format3(val1, val2, val3). It returns true if the
predicate pred_format3(val1, val2, val3) returns true when applied to the given
arguments, and fails and aborts otherwise, either step will be using formatter.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertPredicateFormat3.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_PRED_FORMAT3
from AssertPredicateFormat3.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 1 (NOT 2, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicateFormat3, 002P) {
  EXPECT_EQ(TP_counter, 1); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1173
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicateFormat4.001 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 06.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "ASSERT_PRED_FORMAT4(pred_format4, val1, val2, val3,
val4)", \n
 * which verifies pred_format4(val1, val2, val3, val4). It returns true if the
predicate pred_format4(val1, val2, val3, val4) returns true when applied to the
given arguments, and fails otherwise, either step will be using a predicate
formatter.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when
pred_format4(val1, val2, val3, val4) returns true, fail and abort when
pred_format4(val1, val2, val3, val4) returns false, and aborts.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred_format4(val1, val2, val3,
val4). Use next test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicateFormat4, 001F) {
  TP_counter = 0;
  ASSERT_PRED_FORMAT4(AssertSumIsEven4, 1, 1, 1, 1); // Test result PASSED
  TP_counter++;
  ASSERT_PRED_FORMAT4(AssertSumIsEven4, 1, 1, 2, 1); // Test result FAILED
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1173
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicateFormat4.002 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 06.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "ASSERT_PRED_FORMAT4(pred_format4, val1, val2, val3,
val4)", \n
 * which verifies pred_format4(val1, val2, val3, val4). It returns true if the
predicate pred_format4(val1, val2, val3, val4) returns true when applied to the
given arguments, and fails and aborts otherwise, either step will be using
formatter.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertPredicateFormat4.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_PRED_FORMAT4
from AssertPredicateFormat4.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 1 (NOT 2, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicateFormat4, 002P) {
  EXPECT_EQ(TP_counter, 1); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1174
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicateFormat5.001 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 07.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "ASSERT_PRED_FORMAT5(pred_format5, val1, val2, val3,
val4,val5)", \n
 * which verifies pred_format5(val1, val2, val3, val4, val5). It returns true if
the predicate pred_format5(val1, val2, val3, val4, val5) returns true when
applied to the given arguments, and fails otherwise, either step will be using a
predicate formatter.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when
pred_format5(val1, val2, val3, val4, val5) returns true, fail and abort when
pred_format5(val1, val2, val3, val4, val5) returns false, and aborts.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred_format5(val1, val2, val3,
val4, val5). Use next test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicateFormat5, 001F) {
  TP_counter = 0;
  ASSERT_PRED_FORMAT5(AssertSumIsEven5, 1, 1, 1, 1, 2); // Test result PASSED
  TP_counter++;
  ASSERT_PRED_FORMAT5(AssertSumIsEven5, 1, 1, 1, 1, 1); // Test result FAILED
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1174
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AssertPredicateFormat5.002 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 07.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "ASSERT_PRED_FORMAT5(pred_format5, val1, val2, val3, val4,
val5)", \n
 * which verifies pred_format5(val1, val2, val3, val4, val5). It returns true if
the predicate pred_format5(val1, val2, val3, val4, val5) returns true when
applied to the given arguments, and fails and aborts otherwise, either step will
be using formatter.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertPredicateFormat5.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_PRED_FORMAT5
from AssertPredicateFormat5.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 1 (NOT 2, because Test Case 001 was aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertPredicateFormat5, 002P) {
  EXPECT_EQ(TP_counter, 1); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0087
 * \Reviewer RBR
 * \Origin Seneo
 *
 * \hideinitializer

| Testobject  | ExpectPredicateFormat1.001 |
| :---------- | :------------------------- |
| Author      | J. Ning                    |
| Last Change | 20.08.2018                 |
| Review      | RBR, 28.08.18              |

 * Tests the function "EXPECT_PRED_FORMAT1(pred_format1, val1)", \n
 * which verifies pred_format1(val1). It returns true if the predicate
pred_format1(val1) returns true when applied to the given arguments, and fails
otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when
pred_format1(val1) returns true, fail and does not abort when pred_format1(val1)
returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred_format1(val1). Use next test
case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(ExpectPredicateFormat1, 001F) {

  TP_counter = 0;
  EXPECT_PRED_FORMAT1(IsOdd, 7); // Test result PASSED
  TP_counter++;
  EXPECT_PRED_FORMAT1(IsOdd,
                      4798); // Test result FAILED, test case does not abort
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0087
 * \Reviewer RBR
 * \Origin Seneo
 *
 * \hideinitializer

| Testobject  | ExpectPredicateFormat1.002 |
| :---------- | :------------------------- |
| Author      | J. Ning                    |
| Last Change | 20.08.2018                 |
| Review      | RBR, 28.08.18              |

 * Tests the function "EXPECT_PRED_FORMAT1(pred_format1, val1)", \n
 * which verifies pred_format1(val1). It returns true if the predicate
pred_format1(val1) returns true when applied to the given arguments, and fails
otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectPredicateFormat1.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT	fail will not
abort Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_PRED_FORMAT1 from
ExpectPredicateFormat1.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 2 (NOT 1, because Test Case 001 was not aborted on
fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicateFormat1, 002P) {
  EXPECT_EQ(TP_counter, 2); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1175
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicateFormat2.001 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 07.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "EXPECT_PRED_FORMAT2(pred_format2, val1, val2)", \n
 * which verifies pred_format2(val1,val2). It returns true if the predicate
pred_format2(val1,val2) returns true when applied to the given arguments, and
fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when
pred_format2(val1,val2) returns true, fail and does not abort when
pred_format2(val1,val2) returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred_format2(val1,val2). Use next
test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(ExpectPredicateFormat2, 001F) {

  TP_counter = 0;
  EXPECT_PRED_FORMAT2(IsEqual, 1, 1); // Test result PASSED
  TP_counter++;
  EXPECT_PRED_FORMAT2(IsEqual, 1,
                      2); // Test result FAILED, test case does not abort
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1175
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicateFormat2.002 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 07.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "EXPECT_PRED_FORMAT2(pred_format2, val1, val2)", \n
 * which verifies pred_format2(val1,val2). It returns true if the predicate
pred_format2(val1,val2) returns true when applied to the given arguments, and
fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectPredicateFormat2.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT fail will not abort
Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_PRED_FORMAT2 from
ExpectPredicateFormat2.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 2 (NOT 1, because Test Case 001 was not aborted on
fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicateFormat2, 002P) {
  EXPECT_EQ(TP_counter, 2); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1176
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicateFormat3.001 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 08.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "EXPECT_PRED_FORMAT3(pred_format3, val1, val2, val3)", \n
 * which verifies pred_format3(val1,val2,val3). It returns true if the predicate
pred_format3(val1,val2,val3) returns true when applied to the given arguments,
and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when
pred_format3(val1,val2,val3) returns true, fail and does not abort when
pred_format3(val1,val2,val3) returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of pred_format3(val1,val2,val3). Use
next test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(ExpectPredicateFormat3, 001F) {

  TP_counter = 0;
  EXPECT_PRED_FORMAT3(AssertSumIsEven3, 1, 1, 2); // Test result PASSED
  TP_counter++;
  EXPECT_PRED_FORMAT3(AssertSumIsEven3, 1, 1,
                      1); // Test result FAILED, test case does not abort
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1176
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicateFormat3.002 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 08.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "EXPECT_PRED_FORMAT3(pred_format3, val1, val2, val3)", \n
 * which verifies pred_format3(val1,val2,val3). It returns true if the predicate
pred_format3(val1,val2,val3) returns true when applied to the given arguments,
and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectPredicateFormat3.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT fail will not abort
Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_PRED_FORMAT3 from
ExpectPredicateFormat3.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 2 (NOT 1, because Test Case 001 was not aborted on
fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicateFormat3, 002P) {
  EXPECT_EQ(TP_counter, 2); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1177
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicateFormat4.001 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 08.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "EXPECT_PRED_FORMAT4(pred_format4, val1, val2, val3,
val4)", \n
 * which verifies pred_format4(val1,val2,val3,val4). It returns true if the
predicate pred_format4(val1,val2,val3,val4) returns true when applied to the
given arguments, and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when
pred_format4(val1,val2,val3,val4) returns true, fail and does not abort when
pred_format4(val1,val2,val3,val4) returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of
pred_format4(val1,val2,val3,val4). Use next test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(ExpectPredicateFormat4, 001F) {

  TP_counter = 0;
  EXPECT_PRED_FORMAT4(AssertSumIsEven4, 1, 1, 1, 1); // Test result PASSED
  TP_counter++;
  EXPECT_PRED_FORMAT4(AssertSumIsEven4, 1, 1, 1,
                      2); // Test result FAILED, test case does not abort
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1177
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicateFormat4.002 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 08.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "EXPECT_PRED_FORMAT4(pred_format4, val1, val2, val3,
val4)", \n
 * which verifies pred_format4(val1,val2,val3,val4). It returns true if the
predicate pred_format4(val1,val2,val3,val4) returns true when applied to the
given arguments, and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectPredicateFormat4.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT fail will not abort
Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_PRED_FORMAT4 from
ExpectPredicateFormat4.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 2 (NOT 1, because Test Case 001 was not aborted on
fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicateFormat4, 002P) {
  EXPECT_EQ(TP_counter, 2); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1178
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicateFormat5.001 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 08.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "EXPECT_PRED_FORMAT5(pred_format5, val1, val2, val3, val4,
val5)", \n
 * which verifies pred_format5(val1,val2,val3,val4,val5). It returns true if the
predicate pred_format5(val1,val2,val3,val4,val5) returns true when applied to
the given arguments, and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when
pred_format5(val1,val2,val3,val4,val5) returns true, fail and does not abort
when pred_format5(val1,val2,val3,val4,val5) returns false, and only a warning is
issued.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for false arguments of
pred_format5(val1,val2,val3,val4,val5). Use next test case to check this was
aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(ExpectPredicateFormat5, 001F) {

  TP_counter = 0;
  EXPECT_PRED_FORMAT5(AssertSumIsEven5, 1, 1, 1, 1, 2); // Test result PASSED
  TP_counter++;
  EXPECT_PRED_FORMAT5(AssertSumIsEven5, 1, 1, 1, 1,
                      1); // Test result FAILED, test case does not abort
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1178
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectPredicateFormat5.002 |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 08.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Tests the function "EXPECT_PRED_FORMAT5(pred_format5, val1, val2, val3, val4,
val5)", \n
 * which verifies pred_format5(val1,val2,val3,val4,val5). It returns true if the
predicate pred_format5(val1,val2,val3,val4,val5) returns true when applied to
the given arguments, and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectPredicateFormat5.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT fail will not abort
Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_PRED_FORMAT5 from
ExpectPredicateFormat5.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 2 (NOT 1, because Test Case 001 was not aborted on
fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectPredicateFormat5, 002P) {
  EXPECT_EQ(TP_counter, 2); // Check belongs to prev. test case.
                            // Test result PASSED
}
