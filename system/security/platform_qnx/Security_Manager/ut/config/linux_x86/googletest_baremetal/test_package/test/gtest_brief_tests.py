#!/usr/bin/env python
#
# Copyright 2022 Google Inc. All Rights Reserved.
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

"""Unit test for Google Test test brief.

A user can specify which test(s) in a Google Test program to run via either
the GTEST_BRIEF environment variable or the --gtest_brief flag.
This script tests such functionality by invoking
google_brief_tests.cpp (a program written with Google Test) with different
environments and command line flags.

"""


"""
Example of launch:

python gtest_brief_tests.py gcc ..\..\..\..\build\gcc\gtest_brief.exe
"""
import re
import unittest

import framework.framework as GTestFramework
import framework.utils.gtest_test_utils as GTestUtils

GTestFramework.init("gtest_brief")

# Constants.
BRIEF_FLAG = "gtest_brief"

# The environment variable for specifying brief.
BRIEF_ENV_VAR = "GTEST_BRIEF"

# The command line flag for specifying fail fast.
FAIL_FAST_FLAG = "gtest_fail_fast"

# The command line flag to run disabled tests.
RUN_DISABLED_FLAG = "gtest_also_run_disabled_tests"

# The command line flag for specifying a filter.
FILTER_FLAG = "gtest_filter"

# Utilities.
environ = {}


def SetEnvVar(env_var, value):
    """Sets the env variable to 'value'; unsets it when 'value' is None."""

    if value is not None:
        environ[env_var] = value
    elif env_var in environ:
        del environ[env_var]


def RunAndReturnOutput(test_suite=None, brief=None, run_disabled=False):
    """Runs the test program and returns its output."""
    args = []
    if brief is not None:
        if isinstance(brief, int):
            args += ["--%s=%d" % (BRIEF_FLAG, brief)]
        else:
            args += ["--no%s" % FAIL_FAST_FLAG]
    if test_suite:
        args += ["--%s=%s.*" % (FILTER_FLAG, test_suite)]
    if run_disabled:
        args += ["--%s" % RUN_DISABLED_FLAG]
    (_, stdout) = GTestFramework.create_executor().execute(args, environ)
    return stdout


