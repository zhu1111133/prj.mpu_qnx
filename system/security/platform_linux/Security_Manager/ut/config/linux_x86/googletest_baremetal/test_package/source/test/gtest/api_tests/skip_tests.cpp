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

using ::testing::Test;

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________skip
 * \Req SysRS_1204
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | GtestSkipTest.001  |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 15.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Tests the function "GTEST_SKIP()", \n
 * can be used in individual test cases or in the `SetUp()` methods of classes
derived from either `::testing::Environment` or `::testing::Test`.

For example:
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: test case after
GTEST_SKIP() would be skiped.
 * - <b>Test-Steps:</b>
 * 	- Skip single failed test.
 * - <b>Expected Result:</b>
 *  - Skip fail testcase after GTEST_SKIP().
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(GtestSkipTest, 001S) {
  GTEST_SKIP() << "skipping single test";

  EXPECT_EQ(0, 1); // The warning is going to occur
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________skip
 * \Req SysRS_1204
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | GtestSkipClassTest.001 |
| :---------- | :--------------------- |
| Author      | Nguyen Hoang Duy       |
| Last Change | 15.07.2021             |
| Review      | HTR1HC, 10.08.2021     |

 * Tests the function "GTEST_SKIP()", \n
 * can be used in individual test cases or in the `SetUp()` methods of classes
derived from either `::testing::Environment` or `::testing::Test`.

For example:
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: test case after
GTEST_SKIP() would be skipped.
 * - <b>Test-Steps:</b>
 * 	- Skip test in the Setup(), all TEST_F() will be skipped
 * - <b>Expected Result:</b>
 *  - Skip fail testcase after GTEST_SKIP().
 *
 *  \latexonly \newpage \endlatexonly
 */

class GtestSkipClassTest : public Test {
protected:
  void SetUp() override { GTEST_SKIP() << "skipping all tests for this class"; }
};

TEST_F(GtestSkipClassTest, 001S) { EXPECT_EQ(5, 7); }

TEST_F(GtestSkipClassTest, 002S) { EXPECT_EQ(99, 100); }
