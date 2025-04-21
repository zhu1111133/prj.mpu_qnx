#!/usr/bin/env python
#
# Copyright 2005 Google Inc. All Rights Reserved.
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

"""Unit test for Google Test test filters.

A user can specify which test(s) in a Google Test program to run via either
the GTEST_FILTER environment variable or the --gtest_filter flag.
This script tests such functionality by invoking
google_filter_tests.cpp (a program written with Google Test) with different
environments and command line flags.

"""
import os
import re
import sys
from unittest import skipUnless

import framework.framework as GTestFramework
import framework.utils.gtest_test_utils as GTestUtils

GTestFramework.init("gtest_filter")

# Constants.
# Checks if this platform can pass empty environment variables to child
# processes.  We set an env variable to an empty string and invoke a python
# script in a subprocess to print whether the variable is STILL in
# os.environ.  We then use 'eval' to parse the child's output so that an
# exception is thrown if the input is anything other than 'True' nor 'False'.
CAN_PASS_EMPTY_ENV = False
if sys.executable:
    os.environ["UNSET_VAR"] = "X"
    del os.environ["UNSET_VAR"]
    child = GTestUtils.Subprocess(
        [sys.executable, "-c", "import os; print('UNSET_VAR' not in os.environ)"]
    )
    CAN_UNSET_ENV = eval(child.output)

# Check if this platform can unset environment variables in child processes.
# We set an env variable to a non-empty string, unset it, and invoke
# a python script in a subprocess to print whether the variable
# is NO LONGER in os.environ.
# We use 'eval' to parse the child's output so that an exception
# is thrown if the input is neither 'True' nor 'False'.
CAN_UNSET_ENV = False
if sys.executable:
    os.environ["UNSET_VAR"] = "X"
    del os.environ["UNSET_VAR"]
    child = GTestUtils.Subprocess(
        [sys.executable, "-c", "import os; print('UNSET_VAR' not in os.environ)"]
    )
    CAN_UNSET_ENV = eval(child.output)

# Checks if we should test with an empty filter. This doesn't
# make sense on platforms that cannot pass empty env variables (Win32)
# and on platforms that cannot unset variables (since we cannot tell
# the difference between "" and NULL -- Borland and Solaris < 5.10)
CAN_TEST_EMPTY_FILTER = CAN_PASS_EMPTY_ENV and CAN_UNSET_ENV

# The environment variable for specifying the test filters.
FILTER_ENV_VAR = "GTEST_FILTER"

# The command line flag for specifying the test filters.
FILTER_FLAG = "gtest_filter"

# The command line flag for including disabled tests.
ALSO_RUN_DISABLED_TESTS_FLAG = "gtest_also_run_disabled_tests"

# Command to run the googletest-filter-unittest_ program.
COMMAND = sys.argv[1:]

# Regex for determining whether parameterized tests are enabled in the binary.
PARAM_TEST_REGEX = re.compile(r"/ParamTest")

# Regex for parsing test case names from Google Test's output.
TEST_CASE_REGEX = re.compile(r"^\[\-+\] \d+ tests? from (\w+(/\w+)?)")

# Regex for parsing test names from Google Test's output.
TEST_REGEX = re.compile(r"^\[\s*RUN\s*\].*\.(\w+(/\w+)?)")

# The command line flag to tell Google Test to output the list of tests it
# will run.
LIST_TESTS_FLAG = "--gtest_list_tests"

# Indicates whether Google Test supports death tests.
def is_death_tests_supported() -> bool:
    (_, txt_out) = GTestFramework.create_executor().execute([LIST_TESTS_FLAG], {})
    return "HasDeathTest" in txt_out


# Full names of all tests in googletest-filter-unittests_.
PARAM_TESTS = [
    "SeqP/ParamTest.TestX/0",
    "SeqP/ParamTest.TestX/1",
    "SeqP/ParamTest.TestY/0",
    "SeqP/ParamTest.TestY/1",
    "SeqQ/ParamTest.TestX/0",
    "SeqQ/ParamTest.TestX/1",
    "SeqQ/ParamTest.TestY/0",
    "SeqQ/ParamTest.TestY/1",
]

DISABLED_TESTS = [
    "BarTest.DISABLED_TestFour",
    "BarTest.DISABLED_TestFive",
    "BazTest.DISABLED_TestC",
    "DISABLED_FoobarTest.Test1",
    "DISABLED_FoobarTest.DISABLED_Test2",
    "DISABLED_FoobarbazTest.TestA",
]


def get_death_tests_list() -> list:
    if is_death_tests_supported():
        return [
            "HasDeathTest.Test1",
            "HasDeathTest.Test2",
        ]
    else:
        return []


# All the non-disabled tests.
def get_active_tests_list() -> list:
    return (
        [
            "FooTest.Abc",
            "FooTest.Xyz",
            "BarTest.TestOne",
            "BarTest.TestTwo",
            "BarTest.TestThree",
            "BazTest.TestOne",
            "BazTest.TestA",
            "BazTest.TestB",
        ]
        + get_death_tests_list()
        + PARAM_TESTS
    )


param_tests_present = None

# Utilities.

environ = {}


def SetEnvVar(env_var, value):
    """Sets the env variable to 'value'; unsets it when 'value' is None."""

    if value is not None:
        environ[env_var] = value
    elif env_var in environ:
        del environ[env_var]


