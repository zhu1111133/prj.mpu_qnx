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
/** @file parametrized_tests.cpp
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

/** \brief
 * TestPClass, TestPCheckClass, TestPFailClass and TEST_P_counter is used for
 * testing the TEST_P
 *
 * \Author Nguyen Hoang Duy
 * \Status done
 * \Req SysRS_1213
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 */
class TestPClass : public ::testing::TestWithParam<int> {};
class TestPCheckClass : public ::testing::TestWithParam<int> {};
class TestPFailClass : public ::testing::TestWithParam<int> {};
int TEST_P_counter = 0;

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1213
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestPClass.001     |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 21.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Test function TEST_P(TestFixtureName, TestName), \n
 * defines an individual value-parameterized test named TestName that uses the
test fixture class TestFixtureName. The test suite name is TestFixtureName.
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define TestPClass class that inherits ::testing::TestWithParam<T>
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correctly: TEST_P() defines individual
value-parameterized test corresponding the param defined in
INSTANTIATE_TEST_SUITE_P,
 *                                         and TEST_P() call without a
corresponding INSTANTIATE_TEST_SUITE_P call would be fail.
 * - <b>Test-Steps:</b>
 * 	- Instantiate param with INSTANTIATE_TEST_SUITE_P
 * 	- Increate the TEST_P_counter for each param.
 * - <b>Expected Result:</b>
 *   - Googletest generates 2 test suite corresponding to given 2 params.
 *   - Make sure the 2 following tests run: TestPTesting/TestPClass.001P/0 and
TestPTesting/TestPClass.001P/1
 *  \latexonly \newpage \endlatexonly
 */

TEST_P(TestPClass, 001P) {
  const char *name =
      ::testing::UnitTest::GetInstance()->current_test_info()->name();
  const char *ctestsuite = ::testing::UnitTest::GetInstance()
                               ->current_test_info()
                               ->test_suite_name();
  EXPECT_EQ("\"TestPTesting/TestPClass\"",
            ::testing::PrintToString(ctestsuite));
  if (GetParam() == 3) {
    EXPECT_EQ("\"001P/0\"", ::testing::PrintToString(name));
    TEST_P_counter += 1;
  } else if (GetParam() == 5) {
    EXPECT_EQ("\"001P/1\"", ::testing::PrintToString(name));
    TEST_P_counter += 2;
  } else {
    TEST_P_counter++;
  }
}
INSTANTIATE_TEST_SUITE_P(TestPTesting, TestPClass, ::testing::Values(3, 5));

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1213
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestPCheckClass.002 |
| :---------- | :------------------ |
| Author      | Nguyen Hoang Duy    |
| Last Change | 21.07.2021          |
| Review      | HTR1HC, 10.08.2021  |

 * Test function TEST_P(TestFixtureName, TestName), \n
 * defines an individual value-parameterized test named TestName that uses the
test fixture class TestFixtureName. The test suite name is TestFixtureName.
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Run the test TestPClass.001
 * 	- Define TestPCheckClass class that inherits ::testing::TestWithParam<T>
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correctly: TEST_P() defines individual
value-parameterized test corresponding the param defined in
INSTANTIATE_TEST_SUITE_P,
 *                                         and TEST_P() call without a
corresponding INSTANTIATE_TEST_SUITE_P call would be fail.
 * - <b>Test-Steps:</b>
 * 	- Check the TEST_P_counter value from TestPClass.001
 * - <b>Expected Result:</b>
 *   - Pass
 *  \latexonly \newpage \endlatexonly
 */

TEST_P(TestPCheckClass, 002P) { EXPECT_EQ(TEST_P_counter, 3); }
INSTANTIATE_TEST_SUITE_P(TestPCheckTesting, TestPCheckClass, ::testing::Values(1));

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1213
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestPFailClass.003 |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 21.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Test function TEST_P(TestFixtureName, TestName), \n
 * defines an individual value-parameterized test named TestName that uses the
