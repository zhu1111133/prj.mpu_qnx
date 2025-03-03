# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

'''
TestRunner script for running a test

This script combines the test framework's building blocks from lib & com to build a test framework for COM use cases.
This file contains the main entry function, which defines which arguments are settable via cli.
It then passes control over to the ComTest class to set up and run the test.
'''

import os
import sys
import argparse

from com.com_test import json, TokenReplacer, MachinesConfig, TestConfig, ComTest, TestResult

# Append this folder to the sys path, so we can always import from lib
SCRIPT_FILE_PATH = os.path.dirname(__file__)
sys.path.append(SCRIPT_FILE_PATH)


######################################################
# Start of script
######################################################

def main():
    '''
    Test runner entry point.
    '''
    # TODO pip install the requirements.txt (e.g. paramiko)
    # os.system("pip install -r requirements.txt")
    # Set up & parse configurable arguments
    parser = argparse.ArgumentParser(
        description="TestRunner - Run a test via SSH and a json configuration file")
    parser.add_argument("-c", "--config", default="test.json",
                        help="Path to the test.json configuration. Default: current directory.")
    parser.add_argument("-m", "--machineConfig", default=f"..{os.sep}machines.json",
                        help="Path to the machines.json configuration. Default: parent directory.")
    parser.add_argument("-f", "--commonFilesConfig", default=f"..{os.sep}common_files.json",
                        help="Path to the common_files.json configuration. Default: parent directory.")
    parser.add_argument("-i", "--inputDir", default=os.getcwd(),
                        help="Base dir of the test source files (e.g. apps, config).")
    parser.add_argument("-o", "--outputDir", default=None,
                        help="Base dir of test output files (e.g. logs, test results).")
    args = parser.parse_args(sys.argv[1:])

    # We need to define outputDir later, because it could depend on testDir
    if args.outputDir is None:
        args.outputDir = os.path.join(args.inputDir, "_test")
    # Get the test config json and add configuration items, which are usually
    # the same and don't need duplication in the test jsons
    with open(args.config) as test_config:
        test_json: dict = json.load(test_config)
    with open(args.machineConfig) as machines_config:
        machines_json: dict = json.load(machines_config)
    if "testDir" not in test_json:
        test_json["testDir"] = args.inputDir
    if "outputDir" not in test_json:
        test_json["outputDir"] = args.outputDir
    if "tgtTestDir" not in test_json:
        test_json["tgtTestDir"] = os.path.join("/opt/testapps", test_json["name"])

    token_replacer = TokenReplacer({
        "${tgtTestDir}": test_json["tgtTestDir"],
        "${tgtEcuCfgDir}": "/opt/vrte/rb-com/etc/ecu-cfg/ar-20-11"})
    token_replacer.replaceInDict(test_json)

    machines = MachinesConfig(machines_json)
    target_test = ComTest(TestConfig(test_json, machines, args.commonFilesConfig))
    test_result = target_test.run(timeout=5*60)
    exit_status = 0 if test_result == TestResult.PASSED else 1
    sys.exit(exit_status)


if __name__ == "__main__":
    main()
