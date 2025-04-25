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

int global_integer = 0;

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1203
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | ExpectFatalFailureTest |
| :---------- | :--------------------- |
| Author      | Nguyen Hoang Duy       |
| Last Change | 14.07.2021             |
| Review      | HTR1HC, 10.08.2021     |

 * Tests the function "EXPECT_FATAL_FAILURE(statement, substring)", \n
 * which asserts that `statement` generates a fatal (e.g. `ASSERT_*`) failure in
the current thread whose message contains the given `substring`
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on matching between
return message from statement and substring, fail and abort on not maching.
 * - <b>Test-Steps:</b>
 *  - Tests that EXPECT_FATAL_FAILURE() can reference global variables.
 *  - Tests that EXPECT_FATAL_FAILURE() can reference local static variables.
 *  - Tests that EXPECT_FATAL_FAILURE() succeeds when there is exactly one fatal
failure and no non-fatal failure.
 *  - Tests that EXPECT_FATAL_FAILURE() fails when there is no fatal failure.
 *  - Tests that EXPECT_FATAL_FAILURE() fails when there are two fatal failures.
 *  - Tests that EXPECT_FATAL_FAILURE() fails when there is one non-fatal
failure.
 *  - Tests that EXPECT_FATAL_FAILURE() fails when the statement being tested
returns.
 *  - Tests that EXPECT_FATAL_FAILURE() fails when the statement being tested
throws.
 * - <b>Expected Result:</b>
 *  - Passed for the first 3 Tests, failed for the last 5 tests.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(ExpectFatalFailureTest, CanReferenceGlobalVariablesP) {
  global_integer = 0;
  EXPECT_FATAL_FAILURE(
      { ASSERT_EQ(1, global_integer) << "Expected fatal failure."; },
      "Expected fatal failure.");
}

TEST(ExpectFatalFailureTest, CanReferenceLocalStaticVariablesP) {
  static int n;
  n = 1;
  EXPECT_FATAL_FAILURE({ ASSERT_EQ(0, n) << "Expected fatal failure."; },
                       "Expected fatal failure.");
}

TEST(ExpectFatalFailureTest, SucceedsWhenThereIsOneFatalFailureP) {
  EXPECT_FATAL_FAILURE({ FAIL() << "Expected fatal failure."; },
                       "Expected fatal failure.");
}

TEST(ExpectFatalFailureTest, FailsWhenThereIsNoFatalFailureF) {
  printf("(expecting a failure)\n");
  EXPECT_FATAL_FAILURE({}, "");
}

void FatalFailure() { FAIL() << "Expected fatal failure."; }

TEST(ExpectFatalFailureTest, FailsWhenThereAreTwoFatalFailuresF) {
  printf("(expecting a failure)\n");
  EXPECT_FATAL_FAILURE(
      {
        FatalFailure();
        FatalFailure();
      },
      "");
}

TEST(ExpectFatalFailureTest, FailsWhenThereIsOneNonfatalFailureF) {
  printf("(expecting a failure)\n");
  EXPECT_FATAL_FAILURE({ ADD_FAILURE() << "Expected non-fatal failure."; }, "");
}

TEST(ExpectFatalFailureTest, FailsWhenStatementReturnsF) {
  printf("(expecting a failure)\n");
  EXPECT_FATAL_FAILURE({ return; }, "");
}


//\cond
#if GTEST_HAS_EXCEPTIONS

TEST(ExpectFatalFailureTest, FailsWhenStatementThrowsF) {
  printf("(expecting a failure)\n");
  try {
    EXPECT_FATAL_FAILURE({ throw 0; }, "");
  } catch (int) { // NOLINT
  }
}
//\cond
#endif // GTEST_HAS_EXCEPTIONS
//\endcond


/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1216
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | ExpectNonFatalFailureTest |
| :---------- | :------------------------ |
| Author      | Nguyen Hoang Duy          |
| Last Change | 22.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "EXPECT_NONFATAL_FAILURE(statement, substring)", \n
 * which asserts that `statement` generates a non fatal (e.g. `EXPECT_*`)
failure in the current thread whose message contains the given `substring`
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass on matching between
return message from statement and substring, fail and abort on not maching.
 * - <b>Test-Steps:</b>
 *  - Tests that EXPECT_NONFATAL_FAILURE() can reference global variables.
 *  - Tests that EXPECT_NONFATAL_FAILURE() can reference local static variables.
 *  - Tests that EXPECT_NONFATAL_FAILURE() succeeds when there is exactly one
non-fatal failure and no fatal failure.
 *  - Tests that EXPECT_NONFATAL_FAILURE() fails when there is no non-fatal
