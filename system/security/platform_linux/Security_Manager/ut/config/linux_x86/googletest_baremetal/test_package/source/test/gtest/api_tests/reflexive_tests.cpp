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

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1186
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | DoubleTest.ReflexiveF |
| :---------- | :-------------------- |
| Author      | OD81HC                |
| Last Change | 15.07.2021            |
| Review      | HTR1HC, 10.08.2021    |

 * Tests the function "EXPECT_DOUBLE_EQ(double1, double2)", \n
 * which verifies the equality of two doubles. It returns true if two doubles
are equal, and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when two doubles
are equal, otherwise, fail and does not abort, only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard doubles, defined values).
 * 	- Test function for not equal (double1, double2). Use next test case to
check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the 3 first Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(DoubleTest, ReflexiveF) {
  TP_counter = 0;
  EXPECT_DOUBLE_EQ(0.0, 0.0); // Test result PASSED
  TP_counter++;
  EXPECT_DOUBLE_EQ(1.1, 1.1); // Test result PASSED
  TP_counter++;
  EXPECT_DOUBLE_EQ(-1.1, -1.1); // Test result PASSED
  TP_counter++;
  EXPECT_DOUBLE_EQ(
      0.0,
      1.1); // Test result FAILED, test case proceeds, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1186
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | DoubleTest.ReflexiveP |
| :---------- | :-------------------- |
| Author      | OD81HC                |
| Last Change | 15.07.2021            |
| Review      | HTR1HC, 10.08.2021    |

 * Tests the function "EXPECT_DOUBLE_EQ(double1, double2)", \n
 * which verifies the equality of two doubles. It returns true if two doubles
are equal, and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test DoubleTest.ReflexiveF
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT fail will not abort
Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_DOUBLE_EQ from
DoubleTest.ReflexiveF.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 3, because Test Case DoubleTest.ReflexiveF was
not aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */

TEST(DoubleTest, ReflexiveP) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1187
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | EqualTest.ReflexiveF |
| :---------- | :------------------- |
| Author      | OD81HC               |
| Last Change | 15.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "EXPECT_EQ(int1, int2)", \n
 * which verifies the equality of two integers. It returns true if two integers
are equal, and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on when two integers
are equal, otherwise, fail and does not abort, only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Test function for standard values (standard integers, defined values).
 * 	- Test function for not equal (int1, int2). Use next test case to check
this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the 3 first Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(EqualTest, ReflexiveF) {
  TP_counter = 0;
  EXPECT_EQ(0, 0); // Test result PASSED
  TP_counter++;
  EXPECT_EQ(1, 1); // Test result PASSED
  TP_counter++;
  EXPECT_EQ(-1, -1); // Test result PASSED
  TP_counter++;
  EXPECT_EQ(
      0, 1); // Test result FAILED, test case proceeds, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1187
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | EqualTest.ReflexiveP |
| :---------- | :------------------- |
| Author      | OD81HC               |
| Last Change | 15.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Tests the function "EXPECT_EQ(int1, int2)", \n
 * which verifies the equality of two integers. It returns true if two integers
are equal, and fails otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test EqualTest.ReflexiveF
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT fail will not abort
Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_EQ from
EqualTest.ReflexiveF.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 3, because Test Case EqualTest.ReflexiveF was
not aborted on fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */

TEST(EqualTest, ReflexiveP) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
                            // Test result PASSED
}
