# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from enum import Enum
import subprocess
import os
import logging

logger = logging.getLogger(__name__)

# Global signal to stop all running threads
abort = False


class Overwrite(Enum):
    """Overwrite behavior when copying files."""
    NEVER = 0
    IF_NEWER = 1
    IF_DIFFERENT = 2
    ALWAYS = 3


class TestResult(Enum):
    """Result of the current test."""
    INIT = "INIT"
    PASSED = "PASSED"
    FAILED = "FAILED"
    FAILED_TIMEOUT = "FAILED_TIMEOUT"
    FAILED_ABORTED = "FAILED_ABORTED"


def get_abspath(path: str, maybe_root: str):
    """
    Resolve the given possibly relative path to an absolute path.

    If path is absolute, it is returned unaltered.
    If path is relative, it is returned prefixed by the given maybe_root.
    """
    if path.startswith("/") or path.startswith("$"):
        return path
    return os.path.join(maybe_root, path)


def run_cmd(cmd, print_output=False, shell=False):
    """Wrapper function to run a command."""
    # Capture in case we get an error, otherwise print
    debug_str = cmd
    if isinstance(cmd, list):
        debug_str = " ".join(cmd)
    logger.debug(f"Running cmd: {debug_str}")
    stdout_selector = subprocess.PIPE
    stderr_selector = subprocess.STDOUT
    if print_output:
        stdout_selector = None
        stderr_selector = None
    proc = subprocess.run(cmd, shell=shell, stdout=stdout_selector, stderr=stderr_selector)
    if proc.returncode != 0:
        output = ""
        if not print_output:
            output = proc.stdout.decode("utf-8")
        exception_msg = \
            "Cmd did not work:\n" + \
            f"{cmd}\n" + \
            f"{output}"
        raise Exception(exception_msg)
