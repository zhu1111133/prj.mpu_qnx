#!/usr/bin/python
# ************************************************************************
# *                                                                      *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2024. All rights reserved.    *
# * The reproduction, distribution and utilization of this document as   *
# * well as the communication of its contents to others without explicit *
# * authorization is prohibited. Offenders will be held liable for the   *
# * payment of damages. All rights reserved in the event of the grant of *
# * a patent, utility model or design.                                   *
# *                                                                      *
# ************************************************************************

import csv
from typing import *
from globals import *
import json

def get_exclude_list() -> list:
    """
    Get exclude files list from sca_analysis_exclude_list.csv

    :return: list type of excluded files
    """

    excludefilepath = f"{PROJECT_ROOT}/tests/stmmonitor/sca_analysis_exclude_list.csv"
    excludeList = []
    with open(excludefilepath, "r") as exclude_csv_file:
        exclude_csv_output = csv.reader(exclude_csv_file, delimiter=",")
        for i, line in enumerate(exclude_csv_output):
            if(line[0] != ''):
                excludeList.append(line[0])
    return excludeList

def get_exclude_list_string() -> str:
    """
    Convert excluded files list into string to append into report

    :return: string of excluded files list
    """

    exclude_list = get_exclude_list()
    exclude_list_string = '\n\n'
    if (len(exclude_list) > 0):
        for file in exclude_list:
            exclude_list_string += file
            exclude_list_string += "\n"
        exclude_list_string += '\n'

    return exclude_list_string

def analyze_sca_coverity_report(PROJECT_ROOT: str, isPipeline: bool, isSortByFile: bool = True, branch: str = '') -> Tuple:
    """
    analyze sca coverity report

    :param: PROJECT_ROOT: project root folder
    :param: isPipeline:   Is Azure pipeline the running environment?
    :param: isSortByFile  True: sort by file name, False: sort by checker name
    :param: branch:       branch name if it is a reference branch

    :return: coverity warning count per file, count of unassessed coverity warnings
    """

    try:
        if isPipeline == True:
            report_file = f"{PROJECT_ROOT}/_test/{saved_coverity_report_file}"
            if branch != "":
                report_file = f"{PROJECT_ROOT}/_test/{saved_coverity_report_file_ref}"
        else:
            report_file = f'{PROJECT_ROOT}/_sca/coverity_data/coverity_report.json'

        warn_dict = dict()
        warn_num=0
        category = ''

        if not os.path.isfile(report_file):
            return warn_dict, warn_num

        with open(report_file, 'r') as json_file:
            json_data = json.load(json_file)
            issue_list = json_data['issues']

        for issue in issue_list:
            checkerName = issue['checkerName']
            description = issue['checkerProperties']['subcategoryLongDescription']
            impact = issue['checkerProperties']['impact'] # detect medium & high impact warnings, currently, unused.
            local_triage = issue['localTriage']
            classification : str = ''
            if local_triage is not None:
                classification = local_triage['classification']

            events : dict = issue['events']
            for event in events:
                if event['main'] == True and not classification: # ignore commented warnings (intentional/false positive)
                    file_name = event['strippedFilePathname']
                    line = event['lineNumber']
                    location = f'{file_name}:{line}'

                    message = event['eventDescription']
                    event_tag = event['eventTag'] # use for commenting to ignore warnings.

                    category = file_name if isSortByFile else checkerName
                    if category not in warn_dict:
                        warn_dict[category] = []
                    warn_dict[category].append(f'\tFilename: {file_name}\n\tCategory: {checkerName}\n\tEvent tag: {event_tag} \
                                                    \n\tDescription: {description}\n\tLocation: {location}\n\tMessage: {message}\n\n')
                    warn_num+=1
    except:
        LOGGER.warning('Fail to collect Coverity report')
        warn_num = -1

    return warn_dict, warn_num

