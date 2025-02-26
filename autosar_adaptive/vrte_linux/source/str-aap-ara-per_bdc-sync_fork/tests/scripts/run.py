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

def run_cmd(ssh: SSHClient, cmds: List[str]):
    """
    Run commands on the target

    :param SSHClient ssh: ssh Client to use
    :param list[str] cmds: list of commands to execute, needs full path to the binary
    """

    for i in cmds:
        cmd = i.strip()
        LOGGER.info("Executing \"%s\"", cmd)
        _, out, err = ssh.exec_command(
            f"(cd {os.path.dirname(cmd)}; ./{os.path.basename(cmd)})")
        exit_status = out.channel.recv_exit_status()

        if exit_status == 0:
            LOGGER.debug("run_cmd \"%s\" success", cmd)
        else:
            err = err.readlines()
            LOGGER.error("run_cmd: \"%s\" failed with %d - %s",
                         cmd, exit_status, err)


def collect_testresults(ssh: SSHClient, source: str, dest: str):
    """
    Collect test results from target

    :param SSHClient ssh: ssh Client to use
    :param str source: source directory on the target
    :param str dest: local destination directory
    """

    os.makedirs(dest, exist_ok=True)

    scp = SCPClient(ssh.get_transport())

    LOGGER.debug("collect: SRC: \"%s\" DST: \"%s\"", source, dest)

    # copy test result directory
    scp.get(source, dest, recursive=True)

    scp.close()


def testbench(test_type: str):
    """
    Execute the selected tests

    :param test_type str: Type of test to execute
    """

    # Check that test_type is known
    if test_type not in ['ut', 'bt', 'sct']:
        LOGGER.error("testbench: Unknown test type selected: '%s'", test_type)
        return

    # Open SSH connection to the qemu
    ssh = SSHClient()
    ssh.set_missing_host_key_policy(AutoAddPolicy)
    ssh.connect("127.0.0.1", 2210, "root", "root")

    # Execute the tests
    if test_type == "ut":
        LOGGER.debug("testbench: Executing unit tests")
        testbench_ut(ssh)
        testreport_dir = "_ut_reports"
    elif test_type == "sct":
        LOGGER.debug("testbench: Executing component tests")
        testbench_sct(ssh)
        testreport_dir = "_ct_reports"
    elif test_type == "bt":
        LOGGER.debug("testbench: Executing binary tests")
        testbench_bt(ssh)
        testreport_dir = "_bt_reports"

    # create directory for the test reports on the host
    report_dir = os.path.join(find_repo_root(
        os.getcwd()), "_test_reports", testreport_dir)

    if os.path.isdir(report_dir):
        shutil.rmtree(report_dir)
    os.makedirs(report_dir)

    LOGGER.debug("report_dir: %s", report_dir)

    # Collect the testresults (/. to copy contents of folder but not folder)
    collect_testresults(ssh, "/opt/vrte/_test_reports/.", report_dir)

    ssh.close()

    # Execute the host based tests
    if test_type == "bt":
        LOGGER.debug("testbench: Executing host based binary tests")
        testbench_host_bt()


def testbench_bt(ssh: SSHClient):
    """
    FC specific implementation of BT execution

    :param SSHClient ssh: ssh Client to use
    """

    # Get all tests to execute
    _, out, err = ssh.exec_command("find /opt/vrte/VRTE_BT -iname run.sh")
    exit_status = out.channel.recv_exit_status()

    if exit_status == 0:
        LOGGER.debug("testbench \"find\" success")
    else:
        err = err.readlines()
        LOGGER.error("testbench \"find\" failed with %d - %s",
                     exit_status, err)
        # Cannot execute tests!
        return

    # Execute the tests
    run_cmd(ssh, out.readlines())

def testbench_host_bt():
    host_bt_search_path = os.path.join(find_repo_root(os.getcwd()), "tests", "VRTE_BT", "**", "run_on_host.sh")
    files = glob.glob(host_bt_search_path, recursive=True)
    for f in files:
        LOGGER.info("Executing \"%s\"", f)
        with subprocess.Popen(['bash', f],
                                stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT) as out:
            out.communicate()
            exit_code = out.wait()
            LOGGER.info("Finished with exit_code \"%d\"", exit_code)

def testbench_sct(ssh: SSHClient):
    """
    FC specific implementation of SCT execution

    :param SSHClient ssh: ssh Client to use
    """

    # Get all tests to execute
    _, out, err = ssh.exec_command("find /opt/vrte/VRTE_SCT -iname run.sh")
    exit_status = out.channel.recv_exit_status()

    if exit_status == 0:
        LOGGER.debug("testbench \"find\" success")
    else:
        err = err.readlines()
        LOGGER.error("testbench \"find\" failed with %d - %s",
                     exit_status, err)
        # Cannot execute tests!
        return

    # Execute the tests
    run_cmd(ssh, out.readlines())


def testbench_ut(ssh: SSHClient):
    """
    FC specific implementation of UT execution

    :param SSHClient ssh: ssh Client to use
    """

    # Execute the tests
    run_cmd(ssh, ['/opt/vrte/run_batch.sh'])


if __name__ == "__main__":
    parser = argparse.ArgumentParser()

    parser.add_argument(
        "--wait",
        action="store_true",
        help="wait for key press before terminating QEMU"
    )
    parser.add_argument(
        "-n",
        "--dry-run",
        action="store_true",
        help="start QEMU image without running tests for debugging"
    )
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

    # Try to guess which test shall be executed if none is given
    if args.type is None:
        parent_dir = os.path.basename(Path.cwd())
        if parent_dir == "_ut":
            test_type = "ut"
        elif parent_dir == "_ct":
            test_type = "sct"
        elif parent_dir == "_bt":
            test_type = "bt"
        else:
            LOGGER.error("No test type given (-t) and guessing failed")
            exit(1)
        LOGGER.debug("Guessed test type: %s", test_type)
    else:
        test_type = args.type

    # Directory where the qemu-images are located
    test_dir = Path.cwd()

    # copy over the qcow2 image, that the original qcow2 stays unchanged
    shutil.copy(
        Path.joinpath(test_dir, "qemu-disk.qcow2"),
        Path.joinpath(test_dir, "qemu-disk-tmp.qcow2"),
    )

    # create log directory for qemu
    qemu_log_dir = Path.joinpath(test_dir, "logs")
    if qemu_log_dir.exists():
        shutil.rmtree(qemu_log_dir)
    os.makedirs(qemu_log_dir)

    # start target (QEMU)
    qemu = QemuCtrl("qemu-config.json")
    qemu.start()

    # FC specific handling of tests
    if not args.dry_run:
        testbench(test_type)

    if args.wait or args.dry_run:
        input("Press Enter to terminate QEMU ...")
