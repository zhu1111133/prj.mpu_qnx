#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

import csv
import sys
import os
import subprocess
import shutil

print("--- Check the dependency libraries ---\n")
retVal = os.system("pip list | grep matplotlib > /dev/null")

if retVal != 0:
    if os.system("pip install matplotlib") != 0:
        print("Can not install matplotlib")
        sys.exit()

retVal = os.system("pip list | grep XlsxWriter > /dev/null")
if retVal != 0:
    if os.system("pip install xlsxwriter") != 0:
        print("Can not install xlsxwriter")
        sys.exit()

import matplotlib.pyplot as plt
import xlsxwriter

mainLink = "https://rb-artifactory.bosch.com/artifactory/vrte-snapshot-local/Packages/aarch64/QNX/"
projectQualityLink = mainLink + "stm-aap-state-manager-project/"
projectSharedQualityLink = mainLink + "stm-aap-state-manager-project-shared-platform/"

argList = []
argList = sys.argv

###################################################
# Download and unzip .zip files
def downAndUnzipFile(argList, projectQualityLink, projectSharedQualityLink):
    fileList = []

    for i in range(len(argList) - 2):
        if argList[i + 2][0:1] == 'p':

            localName = "stm-aap-state-manager-project-QUALITY-" + argList[i + 2][2:len(argList[i + 2])]

            fileList.append(["project",\
                            localName + ".zip",\
                            localName,\
                            localName + "/resource/csv_reports/vrte_rmm_general_metrics_qnx_aarch64_stm-aap-state-manager-project.csv",\
                            argList[i + 2][2:len(argList[i + 2])]])
        else:

            localName = "stm-aap-state-manager-project-shared-platform-QUALITY-" + argList[i + 2][2:len(argList[i + 2])]

            fileList.append(["shared",\
                            localName + ".zip",\
                            localName,\
                            localName + "/resource/csv_reports/vrte_rmm_general_metrics_qnx_aarch64_stm-aap-state-manager-project-shared-platform.csv",\
                            argList[i + 2][2:len(argList[i + 2])]])

    # Download the files and unzip them
    print("--- Download the files and unzip them ---\n")
    for item in fileList:

        if item[0] == "project":
            downScript = "wget " + projectQualityLink + item[1]
        else:
            downScript = "wget " + projectSharedQualityLink + item[1]

        unzipScript = "unzip " + item[1] + " -d " + item[2] + " > /dev/null"

        if os.system(downScript) != 0:
            sys.exit()

        if os.system(unzipScript) != 0:
            sys.exit()

    return fileList

###################################################
# Draw bar chart function
def drawBarChart(versionBar, binSizeBar, chartName):
    newColors = ['green','blue','purple','brown','teal', 'black', 'red', 'yellow']
    plt.bar(versionBar, binSizeBar, color=newColors)
    plt.title('Compare Binary Size')
    plt.xlabel('Version')
    plt.ylabel('Binary Size')
    plt.savefig(chartName)

###################################################
# Generate the output data and chart to Excel file
def generateOutput2Excel(versionBar, binSizeBar, libSizeBar, binAndLibSizeBar, outputFileName):
    wb = xlsxwriter.Workbook(outputFileName)

    ws = wb.add_worksheet()

    headings = ['Version', 'Binary', 'Libraries', 'Binary + Libraries']

    ws.write_row('A1', headings)
    ws.write_column('A2', versionBar)
    ws.write_column('B2', binSizeBar)
    ws.write_column('C2', libSizeBar)
    ws.write_column('D2', binAndLibSizeBar)

    chart = wb.add_chart({'type':'column'})

    nameRowIndex = 0
    nameColIndex = 0

    categoryRowIndex = 0
    categoryColIndex = 0

    valueRowIndex = 0
    valueColIndex = 0

    sheetName = "Sheet1"
    for versionIndex in range(3):
        chart.add_series({
        'name':       [sheetName, 0, versionIndex + 1],
        'categories': [sheetName, 1, 0, len(versionBar), 0],
        'values':     [sheetName, 1, versionIndex + 1, len(versionBar), versionIndex + 1],
        })

    chart.set_title ({'name': 'Result of memory checker'})
    chart.set_x_axis({'name': 'Released Version'})
    chart.set_y_axis({'name': 'Memory size (B)'})

    chartType = 2
    chart.set_style(chartType)

    ws.insert_chart('H1', chart)

    wb.close()

