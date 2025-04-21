import re
import sys
import os
import logging
from pathlib import Path
import subprocess
import argparse


class TestInfo:
    def __init__(self) -> None:
        self.status = ""
        self.test_suite = ""
        self.test_name = ""
        self.detail = ""


def check_test_pass(test: TestInfo) -> bool:
    """
    Test PASS have to end with P
    """
    # Normal cases
    if test.test_name.endswith("P"):
        return True

    # Test with param
    if "/" in test.test_name:
        test_name = test.test_name.split("/")[0]
        if test_name.endswith("P"):
            return True

    return False


def check_test_fail(test: TestInfo) -> bool:
    """
    Test FAIL have to end with F
    """
    # Normal cases
    if test.test_name.endswith("F"):
        return True

    # Test with param
    if "/" in test.test_name:
        test_name = test.test_name.split("/")[0]
        if test_name.endswith("F"):
            return True

    return False


def check_test_skip(test: TestInfo) -> bool:
    """
    Test SKIP have to end with S
    """
    return test.test_name.endswith("S")


def check_disable_test(test: TestInfo) -> bool:
    """
    Test should be never executed
    """
    # Disalbed tests
    if test.test_suite.startswith("DISABLED_") or test.test_name.startswith(
        "DISABLED_"
    ):
        return True

    # Uninstantiated prarameterized tests that are suppressed by GTEST_ALLOW_UNINSTANTIATED_PARAMETERIZED_TEST
    if "UninstantiatedParameterizedTestClass" in test.test_suite + test.test_name:
        return True

    return False


def check_others(test: TestInfo) -> bool:
    """
    Check for special cases
    """
    # Uninstantiated prarameterized tests that are not suppressed error
    if "TestPFailClass" in test.test_name and test.status == "FAILED":
        return True

    return False


def extract_test_name(test_output: str) -> list:
    """
    Extract test info from result file using regular expression
    """
    result = []
    if "Global test environment tear-down" not in test_output:
        raise ValueError("Test result is not complete!!!")

    test_pattern = "\[\s*RUN\s*\] (?P<test_suite0>.+?)\.(?P<test_name0>.+?)\r?\n(?P<test_detail>[\s\S]*?)\[\s*(?P<test_status>SKIPPED|FAILED|OK)\s*\] (?P<test_suite1>.+?)\.(?P<test_name1>[^\s,.]+)"
    list_test = re.findall(test_pattern, test_output)
    for test in list_test:
        test_suite0 = test[0]
        test_name0 = test[1]
        test_detail = test[2]
        test_status = test[3]
        test_suite1 = test[4]
        test_name1 = test[5]
        if test_suite0 + test_name0 != test_suite1 + test_name1:
            raise ValueError(
                f"Test {test_suite0}.{test_name0} have wrong format!\n\n{test}"
            )

        test_info = TestInfo()
        test_info.test_suite = test_suite0
        test_info.test_name = test_name0
        test_info.status = test_status
        test_info.detail = test_detail
        result.append(test_info)
    return result


def calc_master_list(path: Path, session="GENERAL_TESTS"):
    result = []
    in_session = False
    with open(str(path), "r") as f:
        for line in f:
            line = line.strip()
            if line and not line.startswith("#"):
                # Detect session. Only get test name in session
                if (not in_session) and re.match(f"-- {session}", line):
                    in_session = True
                    continue
                if in_session and line.startswith("--"):
                    in_session = False
                    break
                if not in_session:
                    continue

                if line not in result:
                    result.append(line)
                else:
                    raise ValueError(f"Test {line} has been already listed!")
            else:
                # Ignore comment that start with '#'
                pass
    if not result:
        raise ValueError(f"Cannot find out any test name with session {session}!")
    return result


def check_unexecuted_test(test: TestInfo, remaining_test_list: list = None):
    if remaining_test_list is not None:
        test_name = f"{test.test_suite}.{test.test_name}"
        if test_name not in remaining_test_list:
            raise ValueError(
                f"Something went wrong! Test {test_name} is not in Master List!"
            )
        else:
            remaining_test_list.remove(test_name)
    else:
        # Feature is not used
        return


def check(test_output: str, master_list: Path):
    """
    Checking result of all test cases.
    """
    test_results = extract_test_name(test_output)
    master_list = calc_master_list(master_list)

    unexecuted_tests = master_list.copy() if master_list is not None else None
    test_issues = []
    test_remains = []
    for test in test_results:
        # Disable tests must not run
        if check_disable_test(test):
            test_remains.append(test)
        # Tests must FAIL
        elif test.status == "FAILED":
            if not check_test_fail(test):
                test_remains.append(test)
        # Tests must PASS
        elif test.status == "OK":
            if not check_test_pass(test):
                test_remains.append(test)
        # Tests must skip
        elif test.status == "SKIPPED":
            if not check_test_skip(test):
                test_remains.append(test)
        else:
            raise ValueError(
                f"Unknown status of test {test.test_suite}.{test.test_name}"
            )

        # Check to ensure all test in master list are executed
        check_unexecuted_test(test, unexecuted_tests)

    # Check for other cases
    for test in test_remains:
        if not check_others(test):
            test_issues.append(test)

    # There is test issue that does not match our expected
    if len(test_issues) > 0:
        logging.warning("Below tests have issue:")
        for test in test_issues:
            logging.warning(
                f'-- Test is {"PASS  " if test.status == "OK" else test.status} but name is {test.test_suite}.{test.test_name}'
            )
        raise RuntimeError(
            "Execution result of GTest tests run does not match expected result"
        )

    # Report unexecuted tests
    if unexecuted_tests is not None and len(unexecuted_tests) > 0:
        logging.warning(
            "Below test(s) is/are not executed (reference from Master List). Note that the option tests are not considered in this list and still need to be checked manually:"
        )
        for test in unexecuted_tests:
            logging.warning(f"-- {test}")


def report_macro_info(test_results):
    """
    Print GoogleTest define.
    """
    env_macro = []
    feature_macro = []
    test_pattern = "\n\[\s*INFO\s*].*:: (?P<gtest_macro>[\s\S]*?)\n"
    for test in test_results:
        if "EnvironmentDescribingMacrosP" in test.test_name:
            list_env_macro = re.findall(test_pattern, test.detail)
            for macro in list_env_macro:
                env_macro.append(macro)
        if "FeatureIndicatingMacrosP" in test.test_name:
            list_feature_macro = re.findall(test_pattern, test.detail)
            for macro in list_feature_macro:
                feature_macro.append(macro)
    logging.info("Below are GoogleTest defines:")
    print("Environment-Describing Macros:")
    for macro in env_macro:
        logging.info(f"-- {macro}")
    logging.info("Feature-Indicating Macros:")
    for macro in feature_macro:
        logging.info(f"-- {macro}")


def execute_test(command, result_in_stdout=False, result_file=None):
    """
    Execute test by given command
    """
    if result_in_stdout:
        if result_file is not None:
            with open(result_file, "wb") as stdout:
                subprocess.run(command, stdout=stdout, stderr=subprocess.STDOUT)
        else:
            raise ValueError("result_file must be provided with result_in_stdout=True")
    else:
        # Print executing info if the result is getted from a script.
        stdout = subprocess.run(
            command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT
        ).stdout.decode()
        logging.info(stdout)
