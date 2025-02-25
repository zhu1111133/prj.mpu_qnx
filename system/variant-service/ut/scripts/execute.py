#!/usr/bin/python

import os
import glob
import shutil

PROJECT_ROOT_DIR = ""
os.chdir("../../../../")
PROJECT_ROOT_DIR = os.getcwd()
print("PROJECT_ROOT_DIR:", PROJECT_ROOT_DIR)


UT_REPORT_PATH = f"{PROJECT_ROOT_DIR}/system/variant-service/ut/scripts/ut_report"
UT_SCRIPT_PATH = f"{PROJECT_ROOT_DIR}/system/variant-service/ut/scripts"
UT_BIN_PATH = f"{PROJECT_ROOT_DIR}/system/variant-service/ut/build"

os.system(f"rm -rf {UT_BIN_PATH}")
os.system(f"rm -rf {UT_REPORT_PATH}")




if os.path.exists(UT_REPORT_PATH):
   shutil.rmtree(UT_REPORT_PATH)

if not os.path.exists(UT_BIN_PATH):
    os.makedirs(UT_BIN_PATH)

os.makedirs(UT_REPORT_PATH, exist_ok=True)
os.makedirs(UT_BIN_PATH, exist_ok=True)

# Copy bin .cexe .csmes to variant-service build folder
cmd_cmmerge = f"cp {PROJECT_ROOT_DIR}/unittest/build/_linux_x86_bin_/unitest/variant-service/VARIANT_SERVICE_UT* {UT_BIN_PATH}"
print(cmd_cmmerge)
os.system(cmd_cmmerge)

# Change current dir to ut build and run bin
os.chdir(UT_BIN_PATH)
for root, dirs, files in os.walk('.'):
    for file in files:
        if file.endswith('_UT'):
            test_path = os.path.join(root, file)
            command = f"./{test_path} --gtest_output=xml:'{UT_SCRIPT_PATH}/ut_report/xml/'"
            os.system(command)


os.chdir(UT_SCRIPT_PATH)
xml_files = sorted(glob.glob(f"{UT_REPORT_PATH}/xml/*.xml"))
xml_file_path = ' '.join(xml_files)


if not os.path.exists(UT_REPORT_PATH):
    os.makedirs(UT_REPORT_PATH)
htmlcmd = f'xsltproc gtest2html.xslt {xml_file_path} > {UT_REPORT_PATH}/ut_report.html'
print(htmlcmd)
os.system(htmlcmd)


