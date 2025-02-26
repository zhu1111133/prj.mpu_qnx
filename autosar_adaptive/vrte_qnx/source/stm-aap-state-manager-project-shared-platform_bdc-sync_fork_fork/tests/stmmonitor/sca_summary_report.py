#!/usr/bin/env python3
""" SCA Summary report """
'''
Helper script to convert SCA report files to HTML file.
Works on local only.
'''

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

import os
import json
import sys
from pathlib import Path
import csv
from typing import Tuple
from globals import LOGGER

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
PROJECT_PATH = str(Path(__file__).resolve().parent.parent.parent)

HTML_DETAIL_SUMMARY_START_TAG = '<details>\n<summary>'
HTML_SUMMARY_END_TAG = '</summary>\n'
HTML_DETAIL_END_TAG = '</details>\n'
HTML_CLOSE_TAG = '</body>\n</html>\n'
REPLACE_STR = '<REPLACE_THIS>'
TITLE = 'Static Code Analysis report'

HTML_OUTPUT_PATH = f"{PROJECT_PATH}/_sca/sca_summary_report.html"
COVERITY_REPORT_FILE = f'{PROJECT_PATH}/_sca/coverity_data/coverity_report.json'
ASTREE_REPORT_FILE = f'{PROJECT_PATH}/_sca/astree_data/vrte_astree_report_alarms-by-category.csv'
EXCLUDE_FILE = f'{PROJECT_PATH}/tests/stmmonitor/sca_analysis_exclude_list.csv'

EXCLUDE_LIST = list()

#########################################################
def html_settings() -> str:
    # Clone from Astree's HTML report
    output_data : str = ''
    output_data += '<!DOCTYPE html>\n<html>\n<head>\n'
    output_data += '<meta http-equiv="Content-Type" content="text/html; charset=UTF-8">\n'
    output_data += '<style>\n'
    output_data += 'h1,h2,h3,h4 {color:#000}\n'
    output_data += 'h2,h3,h4 {margin:3ex 0 0.9ex}\n'
    output_data += 'table {border:none;border-collapse:collapse;counter-reset:rows}\n'
    output_data += 'td,th {padding:.5ex 1ex;text-align:right}\n'
    output_data += 'blockquote {margin-left: 20px}\n'
    output_data += 'blockquote p {padding:10px;background-color:#ddd;border-radius:5px}\n'
    output_data += 'body {counter-reset:h2; background-color:#f6f6f6}\n'
    output_data += 'h2 {counter-reset:h3} h3 {counter-reset:h4}\n'
    output_data += 'h2:before {counter-increment:h2;content:counter(h2) ". "}\n'
    output_data += 'h3:before {counter-increment:h3;content:counter(h2) "." counter(h3) ". "}\n'
    output_data += 'h2.nocount:before,h3.nocount:before{content:"";counter-increment:none}\n'
    output_data += 'table + table {margin-top:2.4ex}\n'
    output_data += 'table {margin-left:-2ex;margin-right:-2ex;max-width:1200px}\n'
    output_data += 'table td:first-child, table th:first-child {padding-left:2ex}\n'
    output_data += 'h2 {margin-left:-0.9em;margin-right:-0.91em;border-left:1px solid #5a89b8;border-right:1px solid #336aa1;'
    output_data += 'border-bottom:1px solid #5183b5;border-top:1px solid #75b0eb;border-radius:2px;padding:0.3ex 0.95em;color:#fff;'
    output_data += 'background-color:#69c;text-shadow:1px 0px 1px #2c6196,0px 1px 1px #2c6196,-1px -0px 1px #2c6196,0px -1px 1px #2c6196;'
    output_data += 'box-shadow:1px 1px 2px 0px rgba(0,5,20,0.3);}\n'
    output_data += 'h1 {margin-bottom:-1ex}\n'
    output_data += '</style>\n'
    output_data += '</head>\n<body>\n'
    output_data += f'<h1>{TITLE}</h1>\n'
    return output_data

#########################################################
def get_exclude_list():
    with open(EXCLUDE_FILE, "r") as exclude_csv_file:
        exclude_csv_output = csv.reader(exclude_csv_file, delimiter=",")
        for i, line in enumerate(exclude_csv_output):
            if(line[0] != ''):
                EXCLUDE_LIST.append(line[0])

