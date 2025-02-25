import os
import glob
import subprocess
import shutil

HTML_DIR_NAME = "utcoverage"
HTML_DIR = "./{}_html".format(HTML_DIR_NAME)

#os.system("rm -fR {}".format(HTML_DIR))
if os.path.exists("utcoverage.html"):
    os.remove("utcoverage.html")

if os.path.exists("utcoverage_html"):
    shutil.rmtree("utcoverage_html")



CSMES_FILE_PATH = "../../../vrte/unitest/build/_linux_x86_bin_/unitest/einc/einc_UT.csmes"
CSEXE_FILE_PATH = "../../../vrte/unitest/build/_linux_x86_bin_/unitest/einc_UT.csexe"

# merge csmes files
csmes_files = glob.glob("../build/*.csmes")
csmes_files = [f for f in csmes_files if not (f.endswith(".a.csmes") or f.endswith(CSMES_FILE_PATH))]

cmd_cmmerge = f"/opt/coco-6.1.0/bin/cmmerge --append -o {CSMES_FILE_PATH} " + " ".join(csmes_files)
print(cmd_cmmerge)
os.system(cmd_cmmerge)

csexe_files = glob.glob("../build/*.csexe")
csexe_files = [f for f in csexe_files if not f.endswith(CSEXE_FILE_PATH)]

cmd_cmcsexeimport = f"/opt/coco-6.1.0/bin/cmcsexeimport --csmes={CSMES_FILE_PATH} --csexe={CSEXE_FILE_PATH} " \
                    + " ".join(csexe_files) + " --policy=merge --title=\"UT_Coverage_report\""


print(cmd_cmcsexeimport)
os.system(cmd_cmcsexeimport)

cmd_report_C1 = f"/opt/coco-6.1.0/bin/cmreport -m {CSMES_FILE_PATH}  --html={HTML_DIR_NAME}_C1 --coverage-decision"
print(cmd_report_C1)
os.system(cmd_report_C1)
cmd_report_C0 = f"/opt/coco-6.1.0/bin/cmreport -m {CSMES_FILE_PATH}  --html={HTML_DIR_NAME}_C0 --coverage-statement-block"
print(cmd_report_C0)
os.system(cmd_report_C0)