###################################################
# Remove temporary files function
def removeTempFiles(fileList):
    for item in fileList:
        os.remove(item[1])
        shutil.rmtree(item[2])

# Compare the HEAD version with the current commit
if sys.argv[1] == '1':
    fileList = downAndUnzipFile(argList, projectQualityLink, projectSharedQualityLink)

    # Get the data from the .csv files
    dataList = []

    for item in fileList:
        sourceList = []

        with open(item[3]) as csvFile:
            csvReader = csv.reader(csvFile, delimiter=';')

            for txtLine in csvReader:
                if txtLine[0].find("/bin/") != -1 or txtLine[0].find("/lib/") != -1:
                    sourceList.append([txtLine[0], txtLine[1]])

            sourceList.sort()

            sourceList.insert(0, [item[4], ""])
            dataList.append(sourceList)

    # Write the result to the output file
    print("--- Generate output .csv file ---\n")
    outputFileName = "memory_compare_" + fileList[0][4] + "_" + fileList[1][4] + ".csv"

    with open(outputFileName, mode='w') as outputCSV:
        outputWriter = csv.writer(outputCSV, delimiter=',', quotechar='"', quoting=csv.QUOTE_MINIMAL)

        outputWriter.writerow(["File Name", dataList[0][0][0], dataList[1][0][0], "Deviation"])

        for i in range(len(dataList[0])):
            if i != 0:
                if dataList[0][0][0] == "HEAD":
                    outputWriter.writerow([dataList[0][i][0], dataList[0][i][1], dataList[1][i][1], int(dataList[1][i][1]) - int(dataList[0][i][1])])
                else:
                    outputWriter.writerow([dataList[0][i][0], dataList[0][i][1], dataList[1][i][1], int(dataList[0][i][1]) - int(dataList[1][i][1])])

    # Remove temporary files
    print("--- Remove temporary files ---\n")
    removeTempFiles(fileList)

#######################################################################################
# Compare size of binary and libs size of many version
elif sys.argv[1] == '2':

    fileList = downAndUnzipFile(argList, projectQualityLink, projectSharedQualityLink)

    # Get the data from the .csv files
    dataList = []
    dataList.append(["", "Binary", "Libs", "Binary + Libs"])
    versionBar          = []
    binSizeBar          = []
    libSizeBar          = []
    binAndLibSizeBar    = []

    for item in fileList:
        with open(item[3]) as csvFile:
            csvReader = csv.reader(csvFile, delimiter=';')

            libSize = 0
            binSize = 0
            binAndLibSize = 0

            for txtLine in csvReader:
                if txtLine[0].find("/bin/") != -1:
                    binSize = txtLine[1]
                    binAndLibSize += int(txtLine[1])

                if txtLine[0].find("/lib/") != -1:
                    libSize += int(txtLine[1])
                    binAndLibSize += int(txtLine[1])

            dataList.append([item[4], binSize, libSize, binAndLibSize])

        binAndLibSizeBar.append(int(binAndLibSize))
        binSizeBar.append(int(binSize))
        versionBar.append(item[4])
        libSizeBar.append(int(libSize))

    # Write the data to output file
    print("--- Generate output .csv file ---\n")
    outputCSVName = "memory_checker_"
    chartName = "memory_checker_"
    outputExcelName = "memory_checker_"

    for i in range(len(fileList)):
        if i != len(fileList) - 1:
            outputCSVName += fileList[i][4] + '_'
            chartName += fileList[i][4] + '_'
            outputExcelName += fileList[i][4] + '_'
        else:
            outputCSVName += fileList[i][4] + ".csv"
            chartName += fileList[i][4] + ".png"
            outputExcelName += fileList[i][4] + ".xlsx"

    with open(outputCSVName, mode='w') as outputCSV:
        outputWriter = csv.writer(outputCSV, delimiter=',', quotechar='"', quoting=csv.QUOTE_MINIMAL)

        for i in range(4):

            outLine = []

            for item in dataList:

                outLine.append(item[i])

            outputWriter.writerow(outLine)

    print("--- Generate the output data and chart to Excel file ---\n")
    generateOutput2Excel(versionBar, binSizeBar, libSizeBar, binAndLibSizeBar, outputExcelName)

    # Remove temporary files
    print("--- Remove temporary files ---\n")
    removeTempFiles(fileList)

print("--- Done ---")
