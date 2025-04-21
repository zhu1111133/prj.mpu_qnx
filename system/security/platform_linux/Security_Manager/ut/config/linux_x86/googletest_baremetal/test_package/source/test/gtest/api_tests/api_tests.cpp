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
 * \Author RTR9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer 
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | NoneQualificationTest.EnvironmentDescribingMacrosP |
| :---------- | :--------------------------------------------------|
| Author      | Tran Tien Trung                                    |
| Last Change |                                                    |
| Review      |                                                    |

 * Test case using to print out GoogleTest Environment-Describing macros to build_and_execution_log.txt.
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Print out GoogleTest Environment-Describing macros to results file.
 * - <b>Test-Steps:</b>
 * 	- Using 'GTEST_LOG()' to print out the GoogleTest Environment-Describing macros.
 * - <b>Expected Result:</b>
 *  - Pass.
 *  \latexonly \newpage \endlatexonly
 */
TEST(NoneQualificationTest, EnvironmentDescribingMacrosP) 
{
  #if GTEST_HAS_CLONE
  GTEST_LOG_(INFO) << "GTEST_HAS_CLONE: " << (GTEST_HAS_CLONE);
  #else
  GTEST_LOG_(INFO) << "GTEST_HAS_CLONE: 0";
  #endif

  #if GTEST_HAS_EXCEPTIONS
  GTEST_LOG_(INFO) << "GTEST_HAS_EXCEPTIONS: " << (GTEST_HAS_EXCEPTIONS);
  #else
  GTEST_LOG_(INFO) << "GTEST_HAS_EXCEPTIONS: 0";
  #endif

  #if GTEST_USES_POSIX_RE
  GTEST_LOG_(INFO) << "GTEST_USES_POSIX_RE: " << (GTEST_USES_POSIX_RE);
  #else
  GTEST_LOG_(INFO) << "GTEST_USES_POSIX_RE: 0";
  #endif

  #if GTEST_HAS_PTHREAD
  GTEST_LOG_(INFO) << "GTEST_HAS_PTHREAD: 1";
  #else
  GTEST_LOG_(INFO) << "GTEST_HAS_PTHREAD: 0";
  #endif

  #if GTEST_HAS_RTTI
  GTEST_LOG_(INFO) << "GTEST_HAS_RTTI: " << (GTEST_HAS_RTTI);
  #else
  GTEST_LOG_(INFO) << "GTEST_HAS_RTTI: 0";
  #endif

  #if GTEST_HAS_STD_WSTRING
  GTEST_LOG_(INFO) << "GTEST_HAS_STD_WSTRING: 1";
  #else
  GTEST_LOG_(INFO) << "GTEST_HAS_STD_WSTRING: 0";
  #endif

  #if GTEST_HAS_SEH
  GTEST_LOG_(INFO) << "GTEST_HAS_SEH: " << (GTEST_HAS_SEH);
  #else
  GTEST_LOG_(INFO) << "GTEST_HAS_SEH: 0";
  #endif

  #if GTEST_HAS_STREAM_REDIRECTION
  GTEST_LOG_(INFO) << "GTEST_HAS_STREAM_REDIRECTION: " << (GTEST_HAS_STREAM_REDIRECTION);
  #else
  GTEST_LOG_(INFO) << "GTEST_HAS_STREAM_REDIRECTION: 0";
  #endif

  #if GTEST_LINKED_AS_SHARED_LIBRARY
  GTEST_LOG_(INFO) << "GTEST_LINKED_AS_SHARED_LIBRARY: " << (GTEST_LINKED_AS_SHARED_LIBRARY);
  #else
  GTEST_LOG_(INFO) << "GTEST_LINKED_AS_SHARED_LIBRARY: 0";
  #endif

  #if GTEST_CREATE_SHARED_LIBRARY
  GTEST_LOG_(INFO) << "GTEST_CREATE_SHARED_LIBRARY: " << (GTEST_CREATE_SHARED_LIBRARY);
  #else
  GTEST_LOG_(INFO) << "GTEST_CREATE_SHARED_LIBRARY: 0";
  #endif

  #ifdef GTEST_DEFAULT_DEATH_TEST_STYLE
  GTEST_LOG_(INFO) << "GTEST_DEFAULT_DEATH_TEST_STYLE: " << (GTEST_DEFAULT_DEATH_TEST_STYLE);
  #else
  GTEST_LOG_(INFO) << "GTEST_DEFAULT_DEATH_TEST_STYLE: 0";
  #endif
}

