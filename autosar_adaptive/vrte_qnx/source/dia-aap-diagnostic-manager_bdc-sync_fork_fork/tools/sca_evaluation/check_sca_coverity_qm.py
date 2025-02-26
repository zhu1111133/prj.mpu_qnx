#!/usr/bin/env python

# This script runs Coverity with the option for QM and prints out the (QM-) filtered defects.
# The script can be called with or without the parameter -s or --run-sca.
# If it is called without the parameter -s or --run-sca, the script will only analyze the coverity report json file and print out the defects.
# Otherwise with the parameter -s or --run-sca, the script will run coverity and then analyze the coverity report json file and print out the defects.
#
# Take care to build the project before without the unit tests.
# Otherwise the static code analysis will also analyze the unit test code and the number of defects will be much higher.
#
# @copyright 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

import subprocess
import json
import argparse
import os

def run_sca():
    """
    Run sca with the option for QM and print out the (QM-) filtered defects.
    """

    # Define the command as a string
    command = "ara-dev sca clean && ara-dev sca run --skip-astree --coverity-profile phase3-qm"

    # Use subprocess.run to execute the command
    subprocess.run(command, shell=True, check=True)

def report():
    """
    Read the coverity report json file and print out the defects together with some essential information.
    """

    # Get the current working directory
    cwd = os.getcwd()

    # Construct the relative path to the JSON file
    json_file = os.path.join(cwd, "_sca/coverity_data/coverity_report.json")

    # Open the file and read the content
    with open(json_file, "r") as file:
        content = file.read()

    # interpret the content as json
    data = json.loads(content)

    # print the number of defects
    print()
    print("Number of QM filtered defects: " + str(len(data["issues"])))

    # print out the type, mainEventFilePathname, mainEventLineNumber and mainEventColumnNumber of each defect in one line for each defect
    for issue in data["issues"]:
        print("Type: " + issue["type"] + ", File: " + issue["mainEventFilePathname"] + ", Line: " + str(issue["mainEventLineNumber"]) + ", Column: " + str(issue["mainEventColumnNumber"]))

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--skip-sca', action='store_true', default=False,
                        help='If set, the run_sca() function will be skipped.')
    args = parser.parse_args()

    if not args.skip_sca:
        run_sca()

    # Analyze the coverity report json file and print out the defects.
    report()

if __name__ == "__main__":
    main()