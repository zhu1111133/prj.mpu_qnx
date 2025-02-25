import os
import unittest

import framework.framework as GTestFramework
import framework.utils.gtest_test_utils as GTestUtils

GTestFramework.init("gtest_filter")

DISABLED_TESTS_EXPECT = [
    "BarTest.DISABLED_TestFour",
    "BarTest.DISABLED_TestFive",
    "BazTest.DISABLED_TestC",
    "DISABLED_FoobarTest.Test1",
    "DISABLED_FoobarTest.DISABLED_Test2",
    "DISABLED_FoobarbazTest.TestA",
]

DISABLED_TESTS_CASE = ["DISABLED_FoobarTest", "DISABLED_FoobarbazTest"]

ALL_TESTS = []
ACTIVE_TESTS = []
DISABLED_TESTS = []


def AlsoRunDisabledTestsFlag():
    return "--gtest_also_run_disabled_tests"


# Utilities
def RunAndReturnOutput(extra_env, args):
    """Runs the test program and returns its output."""

    environ_copy = os.environ.copy()
    environ_copy.update(extra_env)
    (_, stdout) = GTestFramework.create_executor().execute(args, environ_copy)
    return stdout


def GetTests(extra_env, args):
    """Runs the test program and returns a list of test lists.

    Args:
      extra_env: a map from environment variables to their values
      args: command line flags to pass to googletest-shuffle-test_

    Returns:
      A list where the i-th element is the list of tests run in the i-th
      test iteration.
    """

    tests = []
    for line in RunAndReturnOutput(extra_env, args).split("\n"):
        if line.startswith("[ RUN      ]"):
            test = line.strip().replace("[ RUN      ] ", "")
            tests.append(test)
    return tests


def GetTestCases(tests, disabled_test_case=True):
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
            if (test_case.find("DISABLED") != -1) and disabled_test_case:
                test_cases.append(test_case)
    return test_cases


def CalculateTestLists():
    """Calculates the list of tests run under different flags."""
    if not ALL_TESTS:
        ALL_TESTS.extend(GetTests({}, [AlsoRunDisabledTestsFlag()]))

    if not ACTIVE_TESTS:
        ACTIVE_TESTS.extend(GetTests({}, []))


def compare_listcomp(x, y):
    if len(x) != len(y):
        return False
    for i in range(len(x)):
        if x[i] != y[i]:
            return False
    return True


@unittest.skipUnless(
    GTestFramework.get_config().is_options_tests_supported(),
    "Platform doesn't support options tests",
)
class GtestAlsoRunDisableTest(GTestUtils.TestCase):
    def setUp(self):
        CalculateTestLists()
        if not DISABLED_TESTS:
            DISABLED_TESTS.extend(self.GetAllDisabledTest(ALL_TESTS, ACTIVE_TESTS))

    def GetAllDisabledTest(self, list_all_test, list_active_test):
        list_disabled_test = []
        for test in list_all_test:
            if (test in list_all_test) and (test not in list_active_test):
                self.assertTrue((test.find("DISABLED") != -1))
                list_disabled_test.append(test)
        return list_disabled_test

    """
    /** @brief
    *
    * \Author DOL9HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0110
    * \Reviewer OD81HC
    * \Origin Bosch
    * \hideinitializer

    | Testobject  | testAlsoDisabledIncludeAllDisabledTestP       |
    | :---------- | :---------------------------------------------|
    | Author      | DOL9HC                                        |
    | Last Change | 09.12.2021                                    |
    | Review      | OD81HC, 13.12.2021                            |

    *   The API Function "myTestExecutable.exe --gtest_also_run_disabled_tests": check the abilities of gtest_also_run_disabled_tests leads to 
    *   malfunction, introduces errors during executing disabled test cases.
    * - <b>Assumptions:</b>
    * 	- None.
    * - <b>Test-Preconditions:</b>
    * 	- None.
    * - <b>Test-Goal:</b>
    * 	- Verify that the --gtest_also_run_disabled_tests flag is working properly: to include disabled tests in test execution. Pass if the list of the disabled test and the expected disabled test is the same.
    * - <b>Test-Steps:</b>
    * 	- Firstly, gets all the tests including "DISABLED" in name or in the test case including "DISABLED" in the name.
    *   - Secondly, compares the list of test cases with the expected list of the test cases.
    * - <b>Expected Result:</b>
    * 	- OK.
    *   - Manual check: make sure the testAlsoDisabledIncludeAllDisabledTestP is runnable.
    *
    *  \latexonly \newpage \endlatexonly
    */
    """

    def testAlsoDisabledIncludeAllDisabledTestP(self):
        self.assertTrue(compare_listcomp(DISABLED_TESTS, DISABLED_TESTS_EXPECT))

    """
    /** @brief
    *
    * \Author DOL9HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0110
    * \Reviewer OD81HC
    * \Origin Bosch
    * \hideinitializer

    | Testobject  | testAlsoDisabledIncludeAllDisabledTestCaseP   |
    | :---------- | :---------------------------------------------|
    | Author      | DOL9HC                                        |
    | Last Change | 09.12.2021                                    |
    | Review      | OD81HC, 13.12.2021                            |

    *   The API Function "myTestExecutable.exe --gtest_also_run_disabled_tests": check the abilities of gtest_also_run_disabled_tests leads to 
    *   malfunction, introduces errors during executing disabled test cases.
    * - <b>Assumptions:</b>
    * 	- None.
    * - <b>Test-Preconditions:</b>
    * 	- None.
    * - <b>Test-Goal:</b>
    * 	- Verify that the --gtest_also_run_disabled_tests flag is working properly: to include disabled tests in test execution. Pass if the list of the disabled test case and the expected disabled test case is the same.
    * - <b>Test-Steps:</b>
    * 	- Firstly, gets the test case name including "DISABLED".
    *   - Secondly, compares the list of test cases with the expected list of the test cases.
    * - <b>Expected Result:</b>
    * 	- OK.
    *   - Manual check: make sure the testAlsoDisabledIncludeAllDisabledTestCaseP is runnable.
    *
    *  \latexonly \newpage \endlatexonly
    */
    """

    def testAlsoDisabledIncludeAllDisabledTestCaseP(self):
        self.assertTrue(
            compare_listcomp(GetTestCases(DISABLED_TESTS), DISABLED_TESTS_CASE)
        )


if __name__ == "__main__":
    GTestUtils.Main()
