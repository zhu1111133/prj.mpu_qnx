import os
import glob
import shutil

if os.path.exists("ut_report"):
    shutil.rmtree("ut_report")

cmd_cmmerge = f"cp ../build/_build_linux_x86_/app_monitor/prd_UT.csmes ../build"
print(cmd_cmmerge)
os.system(cmd_cmmerge)

os.chdir('../build')
for root, dirs, files in os.walk('.'):
    for file in files:
        if file.endswith('_UT'):
            test_path = os.path.join(root, file)
            command = f"./{test_path} --gtest_output=xml:'../scripts/ut_report/xml/'"
            os.system(command)

os.chdir('../scripts')

xml_files = sorted(glob.glob("ut_report/xml/*.xml"))
xml_file_path = ' '.join(xml_files)

htmlcmd = f'xsltproc gtest2html.xslt {xml_file_path} > ut_report/ut_report.html'
print(htmlcmd)
os.system(htmlcmd)


