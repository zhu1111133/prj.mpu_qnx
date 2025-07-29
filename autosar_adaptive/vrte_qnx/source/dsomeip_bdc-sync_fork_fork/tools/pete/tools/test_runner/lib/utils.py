# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from enum import Enum
import os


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


def print_and_log(prefix, string, file_obj=None, print_string=True):
    """Print a line to the console and write it to a file, if given."""
    line = prefix + string
    if print_string:
        print(line, flush=True)  # Flushing somehow required when invoked via ctest
    if file_obj:
        file_obj.write(line + "\n")
        file_obj.flush()


def shell_cmd_local(cmd):
    print(cmd, flush=True)
    result = os.system(cmd)
    if result != 0:
        raise Exception("cmd did not work: %s" % cmd)