#########################################################
def collect_coverity_report() -> Tuple:
    report_file = COVERITY_REPORT_FILE
    warn_per_file = dict()
    warn_num=0

    try:
        if not os.path.isfile(report_file):
            return warn_per_file, warn_num

        with open(report_file, 'r') as json_file:
            json_data = json.load(json_file)
            issue_list = json_data['issues']

        for issue in issue_list:
            category = issue['checkerName']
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
                    if file_name not in warn_per_file:
                        warn_per_file[file_name] = []
                    warn_per_file[file_name].append(f'<blockquote><p>Category: {category}<br>Event tag: {event_tag}<br> \
                                                    Description: {description}<br>Location: {location}<br>Message: {message}<br></p></blockquote>\n')
                    warn_num+=1
    except:
        LOGGER.warning('Fail to collect Coverity report')

    return warn_per_file, warn_num

#########################################################
def collect_astree_report() -> Tuple:
    report_file = ASTREE_REPORT_FILE
    warn_per_file = dict()
    warn_num=0

    try:
        if not os.path.isfile(report_file):
            return warn_per_file, warn_num

        with open(report_file, 'r') as csv_file:
            csv_output = csv.reader(csv_file, delimiter=";")
            for _, line in enumerate(csv_output):
                if(len(line)>=6):
                    if ((line[0]!='') and (line[1]!='') and (line[4]!='')):
                        if (len(line)>5) and (line[5]==''):
                                file_name = line[3].split(':')[0]
                                if file_name == '':
                                    file_name = 'Unknown location'
                                if file_name in EXCLUDE_LIST:
                                    continue
                                if file_name not in warn_per_file:
                                    warn_per_file[file_name] = []

                                location = line[3]
                                if location == '':
                                    location = 'Not available (Current Astree version does not show)'
                                warn_per_file[file_name].append(f"<blockquote><p>Category: {line[1]}<br>Location: {location}<br> \
                                                                Message: {line[4]}<br></p></blockquote>\n")
                                warn_num+=1
    except:
        LOGGER.warning('Fail to collect Astree report')

    return warn_per_file, warn_num

#########################################################
def format_detail_list(unsorted_list: dict) -> str:
    warn_text : str = ''
    output_text : str = ''
    output_text += '<ul>\n'

    sorted_list = sorted(unsorted_list.items(), key=lambda kv: len(kv[1]), reverse=True)
    for k in sorted_list:
        file_name = k[0]
        count = len(k[1])
        warn_text = '{}{}{}\n'.format(HTML_DETAIL_SUMMARY_START_TAG, REPLACE_STR, HTML_SUMMARY_END_TAG)
        for detail in k[1]:
            warn_text += '{}\n'.format(detail)
        warn_text += HTML_DETAIL_END_TAG
        output_text += warn_text.replace(REPLACE_STR, '{} : {}'.format(file_name, count))
    output_text += '</ul>\n'
    return output_text

#########################################################
def format_summary_warns(astree_list: str, astree_num: int, coverity_list: str, coverity_num: int) -> str:
    summary_warns : str = ''
    summary_warns += '<h2>Summary</h2>\n'
    summary_warns += '<table>\n'
    summary_warns += f'<tr><td>Total warnings</td><td>{(astree_num + coverity_num)}</td></tr>\n'
    summary_warns += f'<tr><td>Coverity warnings</td><td>{coverity_num}</td></tr>\n'
    summary_warns += f'<tr><td>Astree warnings</td><td>{astree_num}</td></tr>\n</table>\n'
    summary_warns += '<h2>Details</h2>\n'
    summary_warns += '<h3>Coverity</h3>\n'
    summary_warns += coverity_list
    summary_warns += '<h3>Astree</h3>\n'
    summary_warns += astree_list
    return summary_warns

#########################################################
def output_to_html():
    get_exclude_list()

    coverity_list, coverity_num = collect_coverity_report()
    astree_list, astree_num = collect_astree_report()

    coverity_detail_list = format_detail_list(coverity_list)
    astree_detail_list = format_detail_list(astree_list)

    output_data : str = ''
    output_data += html_settings()
    output_data += format_summary_warns(astree_detail_list, astree_num, coverity_detail_list, coverity_num)
    output_data += HTML_CLOSE_TAG

    html_output_path = HTML_OUTPUT_PATH

    # force remove old html file
    try:
        os.remove(html_output_path)
    except:
        pass

    try:
        write_pipe = open(html_output_path, 'w')
        write_pipe.write(output_data)
        write_pipe.close()
        LOGGER.info('Merge SCA reports successful.')
        LOGGER.info(f'For more details, please check: {HTML_OUTPUT_PATH}')
    except:
        LOGGER.warning('Error occurs while output to HTML.')

#########################################################
if __name__ == "__main__":
    output_to_html()