@unittest.skipUnless(
    GTestFramework.get_config().is_options_tests_supported(),
    "Platform doesn't support options tests",
)
class GTestBriefUnitTest(GTestUtils.TestCase):
    """Tests the env variable or the command line flag for brief."""

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_1235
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
    * 	- 'RunAndReturnOutput' function has to be defined in advance.
    * 	- 'RunAndReturnOutput' function is responsible for running the test program and returning its output.
    * - <b>Test-Goal:</b>
    *   - Tests the number of failed tests is equal to the expected value.
    * - <b>Test-Steps:</b>
    *   - The test set having a total of 22 failed testcases is the expected value.
    *   - Get the result of the Testcases and check whether the number of failed tests is an equal expected value mentioned above or not.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testDefaultBehaviorP is runnable.
    *  \latexonly \newpage \endlatexonly
    """

    def testDefaultBehaviorP(self):
        txt = RunAndReturnOutput()
        self.assertIn("22 FAILED TEST", txt)

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_1235
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testGoogletestFlagP    |
    | :---------- | :--------------------  |
    | Author      | Nguyen Minh Duc        |
    | Last Change | 13.12.2021             |
    | Review      | OD81HC, 13.12.2021     |
    
    * - <b>Test-Preconditions:</b>
    * 	- 'RunAndReturnOutput' function has to be defined in advance.
    * 	- 'RunAndReturnOutput' function is responsible for running the test program and returning its output.
    * - <b>Test-Goal:</b>
    *   - The test suit that is named 'HasSimpleTest' having 4 failed testcases is the expected value.
    *   - Tests the number of failed tests is equal to the expected value.
    * - <b>Test-Steps:</b>
    *   - Count the number of failed tests and check whether the number of failed tests is equal to the expected value or not.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testGoogletestFlagP is runnable.
    *  \latexonly \newpage \endlatexonly
    """

    def testGoogletestFlagP(self):
        txt = RunAndReturnOutput(test_suite="HasSimpleTest", brief=1)
        occurrences_fail = txt.count("[  FAILED  ]")
        self.assertEqual(occurrences_fail, 4)

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_1235
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testGoogletestFlagForAllTestP |
    | :---------- | :---------------------------  |
    | Author      | Nguyen Minh Duc               |
    | Last Change | 13.12.2021                    |
    | Review      | OD81HC, 13.12.2021            |
    
    * - <b>Test-Preconditions:</b>
    * 	- 'RunAndReturnOutput' function has to be defined in advance.
    * 	- 'RunAndReturnOutput' function is responsible for running the test program and returning its output.
    * - <b>Test-Goal:</b>
    *   - The test set having a total of 22 failed testcases is the expected value.
    *   - Tests all the failed tests are equal to the expected value.
    * - <b>Test-Steps:</b>
    *   - Count the number of all the failed tests and check whether the number of failed tests is equal to the expected value or not.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testGoogletestFlagForAllTestP is runnable.
    *  \latexonly \newpage \endlatexonly
    """

    def testGoogletestFlagForAllTestP(self):
        txt = RunAndReturnOutput(brief=1)
        occurrences_fail = txt.count("[  FAILED  ]")
        self.assertEqual(occurrences_fail, 22)

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_1235
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testGoogletestEnvVarP   |
    | :---------- | :---------------------  |
    | Author      | Nguyen Minh Duc         |
    | Last Change | 13.12.2021              |
    | Review      | OD81HC, 13.12.2021      |
    
    * - <b>Test-Preconditions:</b>
    * 	- 'RunAndReturnOutput' function has to be defined in advance.
    * 	- 'RunAndReturnOutput' function is responsible for running the test program and returning its output.
    *   - The brief environment variable has to be set equal to '1'.
    * - <b>Test-Goal:</b>
    *   - Tests the number of failed tests is equal to the expected value.
    * - <b>Test-Steps:</b>
    *   - The test suit that is named 'HasSimpleTest' having 4 failed testcases is the expected value.
    *   - Count the number of failed tests when setting a brief flag via Google test env var equal to '1' and compare the number of failed tests with the expected value.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testGoogletestEnvVarP is runnable.
    *  \latexonly \newpage \endlatexonly
    """

    def testGoogletestEnvVarP(self):
        try:
            SetEnvVar(BRIEF_ENV_VAR, "1")
            txt = RunAndReturnOutput("HasSimpleTest", brief=1)
            occurrences_fail = txt.count("[  FAILED  ]")
            self.assertEqual(occurrences_fail, 4)

        finally:
            SetEnvVar(BRIEF_ENV_VAR, None)

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_1235
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testGoogletestEnvVarP   |
    | :---------- | :---------------------  |
    | Author      | Nguyen Minh Duc         |
    | Last Change | 13.12.2021              |
    | Review      | OD81HC, 13.12.2021      |
    
    * - <b>Test-Preconditions:</b>
    * 	- 'RunAndReturnOutput' function has to be defined in advance.
    * 	- 'RunAndReturnOutput' function is responsible for running the test program and returning its output.
    *   - The brief environment variable has to be set equal to '1'.
    * - <b>Test-Goal:</b>
    *   - The test set having a total of 22 failed testcases is the expected value.
    *   - Tests all the failed tests are equal to the expected value.
    * - <b>Test-Steps:</b>
    *   - The test suit that is named 'HasSimpleTest' having 4 failed testcases is the expected value.
    *   - Count the number of failed tests when setting a brief flag via Google test env var equal to '1' and compare the number of failed tests with the expected value.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testGoogletestEnvVarP is runnable.
    *  \latexonly \newpage \endlatexonly
    """

    def testGoogletestEnvVarForAllTestP(self):
        try:
            SetEnvVar(BRIEF_ENV_VAR, "1")
            txt = RunAndReturnOutput(brief=1)
            occurrences_fail = txt.count("[  FAILED  ]")
            self.assertEqual(occurrences_fail, 22)

        finally:
            SetEnvVar(BRIEF_ENV_VAR, None)

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_1235
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testFailTestIsCorrespondingP   |
    | :---------- | :----------------------------  |
    | Author      | Nguyen Minh Duc                |
    | Last Change | 13.12.2021                     |
    | Review      | OD81HC, 13.12.2021             |
    
    * - <b>Test-Preconditions:</b>
    * 	- 'RunAndReturnOutput' function has to be defined in advance.
    * 	- 'RunAndReturnOutput' function is responsible for running the test program and returning its output.
    * - <b>Test-Goal:</b>
    * 	- Tests whether the amount of the failed testcases in test suit named 'HasSimpleTest' between specifying the brief and not specifying the brief is the same or not.
    * - <b>Test-Steps:</b>
    *   - Get the result of testcases when no specifying brief flag.
    *   - Gets lines that contain the '[  FAILED  ]' string and insert it into the list named 'list_brief_0' to get the testcases name.
    *   - Eliminates the time at the end lines that are mentioned above.
    *   - Get the result of testcases when specifying the brief flag.
    *   - Gets lines that contain the '[  FAILED  ]' string and insert it into the list named 'list_brief_1' to get the testcases name.
    *   - Eliminates the time at the end lines that are mentioned above.
    *   - Check the list names of the failed testcases when specifying brief flag whether is contained in the list \n
    *   names of the failed Testcases when not specifying the brief flag or not.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testFailTestIsCorrespondingP is runnable.
    *  \latexonly \newpage \endlatexonly
    """

    def testFailTestIsCorrespondingP(self):
        # Get the result of testcases when no specifying brief flag.
        txt_brief_0 = RunAndReturnOutput(test_suite="HasSimpleTest", brief=0)
        string_fail_0 = "[  FAILED  ]"
        list_brief_0 = []
        new_list_brief_0 = []
        idx_f_0 = 0

        # Gets lines that contain 'string_fail_0' and insert it into the 'list_brief_0' list.
        for line in txt_brief_0.splitlines():
            if string_fail_0 in line:
                list_brief_0.insert(idx_f_0, line)
                idx_f_0 += 1

        # Eliminates time in the lines that conaining 'string_fail_0'
        for x in list_brief_0:
            x = re.sub(r"\([0-9]+\s[a-z]+\)", "", x)
            new_list_brief_0.append(x)

        # Get the result of testcases when specifying the brief flag.
        txt_brief_1 = RunAndReturnOutput(test_suite="HasSimpleTest", brief=1)
        string_fail_1 = "[  FAILED  ]"
        list_brief_1 = []
        new_list_brief_1 = []
        idx_f_1 = 0

        # Gets lines that contain 'string_fail_1' and insert it into the 'list_brief_1' list.
        for line in txt_brief_1.splitlines():
            if string_fail_1 in line:
                list_brief_1.insert(idx_f_1, line)
                idx_f_1 += 1

        # Eliminates time in the lines that conaining 'string_fail_1'
        for x in list_brief_1:
            x = re.sub(r"\([0-9]+\s[a-z]+\)", "", x)
            new_list_brief_1.append(x)

        # Check the list names of the failed testcases when specifying brief flag whether is contained in the list \n
        # names of the failed Testcases when no specifying brief flag or not.
        for i in range(len(list_brief_1)):
            self.assertIn(new_list_brief_1[i], new_list_brief_0)

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_1235
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testFailTestIsCorrespondingForAllTestP  |
    | :---------- | :-------------------------------------  |
    | Author      | Nguyen Minh Duc                         |
    | Last Change | 13.12.2021                              |
    | Review      | OD81HC, 13.12.2021                      |
    
    * - <b>Test-Preconditions:</b>
    * 	- 'RunAndReturnOutput' function has to be defined in advance.
    * 	- 'RunAndReturnOutput' function is responsible for running the test program and returning its output.
    * - <b>Test-Goal:</b>
    * 	- Tests whether all the failed testcases between specifying the brief and not specifying the brief is the same or not.
    * - <b>Test-Steps:</b>
    *   - Get the result of all the testcases when no specifying brief flag.
    *   - Gets lines that contain the '[  FAILED  ]' string and insert it into the list named 'list_brief_0' to get the testcases name.
    *   - Eliminates the time at the end lines that are mentioned above.
    *   - Get the result of all the testcases when specifying the brief flag.
    *   - Gets lines that contain the '[  FAILED  ]' string and insert it into the list named 'list_brief_1' to get the testcases name.
    *   - Eliminates the time at the end lines that are mentioned above.
    *   - Check the list names of all the failed testcases when specifying brief flag whether is contained in the list \n
    *   names of the failed Testcases when not specifying the brief flag or not.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testFailTestIsCorrespondingForAllTestP is runnable.
    *  \latexonly \newpage \endlatexonly
    """

    def testFailTestIsCorrespondingForAllTestP(self):
        # Get the result of all the testcases when no specifying brief flag.
        txt_brief_0 = RunAndReturnOutput(brief=0)
        string_fail_0 = "[  FAILED  ]"
        list_brief_0 = []
        new_list_brief_0 = []
        idx_f_0 = 0

        # Gets lines that contain 'string_fail_0' and insert it into the 'list_brief_0' list.
        for line in txt_brief_0.splitlines():
            if string_fail_0 in line:
                list_brief_0.insert(idx_f_0, line)
                idx_f_0 += 1

        # Eliminates time in the lines that conaining 'string_fail_0'
        for x in list_brief_0:
            x = re.sub(r"\([0-9]+\s[a-z]+\)", "", x)
            new_list_brief_0.append(x)

        # Get the result of all the testcases when specifying the brief flag.
        txt_brief_1 = RunAndReturnOutput(brief=1)
        string_fail_1 = "[  FAILED  ]"
        list_brief_1 = []
        new_list_brief_1 = []
        idx_f_1 = 0

        # Gets lines that contain 'string_fail_1' and insert it into the 'list_brief_1' list.
        for line in txt_brief_1.splitlines():
            if string_fail_1 in line:
                list_brief_1.insert(idx_f_1, line)
                idx_f_1 += 1

        # Eliminates time in the lines that conaining 'string_fail_1'
        for x in list_brief_1:
            x = re.sub(r"\([0-9]+\s[a-z]+\)", "", x)
            new_list_brief_1.append(x)

        # Check the list names of the failed testcases when specifying brief flag whether is contained in the list \n
        # names of the failed Testcases when no specifying brief flag or not.
        for i in range(len(new_list_brief_1)):
            self.assertIn(new_list_brief_1[i], new_list_brief_0)

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_1235
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testHaveNotPassedTestCaseP    |
    | :---------- | :---------------------------- |
    | Author      | Nguyen Minh Duc               |
    | Last Change | 13.12.2021                    |
    | Review      | OD81HC, 13.12.2021            |
    
    * - <b>Test-Preconditions:</b>
    * 	- 'RunAndReturnOutput' function has to be defined in advance.
    * 	- 'RunAndReturnOutput' function is responsible for running the test program and returning its output.
    * - <b>Test-Goal:</b>
    *   - The expected value is equal to '0' because when specifying brief flag then only shows the failed testcases.
    * 	- Tests whether the amount of the passed testcases in the test suit named 'HasSimpleTest' is equal to the expected value.
    * - <b>Test-Steps:</b>
    *   - Count the number of passed tests and check whether the number of passed tests is equal to the expected value or not.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testHaveNotPassedTestCaseP is runnable.
    *  \latexonly \newpage \endlatexonly
    """

    def testHaveNotPassedTestCaseP(self):
        txt = RunAndReturnOutput(test_suite="HasSimpleTest", brief=1)
        occurrences_pass = txt.count("[       OK ]")
        self.assertEqual(occurrences_pass, 0)

    """ @brief
    *
    * \Author NYD6HC
    * \Status done
    * \Req __________pass
    * \Req SysRS_1235
    * \Reviewer OD81HC
    * \Origin Bosch
    *
    * \hideinitializer

    | Testobject  | testHaveNotPassedTestCaseForFullTestP |
    | :---------- | :------------------------------------ |
    | Author      | Nguyen Minh Duc                       |
    | Last Change | 13.12.2021                            |
    | Review      | OD81HC, 13.12.2021                    |
    
    * - <b>Test-Preconditions:</b>
    * 	- 'RunAndReturnOutput' function has to be defined in advance.
    * 	- 'RunAndReturnOutput' function is responsible for running the test program and returning its output.
    * - <b>Test-Goal:</b>
    *   - The expected value is equal to '0' because when specifying the brief flag then only shows the failed testcases.
    * 	- Tests whether the amount of the passed testcases in all of the testcases is equal to the expected value.
    * - <b>Test-Steps:</b>
    *   - Counts the number of passed tests and check whether the number of passed tests is equal to the expected value or not.
    * - <b>Expected Result:</b>
    *   - OK.
    *   - Manual check: make sure the testHaveNotPassedTestCaseForFullTestP is runnable.
    *  \latexonly \newpage \endlatexonly
    """

    def testHaveNotPassedTestCaseForFullTestP(self):
        txt = RunAndReturnOutput(brief=1)
        occurrences_pass = txt.count("[       OK ]")
        self.assertEqual(occurrences_pass, 0)


if __name__ == "__main__":
    GTestUtils.Main()
