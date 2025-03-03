import openpyxl
import os

from utils import *

# script start
if __name__ == "__main__":
    tagInsertions = dict()
    statusOverrides = dict()
    chapters = list()
    wb = openpyxl.load_workbook("tools/sphinx_utils/COM_REQ_assignments.xlsx")
    ws = wb.active
    for row in ws.iter_rows(min_row=2):
        check = row[0].value
        if (check is not None) and not (str(check).startswith("x_")):
            depth = str(row[1].value)
            chapter = row[2].value
            tag = row[3].value
            status = row[4].value
            chapters.append(Chapter(chapter, tag, status))
            key = depth + "," + chapter

    scriptDir = os.path.dirname(os.path.realpath(__file__))

    # Step 1: Insert tags and overrides statusses
    outputDir = os.path.join(scriptDir, "tmp")
    os.makedirs(outputDir, exist_ok=True)
    processRstFile(
        "tools/sphinx_utils/AUTOSAR_SWS_CommunicationManagement_old.rst",
        "tools/sphinx_utils/tmp/AUTOSAR_SWS_CommunicationManagement.rst",
        chapters)