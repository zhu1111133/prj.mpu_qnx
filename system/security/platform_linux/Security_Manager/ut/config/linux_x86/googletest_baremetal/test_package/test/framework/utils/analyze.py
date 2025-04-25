# ============================================================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------------------------------------
# copyright (C) 2022 Robert Bosch GmbH.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
# Maintainer(s): EXTERNAL Vladislav Tsendrovskii (XC-DX/ESW4)
# ============================================================================================================

import re


class TestInfo:
    def __init__(self) -> None:
        self.status = ""
        self.test_suite = ""
        self.test_name = ""
        self.detail = ""


# determine expected result of test based on it's name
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


# build list of test results from log file
def extract_test_name(result_file: str) -> list:
    """
    Extract test info from result file using regular expression
    """
    result = []
    test_result = result_file
    if "Global test environment tear-down" not in test_result:
        raise ValueError("Test result is not complete!!!")

    test_pattern = "\[\s*RUN\s*\] (?P<test_suite0>.+?)\.(?P<test_name0>.+?)\r?\n(?P<test_detail>[\s\S]*?)\[\s*(?P<test_status>SKIPPED|FAILED|OK)\s*\] (?P<test_suite1>.+?)\.(?P<test_name1>[^\s,.]+)"
    list_test = re.findall(test_pattern, test_result)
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


# handle of special case
def check_others(test: TestInfo) -> bool:
    """
    Check for special cases
    """
    # Uninstantiated prarameterized tests that are not suppressed error
    if "TestPFailClass" in test.test_name and test.status == "FAILED":
        return "FAILED"
    return None


def check(test_results: str):
    """
    Checking result of all test cases.
    """
    test_results = extract_test_name(test_results)

    result = True
    result_table = []
    for test in test_results:
        # special case
        res = check_others(test)
        if res:
            expected_result = res

        elif check_disable_test(test):
            expected_result = "DISABLED"

        # Tests must FAIL
        elif check_test_fail(test):
            expected_result = "FAILED"

        # Tests must PASS
        elif check_test_pass(test):
            expected_result = "OK"

        # Tests must skip
        elif check_test_skip(test):
            expected_result = "SKIPPED"

        else:
            expected_result = "UNKNOWN"

        matched = expected_result == test.status
        if not matched:
            result = False

        result = {
            "suite": test.test_suite,
            "name": test.test_name,
            "result": test.status,
            "expected": expected_result,
            "matched": matched,
        }
        result_table.append(result)

    header = ["suite", "name", "result", "expected", "matched"]
    return result, header, result_table
