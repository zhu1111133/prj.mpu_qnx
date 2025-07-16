#!/usr/bin/env python
#
# @copyright 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# This script runs the uts and analyzes the result file for a set of suspicious strings
# indicating failed tests.

import subprocess
import os
import re
import argparse

def run_ut():
    """
    Run the unit tests and generate the coverage report.
    """

    # utsia
    command = "ara-dev build-test-environment --test-type unit -- image+assembly"

    # Use subprocess.run to execute the command
    subprocess.run(command, shell=True, check=True)

    # utr
    command = "ara-dev run-tests --test-type unit --"

    # Use subprocess.run to execute the command
    subprocess.run(command, shell=True, check=True)

def report():
    """
    Analyze and report the results of the unit tests.
    """

    # Get the current working directory
    cwd = os.getcwd()

    # Construct the relative path to the file _ut/_test_reports/ut_reports/function-cluster-unittest_reports.txt
    ut_report_file = os.path.join(cwd, "_ut/_test_reports/ut_reports/function-cluster-unittest_reports.txt")

    # Open the file and read the content
    with open(ut_report_file, "r") as file:
        content = file.read()

        # Define the set of strings to search for
        search_strings = [r'\[\s*FAILED\s*\]', r'\babort\b', r'\bsigsegv\b', r'\bsegmentation\b', r'\b: Failure\b', r'\bSegmentation fault\b']

        # Count the number of found lines with strings from the set
        number_of_suspicious_lines = 0
        failed_tests = []
        for line in content.splitlines():
            for string in search_strings:
                if re.search(string, line):
                    failed_tests.append(line)
                    number_of_suspicious_lines += 1
                    break  # Avoid counting a line multiple times if it contains more than one search string

        # Print the number of suspicious lines
        print("\nNumber of suspicious lines in 'function-cluster-unittest_reports.txt': " + str(number_of_suspicious_lines))
        print()
        # if failed_tests is not empty print out each line where one of the strings was found
        if failed_tests:
            print("Suspicious lines found:")
            for line in failed_tests:
                print(line)
            print()

# main function
if __name__ == "__main__":
    # create a parser for the command line arguments
    parser = argparse.ArgumentParser()
    parser.add_argument("--skip", action="store_true", help="skip the unit tests")

    # parse the command line arguments
    args = parser.parse_args()

    # run the unit tests and generate the coverage report, unless --skip is set
    if not args.skip:
        run_ut()

    # print out the failed unit tests
    report()