def analyze_sca_astree_report(PROJECT_ROOT: str, isPipeline: bool, branch: str = '') -> Tuple[dict, int]:
    """
    analyze sca astree report

    :param: PROJECT_ROOT: project root folder
    :param: isPipeline:   Is Azure pipeline the running environment?
    :param: branch:       branch name if it is a reference branch

    :return: astree warning count per file, count of unassessed astree warnings
    """

    countUnassessed=-1
    exclude_file_list = []

    try:
        if(isPipeline == True):
            report_file_name = saved_astree_report_file
            if branch != '':
                report_file_name = saved_astree_report_file_ref
            csvfilepath = f"{PROJECT_ROOT}/_test/{report_file_name}"
        else:
            csvfilepath = f"{PROJECT_ROOT}/_sca/astree_data/vrte_astree_report_alarms-by-category{branch}.csv"

        # Read exclude file list
        exclude_file_list = get_exclude_list()

        countUnassessed=0
        warnPerFile = dict()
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
                                fileName = line[3].split(':')[0]
                                if fileName == '':
                                    fileName = 'Unknown location'
                                if fileName not in warnPerFile:
                                    warnPerFile[fileName] = []

                                location = line[3]
                                if location == '':
                                    location = 'Not available (Current Astree version does not show)'
                                warnPerFile[fileName].append(f"\tCategory: {line[1]}\n\tLocation: {location}\n\tMessage: {line[4]}\n\n")
                                countUnassessed+=1
    except Exception as exception:
        LOGGER.info("Unable to parse the sca report")
        countUnassessed = -1

    return warnPerFile, countUnassessed

def diff_sca_report(warnPerFile: dict(),warnCount, ref_warnPerFile: dict(), ref_warnCount, isPipeline: bool) -> Tuple[str, int]:
    """
    gets difference of two sca reports

    :param: warnPerFile:       warnings per file
    :param: warnCount:         total warning count
    :param: ref_warnPerFile:   warnings per file of reference branch
    :param: ref_warnCount:     total warning count reference branch
    :param: isPipeline:        Is Azure pipeline the running environment?
    :param: exclude_file_list: excluded file list

    :return: report data to be posted, count of introduced warnings
    """

    data = ''
    alignStr = ''
    markdownStr = ''
    introduced_warns = ''
    resolved_warns = ''
    unchanged_warns = ''
    warn_details_summary_start = ''
    warn_details_summary_end = ''
    warn_details_end = ''
    warn_details_summary_bold_start = ''
    warn_details_summary_bold_end = ''
    replace_str = '<REPLACE_THIS>'

    if(isPipeline == True):
        alignStr = '\n'
        markdownStr = '**'
        warn_details_summary_start = '<details><summary>'
        warn_details_summary_end = '</summary>\n'
        warn_details_end = '</details>\n'
        warn_details_summary_bold_start = warn_details_summary_start + '<b>'
        warn_details_summary_bold_end = '</b>' + warn_details_summary_end

    sorted_warnPerFile = sorted(warnPerFile.items(), key=lambda kv: len(kv[1]), reverse=True)
    for k in sorted_warnPerFile:
        filename = k[0]
        count = len(k[1])
        ref_count = 0
        if filename in ref_warnPerFile:
            ref_count = len(ref_warnPerFile[filename])
        if ref_warnCount == -1:
            ref_count = count

        warn_text = '{}{}{}\n'.format(warn_details_summary_start, replace_str, warn_details_summary_end)
        for detail in k[1]:
            warn_text += '{}'.format(detail)
        warn_text += warn_details_end

        if count > ref_count:
            introduced_warns += warn_text.replace(replace_str, '{} : {} ({})'.format(filename, count, ref_count))
        elif count < ref_count:
            resolved_warns += warn_text.replace(replace_str, '{} : {} ({})'.format(filename, count, ref_count))
        else:
            unchanged_warns += warn_text.replace(replace_str, '{} : {}'.format(filename, count))


    sorted_ref_warnPerFile = sorted(ref_warnPerFile.items(), key=lambda kv: len(kv[1]), reverse=True)
    for k in sorted_ref_warnPerFile:
        filename = k[0]
        ref_count = len(k[1])
        if filename not in warnPerFile:
            resolved_warns += '{} : {} ({})\n'.format(filename, 0, ref_count)

    data = "\n"
    data += alignStr
    data += "------------------------------------------------------------------------------------------\n"
    data += "Total number of unassessed warnings: " + str(warnCount) + " \n"
    data += alignStr
    if len(introduced_warns) > 0:
        data += "------------------------------------------------------------------------------------------\n"
        data += alignStr
        data += markdownStr + "Introduced warnings:" + markdownStr + "\n\n"
        data += introduced_warns
        data += alignStr

    if len(resolved_warns) > 0:
        data += "------------------------------------------------------------------------------------------\n"
        data += alignStr
        data += markdownStr + "Resolved warnings:" + markdownStr + "\n\n"
        data += resolved_warns
        data += alignStr

    if len(unchanged_warns) > 0:
        data += "------------------------------------------------------------------------------------------\n"
        data += alignStr
        if ref_warnCount == -1:
            data += markdownStr + "Unassessed warnings:" + markdownStr + "\n\n"
        else:
            data += markdownStr + "Remaining warnings:" + markdownStr + "\n\n"
        data += unchanged_warns
        data += alignStr

    return data, len(introduced_warns)
