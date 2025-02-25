#!/usr/bin/env python
#
# Copyright 2009 Google Inc. All Rights Reserved.
#
# Redistribution and use in source and binary forms, with or without
# modification, are permitted provided that the following conditions are
# met:
#
#     * Redistributions of source code must retain the above copyright
# notice, this list of conditions and the following disclaimer.
#     * Redistributions in binary form must reproduce the above
# copyright notice, this list of conditions and the following disclaimer
# in the documentation and/or other materials provided with the
# distribution.
#     * Neither the name of Google Inc. nor the names of its
# contributors may be used to endorse or promote products derived from
# this software without specific prior written permission.
#
# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
# "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
# LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
# A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
# OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
# SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
# LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
# DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
# THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
# (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
# OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

"""Verifies that test shuffling works."""
import unittest

import framework.framework as GTestFramework
import framework.utils.gtest_test_utils as GTestUtils

GTestFramework.init("gtest_shuffle")

TEST_FILTER = "A*.A:A*.B:C*"

ALL_TESTS = []
ACTIVE_TESTS = []
FILTERED_TESTS = []
SHARDED_TESTS = []

SHUFFLED_ALL_TESTS = []
SHUFFLED_ACTIVE_TESTS = []
SHUFFLED_FILTERED_TESTS = []
SHUFFLED_SHARDED_TESTS = []


def AlsoRunDisabledTestsFlag():
    return "--gtest_also_run_disabled_tests"


def FilterFlag(test_filter):
    return "--gtest_filter=%s" % (test_filter,)


def RepeatFlag(n):
    return "--gtest_repeat=%s" % (n,)


def ShuffleFlag():
    return "--gtest_shuffle"


def RandomSeedFlag(n):
    return "--gtest_random_seed=%s" % (n,)


def RunAndReturnOutput(extra_env, args) -> str:
    """Runs the test program and returns its output."""

    (_, stdout) = GTestFramework.create_executor().execute(args, extra_env)
    return stdout


def GetTestsForAllIterations(extra_env, args):
    """Runs the test program and returns a list of test lists.

    Args:
      extra_env: a map from environment variables to their values
      args: command line flags to pass to googletest-shuffle-test_

    Returns:
      A list where the i-th element is the list of tests run in the i-th
      test iteration.
    """

    test_iterations = []
    for line in RunAndReturnOutput(extra_env, args).split("\n"):
        if line.startswith("----"):
            tests = []
            test_iterations.append(tests)
        elif line.strip():
            tests.append(line.strip())  # 'TestCaseName.TestName'

    return test_iterations


def GetTestCases(tests):
    """Returns a list of test cases in the given full test names.

    Args:
      tests: a list of full test names

    Returns:
      A list of test cases from 'tests', in their original order.
      Consecutive duplicates are removed.
    """

    test_cases = []
    for test in tests:
        test_case = test.split(".")[0]
        if not test_case in test_cases:
            test_cases.append(test_case)

    return test_cases


def CalculateTestLists():
    """Calculates the list of tests run under different flags."""

    if not ALL_TESTS:
        ALL_TESTS.extend(GetTestsForAllIterations({}, [AlsoRunDisabledTestsFlag()])[0])

    if not ACTIVE_TESTS:
        ACTIVE_TESTS.extend(GetTestsForAllIterations({}, [])[0])

    if not FILTERED_TESTS:
        FILTERED_TESTS.extend(
            GetTestsForAllIterations({}, [FilterFlag(TEST_FILTER)])[0]
        )

    if not SHUFFLED_ALL_TESTS:
        SHUFFLED_ALL_TESTS.extend(
            GetTestsForAllIterations(
                {}, [AlsoRunDisabledTestsFlag(), ShuffleFlag(), RandomSeedFlag(1)]
            )[0]
        )

    if not SHUFFLED_ACTIVE_TESTS:
        SHUFFLED_ACTIVE_TESTS.extend(
            GetTestsForAllIterations({}, [ShuffleFlag(), RandomSeedFlag(1)])[0]
        )

    if not SHUFFLED_FILTERED_TESTS:
        SHUFFLED_FILTERED_TESTS.extend(
            GetTestsForAllIterations(
                {}, [ShuffleFlag(), FilterFlag(TEST_FILTER), RandomSeedFlag(1)]
            )[0]
        )


