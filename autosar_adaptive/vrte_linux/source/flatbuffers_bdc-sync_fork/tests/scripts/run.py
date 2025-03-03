#!/usr/bin/env python3
# copyright 2022 Robert Bosch GmbH. All rights reserved.
""" Test runner

execute the selected tests (-t [bt|sct|ut])
"""

import os
import argparse
import logging
import shutil
import glob
import subprocess

from pathlib import Path
from typing import List

from pytatoo.qemu_ctrl import QemuCtrl
from pytatoo.util import Util
from paramiko import SSHClient, AutoAddPolicy
from scp import SCPClient

LOGGER: logging.Logger = logging.getLogger(__name__)


def find_repo_root(path: str) -> str:
    """
    Find the root of a git repository by searching for ".git" in parent directories

    :param str path: absolute path to start searching from
    """
    for i in Path(path).parents:
        git_dir = i.joinpath(".git")
        if git_dir.exists():
            return i

    return ""


def testbench(test_type: str):
    """
    Execute the selected tests

    :param test_type str: Type of test to execute
    """

    # Check that test_type is known
    if test_type not in ['ut', 'bt', 'sct']:
        LOGGER.error("testbench: Unknown test type selected: '%s'", test_type)
        return

    repo_root = find_repo_root(os.getcwd())

    # Execute the tests
    if test_type == "ut":
        LOGGER.debug("testbench: Executing unit tests")
        testbench_ut()
        test_results_path = os.path.join(repo_root, "_ut", "VRTE_UT", "_test_reports")
        testreport_dir = "_ut_reports"
    elif test_type == "sct":
        LOGGER.debug("testbench: Executing component tests")
        testbench_sct()
        test_results_path = os.path.join(repo_root, "_ct", "VRTE_SCT", "_test_reports")
        testreport_dir = "_ct_reports"
    elif test_type == "bt":
        LOGGER.debug("testbench: Executing binary tests")
        testbench_bt()
        test_results_path = os.path.join(repo_root, "_bt", "VRTE_BT", "_test_reports")
        testreport_dir = "_bt_reports"

    # Directory for the test reports
    report_dir = os.path.join(repo_root, "_test_reports", testreport_dir)

    if os.path.isdir(report_dir):
        # Remove existing results
        shutil.rmtree(report_dir)

    LOGGER.debug("report_dir: %s", report_dir)

    # Copy generated testresults to a test results folder shared by all tests
    shutil.copytree(test_results_path, report_dir, dirs_exist_ok=True)

    # Execute the host based tests
    if test_type == "bt":
        LOGGER.debug("testbench: Executing host based binary tests")
        testbench_host_bt()


def testbench_bt():
    """
    FC specific implementation of BT execution
    """

    # Find all BTs by searching for run.sh scripts
    bt_search_path = os.path.join(find_repo_root(os.getcwd()), "_bt", "VRTE_BT", "**", "run.sh")
    files = glob.glob(bt_search_path, recursive=True)

    # Execute BTs
    for f in files:
        # Change to the parent directory of the test
        os.chdir(os.path.dirname(f))

        # Execute the test
        LOGGER.info("Executing \"%s\"", f)
        with subprocess.Popen(['bash', f],
                                stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT) as out:
            out.communicate()
            exit_code = out.wait()
            LOGGER.info("Finished with exit_code \"%d\"", exit_code)


def testbench_host_bt():
    host_bt_search_path = os.path.join(find_repo_root(os.getcwd()), "tests", "VRTE_BT", "**", "run_on_host.py")
    files = glob.glob(host_bt_search_path, recursive=True)
    for f in files:
        LOGGER.info("Executing \"%s\"", f)
        with subprocess.Popen(['python3', f],
                              stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT) as out:
            out.communicate()
            exit_code = out.wait()
            LOGGER.info("Finished with exit_code \"%d\"", exit_code)


def testbench_sct():
    """
    FC specific implementation of SCT execution
    """

    # Find all SCTs by searching for run.sh scripts
    sct_search_path = os.path.join(find_repo_root(os.getcwd()), "_ct", "VRTE_SCT", "**", "run.sh")
    files = glob.glob(sct_search_path, recursive=True)

    # Execute SCTs
    for f in files:
        # Change to the parent directory of the test
        os.chdir(os.path.dirname(f))

        # Execute the test
        LOGGER.info("Executing \"%s\"", f)
        with subprocess.Popen(['bash', f],
                                stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT) as out:
            out.communicate()
            exit_code = out.wait()
            LOGGER.info("Finished with exit_code \"%d\"", exit_code)


def testbench_ut():
    """
    FC specific implementation of UT execution
    """

    # Find the script to run UTs
    run_batch_path = os.path.join(find_repo_root(os.getcwd()), "_ut", "run_batch.sh")

    # Change to the parent directory of the test script
    os.chdir(os.path.dirname(run_batch_path))

    # Execute the test
    LOGGER.info("Executing \"%s\"", run_batch_path)
    with subprocess.Popen(['bash', run_batch_path],
                            stdout=subprocess.PIPE,
                            stderr=subprocess.STDOUT) as out:
        out.communicate()
        exit_code = out.wait()
        LOGGER.info("Finished with exit_code \"%d\"", exit_code)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "-v",
        "--verbose",
        action="store_true",
        help="Enable verbose output"
    )

    parser.add_argument(
        '-t',
        '--type',
        choices=['ut', 'bt', 'sct'],
        help='type of tests to execute'
    )

    args = parser.parse_args()

    logging.basicConfig(
        level=logging.INFO, format="%(asctime)s [%(levelname)-5s] %(name)s %(message)s"
    )

    if args.verbose:
        LOGGER.setLevel(logging.DEBUG)
        LOGGER.debug("Enabled debug logging")

    if args.type is None:
        LOGGER.error("No test type given (-t)")
        exit(1)
    else:
        test_type = args.type

    # Create log directory for test logs
    log_dir = Path.joinpath(find_repo_root(os.getcwd()), "_logs")
    if log_dir.exists():
        shutil.rmtree(log_dir)
    os.makedirs(log_dir)

    # FC specific handling of tests
    testbench(test_type)