test fixture class TestFixtureName. The test suite name is TestFixtureName.
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define TestPFailClass class that inherits ::testing::TestWithParam<T>
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correctly: TEST_P() defines individual
value-parameterized test corresponding the param defined in
INSTANTIATE_TEST_SUITE_P,
 *                                         and TEST_P() call without a
corresponding INSTANTIATE_TEST_SUITE_P call would be fail.
 * - <b>Test-Steps:</b>
 * 	- Create empty TEST_P and do not call INSTANTIATE_TEST_SUITE_P.
 * - <b>Expected Result:</b>
 *   - Fail when do not call INSTANTIATE_TEST_SUITE_P
 *  \latexonly \newpage \endlatexonly
 */

TEST_P(TestPFailClass, 003F) {}

/** \brief
 * UninstantiatedParameterizedTestClass is used for testing
 * GTEST_ALLOW_UNINSTANTIATED_PARAMETERIZED_TEST
 *
 * \Author Nguyen Hoang Duy
 * \Status done
 * \Req SysRS_1214
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 */
class UninstantiatedParameterizedTestClass
    : public ::testing::TestWithParam<int> {};

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1214
 * \Reviewer
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | UninstantiatedParameterizedTestClass.001 |
| :---------- | :--------------------------------------- |
| Author      | Nguyen Hoang Duy                         |
| Last Change | 21.07.2021                               |
| Review      | HTR1HC, 10.08.2021                       |

 * Test function GTEST_ALLOW_UNINSTANTIATED_PARAMETERIZED_TEST(TestSuiteName),
\n
 * allows the value-parameterized test suite TestSuiteName to be uninstantiated
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define UninstantiatedParameterizedTestClass class that inherits
::testing::TestWithParam<T>
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: every TEST_P call without a
corresponding INSTANTIATE_TEST_SUITE_P call causes a failing test in the test
suite GoogleTestVerification.
 *    GTEST_ALLOW_UNINSTANTIATED_PARAMETERIZED_TEST suppresses this failure for
the given test suite.
 * - <b>Test-Steps:</b>
 * 	- Create empty TEST_P and do not call INSTANTIATE_TEST_SUITE_P.
 * 	- Call GTEST_ALLOW_UNINSTANTIATED_PARAMETERIZED_TEST.
 * - <b>Expected Result:</b>
 *   - Test suite will be not instantiated.
 *  \latexonly \newpage \endlatexonly
 */

TEST_P(UninstantiatedParameterizedTestClass, 001P) {}
GTEST_ALLOW_UNINSTANTIATED_PARAMETERIZED_TEST(
    UninstantiatedParameterizedTestClass);


/** \brief
 * This is a class which will be instantiated on runtime.
 *
 * \Author DST
 * \Status done
 * \Req SysRS_0089
 * \Reviewer RBR
 *
 */
class InstantiationClass : public testing::TestWithParam<int> {};

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0089
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | InstantiationClass.001 |
| :---------- | :--------------------- |
| Author      | D. Stolp               |
| Last Change | 29.10.2018             |

 * Test if gtest can execute tests at runtime (with instantiation)
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can instantiate tests at runtime
 * - <b>Test-Steps:</b>
 * 		-Instantiate the test case with specific parameters (list from
0-9)
 * 		-Get the specific parameters at runtime.
 * 		-The test will be executed 10 times. Everytime with the next
specific parameter
 * - <b>Expected Result:</b>
 *  - 1st. test = 0
 *  - 2nd. test = 1
 *  - 3rd. test = 2
 *  - 4th. test = 3
 *  - 5th. test = 4
 *  - 6th. test = 5
 *  - 7th. test = 6
 *  - 8th. test = 7
 *  - 9th. test = 8
 *  - 10th. test = 9
 *  \latexonly \newpage \endlatexonly
 */
TEST_P(InstantiationClass, 001P) {
  static int ctr = 0;
  EXPECT_EQ(ctr, GetParam());
  ctr++;
}

/** \brief
 * This is the specific instantiation for test InstantiationClass.
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0089
 * \Reviewer RBR
 *
 */
INSTANTIATE_TEST_SUITE_P(MyGroup, InstantiationClass, testing::Range(0, 10), testing::PrintToStringParamName());