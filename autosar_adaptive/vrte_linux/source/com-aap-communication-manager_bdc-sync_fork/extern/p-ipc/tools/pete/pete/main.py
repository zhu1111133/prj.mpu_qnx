# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
pete main module for running generic tests.

This example script combines pete's building blocks to provide a generic test framework with all common functionality.
This file contains the main entry function called run, which defines which arguments are settable via cli.
It then passes control over to the Test class to set up and run the test.
"""

import argparse
from argparse import RawTextHelpFormatter
import datetime
import json
import logging
import os
import sys
import time
from typing import List

# All internal imports need to be absolute or relative, depending on
# whether we are running in script mode or module mode
if __name__ == "__main__":
    # Append the package to sys path to make it available
    # to the modules
    script_dir = os.path.dirname(__file__)
    pete_dir = os.path.abspath(os.path.join(script_dir, ".."))
    sys.path.append(pete_dir)
    # Environment
    from lib.environment import Environment
    # Classes we use for the default environment
    from lib.test_runner import TestRunner
    from lib.machine_server_base import MachineServerBase
    from lib.machine_server_qemu_qnx_standalone import MachineServerQemuQnxStandalone
    from lib.machine_server_qemu_qnx_vvc import MachineServerQemuQnxVvc
    from lib.interceptor_gtest import InterceptorGtest
    # Json Configuration of the test
    from lib.test_config import TestConfig
    # Definition of a TestResult with PASSED or FAILED_xyz return values
    from lib.utils import TestResult
    # Default Test class
    from lib.test import Test
    # Helper to get absolute paths more easily
    from lib import utils
else:
    # Environment
    from .lib.environment import Environment
    # Classes we use for the default environment
    from .lib.test_runner import TestRunner
    from .lib.machine_server_base import MachineServerBase
    from .lib.machine_server_qemu_qnx_standalone import MachineServerQemuQnxStandalone
    from .lib.machine_server_qemu_qnx_vvc import MachineServerQemuQnxVvc
    from .lib.interceptor_gtest import InterceptorGtest
    # Json Configuration of the test
    from .lib.test_config import TestConfig
    # Definition of a TestResult with PASSED or FAILED_xyz return values
    from .lib.utils import TestResult
    # Default Test class
    from .lib.test import Test
    # Helper to get absolute paths more easily
    from .lib import utils


logger = logging.getLogger(__name__)


def get_default_environment() -> Environment:
    """Return an envirnoment initialized with pete's common building blocks."""
    env = Environment()
    env.machine_servers = {
        "qemu_qnx_standalone": MachineServerQemuQnxStandalone,
        "qemu_qnx_vvc": MachineServerQemuQnxVvc,
        "stub": MachineServerBase}
    env.test_runners = {
        None: TestRunner,
        "": TestRunner}
    env.interceptors = [
        InterceptorGtest()]
    return env


