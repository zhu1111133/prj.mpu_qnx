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

//\cond
#if GTEST_HAS_DEATH_TEST
//\endcond
void NormalExit(int x) {
  if (x == 0) {
    std::cerr << "Success\n";
    exit(0);
  } else if (x == 9) {
    abort();
  } else {
    std::cerr << "Error\n";
    exit(1);
  }
}

/** @brief
 *
 * \Author MRU
 * \Status done
 * \Req __________pass
 * @Note No requirements available. See googletest documentation for usage
instructions.
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | MyDeathTestLegacy |
| :---------- | :---------------- |
| Author      | M. Ruebesam       |
| Last Change | 29.10.2019        |
| Review      | RBR, 29.10.19     |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct.
 * - <b>Test-Steps:</b>
 * 	- Run tests NormalExit001P, NormalExit002P, NormalExit003F,
NormalExit004F, DeathExit001P, DeathExit002F.
 * - <b>Expected Result:</b>
 *  - Passed for the Tests ending with "P", failed for the others.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(MyDeathTestLegacy, NormalExit001P) {
  EXPECT_EXIT(NormalExit(0), ::testing::ExitedWithCode(0), "Success");
}
TEST(MyDeathTestLegacy, NormalExit002P) {
  ASSERT_EXIT(NormalExit(5), ::testing::ExitedWithCode(1), "Error");
}
TEST(MyDeathTestLegacy, NormalExit003F) {
  EXPECT_EXIT(NormalExit(5), ::testing::ExitedWithCode(0), "Error");
}
TEST(MyDeathTestLegacy, NormalExit004F) {
  EXPECT_EXIT(NormalExit(5), ::testing::ExitedWithCode(1), "test");
}

TEST(MyDeathTestLegacy, DeathExit001P) { ASSERT_DEATH(NormalExit(9), ".*"); }
TEST(MyDeathTestLegacy, DeathExit002F) { EXPECT_DEATH(NormalExit(0), "Error"); }
//\cond
#endif // GTEST_HAS_DEATH_TEST
//\endcond


//\cond
#if GTEST_HAS_DEATH_TEST
//\endcond

using testing::internal::AlwaysFalse;
using testing::internal::AlwaysTrue;

void DieWithMessage(const ::std::string &message) {
  fprintf(stderr, "%s", message.c_str());
  fflush(stderr); // Make sure the text is printed before the process exits.

  // We call _exit() instead of exit(), as the former is a direct
  // system call and thus safer in the presence of threads.  exit()
  // will invoke user-defined exit-hooks, which may do dangerous
  // things that conflict with death tests.
  //
  // Some compilers can recognize that _exit() never returns and issue the
  // 'unreachable code' warning for code following this function, unless
  // fooled by a fake condition.
  if (AlwaysTrue())
    _exit(1);
}

void DieInside(const ::std::string &function) {
  DieWithMessage("death inside " + function + "().");
}

// Death in debug, not option.
int DieInDebugElse12(int *sideeffect) {
  if (sideeffect)
    *sideeffect = 12;
//\cond
#ifndef NDEBUG
  DieInside("DieInDebugElse12");
#endif // NDEBUG \
       //\endcond
  return 12;
}
/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1206
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | ConditionalDeathMacrosDeathTest.001 |
| :---------- | :---------------------------------- |
| Author      | Nguyen Hoang Duy                    |
| Last Change | 16.07.2021                          |
| Review      | HTR1HC, 10.08.2021                  |

 * Test the function ASSERT_DEATH_IF_SUPPORTED(statement, matcher), \n
 * if death tests are supported, behaves the same as ASSERT_DEATH. Otherwise,
verifies nothing. For example:
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct.
 * - <b>Test-Steps:</b>
 * 	- Tests that ASSERT_DEATH_IF_SUPPORTED trigger failures when death tests
are available on the system.
 * - <b>Expected Result:</b>
 *  	- Passed for the Tests ending with "P", failed for the others.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(ConditionalDeathMacrosDeathTest, 001P) {
  // death test - match matcher
  ASSERT_DEATH_IF_SUPPORTED(DieInside("CondDeathTestAssertMacro"),
                            "death inside CondDeathTestAssertMacro");

  // death test - do not match matcher
  EXPECT_FATAL_FAILURE(ASSERT_DEATH_IF_SUPPORTED(
                           DieInside("CondDeathTestAssertMacro"), "not-match"),
                       "");
  //  non-death test - match matcher
  EXPECT_FATAL_FAILURE(ASSERT_DEATH_IF_SUPPORTED(;, ""), "");
  // non-death test - do not match matcher
  EXPECT_FATAL_FAILURE(ASSERT_DEATH_IF_SUPPORTED(;, "not-match"), "");
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1215
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | ConditionalDeathMacrosDeathTest.003 |
| :---------- | :---------------------------------- |
| Author      | Nguyen Hoang Duy                    |
| Last Change | 21.07.2021                          |
| Review      | HTR1HC, 10.08.2021                  |

 * Test the function EXPECT_DEATH_IF_SUPPORTED(statement, matcher), \n
 * if death tests are supported, behaves the same as EXPECT_DEATH. Otherwise,
verifies nothing. For example:
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: Pass when statement is dead
and the stderr match the matcher.
 * - <b>Test-Steps:</b>
 * 	- Tests that EXPECT_DEATH_IF_SUPPORTED trigger failures when death tests
are available on the system.
 * - <b>Expected Result:</b>
 *  	- Passed for the Tests ending with "P", failed for the others.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(ConditionalDeathMacrosDeathTest, 003P) {
  // death test - match matcher
  EXPECT_DEATH_IF_SUPPORTED(DieInside("CondDeathTestAssertMacro"),
                            "death inside CondDeathTestAssertMacro");
  // death test - do not match matcher
  EXPECT_NONFATAL_FAILURE(
      EXPECT_DEATH_IF_SUPPORTED(DieInside("CondDeathTestAssertMacro"),
                                "not-match"),
      "");
  //  non-death test - match matcher
  EXPECT_NONFATAL_FAILURE(EXPECT_DEATH_IF_SUPPORTED(;, ""), "");
  // non-death test - do not match matcher
  EXPECT_NONFATAL_FAILURE(EXPECT_DEATH_IF_SUPPORTED(;, "not-match"), "");
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1228
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | TestAssertDebugDeath.001 |
| :---------- | :----------------------- |
| Author      | Ho Tuan Linh             |
| Last Change | 05.08.2021               |
| Review      | HTR1HC, 10.08.2021       |

 * Test the function ASSERT_DEBUG_DEATH(statement, matcher), \n
 * In debug mode, behaves the same as `EXPECT_DEATH`. When not in debug mode
(i.e. `NDEBUG` is defined), just executes `statement`.
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct, that is, you can stream a
message to it: in debug mode and in option mode.
 * - <b>Test-Steps:</b>
 *  - Tests that ASSERT_DEBUG_DEATH works as expected, that is, you can stream a
message to it:
 *      + In debug mode, it: Asserts on death and Has no side effect.
 *      + In option mode, it: Has side effects but does not assert.
 *  - Checks that the assignment occurs in option mode (sideeffect).
 *  - Checks that the assignment does not occur in dbg mode (no sideeffect).
 * - <b>Expected Result:</b>
 *  - Passed for the all test case.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(TestAssertDebugDeath, 001P) {
  int sideeffect = 0;
  ASSERT_DEBUG_DEATH(DieInDebugElse12(&sideeffect), "death.*DieInDebugElse12")
      << "Must accept a streamed message";
//\cond
#ifdef NDEBUG
  //\endcond
  // Checks that the assignment occurs in option mode (sideeffect).
  EXPECT_EQ(12, sideeffect);
//\cond
#else
  //\endcond
  // Checks that the assignment does not occur in dbg mode (no sideeffect).
  EXPECT_EQ(0, sideeffect);
//\cond
#endif
  //\endcond
}
#ifndef NDEBUG
void AssertDebugDeathHelper(bool *aborted) {
  *aborted = true;
  GTEST_LOG_(INFO) << "Before ASSERT_DEBUG_DEATH";
  ASSERT_DEBUG_DEATH(GTEST_LOG_(INFO) << "In ASSERT_DEBUG_DEATH"; return, "")
      << "This is expected to fail.";
  GTEST_LOG_(INFO) << "After ASSERT_DEBUG_DEATH";
  *aborted = false;
}
/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1228
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | TestAssertDebugDeath.002 |
| :---------- | :----------------------- |
| Author      | Ho Tuan Linh             |
| Last Change | 05.08.2021               |
| Review      | HTR1HC, 10.08.2021       |

 * Test the function ASSERT_DEBUG_DEATH(statement, matcher), \n
 * In debug mode, behaves the same as `EXPECT_DEATH`. When not in debug mode
(i.e. `NDEBUG` is defined), just executes `statement`.
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: in debug mode aborts the
function on failure.
 * - <b>Test-Steps:</b>
 *  - Define marco AssertDebugDeathHelper()
 *  - Tests that ASSERT_DEBUG_DEATH in debug mode aborts the function on
failure.
 * - <b>Expected Result:</b>
 *  - Passed for the all test case.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(TestAssertDebugDeath, 002P) {
  static bool aborted;
  aborted = false;
  EXPECT_FATAL_FAILURE(AssertDebugDeathHelper(&aborted), "");
  EXPECT_TRUE(aborted);
}
#endif //NDEBUG
//\cond
#else  // !GTEST_HAS_DEATH_TEST
//\endcond

void FuncWithAssert(int *n) {
  ASSERT_DEATH_IF_SUPPORTED(return;, "");
  (*n)++;
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1206
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | ConditionalDeathMacrosDeathTest.002 |
| :---------- | :---------------------------------- |
| Author      | Nguyen Hoang Duy                    |
| Last Change | 16.07.2021                          |
| Review      | HTR1HC, 10.08.2021                  |

 * Test the function ASSERT_DEATH_IF_SUPPORTED(statement, matcher), \n
 * if death tests are supported, behaves the same as ASSERT_DEATH. Otherwise,
verifies nothing. For example:
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct.
 * - <b>Test-Steps:</b>
 * 	- Tests that ASSERT_DEATH_IF_SUPPORTED does not return from the current
function (as ASSERT_DEATH does) if death tests are not supported
 * - <b>Expected Result:</b>
 *  	- Passed for the Tests ending with "P", failed for the others.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ConditionalDeathMacrosTest, 002P) {
  int n = 0;
  FuncWithAssert(&n);
  ASSERT_DEATH_IF_SUPPORTED({ exit(1); }, "");
  EXPECT_EQ(1, n);
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1215
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | ConditionalDeathMacrosDeathTest.004 |
| :---------- | :---------------------------------- |
| Author      | Nguyen Hoang Duy                    |
| Last Change | 21.07.2021                          |
| Review      | HTR1HC, 10.08.2021                  |

 * Test the function EXPECT_DEATH_IF_SUPPORTED(statement, matcher), \n
 * if death tests are supported, behaves the same as EXPECT_DEATH. Otherwise,
verifies nothing. For example:
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct.
 * - <b>Test-Steps:</b>
 * 	- Tests that EXPECT_DEATH_IF_SUPPORTED does not return from the current
function (as EXPECT_DEATH does) if death tests are not supported
 * - <b>Expected Result:</b>
 *  	- Passed for the Tests ending with "P", failed for the others.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ConditionalDeathMacrosTest, 004P) {
  EXPECT_DEATH_IF_SUPPORTED({ exit(1); }, "");
  EXPECT_DEATH_IF_SUPPORTED(;, "");
  EXPECT_EQ(1, 1);
}

//\cond
#endif // !GTEST_HAS_DEATH_TEST


//\cond
#if GTEST_HAS_DEATH_TEST
//\endcond

void NonExit() { std::cerr << "NonExit\n"; }

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1182
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit001F |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 20.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit001F with statement NonExit().
 * - <b>Expected Result:</b>
 *  - FAILED when passing a non-exit function.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit001F) { EXPECT_DEATH(NonExit(), "NonExit"); }

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1182
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit002F |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 21.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit002F with statement NonExit().
 * - <b>Expected Result:</b>
 *  - FAILED when passing a non-exit function and string-out is not matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit002F) { EXPECT_DEATH(NonExit(), "Exit"); }

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1182
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit003F |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 21.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit003F with statement
NormalExit(none_zero_code).
 * - <b>Expected Result:</b>
 *  - FAILED when passing an exit function but string-out is not matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit003F) { EXPECT_DEATH(NormalExit(1), "Error1"); }

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1182
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

|Testobject|MyDeathTest.DeathExit001P|
 | 					    | MyDeathTest.DeathExit002P
| |             | MyDeathTest.DeathExit003P | | :---------- |
:------------------------ | | Author      | OD81HC                    | | Last
Change | 21.07.2021                | | Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit001P, DeathExit002P, DeathExit003P with
statement NormalExit(none_zero_code).
 * - <b>Expected Result:</b>
 *  - PASSED: passing an exit function and string-out is matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit001P) { EXPECT_DEATH(NormalExit(1), ""); }
TEST(MyDeathTest, DeathExit002P) { EXPECT_DEATH(NormalExit(5), "Error"); }
TEST(MyDeathTest, DeathExit003P) { EXPECT_DEATH(NormalExit(9), ".*"); }

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1182
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit004F |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 21.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * 	- Fail and does not abort when the statement is a none-exit function,
returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit004F with statement NonExit(). Use next
test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 3 Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit004F) {
  TP_counter = 0;
  EXPECT_DEATH(NormalExit(1), ""); // Test result PASSED
  TP_counter++;
  EXPECT_DEATH(NormalExit(5), "Error"); // Test result PASSED
  TP_counter++;
  EXPECT_DEATH(NormalExit(9), ".*"); // Test result PASSED
  TP_counter++;
  EXPECT_DEATH(NonExit(), "Exit"); // Test result FAILED, test case proceeds,
                                   // only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1182
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit004P |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 21.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test MyDeathTest.DeathExit004F
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * 	- Fail and does not abort when the statement is a none-exit function,
returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit004P.
 * 	- Test TP_counter was increased after fail of DeathExit004F from
MyDeathTest.DeathExit004F.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 3, because Test Case DeathExit_004_F was not
aborted on fail).
 *  - PASSED
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit004P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1182
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit005F |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 21.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * 	- Fail and does not abort when the statement is an exit function but
string-out is not matched, returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit005F with statement
NormalExit(none_zero_code) but string-out is not matched. Use next test case to
check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 3 Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit005F) {
  TP_counter = 0;
  EXPECT_DEATH(NormalExit(1), ""); // Test result PASSED
  TP_counter++;
  EXPECT_DEATH(NormalExit(5), "Error"); // Test result PASSED
  TP_counter++;
  EXPECT_DEATH(NormalExit(9), ".*"); // Test result PASSED
  TP_counter++;
  EXPECT_DEATH(NormalExit(1), "Error1"); // Test result FAILED, test case
                                         // proceeds, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1182
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit005P |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 21.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test MyDeathTest.DeathExit005F
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * 	- Fail and does not abort when the statement is an exit function but
string-out is not matched, returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit005P.
 * 	- Test TP_counter was increased after fail of DeathExit005F from
MyDeathTest.DeathExit005F.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 3, because Test Case DeathExit005F was not
aborted on fail).
 *  - PASSED
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit005P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1192
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit010F |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 21.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit010F with statement NonExit().
 * - <b>Expected Result:</b>
 *  - FAILED when passing a non-exit function.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit010F) { ASSERT_DEATH(NonExit(), "NonExit"); }

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1192
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit020F |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 21.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit020F with statement NonExit().
 * - <b>Expected Result:</b>
 *  - FAILED when passing a non-exit function and string-out is not matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit020F) { ASSERT_DEATH(NonExit(), "Exit"); }

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1192
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit030F |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 21.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit030F with statement
NormalExit(none_zero_code).
 * - <b>Expected Result:</b>
 *  - FAILED when passing an exit function but string-out is not matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit030F) { ASSERT_DEATH(NormalExit(1), "Error1"); }

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1192
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

|Testobject|MyDeathTest.DeathExit010P|
 | 					    | MyDeathTest.DeathExit020P
| |             | MyDeathTest.DeathExit030P | | :---------- |
:------------------------ | | Author      | OD81HC                    | | Last
Change | 21.07.2021                | | Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit010P, DeathExit020P, DeathExit030P with
statement NormalExit(none_zero_code).
 * - <b>Expected Result:</b>
 *  - PASSED: passing an exit function and string-out is matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit010P) { ASSERT_DEATH(NormalExit(1), ""); }
TEST(MyDeathTest, DeathExit020P) { ASSERT_DEATH(NormalExit(5), "Error"); }
TEST(MyDeathTest, DeathExit030P) { ASSERT_DEATH(NormalExit(9), ".*"); }

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1192
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit040F |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 21.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * 	- Fail and abort when the statement is a none-exit function, returns
false.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit040F with statement NonExit(). Use next
test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 3 Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit040F) {
  TP_counter = 0;
  ASSERT_DEATH(NormalExit(1), ""); // Test result PASSED
  TP_counter++;
  ASSERT_DEATH(NormalExit(5), "Error"); // Test result PASSED
  TP_counter++;
  ASSERT_DEATH(NormalExit(9), ".*"); // Test result PASSED
  TP_counter++;
  ASSERT_DEATH(NonExit(), "Exit"); // Test result FAILED, and abort.
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1192
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit040P |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 21.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test MyDeathTest.DeathExit040F
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * 	- Fail and abort when the statement is a none-exit function, returns
false.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit040P.
 * 	- Test TP_counter was not increased after fail of DeathExit040F from
MyDeathTest.DeathExit040F.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 3 (NOT 4, because Test Case DeathExit040F was aborted
on fail).
 *  - PASSED
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit040P) {
  EXPECT_EQ(TP_counter, 3); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1192
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit050F |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 21.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * 	- Fail and abort when the statement is an exit function but string-out
is not matched, returns false.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit050F with statement
NormalExit(none_zero_code) but string-out is not matched. Use next test case to
check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 3 Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit050F) {
  TP_counter = 0;
  ASSERT_DEATH(NormalExit(1), ""); // Test result PASSED
  TP_counter++;
  ASSERT_DEATH(NormalExit(5), "Error"); // Test result PASSED
  TP_counter++;
  ASSERT_DEATH(NormalExit(9), ".*"); // Test result PASSED
  TP_counter++;
  ASSERT_DEATH(NormalExit(1), "Error1"); // Test result FAILED, and abort.
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1192
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.DeathExit050P |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 21.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "DEATH TEST", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test MyDeathTest.DeathExit050F
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_DEATH passed on
when the statement argument is causes the process to terminate with none zero
exit, it is the code returned by process.
 * 	- Fail and abort when the statement is an exit function but string-out
is not matched, returns false.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.DeathExit050P.
 * 	- Test TP_counter was not increased after fail of DeathExit050F from
MyDeathTest.DeathExit050F.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 3 (NOT 4, because Test Case DeathExit050F was aborted
on fail).
 *  - PASSED
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, DeathExit050P) {
  EXPECT_EQ(TP_counter, 3); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1188
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit001F |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit001F with statement NonExit().
 * - <b>Expected Result:</b>
 *  - FAILED when passing a non-exit function.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit001F) {
  EXPECT_EXIT(NonExit(), ::testing::ExitedWithCode(0), "NonExit");
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1188
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit002F |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit002F with statement NonExit().
 * - <b>Expected Result:</b>
 *  - FAILED when passing a non-exit function and string-out is not matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit002F) {
  EXPECT_EXIT(NonExit(), ::testing::ExitedWithCode(0), "Exit");
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1188
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit003F |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit003F with statement
NormalExit(exit_code).
 * - <b>Expected Result:</b>
 *  - FAILED when passing an exit function but string-out is not matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit003F) {
  EXPECT_EXIT(NormalExit(1), ::testing::ExitedWithCode(1), "Error1");
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1188
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

|Testobject|MyDeathTest.NormalExit001P|
 |             | MyDeathTest.NormalExit002P |
 | :---------- | :------------------------- |
 | Author      | OD81HC                     |
 | Last Change | 22.07.2021                 |
 | Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit001P, NormalExit002P with statement
NormalExit(exit_code).
 * - <b>Expected Result:</b>
 *  - PASSED: passing an exit function and string-out is matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit001P) {
  EXPECT_EXIT(NormalExit(0), ::testing::ExitedWithCode(0), "Success");
}
TEST(MyDeathTest, NormalExit002P) {
  EXPECT_EXIT(NormalExit(5), ::testing::ExitedWithCode(1), "Error");
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1188
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit004F |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * 	- Fail and does not abort when the statement is a none-exit function,
returns false.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit004F with statement NonExit(). Use
next test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 2 Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit004F) {
  TP_counter = 0;
  EXPECT_EXIT(NormalExit(0), ::testing::ExitedWithCode(0),
              "Success"); // Test result PASSED
  TP_counter++;
  EXPECT_EXIT(NormalExit(5), ::testing::ExitedWithCode(1),
              "Error"); // Test result PASSED
  TP_counter++;
  EXPECT_EXIT(NonExit(), ::testing::ExitedWithCode(0),
              "Exit"); // Test result FAILED, test case proceeds, only a warning
                       // is issued.
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1188
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit004P |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test MyDeathTest.NormalExit004F
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * 	- Fail and does not abort when the statement is a none-exit function,
returns false.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit004P.
 * 	- Test TP_counter was increased after fail of NormalExit004F from
MyDeathTest.NormalExit004F.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 3 (NOT 2, because Test Case NormalExit004F was not
aborted on fail).
 *  - PASSED
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit004P) {
  EXPECT_EQ(TP_counter, 3); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1188
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit005F |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * 	- Fail and does not abort when the statement is an exit function but
string-out is not matched, returns false.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit005F with statement
NormalExit(exit_code) but string-out is not matched. Use next test case to check
this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 2 Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit005F) {
  TP_counter = 0;
  EXPECT_EXIT(NormalExit(0), ::testing::ExitedWithCode(0),
              "Success"); // Test result PASSED
  TP_counter++;
  EXPECT_EXIT(NormalExit(5), ::testing::ExitedWithCode(1),
              "Error"); // Test result PASSED
  TP_counter++;
  EXPECT_EXIT(NormalExit(1), ::testing::ExitedWithCode(1),
              "Error1"); // Test result FAILED, test case proceeds, only a
                         // warning is issued.
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1188
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit005P |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test MyDeathTest.NormalExit005F
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function EXPECT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * 	- Fail and does not abort when the statement is an exit function but
string-out is not matched, returns false.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit005P.
 * 	- Test TP_counter was increased after fail of NormalExit005F from
MyDeathTest.NormalExit005F.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 3 (NOT 2, because Test Case NormalExit005F was not
aborted on fail).
 *  - PASSED
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit005P) {
  EXPECT_EQ(TP_counter, 3); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1193
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit010F |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit010F with statement NonExit().
 * - <b>Expected Result:</b>
 *  - FAILED when passing a non-exit function.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit010F) {
  ASSERT_EXIT(NonExit(), ::testing::ExitedWithCode(0), "NonExit");
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1193
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit020F |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit020F with statement NonExit().
 * - <b>Expected Result:</b>
 *  - FAILED when passing a non-exit function and string-out is not matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit020F) {
  ASSERT_EXIT(NonExit(), ::testing::ExitedWithCode(0), "Exit");
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1193
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit030F |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit030F with statement
NormalExit(exit_code).
 * - <b>Expected Result:</b>
 *  - FAILED when passing an exit function but string-out is not matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit030F) {
  ASSERT_EXIT(NormalExit(1), ::testing::ExitedWithCode(1), "Error1");
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1193
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

|Testobject|MyDeathTest.NormalExit010P|
 |             | MyDeathTest.NormalExit020P |
 | :---------- | :------------------------- |
 | Author      | OD81HC                     |
 | Last Change | 22.07.2021                 |
 | Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit010P, NormalExit020P with statement
NormalExit(exit_code).
 * - <b>Expected Result:</b>
 *  - PASSED: passing an exit function and string-out is matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit010P) {
  ASSERT_EXIT(NormalExit(0), ::testing::ExitedWithCode(0), "Success");
}
TEST(MyDeathTest, NormalExit020P) {
  ASSERT_EXIT(NormalExit(5), ::testing::ExitedWithCode(1), "Error");
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1193
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit040F |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * 	- Fail and abort when the statement is a none-exit function, returns
false.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit040F with statement NonExit(). Use
next test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 2 Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit040F) {
  TP_counter = 0;
  ASSERT_EXIT(NormalExit(0), ::testing::ExitedWithCode(0),
              "Success"); // Test result PASSED
  TP_counter++;
  ASSERT_EXIT(NormalExit(5), ::testing::ExitedWithCode(1),
              "Error"); // Test result PASSED
  TP_counter++;
  ASSERT_EXIT(NonExit(), ::testing::ExitedWithCode(0),
              "Exit"); // Test result FAILED, and abort.
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1193
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit040P |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test MyDeathTest.NormalExit040F
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * 	- Fail and abort when the statement is a none-exit function, returns
false.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit040P.
 * 	- Test TP_counter was not increased after fail of NormalExit040F from
MyDeathTest.NormalExit040F.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 2 (NOT 3, because Test Case NormalExit040F was aborted
on fail).
 *  - PASSED
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit040P) {
  EXPECT_EQ(TP_counter, 2); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1193
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit050F |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * 	- Fail and abort when the statement is an exit function but string-out
is not matched, returns false.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit050F with statement
NormalExit(exit_code) but string-out is not matched. Use next test case to check
this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 2 Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit050F) {
  TP_counter = 0;
  ASSERT_EXIT(NormalExit(0), ::testing::ExitedWithCode(0),
              "Success"); // Test result PASSED
  TP_counter++;
  ASSERT_EXIT(NormalExit(5), ::testing::ExitedWithCode(1),
              "Error"); // Test result PASSED
  TP_counter++;
  ASSERT_EXIT(NormalExit(1), ::testing::ExitedWithCode(1),
              "Error1"); // Test result FAILED, and abort.
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1193
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.NormalExit050P |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 22.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the exit functionality of an application.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test MyDeathTest.NormalExit050F
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function ASSERT_EXIT passed on
when the statement argument causes the process to terminate with an exit status
that satisfies predicate argument, and produces stderr output that matches
matcher argument.
 * 	- Fail and abort when the statement is an exit function but string-out
is not matched, returns false.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.NormalExit050P.
 * 	- Test TP_counter was not increased after fail of NormalExit050F from
MyDeathTest.NormalExit050F.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 2 (NOT 3, because Test Case NormalExit050F was aborted
on fail).
 *  - PASSED
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, NormalExit050P) {
  EXPECT_EQ(TP_counter, 2); // Check belongs to prev. test case.
                            // Test result PASSED
}

//\cond
#if !NDEBUG
//\endcond

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1231
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.ExpectDebugDeath001F |
| :---------- | :------------------------------- |
| Author      | OD81HC                           |
| Last Change | 03.08.2021                       |
| Review      | HTR1HC, 10.08.2021               |

 * Tests the function "DEATH TEST" in debug mode, \n
 * which can be used to test the exit functionality of an application with debug
mode.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: In debug mode, API function
EXPECT_DEBUG_DEATH passed on when the statement argument is causes the process
to terminate with none zero exit, it is the code returned by process.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.ExpectDebugDeath001F with statement NonExit().
 * - <b>Expected Result:</b>
 *  - FAILED when passing a non-exit function.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, ExpectDebugDeath001F) {
  EXPECT_DEBUG_DEATH(NonExit(), "NonExit");
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1231
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.ExpectDebugDeath002F |
| :---------- | :------------------------------- |
| Author      | OD81HC                           |
| Last Change | 03.08.2021                       |
| Review      | HTR1HC, 10.08.2021               |

 * Tests the function "DEATH TEST" in debug mode, \n
 * which can be used to test the exit functionality of an application with debug
mode.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: In debug mode, API function
EXPECT_DEBUG_DEATH passed on when the statement argument is causes the process
to terminate with none zero exit, it is the code returned by process.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.ExpectDebugDeath002F with statement NonExit().
 * - <b>Expected Result:</b>
 *  - FAILED when passing a non-exit function and string-out is not matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, ExpectDebugDeath002F) {
  EXPECT_DEBUG_DEATH(NonExit(), "Exit");
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1231
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.ExpectDebugDeath003F |
| :---------- | :------------------------------- |
| Author      | OD81HC                           |
| Last Change | 03.08.2021                       |
| Review      | HTR1HC, 10.08.2021               |

 * Tests the function "DEATH TEST" in debug mode, \n
 * which can be used to test the exit functionality of an application with debug
mode.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: In debug mode, API function
EXPECT_DEBUG_DEATH passed on when the statement argument is causes the process
to terminate with none zero exit, it is the code returned by process.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.ExpectDebugDeath003F with statement
NormalExit(none_zero_code).
 * - <b>Expected Result:</b>
 *  - FAILED when passing an exit function but string-out is not matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, ExpectDebugDeath003F) {
  EXPECT_DEBUG_DEATH(NormalExit(1), "Error1");
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1231
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

|Testobject|MyDeathTest.ExpectDebugDeath001P|
 | 				 |MyDeathTest.ExpectDebugDeath002P|
 |             | MyDeathTest.ExpectDebugDeath003P |
 | :---------- | :------------------------------- |
 | Author      | OD81HC                           |
 | Last Change | 03.08.2021                       |
 | Review      | HTR1HC, 10.08.2021               |

 * Tests the function "DEATH TEST" in debug mode, \n
 * which can be used to test the exit functionality of an application with debug
mode.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: In debug mode, API function
EXPECT_DEBUG_DEATH passed on when the statement argument is causes the process
to terminate with none zero exit, it is the code returned by process.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.ExpectDebugDeath001P, ExpectDebugDeath002P,
ExpectDebugDeath003P with statement NormalExit(none_zero_code).
 * - <b>Expected Result:</b>
 *  - PASSED: passing an exit function and string-out is matched.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, ExpectDebugDeath001P) {
  EXPECT_DEBUG_DEATH(NormalExit(1), "");
}
TEST(MyDeathTest, ExpectDebugDeath002P) {
  EXPECT_DEBUG_DEATH(NormalExit(5), "Error");
}
TEST(MyDeathTest, ExpectDebugDeath003P) {
  EXPECT_DEBUG_DEATH(NormalExit(9), ".*");
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1231
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.ExpectDebugDeath004F |
| :---------- | :------------------------------- |
| Author      | OD81HC                           |
| Last Change | 03.08.2021                       |
| Review      | HTR1HC, 10.08.2021               |

 * Tests the function "DEATH TEST" in debug mode, \n
 * which can be used to test the exit functionality of an application with debug
mode.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: In debug mode, API function
EXPECT_DEBUG_DEATH passed on when the statement argument is causes the process
to terminate with none zero exit, it is the code returned by process.
 * 	- Fail and does not abort when the statement is a none-exit function,
returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.ExpectDebugDeath004F with statement NonExit().
Use next test case to check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 3 Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, ExpectDebugDeath004F) {
  TP_counter = 0;
  EXPECT_DEBUG_DEATH(NormalExit(1), ""); // Test result PASSED
  TP_counter++;
  EXPECT_DEBUG_DEATH(NormalExit(5), "Error"); // Test result PASSED
  TP_counter++;
  EXPECT_DEBUG_DEATH(NormalExit(9), ".*"); // Test result PASSED
  TP_counter++;
  EXPECT_DEBUG_DEATH(NonExit(), "Exit"); // Test result FAILED, test case
                                         // proceeds, only a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1231
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.ExpectDebugDeath004P |
| :---------- | :------------------------------- |
| Author      | OD81HC                           |
| Last Change | 03.08.2021                       |
| Review      | HTR1HC, 10.08.2021               |

 * Tests the function "DEATH TEST" in debug mode, \n
 * which can be used to test the exit functionality of an application with debug
mode.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test MyDeathTest.ExpectDebugDeath004F
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: In debug mode, API function
EXPECT_DEBUG_DEATH passed on when the statement argument is causes the process
to terminate with none zero exit, it is the code returned by process.
 * 	- Fail and does not abort when the statement is a none-exit function,
returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.ExpectDebugDeath004P.
 * 	- Test TP_counter was increased after fail of ExpectDebugDeath004F from
MyDeathTest.ExpectDebugDeath004F.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 3, because Test Case ExpectDebugDeath004F was
not aborted on fail).
 *  - PASSED
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, ExpectDebugDeath004P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1231
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.ExpectDebugDeath005F |
| :---------- | :------------------------------- |
| Author      | OD81HC                           |
| Last Change | 03.08.2021                       |
| Review      | HTR1HC, 10.08.2021               |

 * Tests the function "DEATH TEST" in debug mode, \n
 * which can be used to test the exit functionality of an application with debug
mode.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: In debug mode, API function
EXPECT_DEBUG_DEATH passed on when the statement argument is causes the process
to terminate with none zero exit, it is the code returned by process.
 * 	- Fail and does not abort when the statement is an exit function but
string-out is not matched, returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.ExpectDebugDeath005F with statement
NormalExit(none_zero_code) but string-out is not matched. Use next test case to
check this was aborted.
 * - <b>Expected Result:</b>
 *  - Passed for the first 3 Test, failed for the last one.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, ExpectDebugDeath005F) {
  TP_counter = 0;
  EXPECT_DEBUG_DEATH(NormalExit(1), ""); // Test result PASSED
  TP_counter++;
  EXPECT_DEBUG_DEATH(NormalExit(5), "Error"); // Test result PASSED
  TP_counter++;
  EXPECT_DEBUG_DEATH(NormalExit(9), ".*"); // Test result PASSED
  TP_counter++;
  EXPECT_DEBUG_DEATH(NormalExit(1),
                     "Error1"); // Test result FAILED, test case proceeds, only
                                // a warning is issued
  TP_counter++;
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1231
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MyDeathTest.ExpectDebugDeath005P |
| :---------- | :------------------------------- |
| Author      | OD81HC                           |
| Last Change | 03.08.2021                       |
| Review      | HTR1HC, 10.08.2021               |

 * Tests the function "DEATH TEST" in debug mode, \n
 * which can be used to test the exit functionality of an application with debug
mode.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test MyDeathTest.ExpectDebugDeath005F
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: In debug mode, API function
EXPECT_DEBUG_DEATH passed on when the statement argument is causes the process
to terminate with none zero exit, it is the code returned by process.
 * 	- Fail and does not abort when the statement is an exit function but
string-out is not matched, returns false, and only a warning is issued.
 * - <b>Test-Steps:</b>
 * 	- Run tests MyDeathTest.ExpectDebugDeath005P.
 * 	- Test TP_counter was increased after fail of ExpectDebugDeath005F from
MyDeathTest.ExpectDebugDeath005F.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 4 (NOT 3, because Test Case ExpectDebugDeath005F was
not aborted on fail).
 *  - PASSED
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MyDeathTest, ExpectDebugDeath005P) {
  EXPECT_EQ(TP_counter, 4); // Check belongs to prev. test case.
                            // Test result PASSED
}

//\cond
#endif // NDEBUG

#endif // GTEST_HAS_DEATH_TEST
//\endcond
