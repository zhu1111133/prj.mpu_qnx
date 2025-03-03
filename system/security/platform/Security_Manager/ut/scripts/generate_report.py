import os
import glob
import subprocess
import shutil

COCO_DIR = "/opt/coco-7.2.0/bin"
SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
UT_BUILD_PATH = SCRIPT_DIR + "/../build/_linux_x86_bin_/unitest/Security_UT/"
UT_BINARY = UT_BUILD_PATH + "Security_UT"

REPORT_PATH = SCRIPT_DIR + "/../build/report"

if os.path.exists(UT_BINARY):
    subprocess.run(UT_BINARY, cwd=UT_BUILD_PATH, shell=True)
else:
    print("pls build the ut binary first")
    exit()

os.makedirs(REPORT_PATH, exist_ok=True)

HTML_DIR_NAME = "utcoverage"
HTML_DIR = "./{}_html".format(HTML_DIR_NAME)
 
#os.system("rm -fR {}".format(HTML_DIR))
if os.path.exists("utcoverage.html"):
    os.remove("utcoverage.html")
 
if os.path.exists("utcoverage_html"):
    shutil.rmtree("utcoverage_html")
 
 
CSMES_FILE = "Security_UT.csmes"
CSEXE_FILE =  "Security_UT.csexe"
CSMES_FILE_PATH = UT_BUILD_PATH + CSMES_FILE
CSEXE_FILE_PATH = UT_BUILD_PATH + CSEXE_FILE
 
# merge csmes files
csmes_files = glob.glob(UT_BUILD_PATH + "*.csmes")
csmes_files = [f for f in csmes_files if not (f.endswith(".a.csmes") or f.endswith(CSMES_FILE))]
 
cmd_cmmerge = f"{COCO_DIR}/cmmerge --append -o {CSMES_FILE_PATH} " + " ".join(csmes_files)
print(cmd_cmmerge)
os.system(cmd_cmmerge)
 
csexe_files = glob.glob(UT_BUILD_PATH+"*.csexe")
csexe_files = [f for f in csexe_files if not f.endswith(CSEXE_FILE)]
 
cmd_cmcsexeimport = f"{COCO_DIR}/cmcsexeimport --csmes={CSMES_FILE_PATH} --csexe={CSEXE_FILE_PATH} " \
                    + " ".join(csexe_files) + " --policy=merge --title=\"UT_Coverage_report\""
 

subprocess.run(cmd_cmcsexeimport, cwd=REPORT_PATH, shell=True)
 
cmd_report_C1 = f"{COCO_DIR}/cmreport -m {CSMES_FILE_PATH}  --html={HTML_DIR_NAME}_C1 --coverage-decision"
print(cmd_report_C1)

subprocess.run(cmd_report_C1, cwd=REPORT_PATH, shell=True)
cmd_report_C0 = f"{COCO_DIR}/cmreport -m {CSMES_FILE_PATH}  --html={HTML_DIR_NAME}_C0 --coverage-statement-block"
print(cmd_report_C0)

subprocess.run(cmd_report_C0, cwd=REPORT_PATH, shell=True)
