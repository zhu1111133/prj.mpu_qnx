#!/usr/bin/env python

# This script runs Astree with the option for QM and prints out the (QM-) filtered defects.
#
# Take care to build the project before without the unit tests.
# Otherwise the static code analysis will also analyze the unit test code and the number of
# defects will be much higher.
#
# @copyright 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

import argparse
import subprocess
import os
import xmltodict

def run_astree():
    """
    Run astree with the option for QM and print out the (QM-) filtered defects.
    """

    # Define the command as a string
    command = "ara-dev sca clean && ara-dev sca run --skip-coverity --astree-profile phase3-qm"

    # Use subprocess.run to execute the command
    subprocess.run(command, shell=True, check=True)

def print_findings(data):
    """
    Analyze and print out some information to the findings of the astree report.
    """
    if "analysis" in data.get("a3c", {}):
        if "findings" in data["a3c"]["analysis"]:
            if data["a3c"]["analysis"]["findings"] is not None:
                if "finding" in data["a3c"]["analysis"]["findings"]:
                    finding = data["a3c"]["analysis"]["findings"]["finding"]
                    # print out the text of each finding
                    # The exact location will not be given out yet. Could be extended in the future.
                    for element in finding:
                        duplicate = element["@duplicate"]
                        if duplicate == '0':
                            textline = element["textline"]
                            for element in textline:
                                if isinstance(element, dict) and "#text" in element:
                                    print(element["#text"])
                            print()

def report():
    """
    Read the astree report xml file and print out the defects together with some essential information.
    """

    # Get the current working directory
    cwd = os.getcwd()

    # Construct the relative path to the JSON file
    xml_file = os.path.join(cwd, "_sca/astree_data/vrte_astree_report_xml-report.xml")

    # Open the file and read the content
    with open(xml_file, "r", encoding="utf-8") as file:
        content = file.read()

    # interpret the xml content
    data = xmltodict.parse(content)

    # search in data dict for 'analysis' and then in 'summary' and determine the value for 'rule_violations'
    rule_violations = data["a3c"]["analysis"]["summary"]["@rule_violations"]

    # print out the number of rule violations
    print()
    print("Number of rule violations: " + rule_violations)
    print()

    print_findings(data)

    if rule_violations != '0':
        print("Hint: Look into vrte_astree_report_text-report.txt or vrte_astree_report_alarms-by-file.html for further information.")

def main():
    """
    Main function
    """

    # Create the parser
    parser = argparse.ArgumentParser(description="Process some integers.")

    # Add the arguments
    parser.add_argument('--skip', action='store_true',
                        help='an optional argument to skip run_astree')

    # Parse the arguments
    args = parser.parse_args()

    if not args.skip:
        run_astree()

    # report will be given out in any case
    report()

if __name__ == "__main__":
    main()