failure.
 *  - Tests that EXPECT_NONFATAL_FAILURE() fails when there are two non-fatal
failures.
 *  - Tests that EXPECT_NONFATAL_FAILURE() fails when there is one fatal
failure.
 *  - Tests that EXPECT_NONFATAL_FAILURE() fails when the statement being tested
returns.
 *  - Tests that EXPECT_NONFATAL_FAILURE() fails when the statement being tested
throws.
 * - <b>Expected Result:</b>
 *  - Passed for the first 3 Tests, failed for the last 5 tests.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(ExpectNonfatalFailureTest, CanReferenceGlobalVariablesP) {
  global_integer = 0;
  EXPECT_NONFATAL_FAILURE(
      { EXPECT_EQ(1, global_integer) << "Expected non-fatal failure."; },
      "Expected non-fatal failure.");
}

TEST(ExpectNonfatalFailureTest, CanReferenceLocalVariablesP) {
  int m = 0;
  static int n;
  n = 1;
  EXPECT_NONFATAL_FAILURE({ EXPECT_EQ(m, n) << "Expected non-fatal failure."; },
                          "Expected non-fatal failure.");
}

TEST(ExpectNonfatalFailureTest, SucceedsWhenThereIsOneNonfatalFailureP) {
  EXPECT_NONFATAL_FAILURE({ ADD_FAILURE() << "Expected non-fatal failure."; },
                          "Expected non-fatal failure.");
}

TEST(ExpectNonfatalFailureTest, FailsWhenThereIsNoNonfatalFailureF) {
  printf("(expecting a failure)\n");
  EXPECT_NONFATAL_FAILURE({}, "");
}

TEST(ExpectNonfatalFailureTest, FailsWhenThereAreTwoNonfatalFailuresF) {
  printf("(expecting a failure)\n");
  EXPECT_NONFATAL_FAILURE(
      {
        ADD_FAILURE() << "Expected non-fatal failure 1.";
        ADD_FAILURE() << "Expected non-fatal failure 2.";
      },
      "");
}

TEST(ExpectNonfatalFailureTest, FailsWhenThereIsOneFatalFailureF) {
  printf("(expecting a failure)\n");
  EXPECT_NONFATAL_FAILURE({ FAIL() << "Expected fatal failure."; }, "");
}

TEST(ExpectNonfatalFailureTest, FailsWhenStatementReturnsF) {
  printf("(expecting a failure)\n");
  EXPECT_NONFATAL_FAILURE({ return; }, "");
}

//\cond
#if GTEST_HAS_EXCEPTIONS
//\endcond
TEST(ExpectNonfatalFailureTest, FailsWhenStatementThrowsF) {
  printf("(expecting a failure)\n");
  try {
    EXPECT_NONFATAL_FAILURE({ throw 0; }, "");
  } catch (int) { // NOLINT
  }
}
//\cond
#endif // GTEST_HAS_EXCEPTIONS
//\endcond

void Subroutine() { EXPECT_EQ(42, 42); }

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1207
 * \Reviewer
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | NoFatalFailureTest.ExpectNoFatalFailure |
| :---------- | :-------------------------------------- |
| Author      | Nguyen Hoang Duy                        |
| Last Change | 19.07.2021                              |

 * Tests the function "EXPECT_NO_FATAL_FAILURE(statement)", \n
 * which `statement` doesn't generate any new fatal failures in the current
thread.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correctly: Pass when the statement
does not generate fatal failures and vice versa for fail
 * - <b>Test-Steps:</b>
 *  - Tests that EXPECT_NO_FATAL_FAILURE() pass when the statement does not
generate new fatal.
 *  - Tests that EXPECT_NO_FATAL_FAILURE() fail when the statement does generate
new fatal.
 *  - Tests that EXPECT_NO_FATAL_FAILURE() fail when the statement does generate