def RunAndReturnOutput(args=None):
    """Runs the test program and returns its output."""
    if not args:
        args = []
    (_, txt_out) = GTestFramework.create_executor().execute(args, environ)
    return txt_out


def RunAndExtractTestList(args=None):
    """Runs the test program and returns its exit code and a list of tests run."""
    if not args:
        args = []
    (exit_code, txt_out) = GTestFramework.create_executor().execute(args, {})
    tests_run = []
    test_case = ""
    test = ""
    for line in txt_out.split("\n"):
        match = TEST_CASE_REGEX.match(line)
        if match is not None:
            test_case = match.group(1)
        else:
            match = TEST_REGEX.match(line)
            if match is not None:
                test = match.group(1)
                tests_run.append(test_case + "." + test)
    return (tests_run, exit_code)


@skipUnless(
    GTestFramework.get_config().is_options_tests_supported(),
    "Platform doesn't support options tests",
)
class GTestFilterUnitTest(GTestUtils.TestCase):
    """Tests the env variable or the command line flag to filter tests."""

    def AssertSetEqual(self, lhs, rhs):
        """Asserts that two sets are equal."""

        for elem in lhs:
            self.assertTrue(elem in rhs, "%s in %s" % (elem, rhs))

        for elem in rhs:
            self.assertTrue(elem in lhs, "%s in %s" % (elem, lhs))

    def AdjustForParameterizedTests(self, tests_to_run):
        """Adjust tests_to_run in case value parameterized tests are disabled."""

        global param_tests_present
        if not param_tests_present:
            return list(set(tests_to_run) - set(PARAM_TESTS))
        else:
            return tests_to_run

    def RunAndVerify(self, gtest_filter, tests_to_run):
        """Checks that the binary runs correct set of tests for a given filter."""
        tests_to_run = self.AdjustForParameterizedTests(tests_to_run)

        # First, tests using the environment variable.

        # Next, tests using the command line flag.
        if gtest_filter is None:
            args = []
        else:
            args = ["--%s=%s" % (FILTER_FLAG, gtest_filter)]

        tests_run = RunAndExtractTestList(args)[0]
        self.AssertSetEqual(tests_run, tests_to_run)

    def RunAndVerifyAllowingDisabled(self, gtest_filter, tests_to_run):
        """
        Checks that the binary runs correct set of tests for the given filter.Runs googletest-filter-unittest_ with the given filter, and enables
        disabled tests. Verifies that the right set of tests were run.
        Args:
          gtest_filter: A filter to apply to the tests.
          tests_to_run: A set of tests expected to run.
        """

        tests_to_run = self.AdjustForParameterizedTests(tests_to_run)

        # Construct the command line.
        args = ["--%s" % ALSO_RUN_DISABLED_TESTS_FLAG]
        if gtest_filter is not None:
            args.append("--%s=%s" % (FILTER_FLAG, gtest_filter))

        tests_run = RunAndExtractTestList(args)[0]
        self.AssertSetEqual(tests_run, tests_to_run)

    def setUp(self):
        """Sets up test case.
        Determines whether value-parameterized tests are enabled in the binary and
        sets the flags accordingly.
        """

        global param_tests_present
        if param_tests_present is None:
            param_tests_present = (
                PARAM_TEST_REGEX.search(RunAndReturnOutput()) is not None
            )

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testDefaultBehaviorP   |
    | :---------- | :--------------------  |
    | Author      | Nguyen Minh Duc        |
    | Last Change | 13.12.2021             |
    | Review      | OD81HC, 13.12.2021     |

    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = None'
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' the function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * - <b>Test-Goal:</b>
    * 	- Tests all of the testcases in the get_active_tests_list() list will be executed when setting 'gtest_filter = None'.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = None', 'tests_to_run = get_active_tests_list()' to verify that when no specifying
    *   filter flag then all of testcases in the get_active_tests_list() list will be executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testDefaultBehaviorP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testDefaultBehaviorP(self):
        self.RunAndVerify(None, get_active_tests_list())

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  |  testEmptyFilterP   |
    | :---------- | :-----------------  |
    | Author      | Nguyen Minh Duc     |
    | Last Change | 13.12.2021          |
    | Review      | OD81HC, 13.12.2021  |
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = '''
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' the function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * - <b>Test-Goal:</b>
    * 	- Tests there are not any testcases are executed when setting 'gtest_filter='''.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = ''', 'tests_to_run = []' to verify there are not any testcases are executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testEmptyFilterP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testEmptyFilterP(self):
        self.RunAndVerify("", [])

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  |  testBadFilterP     |
    | :---------- | :-----------------  |
    | Author      | Nguyen Minh Duc     |
    | Last Change | 13.12.2021          |
    | Review      | OD81HC, 13.12.2021  |
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = BadFilter'
    *   - 'gtest_also_run_disabled_tests' has to be set.
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * 	- 'RunAndVerifyAllowingDisabled' function has to be defined in advance.
    *   - 'RunAndVerifyAllowingDisabled' function is responsible for checking that the binary runs the correct set of tests for the given filter. Runs 'gtest_filter_tests' with the given filter, and enables disabled tests. Verifies that the right set of tests was run.
    * - <b>Test-Goal:</b>
    * 	- Tests there are not any testcases are executed when setting 'gtest_filter=BadFilter'.
    *   - Tests there are not any testcases are executed when setting 'gtest_filter=BadFilter' and '--gtest_also_run_disabled_tests'.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = BadFilter', 'tests_to_run = []' to verify that when specifying gtest_filter equal 
    *   string that matches nothing then there are not any testcase are executed.
    *   - Call 'RunAndVerifyAllowingDisabled' function and put 'gtest_filter = BadFilter', 'tests_to_run = []' to verify that when specifying gtest_filter equal 
    *   string that matches then there are not any testcase are executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testBadFilterP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testBadFilterP(self):
        self.RunAndVerify("BadFilter", [])
        self.RunAndVerifyAllowingDisabled("BadFilter", [])

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testFullNameP       |
    | :---------- | :-----------------  |
    | Author      | Nguyen Minh Duc     |
    | Last Change | 13.12.2021          |
    | Review      | OD81HC, 13.12.2021  |
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = FooTest.Xyz'
    *   - 'gtest_also_run_disabled_tests' has to be set.
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * 	- 'RunAndVerifyAllowingDisabled' function has to be defined in advance.
    *   - 'RunAndVerifyAllowingDisabled' function is responsible for checking that the binary runs the correct set of tests for the given filter. Runs 'gtest_filter_tests' with the given filter, and enables disabled tests. Verifies that the right set of tests was run.
    * - <b>Test-Goal:</b>
    * 	- Tests filtering by full name.
    *   - Tests when setting 'gtest_filter = FooTest.Xyz' then only 'FooTest.Xyz' testcase will be executed.
    *   - Tests when setting 'gtest_filter = FooTest.Xyz' and '--gtest_also_run_disabled_tests' then only 'FooTest.Xyz' testcase will be executed.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = FooTest.Xyz', 'tests_to_run = ['FooTest.Xyz']' to verify that when specifying 
    *   gtest_filter equal 'FooTest.Xyz' then testcase named 'FooTest.Xyz' will be executed.
    *   - Call 'RunAndVerifyAllowingDisabled' function and put 'gtest_filter = BadFilter', 'tests_to_run=['FooTest.Xyz']' to verify that when specifying 
    *   gtest_filter equal 'FooTest.Xyz' then testcase named 'FooTest.Xyz' will be executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testFullNameP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testFullNameP(self):
        self.RunAndVerify("FooTest.Xyz", ["FooTest.Xyz"])
        self.RunAndVerifyAllowingDisabled("FooTest.Xyz", ["FooTest.Xyz"])

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testUniversalFiltersP   |
    | :---------- | :---------------------- |
    | Author      | Nguyen Minh Duc         |
    | Last Change | 13.12.2021              |
    | Review      | OD81HC, 13.12.2021      |
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = *'
    *   - 'gtest_filer = *.*'
    *   - 'gtest_also_run_disabled_tests' has to be set.
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * 	- 'RunAndVerifyAllowingDisabled' function has to be defined in advance.
    *   - 'RunAndVerifyAllowingDisabled' function is responsible for checking that the binary runs the correct set of tests for the given filter. Runs 'gtest_filter_tests' with the given filter, and enables disabled tests. Verifies that the right set of tests was run.
    * - <b>Test-Goal:</b>
    *   - Tests when setting 'gtest_filter = *' then all of the testcases in the get_active_tests_list() list will be executed.
    *   - Tests when setting 'gtest_filter = *.*' then all of the testcases in the get_active_tests_list() list will be executed.
    *   - Tests when setting 'gtest_filter = *' and 'gtest_also_run_disabled_tests' then all of testcases in the get_active_tests_list() list and the DISABLED_TESTS list will be executed.
    *   - Tests when setting 'gtest_filter = *.*' and 'gtest_also_run_disabled_tests' then all of testcases in the get_active_tests_list() list and the DISABLED_TESTS list will be executed.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = *', 'tests_to_run = get_active_tests_list()' to verify that when specifying gtest_filter equal '*' then
    *   all of the testcases in the get_active_tests_list() list will be executed.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = *.*', 'tests_to_run = get_active_tests_list()' to verify that when specifying gtest_filter equal *.* then
    *   all of the testcases in the get_active_tests_list() list will be executed.
    *   - Call 'RunAndVerifyAllowingDisabled' function and put 'gtest_filter = *', 'tests_to_run = get_active_tests_list() + DISABLED_TESTS' to verify 
    *   that when specifying gtest_filter equal '*' then all of the testcases in the get_active_tests_list() list and the DISABLED_TESTS list will be executed.
    *   - Call 'RunAndVerifyAllowingDisabled' function and put 'gtest_filter= *.* ', 'tests_to_run = get_active_tests_list() + DISABLED_TESTS' to verify 
    *   that when specifying gtest_filter equal '*.*' then all of the testcases in the get_active_tests_list() list and the DISABLED_TESTS list will be executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testUniversalFiltersP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testUniversalFiltersP(self):
        self.RunAndVerify("*", get_active_tests_list())
        self.RunAndVerify("*.*", get_active_tests_list())
        self.RunAndVerifyAllowingDisabled("*", get_active_tests_list() + DISABLED_TESTS)
        self.RunAndVerifyAllowingDisabled(
            "*.*", get_active_tests_list() + DISABLED_TESTS
        )

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testFilterByTestCaseP   |
    | :---------- | :---------------------- |
    | Author      | Nguyen Minh Duc         |
    | Last Change | 13.12.2021              |
    | Review      | OD81HC, 13.12.2021      |
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = FooTest.*'
    *   - 'gtest_filer = BazTest.*'
    *   - 'gtest_also_run_disabled_tests' has to be set.
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * 	- 'RunAndVerifyAllowingDisabled' function has to be defined in advance.
    *   - 'RunAndVerifyAllowingDisabled' function is responsible for checking that the binary runs the correct set of tests for the given filter. Runs 'gtest_filter_tests' with the given filter, and enables disabled tests. Verifies that the right set of tests was run.
    * - <b>Test-Goal:</b>
    * 	- Tests when setting 'gtest_filter = FooTest.*' then 'FooTest.Abc' and 'FooTest.Xyz' testcases will be executed.
    * 	- Tests when setting 'gtest_filter = BazTest.*' then all of the testcases in the BAZ_TESTS list will be executed.
    * 	- Tests when setting 'gtest_filter = BazTest.*' and 'gtest_also_run_disabled_tests' then all of the testcases in the BAZ_TESTS list and testcase named 'BazTest.DISABLED_TestC' will be executed.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = FooTest.*', 'tests_to_run = ['FooTest.Abc', 'FooTest.Xyz']' to verify when specifying gtest_filter 
    *   equal 'FooTest.*' then all of the testcases that named corresponding with regex 'FooTest.*' will be executed.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = BazTest.*', 'tests_to_run = BAZ_TESTS' to verify when specifying gtest_filter 
    *   equal 'BazTest.*' then all of the testcases that named corresponding with regex 'BazTest.*' will be executed.
    *   - Call 'RunAndVerifyAllowingDisabled' function and put 'gtest_filter = BazTest.*', 'tests_to_run = BAZ_TESTS + ['BazTest.DISABLED_TestC']' to verify when
    *   specifying gtest_filter equal 'FooTest.*' then all of the testcases in the BAZ_TESTS list and testcase named 'BazTest.DISABLED_TestC' will be executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testFilterByTestCaseP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testFilterByTestCaseP(self):
        self.RunAndVerify("FooTest.*", ["FooTest.Abc", "FooTest.Xyz"])

        BAZ_TESTS = ["BazTest.TestOne", "BazTest.TestA", "BazTest.TestB"]
        self.RunAndVerify("BazTest.*", BAZ_TESTS)
        self.RunAndVerifyAllowingDisabled(
            "BazTest.*", BAZ_TESTS + ["BazTest.DISABLED_TestC"]
        )

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testFilterByTestP   |
    | :---------- | :-----------------  |
    | Author      | Nguyen Minh Duc     |
    | Last Change | 13.12.2021          |
    | Review      | OD81HC, 13.12.2021  |
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = *.TestOne'.
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * - <b>Test-Goal:</b>
    * 	- Tests when setting 'gtest_filter = *.TestOne' then 'BarTest.TestOne' and 'BazTest.TestOne' testcases will be executed.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = *.TestOne', 'tests_to_run = ['FooTest.Abc', 'FooTest.Xyz']' to verify when specifying gtest_filter 
    *   equal '*.TestOne' then all of the testcases that named corresponding with '*.TestOne' regex will be executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testFilterByTestP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testFilterByTestP(self):
        self.RunAndVerify("*.TestOne", ["BarTest.TestOne", "BazTest.TestOne"])

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testFilterDisabledTestsP   |
    | :---------- | :------------------------  |
    | Author      | Nguyen Minh Duc            |
    | Last Change | 13.12.2021                 |
    | Review      | OD81HC, 13.12.2021         |
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = DISABLED_FoobarTest.Test1'
    *   - 'gtest_filer = *DISABLED_*'
    *   - 'gtest_filer = *.DISABLED_*'
    *   - 'gtest_filer = DISABLED_*'
    *   - 'gtest_also_run_disabled_tests' has to be set.
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * 	- 'RunAndVerifyAllowingDisabled' function has to be defined in advance.
    *   - 'RunAndVerifyAllowingDisabled' function is responsible for checking that the binary runs the correct set of tests for the given filter. Runs 'gtest_filter_tests' with the given filter, and enables.
    *   disabled tests. Verifies that the right set of tests was run.
    * - <b>Test-Goal:</b>
    *   - Tests when setting 'gtest_filter = DISABLED_FoobarTest.Test1' then there are not any testcases that will be executed.
    *   - Tests when setting 'gtest_filter = DISABLED_FoobarTest.Test1' and 'gtest_also_run_disabled_tests' then only testcase named 'DISABLED_FoobarTest.Test1' will be executed.
    *   - Tests when setting 'gtest_filter = *DISABLED_*' then there are not any testcases that will be executed.
    *   - Tests when setting 'gtest_filter = *DISABLED_*' and 'gtest_also_run_disabled_tests' then all of the testcases in the DISABLED_TESTS list will be executed.
    *   - Tests when setting 'gtest_filter = *.DISABLED_*' then there are not any testcases that will be executed.
    *   - Tests when setting 'gtest_filter = *.DISABLED_*' and 'gtest_also_run_disabled_tests' then all of the testcases in the ['BarTest.DISABLED_TestFour', 'BarTest.DISABLED_TestFive','BazTest.DISABLED_TestC','DISABLED_FoobarTest.DISABLED_Test2',] list will be executed.
    *   - Tests when setting 'gtest_filter = DISABLED_*' then there are not any testcases that will be executed.
    *   - Tests when setting 'gtest_filter = DISABLED_*' and 'gtest_also_run_disabled_tests' then all of the testcases in the ['DISABLED_FoobarTest.Test1','DISABLED_FoobarTest.DISABLED_Test2''DISABLED_FoobarbazTest.TestA',] list will be executed.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = DISABLED_FoobarTest.Test1', 'tests_to_run = []' to verify that there are not any testcases that will be executed.
    *   - Call 'RunAndVerifyAllowingDisabled' function and put 'gtest_filter = DISABLED_FoobarTest.Test1', 'tests_to_run = ['DISABLED_FoobarTest.Test1']' to verify that
    *   testcase named 'DISABLED_FoobarTest.Test1' will be executed.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = *DISABLED_*', 'tests_to_run = []' to verify that there are not any testcases that will be executed.
    *   - Call 'RunAndVerifyAllowingDisabled' function and put 'gtest_filter = *DISABLED_*', 'tests_to_run = DISABLED_TESTS' to verify that 'RunAndVerifyAllowingDisabled' will allow tester to execute 
    *   all of testcases in the DISABLED_TESTS list.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = *.DISABLED_*','tests_to_run = []' to verify that there are not any testcases that will be executed.
    *   - Call 'RunAndVerifyAllowingDisabled' function and put 'gtest_filter = *DISABLED_*', 'tests_to_run = ['BarTest.DISABLED_TestFour','BarTest.DISABLED_TestFive','BazTest.DISABLED_TestC','DISABLED_FoobarTest.DISABLED_Test2',]'
    *   to verify that all of the testcases named corresponding with '*.DISABLED_*' regex will be executed.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = DISABLED_*', 'tests_to_run = []' to verify that there are not any testcases that will be executed.
    *   - Call 'RunAndVerifyAllowingDisabled' function and put 'gtest_filter = DISABLED_*', 'tests_to_run = ['DISABLED_FoobarTest.Test1','DISABLED_FoobarTest.DISABLED_Test2','DISABLED_FoobarbazTest.TestA']'
    *   to verify that all of the testcases named corresponding with 'DISABLED_*' regex will be executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testFilterDisabledTestsP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testFilterDisabledTestsP(self):
        self.RunAndVerify("DISABLED_FoobarTest.Test1", [])
        self.RunAndVerifyAllowingDisabled(
            "DISABLED_FoobarTest.Test1", ["DISABLED_FoobarTest.Test1"]
        )

        self.RunAndVerify("*DISABLED_*", [])
        self.RunAndVerifyAllowingDisabled("*DISABLED_*", DISABLED_TESTS)

        self.RunAndVerify("*.DISABLED_*", [])
        self.RunAndVerifyAllowingDisabled(
            "*.DISABLED_*",
            [
                "BarTest.DISABLED_TestFour",
                "BarTest.DISABLED_TestFive",
                "BazTest.DISABLED_TestC",
                "DISABLED_FoobarTest.DISABLED_Test2",
            ],
        )

        self.RunAndVerify("DISABLED_*", [])
        self.RunAndVerifyAllowingDisabled(
            "DISABLED_*",
            [
                "DISABLED_FoobarTest.Test1",
                "DISABLED_FoobarTest.DISABLED_Test2",
                "DISABLED_FoobarbazTest.TestA",
            ],
        )

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testWildcardInTestCaseNameP   |
    | :---------- | :---------------------------  |
    | Author      | Nguyen Minh Duc               |
    | Last Change | 13.12.2021                    |
    | Review      | OD81HC, 13.12.2021            |
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = *a*.*'
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * - <b>Test-Goal:</b>
    *   - Tests when setting 'gtest_filter = *a*.*' then all of the testcases in the ['BarTest.TestOne','BarTest.TestTwo','BarTest.TestThree','BazTest.TestOne','BazTest.TestA','BazTest.TestB', ], 
    *   the DEATH_TESTS list and the PARAM_TESTS list in will be executed.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = *a*.*', 'tests_to_run = ['BarTest.TestOne', 'BarTest.TestTwo', 'BarTest.TestThree','BazTest.TestOne','BazTest.TestA','BazTest.TestB', ] + DEATH_TESTS + PARAM_TESTS'
    *   to verify when specifying gtest_filter equal '*a*.*' then all of the testcases that named corresponding with regex '*a*.*' will be executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testWildcardInTestCaseNameP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testWildcardInTestCaseNameP(self):
        self.RunAndVerify(
            "*a*.*",
            [
                "BarTest.TestOne",
                "BarTest.TestTwo",
                "BarTest.TestThree",
                "BazTest.TestOne",
                "BazTest.TestA",
                "BazTest.TestB",
            ]
            + get_death_tests_list()
            + PARAM_TESTS,
        )

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testWildcardInTestNameP   |
    | :---------- | :-----------------------  |
    | Author      | Nguyen Minh Duc           |
    | Last Change | 13.12.2021                |
    | Review      | OD81HC, 13.12.2021        |   
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = *.*A*'
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * - <b>Test-Goal:</b>
    *   - Tests when setting 'gtest_filter = *.*A*' then the testcases named 'FooTest.Abc' and 'BazTest.TestA' will be executed.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = *.*A*' ,'tests_to_run= ['FooTest.Abc', 'BazTest.TestA']' to verify when 
    *   specifying gtest_filter equal '*.*A*' then all of the testcases that named corresponding with '*.*A*' regex will be executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testWildcardInTestNameP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testWildcardInTestNameP(self):
        self.RunAndVerify("*.*A*", ["FooTest.Abc", "BazTest.TestA"])

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testFilterWithoutDotP   |
    | :---------- | :---------------------  |
    | Author      | Nguyen Minh Duc         |
    | Last Change | 13.12.2021              |
    | Review      | OD81HC, 13.12.2021      |  
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = *z*'.
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * - <b>Test-Goal:</b>
    *   - Tests when setting 'gtest_filter = *z*' then the testcases named 'FooTest.Xyz', 'BazTest.TestOne', 'BazTest.TestA' and 'BazTest.TestB' will be executed.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = *z*', 'tests_to_run = ['FooTest.Xyz','BazTest.TestOne', 'BazTest.TestA','BazTest.TestB',]'
    *   to verify when specifying gtest_filter equal '*z*' then all of the testcases that named corresponding with '*z*' regex will be executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testFilterWithoutDotP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testFilterWithoutDotP(self):
        self.RunAndVerify(
            "*z*",
            [
                "FooTest.Xyz",
                "BazTest.TestOne",
                "BazTest.TestA",
                "BazTest.TestB",
            ],
        )

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testFilterWithQuestionMarkP   |
    | :---------- | :---------------------------  |
    | Author      | Nguyen Minh Duc               |
    | Last Change | 13.12.2021                    |
    | Review      | OD81HC, 13.12.2021            |
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = SeqP/ParamTest.Test?/0'
    *   - 'gtest_filer = HasDeathTest.Test?'
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * - <b>Test-Goal:</b>
    *   - Tests when setting 'gtest_filter = SeqP/ParamTest.Test?/0' then all of the testcases in the ['SeqP/ParamTest.TestX/0','SeqP/ParamTest.TestY/0',] will be executed.
    *   - Tests when setting 'gtest_filter = HasDeathTest.Test?'then all of testcases in the ['HasDeathTest.Test1','HasDeathTest.Test2',] will be executed.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'SeqP/ParamTest.Test?/0', 'tests_to_run = ['SeqP/ParamTest.TestX/0','SeqP/ParamTest.TestY/0',] to verify when specifying 
    *   gtest_filter equal 'SeqP/ParamTest.Test?/0' then all of the testcases that named corresponding with regex 'SeqP/ParamTest.Test?/0' will be executed.
    *   - Call 'RunAndVerify' function and put 'HasDeathTest.Test?', 'tests_to_run = ['HasDeathTest.Test1','HasDeathTest.Test2',] to verify when specifying 
    *   gtest_filter equal 'HasDeathTest.Test?' then all of the testcases that named corresponding with regex 'HasDeathTest.Test?' will be executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testFilterWithQuestionMarkP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testFilterWithQuestionMarkP(self):
        self.RunAndVerify(
            "SeqP/ParamTest.Test?/0",
            [
                "SeqP/ParamTest.TestX/0",
                "SeqP/ParamTest.TestY/0",
            ],
        )

        self.RunAndVerify(
            "HasDeathTest.Test?",
            [
                "HasDeathTest.Test1",
                "HasDeathTest.Test2",
            ],
        )

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testTwoPatternsP    |
    | :---------- | :-----------------  |
    | Author      | Nguyen Minh Duc     |
    | Last Change | 13.12.2021          |
    | Review      | OD81HC, 13.12.2021  |
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = Foo*.*:*A*'.
    *   - 'gtest_filer = :*A*'.
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * - <b>Test-Goal:</b>
    *   - Tests when setting 'gtest_filter = Foo*.*:*A*' then the testcases named 'FooTest.Abc', 'FooTest.Xyz' and 'BazTest.TestA' will be executed.
    *   - Tests when setting 'gtest_filter = :*A*' then the testcases named 'FooTest.Abc' and 'BazTest.TestA' will be executed.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = Foo*.*:*A*' and 'tests_to_run = ['FooTest.Abc','FooTest.Xyz','BazTest.TestA',]' 
    *   to verify when specifying gtest_filter equal 'Foo*.*:*A*' then all of the testcases that named corresponding with 'Foo*.*:*A*' regex will be executed.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = :*A*' and 'tests_to_run = ['FooTest.Abc', 'BazTest.TestA']' *   to verify when 
    *   specifying gtest_filter equal ':*A*' then all of the testcases that named corresponding with ':*A*' regex will be executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testTwoPatternsP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testTwoPatternsP(self):
        self.RunAndVerify(
            "Foo*.*:*A*",
            [
                "FooTest.Abc",
                "FooTest.Xyz",
                "BazTest.TestA",
            ],
        )

        # An empty pattern + a non-empty one
        self.RunAndVerify(":*A*", ["FooTest.Abc", "BazTest.TestA"])

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testThreePatternsP   |
    | :---------- | :------------------  |
    | Author      | Nguyen Minh Duc      |
    | Last Change | 13.12.2021           |
    | Review      | OD81HC, 13.12.2021   |
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = *oo*:*A*:*One'.
    *   - 'gtest_filer = *oo*::*One'.
    *   - 'gtest_filer = *oo*:*A*:*One'.
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * - <b>Test-Goal:</b>
    *   - Tests when setting 'gtest_filter = *oo*:*A*:*One' then the testcases named 'FooTest.Abc', 'FooTest.Xyz' ,'BarTest.TestOne', 'BazTest.TestOne' and 'BazTest.TestA' will be executed.
    *   - Tests when setting 'gtest_filter = *oo*::*One*' then the testcases named 'FooTest.Abc', 'FooTest.Xyz' ,'BarTest.TestOne' and 'BazTest.TestOne' will be executed.
    *   - Tests when setting 'gtest_filter = *oo*::' then the testcases named 'FooTest.Abc' and 'FooTest.Xyz' will be executed.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = *oo*:*A*:*One', 'tests_to_run = ['FooTest.Abc','FooTest.Xyz','BarTest.TestOne','BazTest.TestOne','BazTest.TestA',]'
    *   to verify when specifying gtest_filter equal '*oo*:*A*:*One' then all of the testcases that named corresponding with '*oo*:*A*:*One' regex will be executed.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = *oo*::*One', 'tests_to_run = ['FooTest.Abc','FooTest.Xyz','BarTest.TestOne','BazTest.TestOne',]'
    *   to verify when specifying gtest_filter equal '*oo*::*One' then all of the testcases that named corresponding with '*oo*::*One' regex will be executed.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = *oo*::', 'tests_to_run =  ['FooTest.Abc','FooTest.Xyz',]' * to verify when specifying gtest_filter 
    *   equal '*oo*::' then all of the testcases that named corresponding with '*oo*::' regex will be executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testThreePatternsP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testThreePatternsP(self):
        self.RunAndVerify(
            "*oo*:*A*:*One",
            [
                "FooTest.Abc",
                "FooTest.Xyz",
                "BarTest.TestOne",
                "BazTest.TestOne",
                "BazTest.TestA",
            ],
        )

        # The 2nd pattern is empty.
        self.RunAndVerify(
            "*oo*::*One",
            [
                "FooTest.Abc",
                "FooTest.Xyz",
                "BarTest.TestOne",
                "BazTest.TestOne",
            ],
        )

        # The last 2 patterns are empty.
        self.RunAndVerify(
            "*oo*::",
            [
                "FooTest.Abc",
                "FooTest.Xyz",
            ],
        )

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_0108
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testNegativeFiltersP   |
    | :---------- | :--------------------  |
    | Author      | Nguyen Minh Duc        |
    | Last Change | 13.12.2021             |
    | Review      | OD81HC, 13.12.2021     |
    
    * - <b>Test-Preconditions:</b>
    *   - 'gtest_filer = *-BazTest.TestOne'.
    *   - 'gtest_filer = *-FooTest.Abc:BazTest.*'.
    *   - 'gtest_filer = BarTest.*-BarTest.TestOne'.
    *   - 'gtest_filer = -FooTest.Abc:FooTest.Xyz:BazTest.*'.
    *   - 'gtest_filer = */*'.
    *   - 'gtest_filer = SeqP/*'.
    *   - 'gtest_filer = */0'.
    * 	- 'RunAndVerify' function has to be defined in advance.
    *   - 'RunAndVerify' function is responsible for checking that the binary runs the correct set of tests for a given filter.
    * - <b>Test-Goal:</b>
    *   - Tests when setting 'gtest_filter = *-BazTest.TestOne' then the testcases named in the ['FooTest.Abc','FooTest.Xyz', 'BarTest.TestOne', 'BarTest.TestTwo', 'BarTest.TestThree','BazTest.TestA','BazTest.TestB',] list, the get_death_tests_list() list and the PARAM_TESTS list will be executed.
    *   - Tests when setting 'gtest_filter = *-FooTest.Abc:BazTest.*' then the testcases named in the ['FooTest.Xyz', 'BarTest.TestOne', 'BarTest.TestTwo', 'BarTest.TestThree',] list, the get_death_tests_list() list and the PARAM_TESTS list will be executed.
    *   - Tests when setting 'gtest_filter = BarTest.*-BarTest.TestOne' then the testcases named in the ['BarTest.TestTwo', 'BarTest.TestThree',] list will be executed.
    *   - Tests when setting 'gtest_filter = -FooTest.Abc:FooTest.Xyz:BazTest.*' then the testcases named in the ['BarTest.TestOne', 'BarTest.TestTwo', 'BarTest.TestThree',] list, the get_death_tests_list() list and the PARAM_TESTS list will be executed.
    *   - Tests when setting 'gtest_filter = */*' then the testcases named in the PARAM_TESTS list will be executed.
    *   - Tests when setting 'gtest_filter = SeqP/*' then the testcases named in the ['SeqP/ParamTest.TestX/0', 'SeqP/ParamTest.TestX/1','SeqP/ParamTest.TestY/0','SeqP/ParamTest.TestY/1',] list will be executed.
    *   - Tests when setting 'gtest_filter = */0' then the testcases named in the ['SeqP/ParamTest.TestX/0', 'SeqP/ParamTest.TestY/0','SeqQ/ParamTest.TestX/0','SeqQ/ParamTest.TestY/0',] list will be executed.
    * - <b>Test-Steps:</b>
    *   - Call 'RunAndVerify' function and put 'gtest_filter = *-BazTest.TestOne', 'tests_to_run = ['FooTest.Abc','FooTest.Xyz','BarTest.TestOne','BarTest.TestTwo','BarTest.TestThree','BazTest.TestA','BazTest.TestB',] + get_death_tests_list() + PARAM_TESTS'
    *   to verify when specifying gtest_filter equal '*-BazTest.TestOne' then all of the testcases that named corresponding with '*-BazTest.TestOne' regex will be executed.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = *-FooTest.Abc:BazTest.*', 'tests_to_run = ['FooTest.Xyz','BarTest.TestOne','BarTest.TestTwo','BarTest.TestThree','BazTest.TestA','BazTest.TestB',] + get_death_tests_list() + PARAM_TESTS'
    *   to verify when specifying gtest_filter equal '*-FooTest.Abc:BazTest.*' then all of the testcases that named corresponding with '*-FooTest.Abc:BazTest.*' regex will be executed.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = BarTest.*-BarTest.TestOne', 'tests_to_run = ['BarTest.TestTwo','BarTest.TestThree',]'
    *   to verify when specifying gtest_filter equal 'BarTest.*-BarTest.TestOne' then all of the testcases that named corresponding with 'BarTest.*-BarTest.TestOne' regex will be executed.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = -FooTest.Abc:FooTest.Xyz:BazTest.*', 'tests_to_run = ['BarTest.TestOne','BarTest.TestTwo','BarTest.TestThree',] + get_death_tests_list() + PARAM_TESTS'
    *   to verify when specifying gtest_filter equal '-FooTest.Abc:FooTest.Xyz:BazTest.*' then all of the testcases that named corresponding with '-FooTest.Abc:FooTest.Xyz:BazTest.*' regex will be executed.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = */*', 'tests_to_run = PARAM_TESTS'
    *   to verify when specifying gtest_filter equal '*/*' then all of the testcases that named corresponding with '*/*' regex will be executed.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = SeqP/*', 'tests_to_run = ['SeqP/ParamTest.TestX/0','SeqP/ParamTest.TestX/1','SeqP/ParamTest.TestY/0','SeqP/ParamTest.TestY/1',]'
    *   to verify when specifying gtest_filter equal 'SeqP/*' then all of the testcases that named corresponding with 'SeqP/*' regex will be executed.
    *   - Call 'RunAndVerify' function and put 'gtest_filter = */0*', 'tests_to_run = ['SeqP/ParamTest.TestX/0','SeqP/ParamTest.TestY/0','SeqQ/ParamTest.TestX/0','SeqQ/ParamTest.TestY/0',]'
    *   to verify when specifying gtest_filter equal '*/0*' then all of the testcases that named corresponding with '*/0*' regex will be executed.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testNegativeFiltersP is runnable.
    *  \latexonly \newpage \endlatexonly
  """

    def testNegativeFiltersP(self):
        self.RunAndVerify(
            "*-BazTest.TestOne",
            [
                "FooTest.Abc",
                "FooTest.Xyz",
                "BarTest.TestOne",
                "BarTest.TestTwo",
                "BarTest.TestThree",
                "BazTest.TestA",
                "BazTest.TestB",
            ]
            + get_death_tests_list()
            + PARAM_TESTS,
        )

        self.RunAndVerify(
            "*-FooTest.Abc:BazTest.*",
            [
                "FooTest.Xyz",
                "BarTest.TestOne",
                "BarTest.TestTwo",
                "BarTest.TestThree",
            ]
            + get_death_tests_list()
            + PARAM_TESTS,
        )

        self.RunAndVerify(
            "BarTest.*-BarTest.TestOne",
            [
                "BarTest.TestTwo",
                "BarTest.TestThree",
            ],
        )

        # Tests without leading '*'.
        self.RunAndVerify(
            "-FooTest.Abc:FooTest.Xyz:BazTest.*",
            [
                "BarTest.TestOne",
                "BarTest.TestTwo",
                "BarTest.TestThree",
            ]
            + get_death_tests_list()
            + PARAM_TESTS,
        )

        # Value parameterized tests.
        self.RunAndVerify("*/*", PARAM_TESTS)

        # Value parameterized tests filtering by the sequence name.
        self.RunAndVerify(
            "SeqP/*",
            [
                "SeqP/ParamTest.TestX/0",
                "SeqP/ParamTest.TestX/1",
                "SeqP/ParamTest.TestY/0",
                "SeqP/ParamTest.TestY/1",
            ],
        )

        # Value parameterized tests filtering by the test name.
        self.RunAndVerify(
            "*/0",
            [
                "SeqP/ParamTest.TestX/0",
                "SeqP/ParamTest.TestY/0",
                "SeqQ/ParamTest.TestX/0",
                "SeqQ/ParamTest.TestY/0",
            ],
        )


if __name__ == "__main__":
    GTestUtils.Main()
