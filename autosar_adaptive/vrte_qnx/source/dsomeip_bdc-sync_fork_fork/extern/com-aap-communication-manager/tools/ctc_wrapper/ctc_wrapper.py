# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

#################################################################
#
#                        CTC WRAPPER
# 
# A simple script to provide rudimentary support for executing
# CTC++ locally.
#
# HOW TO:
# -------
# Call it with the name of the test you want to generate coverage
# reports for.
# For example:
# 'python3 ctc_wrapper.py transport_UT'
#
# LIMITATIONS & HINTS:
# ------------
# - Build folder has to be _build
# - The codecoverage package needs to be available where the VRTE puts it:
#   /home/$ENV{USER}/.conan/data/codecoverage/1.0.4/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31
# - License server must be given via ENV variable LM_LICENSE_FILE
# 
#################################################################

import argparse
import os
import re
import subprocess
import sys

ScriptPath = os.path.dirname(os.path.abspath(__file__))
User = os.environ["USER"]

#################################################################
#
# Temp. list of global variables for configuration
#
#################################################################

# Base path of the cmake project
ProjectPath = os.path.abspath(os.path.join(ScriptPath, "..", ".."))
# Location of the symbol file
SymFilePath = os.path.join(ProjectPath, "_build", "ALL.sym")
# Path of the codecoverage conan package
CodeCoveragePath = "/home/" + User + "/.conan/data/codecoverage/1.0.4/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31"
# CTC executables required for generating the report
Ctc2Dat = os.path.join(CodeCoveragePath, "ctctool", "bin", "ctc2dat")
CtcPost = os.path.join(CodeCoveragePath, "ctctool", "bin", "ctcpost")
Ctc2Html = os.path.join(CodeCoveragePath, "ctctool", "bin", "ctc2html")


#################################################################
#
# Temp. list of ENV vars required for CTC
#
#################################################################

# This is where CTC looks for ctc.ini (on Linux at least, says the ctc docu..)
os.environ["CTCHOME"] = os.path.join(CodeCoveragePath, "ctc-cfg", "cloud")


#################################################################
#
# The actual script code...
#
#################################################################


######################################################
# Start of script
######################################################

if __name__ == "__main__":
    # Set up & parse arguments
    parser = argparse.ArgumentParser(description="ctc_wrapper - Can't do much, but that also not very well!")
    parser.add_argument("ut_name", help="Name of the UT to generate a report for.")
    args = parser.parse_args(sys.argv[1:])

    # Check whether LM_LICENSE_FILE is available
    if "LM_LICENSE_FILE" not in os.environ:
        raise ValueError("ENV var LM_LICENSE_FILE must be set for CTC coverage postprocessing.")

    # Get the test name, allow with or without _UT suffix (we only support UTs anyway)
    testName = args.ut_name

    # Directory of the instrumented & executed test
    # cwd = os.path.join(ProjectPath, "_build", "tests", "VRTE_UT", testName)
    cwd = os.path.join("/export/vm/qnx_vm_x86_64/machines/10/share/__ln/opt/testapps", testName)
    MonTxtFilePath = os.path.join(cwd, "MON.txt")
    MonDatFilePath = os.path.join(cwd, "MON.dat")


    # Convert the MON.txt to MON.dat
    # HINT:
    # "-s" means no log messages, leave out if there are problems to be analyzed
    Ctc2DatCmd = "cd " + cwd + " && " + Ctc2Dat + " -s " + " -i " + MonTxtFilePath + " -o " + os.path.join(cwd, MonDatFilePath)
    ret = subprocess.call(Ctc2DatCmd, shell=True)
    if(ret != 0):
        print("ctc2dat failed!")
        exit(1)

    # Convert the MON.dat to some text report
    CtcPostCmd = "cd " + cwd + " && " + CtcPost + " -fd " + SymFilePath + " " + MonDatFilePath + " -nf */tests/* -nf */extern/* " + " -p report.txt"
    ret = subprocess.call(CtcPostCmd, shell=True)
    if(ret != 0):
        print("ctcpost failed!")
        exit(1)

    # Convert the text report to a HTML Report
    Ctc2HtmlCmd = "cd " + cwd + " && " + Ctc2Html + " -nsb " + " -t 85 " + " -i report.txt"
    ret = subprocess.call(Ctc2HtmlCmd, shell=True)
    if(ret != 0):
        print("ctc2html failed!")
        exit(1)

    HtmlFilePath = os.path.abspath(cwd + "/CTCHTML")
    print("Coverage report generated in: " + HtmlFilePath)

    exit(0)