def run(argv: List[str] = sys.argv[1:], environment: Environment = get_default_environment()):
    """
    pete's main function, automatically called when used in script mode.

    This run function provides an example configuration to combine pete's
    building blocks into a generic test framework.
    """
    # Activate logging module, early stage for development:
    # Enable debug log level and print everything to one log file.
    logging.basicConfig(
        format="%(asctime)s %(levelname)-8s %(name)s %(message)s",
        datefmt='%Y-%m-%d %H:%M:%S',
        level=logging.DEBUG, filename="pete_debug.log", filemode="w")

    start_time = time.time()
    logger.debug("Start of run function")

    # Set up & parse configurable arguments
    parser = argparse.ArgumentParser(
        description="PETE - Python-based Extensible Testing Environment.\n"
                    "Run tests with automated target deployment, based on json configuration files.",
        formatter_class=RawTextHelpFormatter)
    parser.add_argument("-t", "--test", metavar="<path>", default="test.json",
                        help="Path to the test json.\n"
                        "Default: test.json in current directory.")
    parser.add_argument("-m", "--machines", metavar="<path>", default=None,
                        help="Path to the machines json.\n"
                        "Default: machines.json in parent directory of test.")
    parser.add_argument("-c", "--commonFiles", metavar="<path>", default=None,
                        help="Path to the common files json.\n"
                        "Default: None.")
    parser.add_argument("-o", "--outputDir", metavar="<path>", default=None,
                        help="Local dir of the test output files (e.g. logs, test results).\n"
                        "Default: Directory \"_test\" under the dir of the test json.")
    parser.add_argument("-lt", "--localTestDir", metavar="<path>", default=None,
                        help="Local dir of the test input files (e.g. apps, config).\n"
                        "Default: Directory of the test json.")
    args = parser.parse_args(argv)

    # Resolve all parameters based on priority cli -> json -> default
    # We need to ensure we process the configuration in the right order, depending
    # on the dependencies between them

    # First get the test json to find out which parameters are also set there
    test_json_dir_path = os.path.abspath(os.path.dirname(args.test))
    with open(args.test, encoding="utf8") as test_config_file:
        test_json: dict = json.load(test_config_file)

    # Now interpret all parameters
    if args.localTestDir:
        if "localTestDir" in test_json:
            logger.warning("\"localTestDir\" in test json overridden by command line argument.")
        test_json["localTestDir"] = os.path.abspath(args.localTestDir)
    elif "localTestDir" in test_json:
        test_json["localTestDir"] = utils.get_abspath(test_json["localTestDir"], test_json_dir_path)
    else:
        test_json["localTestDir"] = test_json_dir_path

    if args.outputDir:
        if "outputDir" in test_json:
            logger.warning("\"outputDir\" in test json overridden by command line argument.")
        test_json["outputDir"] = os.path.abspath(args.outputDir)
    elif "outputDir" in test_json:
        test_json["outputDir"] = utils.get_abspath(test_json["outputDir"], test_json_dir_path)
    else:
        test_json["outputDir"] = os.path.join(test_json_dir_path, "_test")

    if args.machines:
        if "machines" in test_json:
            logger.warning("\"machines\" in test json overridden by command line argument.")
        test_json["machines"] = os.path.abspath(args.machines)
    elif "machines" in test_json:
        test_json["machines"] = utils.get_abspath(test_json["machines"], test_json_dir_path)
    else:
        test_json["machines"] = os.path.join(test_json_dir_path, "..", "machines.json")

    if args.commonFiles:
        if "commonFiles" in test_json:
            logger.warning("\"commonFiles\" in test json overridden by command line argument.")
        test_json["commonFiles"] = os.path.abspath(args.commonFiles)
    elif "commonFiles" in test_json:
        test_json["commonFiles"] = utils.get_abspath(test_json["commonFiles"], test_json_dir_path)
    else:
        test_json["commonFiles"] = None

    # A test directory on the target is mandatory, use a default one if none is given
    # TODO: Do we need this also configurable per cli?
    # Probably yes, if the binaries have been deployed for us
    if "remoteTestDir" not in test_json:
        test_json["remoteTestDir"] = os.path.join("/opt/testapps", test_json["name"])

    # We support variable syntax ${myvar} in the jsons for just-in-time replacement
    # The time has come ;-)
    environment.token_replacer.insertEntries({
        "${localTestDir}": test_json["localTestDir"],
        "${outputDir}": test_json["outputDir"],
        "${remoteTestDir}": test_json["remoteTestDir"],
        "${myCustomDir}": "/opt/pete_demo"})
    environment.token_replacer._replaceInDict(test_json)

    with open(test_json["machines"], encoding="utf8") as machines_config_file:
        machines_json: dict = json.load(machines_config_file)
        environment.token_replacer._replaceInDict(machines_json)

    # common_files.json is optional
    common_files_json: dict = None
    common_files_path = test_json["commonFiles"]
    if common_files_path:
        with open(common_files_path, encoding="utf8") as common_files_config_file:
            common_files_json = json.load(common_files_config_file)
            # If we use relative paths in the common files json, it's more
            # intuitive if these are relative to the json file itself
            common_files_json["__baseDir"] = os.path.abspath(os.path.dirname(common_files_path))
            environment.token_replacer._replaceInDict(common_files_json)

    test_config = TestConfig(test_json, machines_json, common_files_json)
    test_config.assert_src_paths_available()

    test = Test(test_config, environment)
    test_result = test.run(timeout=5*60)
    exit_status = 0 if test_result == TestResult.PASSED else 1

    end_time = time.time()
    delta_time = int(end_time-start_time)
    logger.debug("End of run function, total time %s", str(datetime.timedelta(seconds=delta_time)))
    logger.debug("Returning exit status %i", exit_status)

    # Exit without raising an exception, we use the exit status to report a failed test
    return exit_status


if __name__ == "__main__":
    try:
        ret = run()
        # Exit without raising an exception, we use the exit status to report a failed test
        os._exit(ret)  # pylint: disable=protected-access
    except Exception as e:
        logger.error("Exiting due to uncaught exception")
        logger.exception(e)
        raise
