#!/usr/bin/python

import os
import glob
import subprocess
import shutil

PROJECT_ROOT_DIR = ""
os.chdir("../../../../")
PROJECT_ROOT_DIR = os.getcwd()
print("PROJECT_ROOT_DIR:", PROJECT_ROOT_DIR)

UT_SCRIPT_PATH = f"{PROJECT_ROOT_DIR}/system/variant-service/ut/scripts"
UT_BIN_PATH = f"{PROJECT_ROOT_DIR}//system/variant-service/ut/build"



HTML_DIR_NAME = "utcoverage"
HTML_DIR = f"{PROJECT_ROOT_DIR}/system/variant-service/ut/scripts/{HTML_DIR_NAME}"
print("HTML_DIR: ", HTML_DIR)

#os.system("rm -fR {}".format(HTML_DIR))
if os.path.exists(f"{UT_SCRIPT_PATH}/utcoverage.html"):
    os.remove(f"{UT_SCRIPT_PATH}/utcoverage.html")

if os.path.exists(HTML_DIR):
    shutil.rmtree(HTML_DIR)

CSMES_FILE_PATH = f"{UT_BIN_PATH}/VARIANT_SERVICE_UT.csmes"
CSEXE_FILE_PATH = f"{UT_BIN_PATH}/VARIANT_SERVICE_UT.csexe"

# merge csmes files
csmes_files = glob.glob(f"{UT_BIN_PATH}/*.csmes")
csmes_files = [f for f in csmes_files if not (f.endswith(".a.csmes") or f.endswith(CSMES_FILE_PATH))]

cmd_cmmerge = f"/opt/coco-7.2.0/bin/cmmerge --append -o {CSMES_FILE_PATH} " + " ".join(csmes_files)
print(cmd_cmmerge)
os.system(cmd_cmmerge)

csexe_files = glob.glob(f"{UT_BIN_PATH}/*.csexe")
csexe_files = [f for f in csexe_files if not f.endswith(CSEXE_FILE_PATH)]

cmd_cmcsexeimport = f"/opt/coco-7.2.0/bin/cmcsexeimport --csmes={CSMES_FILE_PATH} --csexe={CSEXE_FILE_PATH} " \
                    + " ".join(csexe_files) + " --policy=merge --title=\"dead code feature\""
print(cmd_cmcsexeimport)
os.system(cmd_cmcsexeimport)


cmd_report = f"/opt/coco-7.2.0/bin/cmreport -m {CSMES_FILE_PATH} --html={HTML_DIR}"
print(cmd_report)
os.system(cmd_report)
