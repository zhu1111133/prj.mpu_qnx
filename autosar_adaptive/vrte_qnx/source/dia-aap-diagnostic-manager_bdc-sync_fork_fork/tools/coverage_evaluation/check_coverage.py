#!/usr/bin/env python
#
# @copyright 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# This script runs the coverage evaluation and the post process for the coverage statistics.

import subprocess
import os
import re

def run_coverage():
    """
    Run the coverage evaluation
    """

    # utsia
    command = "ara-dev build-test-environment --test-type unit -- image+assembly"
    subprocess.run(command, shell=True, check=True)

    # utr
    command = "ara-dev run-tests --test-type unit --"
    subprocess.run(command, shell=True, check=True)

    # do coverage
    command = "ara-dev cc run"
    subprocess.run(command, shell=True, check=True)

def run_statistics():
    """
    Run the coverage statistics
    """

    # Parser_HtmlToExcl.py
    command = "python ./tools/coverage_evaluation/Parser_HtmlToExcl.py --mode=convert --file1=./_quality/unit_tests/code_coverage_reports/index.html"

    # Use subprocess.run to execute the command
    subprocess.run(command, shell=True, check=True)

    # run ./tools/ut_util/check_ut.py --skip
    command = "python ./tools/ut_util/check_ut.py --skip"
    subprocess.run(command, shell=True, check=True)

# main function
if __name__ == "__main__":
    run_coverage()
    run_statistics()