/** @brief
 *
 * \Author RTR9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer 
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | NoneQualificationTest.FeatureIndicatingMacrosP |
| :---------- | :----------------------------------------------|
| Author      | Tran Tien Trung                                |
| Last Change |                                                |
| Review      |                                                |

 * Test case using to print out GoogleTest Feature-Indicating macros to build_and_execution_log.txt.
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Print out GoogleTest Feature-Indicating macros to results file.
 * - <b>Test-Steps:</b>
 * 	- Using 'GTEST_LOG()' to print out the GoogleTest Feature-Indicating macros.
 * - <b>Expected Result:</b>
 *  - Pass.
 *  \latexonly \newpage \endlatexonly
 */
TEST(NoneQualificationTest, FeatureIndicatingMacrosP)
{
  #if GTEST_HAS_DEATH_TEST
  GTEST_LOG_(INFO) << "GTEST_HAS_DEATH_TEST: " << (GTEST_HAS_DEATH_TEST);
  #else
  GTEST_LOG_(INFO) << "GTEST_HAS_DEATH_TEST: UNDEFINED";
  #endif

  #if GTEST_HAS_TYPED_TEST
  GTEST_LOG_(INFO) << "GTEST_HAS_TYPED_TEST: " << (GTEST_HAS_TYPED_TEST);
  #else
  GTEST_LOG_(INFO) << "GTEST_HAS_TYPED_TEST: UNDEFINED";
  #endif

  #if GTEST_HAS_TYPED_TEST_P
  GTEST_LOG_(INFO) << "GTEST_HAS_TYPED_TEST_P: " << (GTEST_HAS_TYPED_TEST_P);
  #else
  GTEST_LOG_(INFO) << "GTEST_HAS_TYPED_TEST_P: UNDEFINED";
  #endif

  #if GTEST_IS_THREADSAFE
  GTEST_LOG_(INFO) << "GTEST_IS_THREADSAFE: 1";
  #else
  GTEST_LOG_(INFO) << "GTEST_IS_THREADSAFE: UNDEFINED";
  #endif

  #if GTEST_USES_POSIX_RE
  GTEST_LOG_(INFO) << "GTEST_USES_POSIX_RE: " << (GTEST_USES_POSIX_RE);
  #else
  GTEST_LOG_(INFO) << "GTEST_USES_POSIX_RE: UNDEFINED";
  #endif

  #if GTEST_USES_SIMPLE_RE
  GTEST_LOG_(INFO) << "GTEST_USES_SIMPLE_RE: " << (GTEST_USES_SIMPLE_RE);
  #else
  GTEST_LOG_(INFO) << "GTEST_USES_SIMPLE_RE: UNDEFINED";
  #endif
}

/** @brief
 *
 * \Author MRU
 * \Status NA
 * \Req __________pass
 * \Req SysRS_0037 \Req SysRS_0049 \Req SysRS_0095
 * \Req SysRS_0100 \Req SysRS_0107
 * \Req SysRS_0108 \Req SysRS_0109 \Req SysRS_0110
 * \Req SysRS_0111 \Req SysRS_0112
 * \Req SysRS_0052
 * \Req SysRS_0053 \Req SysRS_0054 \Req SysRS_0055
 * \Req SysRS_0056 \Req SysRS_0057 \Req SysRS_0058
 * \Req SysRS_0059
 * \Req SysRS_0120 \Req SysRS_0121
 * \Req SysRS_0122 \Req SysRS_0123 \Req SysRS_0124
 * \Req SysRS_0140
 * \Reviewer MRU
 * \hideinitializer
 *
 * These Requirements are not applicable in ANSI C or GTEST framework @Bosch!
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(NA, na_P){};

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1211
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestMacroTest.001  |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 20.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Test function TEST(TestSuiteName,TestName), \n
 * defines an individual test named TestName in the test suite TestSuiteName
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correctly: The TEST() function must be
called.
 * - <b>Test-Steps:</b>
 * 	- Increate the TP_counter if the TEST() function is called.
 * - <b>Expected Result:</b>
 *  - The Test suite name is TestMarcoTest and the test name is 001P.
 *  \latexonly \newpage \endlatexonly
 */

