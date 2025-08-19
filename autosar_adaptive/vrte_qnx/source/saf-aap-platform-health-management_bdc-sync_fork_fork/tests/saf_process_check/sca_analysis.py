#!/usr/bin/python
# ********************************************************************************************************************
# * copyright (c) 2023, ETAS GmbH. All rights reserved.                                                              *
# *                                                                                                                  *
# * The reproduction, distribution and utilization of this file as                                                   *
# * well as the communication of its contents to others without express                                              *
# * authorization is prohibited. Offenders will be held liable for the                                               *
# * payment of damages. All rights reserved in the event of the grant                                                *
# * of a patent, utility model or design.                                                                            *
# ********************************************************************************************************************

import csv
import typing 

def analyze_sca_report(PROJECT_ROOT: str, isPipeline: bool) -> typing.Tuple[str, int]:
    """
    analyze sca report

    :param: PROJECT_ROOT: project root folder
    :param: isPipeline:   Is Azure pipeline the running environment?

    :return: unassessed warning report data, count of unassessed warnings
    """

    data = ''
    countUnassessed=-1
    exclude_file_list = []
    alignStr = ''
    markdownStr = ''

    try:
        if(isPipeline == True):
            excludefilepath = f"{PROJECT_ROOT}/tests/saf_process_check/sca_analysis_exclude_list.csv"
            csvfilepath = f"{PROJECT_ROOT}/_test/vrte_extended_astree_report_alarms-by-category.csv"
            alignStr = '\n'
            markdownStr = '**'
        else:
            excludefilepath = f"{PROJECT_ROOT}/tests/saf_process_check/sca_analysis_exclude_list.csv"
            csvfilepath = f"{PROJECT_ROOT}/_sca/astree_data/vrte_astree_report_alarms-by-category.csv"

        # Read exclude file list
        with open(excludefilepath, "r") as exclude_csv_file:
            exclude_csv_output = csv.reader(exclude_csv_file, delimiter=",")
            for i, line in enumerate(exclude_csv_output):
                if(line[0] != ''):
                    exclude_file_list.append(line[0])

        data = "\n"
        data += alignStr
        data += "------------------------------------------------------------------------------------------\n"
        data += alignStr
        data += markdownStr + "Unassessed Warnings:" + markdownStr + "\n\n"
        countUnassessed=0

        # Read SCA warning report
        with open(csvfilepath, "r") as csvfile:
            csv_output = csv.reader(csvfile, delimiter=";")
            for i, line in enumerate(csv_output):
                if(len(line)>=6):
                    # Column A (0): Type
                    # Column B (1): Category
                    # Column D (3): Original location
                    # Column E (4): Message
                    # Column F (5): Classification
                    if ((line[0]!='') and (line[1]!='') and (line[3]!='') and (line[4]!='')):
                        flagExclude = False
                        # Ignore report for excluded files
                        for exclude_file in exclude_file_list:
                            if exclude_file in line[3]:
                                flagExclude = True
                        if (flagExclude == False) and (len(line)>5):
                            # report only if classification is empty
                            if(line[5]==''):
                                data += 'Row: {}\nType: {}\nCategory: {}\nLocation: {}\nMessage: {}\n\n'.\
                                    format(i, line[0], line[1], line[3], line[4])
                                countUnassessed+=1

        if(countUnassessed==0):
            data += "None\n"
            data += alignStr

        data += "------------------------------------------------------------------------------------------\n"
        data += alignStr
        data += "Total number of unassessed warnings: " + str(countUnassessed) + " \n"
        data += alignStr
        data += "------------------------------------------------------------------------------------------\n"
        data += alignStr

        if(len(exclude_file_list)>0):
            data += markdownStr + "Excluded files:" + markdownStr + "\n\n"
            for exclude_file in exclude_file_list:
                data += exclude_file
                data += "\n"
            data += "\n"
            data += alignStr
        data += "------------------------------------------------------------------------------------------\n"
        data += alignStr

    except Exception as exception:
        data += "Unable to parse the sca report"
        countUnassessed = -1

    return data, countUnassessed