@unittest.skipUnless(
    GTestFramework.get_config().is_options_tests_supported(),
    "Platform doesn't support options tests",
)
class GTestShuffleUnitTest(GTestUtils.TestCase):
    """Tests test shuffling."""

    def setUp(self):
        """
        - Run the execution file with --gtest_also_run_disabled flag. Use output to get the name of the all the test (including disabled test).
        - Run the execution file . Use output to get the name of the active test.
        - Run the execution file with --gtest_filter='A*.A:A*.B:C*'. Use output to get the name of the filtered test.
        - Run the execution file with --gtest_also_run_disabled flag and --gtest_shuffle. Use output to get the name of the all the test after the shuffle (including disabled test).
        - Run the execution file with --gtest_shuffle. Use output to get the name of the active test after the shuffle.
        - Run the execution file with --gtest_filter='A*.A:A*.B:C*' and --gtest_shuffle. Use output to get the name of the filtered test after the shuffle.
        """
        CalculateTestLists()

    """
  @brief
 *
 * \Author DOL9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0112
 * \Reviewer OD81HC
 * \Origin Bosch
 * \hideinitializer

| Testobject  | testShufflePreservesNumberOfTestsP       |
| :---------- | :----------------------------------------|
| Author      | DOL9HC                                   |
| Last Change | 08.12.2021                               |
| Review      | OD81HC, 13.12.2021                       |

 * Test for the API function "myTestExecutable.exe --gtest_shuffle":
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run the' setUp' function to get the list of all declared tests, active tests, and filtered tests.
 * - <b>Test-Goal:</b>
 * 	- Number of all tests declared, active tests, and filtered tests before and after the shuffle is the same.
 * - <b>Test-Steps:</b>
 *  - The function compares the number of tests before the shuffle with the number of tests after the shuffle.
 *  - The function compares the number of all tests, active tests, and tests with a filter.
 * - <b>Expected Result:</b>
 *  - OK.
 *  - Manual check: make sure the testShufflePreservesNumberOfTestsP is runnable.
 *
 *  \latexonly \newpage \endlatexonly
  """

    def testShufflePreservesNumberOfTestsP(self):
        self.assertEqual(len(ALL_TESTS), len(SHUFFLED_ALL_TESTS))
        self.assertEqual(len(ACTIVE_TESTS), len(SHUFFLED_ACTIVE_TESTS))
        self.assertEqual(len(FILTERED_TESTS), len(SHUFFLED_FILTERED_TESTS))

    """
  @brief
 *
 * \Author DOL9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0112
 * \Reviewer OD81HC
 * \Origin Bosch
 * \hideinitializer

| Testobject  | testShuffleChangesTestOrderP      |
| :---------- | :---------------------------------|
| Author      | DOL9HC                            |
| Last Change | 08.12.2021                        |
| Review      | OD81HC, 13.12.2021                |

 * Test for the API function "myTestExecutable.exe --gtest_shuffle":
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run the 'setUp' function to get the list of all declared tests, active tests, and filtered tests.
 * - <b>Test-Goal:</b>
 * 	- Compare the order of test after the shuffle different from the order before the shuffle.
 * - <b>Test-Steps:</b>
 *  - The function compares the tests after the shuffle with the tests before the shuffle.
 *  - The function compares the number of all test cases, active tests, and tests with a filter.
 * - <b>Expected Result:</b>
 *  - OK.
 *  - Manual check: make sure the testShuffleChangesTestOrderP is runnable.
 *
 *  \latexonly \newpage \endlatexonly
  """

    def testShuffleChangesTestOrderP(self):
        self.assertTrue(SHUFFLED_ALL_TESTS != ALL_TESTS, SHUFFLED_ALL_TESTS)
        self.assertTrue(SHUFFLED_ACTIVE_TESTS != ACTIVE_TESTS, SHUFFLED_ACTIVE_TESTS)
        self.assertTrue(
            SHUFFLED_FILTERED_TESTS != FILTERED_TESTS, SHUFFLED_FILTERED_TESTS
        )

    """
  @brief
 *
 * \Author DOL9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0112
 * \Reviewer OD81HC
 * \Origin Bosch
 * \hideinitializer

| Testobject  | testShuffleChangesTestCaseOrderP       |
| :---------- | :--------------------------------------|
| Author      | DOL9HC                                 |
| Last Change | 08.12.2021                             |
| Review      | OD81HC, 13.12.2021                     |

 * Test for the API function "myTestExecutable.exe --gtest_shuffle":
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run the 'setUp' function to get the list of all declared tests, active tests, and filtered tests.
 * - <b>Test-Goal:</b>
 * 	- Compare the order of the test case after the shuffle different from the order before the shuffle.
 * - <b>Test-Steps:</b>
 *  - The function gets the list of test cases after the shuffle and compares it with the list of test case before the shuffle.
 *  - The function compares the list of all tests (include disabled tests), active tests, and tests with a filter.
 * - <b>Expected Result:</b>
 *  - OK.
 *  - Manual check: make sure the testShuffleChangesTestCaseOrderP is runnable.
 *
 *  \latexonly \newpage \endlatexonly
  """

    def testShuffleChangesTestCaseOrderP(self):
        self.assertTrue(
            GetTestCases(SHUFFLED_ALL_TESTS) != GetTestCases(ALL_TESTS),
            GetTestCases(SHUFFLED_ALL_TESTS),
        )
        self.assertTrue(
            GetTestCases(SHUFFLED_ACTIVE_TESTS) != GetTestCases(ACTIVE_TESTS),
            GetTestCases(SHUFFLED_ACTIVE_TESTS),
        )
        self.assertTrue(
            GetTestCases(SHUFFLED_FILTERED_TESTS) != GetTestCases(FILTERED_TESTS),
            GetTestCases(SHUFFLED_FILTERED_TESTS),
        )

    """
  @brief
 *
 * \Author DOL9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0112
 * \Reviewer OD81HC
 * \Origin Bosch
 * \hideinitializer

| Testobject  | testShuffleDoesNotRepeatTestP       |
| :---------- | :-----------------------------------|
| Author      | DOL9HC                              |
| Last Change | 08.12.2021                          |
| Review      | OD81HC, 13.12.2021                  |

 * Test for the API function "myTestExecutable.exe --gtest_shuffle":
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run the 'setUp' function to get the list of all declared tests, active tests, and filtered tests.
 * - <b>Test-Goal:</b>
 * 	- Test failed if a test runs more than one time after the shuffle
 * - <b>Test-Steps:</b>
 *  - The function counts the number of each test after the shuffle and compares it with the pre-defined expected number of tests.
 * - <b>Expected Result:</b>
 *  - OK.
 *  - Manual check: make sure the testShuffleDoesNotRepeatTestP is runnable.
 *
 *  \latexonly \newpage \endlatexonly
  """

    def testShuffleDoesNotRepeatTestP(self):
        for test in SHUFFLED_ALL_TESTS:
            self.assertEqual(
                1, SHUFFLED_ALL_TESTS.count(test), "%s appears more than once" % (test,)
            )
        for test in SHUFFLED_ACTIVE_TESTS:
            self.assertEqual(
                1,
                SHUFFLED_ACTIVE_TESTS.count(test),
                "%s appears more than once" % (test,),
            )
        for test in SHUFFLED_FILTERED_TESTS:
            self.assertEqual(
                1,
                SHUFFLED_FILTERED_TESTS.count(test),
                "%s appears more than once" % (test,),
            )

    """
  @brief
 *
 * \Author DOL9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0112
 * \Reviewer OD81HC
 * \Origin Bosch
 * \hideinitializer

| Testobject  | testShuffleDoesNotCreateNewTestP       |
| :---------- | :--------------------------------------|
| Author      | DOL9HC                                 |
| Last Change | 08.12.2021                             |
| Review      | OD81HC, 13.12.2021                     |

 * Test for the API function "myTestExecutable.exe --gtest_shuffle":
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run the 'setUp' function to get the list of all declared tests, active tests, and filtered tests.
 * - <b>Test-Goal:</b>
 * 	- Pass if there is no new test added after the shuffle
 * - <b>Test-Steps:</b>
 *  - The function asserts if a test is both in the test list before and after the shuffle.
 * - <b>Expected Result:</b>
 *  - OK.
 *  - Manual check: make sure the testShuffleDoesNotCreateNewTestP is runnable.
 *
 *  \latexonly \newpage \endlatexonly
  """

    def testShuffleDoesNotCreateNewTestP(self):
        for test in SHUFFLED_ALL_TESTS:
            self.assertTrue(test in ALL_TESTS, "%s is an invalid test" % (test,))
        for test in SHUFFLED_ACTIVE_TESTS:
            self.assertTrue(test in ACTIVE_TESTS, "%s is an invalid test" % (test,))
        for test in SHUFFLED_FILTERED_TESTS:
            self.assertTrue(test in FILTERED_TESTS, "%s is an invalid test" % (test,))

    """
  @brief
 *
 * \Author DOL9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0112
 * \Reviewer OD81HC
 * \Origin Bosch
 * \hideinitializer

| Testobject  | testShuffleIncludesAllTestsP  |
| :---------- | :-----------------------------|  
| Author      | DOL9HC                        |  
| Last Change | 08.12.2021                    |  
| Review      | OD81HC, 13.12.2021            |

 * Test for the API function "myTestExecutable.exe --gtest_shuffle":
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run the 'setUp' function to get the list of all declared tests, active tests, and filtered tests.
 * - <b>Test-Goal:</b>
 * 	- Assert if all the tests exist before the shuffle, still exist after the shuffle.
 * - <b>Test-Steps:</b>
 *  - The function asserts if a test is both in the test list before and after the shuffle.
 * - <b>Expected Result:</b>
 *  - OK.
 *  - Manual check: make sure the testShuffleIncludesAllTestsP is runnable.
 *
 *  \latexonly \newpage \endlatexonly
 """

    def testShuffleIncludesAllTestsP(self):
        for test in ALL_TESTS:
            self.assertTrue(test in SHUFFLED_ALL_TESTS, "%s is missing" % (test,))
        for test in ACTIVE_TESTS:
            self.assertTrue(test in SHUFFLED_ACTIVE_TESTS, "%s is missing" % (test,))
        for test in FILTERED_TESTS:
            self.assertTrue(test in SHUFFLED_FILTERED_TESTS, "%s is missing" % (test,))

    """
  @brief
 *
 * \Author DOL9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0112
 * \Reviewer OD81HC
 * \Origin Bosch
 * \hideinitializer

| Testobject  | testShuffleLeavesDeathTestsAtFrontP  |
| :---------- | :------------------------------------|
| Author      | DOL9HC                               |
| Last Change | 08.12.2021                           |
| Review      | OD81HC, 13.12.2021                   |

 * Test for the API function "myTestExecutable.exe --gtest_shuffle":
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run the 'setUp' function to get the list of all declared tests, active tests, and filtered tests.
 * - <b>Test-Goal:</b>
 * 	- Assert if a death tests leave at the front of the tests.
 * - <b>Test-Steps:</b>
 *  - The function run 'setUp' function to get the list of tests
 *  - The function first set a variable named 'non_death_test_found' has value 'False'
 *  - The function asserts if a test has the prefix 'DeathTest.'. If the test doesn't have the prefix 'DeathTest.', the variable 'non_death_test_found' is set to 'True'.
 *  - If a test has prefix 'DeathTest'. The function assert if the variable 'non_death_test_found'. If the variable 'non_death_test_found' has value equal 'True'. Test will be failed.
 * - <b>Expected Result:</b>
 *  - OK.
 *  - Manual check: make sure the testShuffleLeavesDeathTestsAtFrontP is runnable.
 *
 *  \latexonly \newpage \endlatexonly
 """

    def testShuffleLeavesDeathTestsAtFrontP(self):
        non_death_test_found = False
        for test in SHUFFLED_ACTIVE_TESTS:
            if "DeathTest." in test:
                self.assertTrue(
                    not non_death_test_found,
                    "%s appears after a non-death test" % (test,),
                )
            else:
                non_death_test_found = True

    def _VerifyTestCasesDoNotInterleave(self, tests):
        test_cases = []
        for test in tests:
            [test_case, _] = test.split(".")
            if len(test_cases) != 0:
                if test_cases[-1] != test_case:
                    test_cases.append(test_case)
                    self.assertEqual(
                        1,
                        test_cases.count(test_case),
                        "Test case %s is not grouped together in %s"
                        % (test_case, tests),
                    )
            else:
                test_cases.append(test_case)

    """
  @brief
 *
 * \Author DOL9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0112
 * \Reviewer OD81HC
 * \Origin Bosch
 * \hideinitializer

| Testobject  | testShuffleDoesNotInterleaveTestCasesP |
| :---------- | :--------------------------------------|
| Author      | DOL9HC                                 |
| Last Change | 08.12.2021                             |
| Review      | OD81HC, 13.12.2021                     |
                                         |

 * Test for the API function "myTestExecutable.exe --gtest_shuffle":
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Assert if all the tests in one test case run before changing to another test case.
 * - <b>Test-Steps:</b>
 *  - The function calls another function named '_VerifyTestCasesDoNotInterleave', which finds the test case of each test.
 *  - The function '_VerifyTestCasesDoNotInterleave' asserts If the test case of the present test case is different from the test case of the previous test. If True it appends the new test case.
 *  - The function '_VerifyTestCasesDoNotInterleave' then count the number of the test case. If the number of test cases is different from '1', the test failed.
 *  - The function 'testShuffleDoesNotInterleaveTestCases' asserts all tests (include disabled test), active tests, and tests with filter.
 * - <b>Expected Result:</b>
 *  - OK.
 *  - Manual check: make sure the testShuffleDoesNotInterleaveTestCasesP is runnable.
 *
 *  \latexonly \newpage \endlatexonly
 """

    def testShuffleDoesNotInterleaveTestCasesP(self):
        self._VerifyTestCasesDoNotInterleave(SHUFFLED_ALL_TESTS)
        self._VerifyTestCasesDoNotInterleave(SHUFFLED_ACTIVE_TESTS)
        self._VerifyTestCasesDoNotInterleave(SHUFFLED_FILTERED_TESTS)


if __name__ == "__main__":
    GTestUtils.Main()