new non-fatal.
 * - <b>Expected Result:</b>
 *  - Passed for the all Tests.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(NoFatalFailureTest, ExpectNoFatalFailureP) {
  EXPECT_NO_FATAL_FAILURE(;);
  EXPECT_NO_FATAL_FAILURE(SUCCEED());
  EXPECT_NO_FATAL_FAILURE(Subroutine());
  EXPECT_NO_FATAL_FAILURE({ SUCCEED(); });
  EXPECT_NONFATAL_FAILURE(
      EXPECT_NO_FATAL_FAILURE(ADD_FAILURE() << "non-fatal failture"),
      "non-fatal failture");
  EXPECT_FATAL_FAILURE(EXPECT_NO_FATAL_FAILURE(FAIL() << "fatal failure"),
                       "fatal failure");
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1208
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | NoFatalFailureTest.AssertNoFatalFailureF |
| :---------- | :--------------------------------------- |
| Author      | Nguyen Hoang Duy                         |
| Last Change | 19.07.2021                               |
| Review      | HTR1HC, 10.08.2021                       |

 * Tests the function "ASSERT_NO_FATAL_FAILURE(statement)", \n
 * which `statement` doesn't generate any new fatal failures in the current
thread.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correctly: Pass when the statement
does not generate fatal failures and vice versa for fail
 * - <b>Test-Steps:</b>
 *  - Tests that ASSERT_NO_FATAL_FAILURE() pass when the statement does not
generate new fatal.
 *  - Tests that ASSERT_NO_FATAL_FAILURE() fail when the statement does generate
new fatal.
 *  - Tests that ASSERT_NO_FATAL_FAILURE() fail when the statement does generate
new non-fatal.
 * - <b>Expected Result:</b>
 *  - Passed for the 6 Tests, Failed for last test.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(NoFatalFailureTest, AssertNoFatalFailureF) {
  TP_counter = 0;
  // Result should pass
  ASSERT_NO_FATAL_FAILURE(;);
  TP_counter++;
  ASSERT_NO_FATAL_FAILURE(SUCCEED());
  TP_counter++;
  ASSERT_NO_FATAL_FAILURE(Subroutine());
  TP_counter++;
  ASSERT_NO_FATAL_FAILURE({ SUCCEED(); });
  TP_counter++;
  EXPECT_NONFATAL_FAILURE(
      ASSERT_NO_FATAL_FAILURE(ADD_FAILURE() << "non-fatal failure"),
      "non-fatal failure");
  TP_counter++;
  EXPECT_FATAL_FAILURE(ASSERT_NO_FATAL_FAILURE(FAIL() << "fatal failure"),
                       "fatal failure");
  TP_counter++;
  // Result should fail
  ASSERT_NO_FATAL_FAILURE(FAIL());
  TP_counter++;
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1208
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | NoFatalFailureTest.AssertNoFatalFailureP |
| :---------- | :--------------------------------------- |
| Author      | Nguyen Hoang Duy                         |
| Last Change | 23.07.2021                               |
| Review      | HTR1HC, 10.08.2021                       |

 * Tests the function "ASSERT_NO_FATAL_FAILURE(statement)", \n
 * which `statement` doesn't generate any new fatal failures in the current
thread.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run the test NoFatalFailureTest.AssertNoFatalFailureF
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correctly: Pass when the statement
does not generate fatal failures and vice versa for fail
 * - <b>Test-Steps:</b>
 *  - Check the TP_counter value from NoFatalFailureTest.AssertNoFatalFailureF.
 * - <b>Expected Result:</b>
 *  - Passed.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(NoFatalFailureTest, AssertNoFatalFailureP) { EXPECT_EQ(TP_counter, 6); }


/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________fail
 * \Req SysRS_0030
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AddFailure.001 |
| :---------- | :------------- |
| Author      | J. Ning        |
| Last Change | 27.08.2018     |
| Review      | RBR, 28.08.18  |

 * Tests the function "ADD_FAILURE()", \n
 * which generate a nonfatal failure and only a warning is issued.
 *
 * - <b>Assumptions:</b>
 * 	- Implemented tests.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function calls and generate a success.
 * - <b>Test-Steps:</b>
 * 	- Insert in "TEST(T_SUCCEED_CC, 001){ADD_FAILURE();}"
 * - <b>Expected Result:</b>
 *  - Tests are executed and reported in std::cout.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AddFailure, 001F) {
  TP_counter = 0;
  ADD_FAILURE()
      << "Failure is added."; // Added a failure and only a warning is issued.
  TP_counter++;
}

/** @brief
 *
 * \Author JNI
 * \Status done
 * \Req __________pass
 * \Req SysRS_0030
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AddFailure.002 |
| :---------- | :------------- |
| Author      | J. Ning        |
| Last Change | 27.08.2018     |
| Review      | RBR, 28.08.18  |

 * Tests the function "ADD_FAILURE()", \n
 * which generate a nonfatal failure and only a warning is issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AddFailure.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT	fail will not
abort Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter increased after call of ADD_FAILURE() from
AddFailure.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 1 (NOT 0, because Test Case 001 was not aborted on
fail).
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AddFailure, 002P) {
  EXPECT_EQ(TP_counter, 1); // Test result PASSED
                            // Check belongs to prev. test case.
}

/** @brief
 *
 * \Author HTR1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0030
 * \Reviewer
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | AddFailure.003 |
| :---------- | :------------- |
| Author      | HTR1HC         |
| Last Change | 07.07.2021     |
| Review      |                |

 * Tests the function "ADD_FAILURE()", \n
 * which generate a nonfatal failure and only a warning is issued and the
function run until the end
 *
 * - <b>Assumptions:</b>
 * 	- Implemented tests.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the "non failure" is raised with correct message.
 *  - The function contains the non failure call is running until the end
 * - <b>Test-Steps:</b>
 * 	- Call AddFailureHelper function which contains the non failure call
 * - <b>Expected Result:</b>
 *  - Expected "Intentional failure." text from nonfatal failure using
EXPECT_NONFATAL_FAILURE
 *  - The input parameter "aborted" is "false", which proves the
AddFailureHelper running until the end
 *  \latexonly \newpage \endlatexonly
 */

void AddFailureHelper(bool *aborted) {
  *aborted = true;
  ADD_FAILURE() << "Intentional failure.";
  *aborted = false;
}

// Tests ADD_FAILURE.
TEST(AddFailure, 003P) {
  bool aborted = true;
  EXPECT_NONFATAL_FAILURE(AddFailureHelper(&aborted), "Intentional failure.");
  EXPECT_FALSE(aborted);
}

/** @brief
 *
 * \Author HTR1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0030
 * \Reviewer
 * \Origin Modified_Google
 *
 * \hideinitializer


| Testobject  | AddFailureAt.001 |
| :---------- | :--------------- |
| Author      | HTR1HC           |
| Last Change | 07.07.2021       |
| Review      |                  |

 * Tests the function "ADD_FAILURE_AT()", \n
 * which generate a nonfatal failure with file name and line number
 *
 * - <b>Assumptions:</b>
 * 	- Implemented tests.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the "non failure" is trigged with correct message. The message
contains file name and file number as input in APi parameters
 * - <b>Test-Steps:</b>
 * 	- Call ADD_FAILURE_AT with specified "foo.cc" and line number "42"
 * - <b>Expected Result:</b>
 *  - Manual review: Expected the text in output console with correct failure
file name "foo.cc"
 *  - Manual review: Expected the text in output console with correct failure
lien number "42"
 *  \latexonly \newpage \endlatexonly
 */

// Tests ADD_FAILURE_AT.
TEST(AddFailureAt, 001F) {
  // Verifies that ADD_FAILURE_AT does generate a nonfatal failure and
  // the failure message contains the user-streamed part.
  //  ADD_FAILURE_AT("foo.cc", 42) << "Wrong!", "Wrong!");
  ADD_FAILURE_AT("foo.cc", 42);
}

/** @brief
 *
 * \Author HTR1HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1225
 * \Reviewer
 * \Origin Modified_Google
 *
 * \hideinitializer


| Testobject  | AddFailureAt.001 |
| :---------- | :--------------- |
| Author      | HTR1HC           |
| Last Change | 12.07.2021       |
| Review      |                  |

 * Tests the function "ADD_FAILURE_AT()", \n
 * which generate a nonfatal failure with file name and line number
 *
 * - <b>Assumptions:</b>
 * 	- Implemented tests.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the "non failure" is trigged with correct message.
 * - <b>Test-Steps:</b>
 * 	- Call ADD_FAILURE_AT with specified "foo.cc" and line number "42" with
corresponding messange "Wrong!" and "Failed".
 *  - Call ADD_FAILURE_AT with specified "foo.cc" and line number "42" with no
user stream message.
 * - <b>Expected Result:</b>
 *  - Expected the failure stream contain message part "Wrong!"
 *  - Expected the failure stream contain message part "Failed!"
 *  \latexonly \newpage \endlatexonly
 */

// Tests ADD_FAILURE_AT.
TEST(AddFailureAt, 001P) {
  // Verifies that ADD_FAILURE_AT does generate a nonfatal failure and
  // the failure message contains the user-streamed part.
  EXPECT_NONFATAL_FAILURE(ADD_FAILURE_AT("foo.cc", 42) << "Wrong!", "Wrong!");

  // Verifies that the user-streamed part is optional.
  EXPECT_NONFATAL_FAILURE(ADD_FAILURE_AT("foo.cc", 42), "Failed");

  // Unfortunately, we cannot verify that the failure message contains
  // the right file path and line number the same way, as
  // EXPECT_NONFATAL_FAILURE() doesn't get to see the file path and
  // line number.  Instead, we do that in googletest-output-test_.cc.
}