TEST(TestMacroTest, 001P) {
  const char *cname =
      ::testing::UnitTest::GetInstance()->current_test_info()->name();
  const char *ctestsuite = ::testing::UnitTest::GetInstance()
                               ->current_test_info()
                               ->test_suite_name();
  EXPECT_EQ("\"001P\"", ::testing::PrintToString(cname));
  EXPECT_EQ("\"TestMacroTest\"", ::testing::PrintToString(ctestsuite));
  TP_counter = 0;
  TP_counter++;
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1211
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestMacroTest.002  |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 20.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Test function TEST(TestSuiteName,TestName), \n
 * defines an individual test named TestName in the test suite TestSuiteName
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Run test TestMacroTest.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correctly: The TEST() function must be
called.
 * - <b>Test-Steps:</b>
 * 	- Check TP_counter value from TestMacroTest.001.
 * - <b>Expected Result:</b>
 *   - Pass.
 *   - Manual check: make sure the TestSuite TestMarcoTest.002P is run.
 *  \latexonly \newpage \endlatexonly
 */

TEST(TestMacroTest, 002P) { EXPECT_EQ(TP_counter, 1); }


/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0003
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | ExpectTest.ExpectNe |
| :---------- | :------------------ |
| Author      | Nguyen Hoang Duy    |
| Last Change | 09.07.2021          |
| Review      | HTR1HC, 10.08.2021  |

 * Tests the function "EXPECT_NE(val1, val2)", \n
 * which compares two values and returns true for value1 !== value2, and issue a
warning if not.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on inequality of
parameters, Fail on equality of parameters and proceed the test case with a
warning.
 * - <b>Test-Steps:</b>
 * 	- Test function for not equal integer.
 * 	- Test function for equal char.
 * 	- Test function for equal integer.
 * 	- Test function for equal null-pointer.
 * 	- Test function for equal pointer.
 * - <b>Expected Result:</b>
 *  - Passed for the first 4 Tests, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

// Tests EXPECT_NE.
TEST(ExpectTest, ExpectNeP) {
  EXPECT_NE(6, 7);

  EXPECT_NONFATAL_FAILURE(EXPECT_NE('a', 'a'),
                          "Expected: ('a') != ('a'), "
                          "actual: 'a' (97, 0x61) vs 'a' (97, 0x61)");
  EXPECT_NONFATAL_FAILURE(EXPECT_NE(2, 2), "2");
  char *const p0 = nullptr;
  EXPECT_NONFATAL_FAILURE(EXPECT_NE(p0, p0), "p0");

  void *pv1 = (void *)0x1234; // NOLINT
  char *const p1 = reinterpret_cast<char *>(pv1);
  EXPECT_NONFATAL_FAILURE(EXPECT_NE(p1, p1), "p1");
}



::testing::AssertionResult ResultIsEven(int n) {
  if ((n % 2) == 0)
    return ::testing::AssertionSuccess() << n << " is even";
  else
    return ::testing::AssertionFailure() << n << " is odd";
}

::testing::AssertionResult ResultIsEvenNoExplanation(int n) {
  if ((n % 2) == 0)
    return ::testing::AssertionSuccess();
  else
    return ::testing::AssertionFailure() << n << " is odd";
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0012
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | AssertionTest.AssertTrueWithAssertionResult |
| :---------- | :------------------------------------------ |
| Author      | Nguyen Hoang Duy                            |
| Last Change | 12.07.2021                                  |
| Review      | HTR1HC, 10.08.2021                          |

 * Tests the function "ASSERT_TRUE(bool condition)", \n
 * which compares actual value and returns true for actual value == true.
 * - <b>Assumptions:</b>
 *  -Tests ASSERT_TRUE(predicate) for predicates returning AssertionResult.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on true, fail and
abort on false of actual value.
 * - <b>Test-Steps:</b>
 * 	- Test function for AssertionResult value return from function call.
 * - <b>Expected Result:</b>
 *  - Passed for the all tests.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(AssertionTest, AssertTrueWithAssertionResultP) {
  ASSERT_TRUE(ResultIsEven(2));
  EXPECT_FATAL_FAILURE(ASSERT_TRUE(ResultIsEven(3)),
                       "Value of: ResultIsEven(3)\n"
                       "  Actual: false (3 is odd)\n"
                       "Expected: true");
  ASSERT_TRUE(ResultIsEvenNoExplanation(2));
  EXPECT_FATAL_FAILURE(ASSERT_TRUE(ResultIsEvenNoExplanation(3)),
                       "Value of: ResultIsEvenNoExplanation(3)\n"
                       "  Actual: false (3 is odd)\n"
                       "Expected: true");
}


/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0028
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | SUCCEED.001   |
| :---------- | :------------ |
| Author      | J. Ning       |
| Last Change | 16.08.2018    |
| Review      | RBR, 28.08.18 |

 * Tests the function "SUCCEED()", \n
 * which generate a success when it is called.
 *
 * - <b>Assumptions:</b>
 * 	- Implemented tests.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function calls and generate a success.
 * - <b>Test-Steps:</b>
 * 	- Insert in "TEST(SUCCEED, 001){SUCCEED();}"
 * - <b>Expected Result:</b>
 *  - Tests are executed and reported in std::cout.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(SUCCEED, 001P) {
  TP_counter = 0;
  SUCCEED() << "Succeeded."; // Generate a success. This does NOT make the
                             // overall test succeed.
  TP_counter++;
  // Test result PASSED
} // Note: SUCCEED() is purely documentary and currently doesn't generate any
// user-visible output. Thus, "Succeeded." is defined as output.

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0028
 * \Reviewer HTR1HC
 * \Origin Modified_Seneo
 *
 * \hideinitializer

| Testobject  | SUCCEED.002        |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 19.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Tests the function "SUCCEED()", \n
 * which generate a success when it is called.
 *
 * - <b>Assumptions:</b>
 * 	- Implemented tests.
 * - <b>Test-Preconditions:</b>
 * 	- Run test SUCCEED.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function calls and generate a success.
 * - <b>Test-Steps:</b>
 * 	- Check the TP_counter value from SUCCEED.001.
 * - <b>Expected Result:</b>
 *  - TP_counter equals 1
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(SUCCEED, 002P) { EXPECT_EQ(TP_counter, 1); }

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0029
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | FAIL.001      |
| :---------- | :------------ |
| Author      | J. Ning       |
| Last Change | 16.08.2018    |
| Review      | RBR, 28.08.18 |

 * Tests the function "FAIL()", \n
 * which generate a fatal failure when it is called, and test case has to be
aborted.
 *
 * - <b>Assumptions:</b>
 * 	- Implemented tests.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function calls and generate a fatal failure and test case
has to be aborted.
 * - <b>Test-Steps:</b>
 * 	- Insert in "TEST(T__CC, 001){SUCCEED();}"
 * - <b>Expected Result:</b>
 *  - Tests are executed and reported in std::cout.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(FAIL, 001F) {
  TP_counter = 0;
  // FAIL() generates a fatal failure,
  // it can control the flow.
  FAIL() << "API function FAIL() is called.";

  TP_counter++; // the warning is going to occur
} // Test result FAILED

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0029
 * \Reviewer HTR1HC
 * \Origin Modified_Seneo
 *
 * \hideinitialize
| Testobject  | FAIL.002           |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 19.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Tests the function "FAIL()", \n
 * which generate a fatal failure when it is called, and test case has to be
aborted.
 *
 * - <b>Assumptions:</b>
 * 	- Implemented tests.
 * - <b>Test-Preconditions:</b>
 * 	- Run test FAIL.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function calls and generate a fatal failure and test case
has to be aborted.
 * - <b>Test-Steps:</b>
 * 	- Check the TP_counter value from FAIL.001.
 * - <b>Expected Result:</b>
 *  	- TP_counter equal 0
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(FAIL, 002P) { EXPECT_EQ(TP_counter, 0); } // Test result FAILED.



/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0036
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | COUT.001      |
| :---------- | :------------ |
| Author      | J. Ning       |
| Last Change | 20.08.2018    |
| Review      | RBR, 28.08.18 |

 * Tests the function "std::cout", \n
 * which writes a text to the log.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function std::cout << "XXX" writes the Text "XXX" to the
log file.
 * - <b>Test-Steps:</b>
 * 	- Call function in a testcase.
 * - <b>Expected Result:</b>
 *  - Text "XXX" can be found in the log file.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(FinalResult, 001P) { std::cout << "XXX" << '\n'; }

