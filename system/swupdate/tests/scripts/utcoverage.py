import os
import glob
import subprocess
import shutil

HTML_DIR_NAME = "utcoverage"
HTML_DIR = "./{}_html".format(HTML_DIR_NAME)

if os.path.exists("ut"):
    shutil.rmtree("ut")
if os.path.exists("ut_report"):
    shutil.rmtree("ut_report")

#os.system("rm -fR {}".format(HTML_DIR))
if os.path.exists("utcoverage.html"):
    os.remove("utcoverage.html")

if os.path.exists("utcoverage_html"):
    shutil.rmtree("utcoverage_html")


cmd_cmmerge = f"mkdir ut"
print(cmd_cmmerge)
os.system(cmd_cmmerge)
cmd_cmmerge = f"cp ../../../vrte/unitest/build/_linux_x86_bin_/unitest/swupdate/Components/swupdate_otaclient_UT.csmes ut/"
print(cmd_cmmerge)
os.system(cmd_cmmerge)
cmd_cmmerge = f"cp ../../../vrte/unitest/build/_linux_x86_bin_/unitest/swupdate/Components/FunctionManager/libFunctionManager.a.csmes ut/"
print(cmd_cmmerge)
os.system(cmd_cmmerge)
cmd_cmmerge = f"cp ../../../vrte/unitest/build/_linux_x86_bin_/unitest/swupdate/swupdate_otaclient_UT ut/"
print(cmd_cmmerge)
os.system(cmd_cmmerge)
cmd_cmmerge = f"cp ../../../vrte/unitest/build/_linux_x86_bin_/unitest/swupdate/pkgmgr_UT ut/"
print(cmd_cmmerge)
os.system(cmd_cmmerge)
cmd_cmmerge = f"cp ../../../vrte/unitest/build/_linux_x86_bin_/unitest/swupdate/stepmgr_UT ut/"
print(cmd_cmmerge)
os.system(cmd_cmmerge)
cmd_cmmerge = f"cp ../../../vrte/unitest/build/_linux_x86_bin_/unitest/swupdate/vehicle_package_manifest_UT ut/"
print(cmd_cmmerge)
os.system(cmd_cmmerge)
cmd_cmmerge = f"cp ../../../vrte/unitest/build/_linux_x86_bin_/unitest/swupdate/submgr_UT ut/"
print(cmd_cmmerge)
os.system(cmd_cmmerge)

CSMES_FILE_PATH = "swupdate_otaclient_UT.csmes"
CSEXE_FILE_PATH = "swupdate_otaclient_UT.csexe"

# execute UT and generate ut_report
os.chdir('ut')
for root, dirs, files in os.walk('.'):
    for file in files:
        if file.endswith('_UT'):
            test_path = os.path.join(root, file)
            command = f"./{test_path} --gtest_output=xml:'ut_report/xml/'"
            os.system(command)

xml_files = sorted(glob.glob("ut_report/xml/*.xml"))
xml_file_path = ' '.join(xml_files)

htmlcmd = f'xsltproc gtest2html.xslt {xml_file_path} > ut_report/ut_report.html'
print(htmlcmd)
os.system(htmlcmd)


# merge csmes files
csmes_files = glob.glob("./*.csmes")
csmes_files = [f for f in csmes_files if not (f.endswith(".a.csmes") or f.endswith(CSMES_FILE_PATH))]

cmd_cmmerge = f"/opt/coco-6.1.0/bin/cmmerge --append -o {CSMES_FILE_PATH} " + " ".join(csmes_files)
print(cmd_cmmerge)
os.system(cmd_cmmerge)

csexe_files = glob.glob("./*.csexe")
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