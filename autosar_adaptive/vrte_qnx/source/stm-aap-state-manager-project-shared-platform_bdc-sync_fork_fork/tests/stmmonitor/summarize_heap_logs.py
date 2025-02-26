#!/usr/bin/python
# ************************************************************************
# *                                                                      *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2023. All rights reserved.    *
# * The reproduction, distribution and utilization of this document as   *
# * well as the communication of its contents to others without explicit *
# * authorization is prohibited. Offenders will be held liable for the   *
# * payment of damages. All rights reserved in the event of the grant of *
# * a patent, utility model or design.                                   *
# *                                                                      *
# ************************************************************************

"""
summarize_heap_logs Module
"""

from pathlib import Path
import os
import subprocess
from typing import Tuple

CONFIG_EXTRACT_LINE           = True # flag to add source line information into report
CONFIG_GEN_PLAIN_REPORT       = True # flag to generate detailed plain(none-xml) report
CONFIG_GEN_PR_REPORT          = True # flag to generate xml report to be posted to Pull Request
CONFIG_MAX_TEXT_LEN           = 145000 # PR comment text size limit
CONFIG_LOGS_FOLDER            = "_converted_heap_logs"
CONFIG_PLAIN_REPORT_FILE_NAME = "heap_summary.log"
CONFIG_PR_REPORT_FILE_NAME    = "heap_summary_pull_request.log"

DETAIL_LEVEL_1   = 1 # prints file information without extracting the source line
DETAIL_LEVEL_2   = 2 # prints file information with the source line
DETAIL_LEVEL_3   = 3 # prints interested line of a single occurence per line
DETAIL_LEVEL_4   = 4 # prints interested line of all occurences per line
MAX_DETAIL_LEVEL = 5 # prints call stack of all occurences per line

def insertToMap(_el1 : str, _el2 : str, _el3 : str, _el4 : Tuple[str, str], _map : dict()):
    '''
    insert elements in the given nested map
    _el1 : file name
    _el2 : file name and line number if available
    _el3 : interested stack call row
    _el4 : stack call and row to display

    :return : updated map
    '''
    if _el1 not in _map:
        _map[_el1] = dict()
    if _el2 not in _map[_el1]:
        _map[_el1][_el2] = dict()
    _map[_el1][_el2][_el3] = _el4

    return _map

def print_callstack_map(_map : dict(), _proj_path : str, _enable_xml_tags : bool, _detail_level : int):
    '''
    prints elements of the given nested map
    _map      : nested map
    _proj_path : the project's home directory on the machine where the logs are generated

    :return : generated text output, number of lines where at least 1 allocation occurs, count of distinct allocations
    '''
    xml_summary_start = ""
    xml_summary_end = ""
    xml_details_end = ""
    map_trace = ""
    alloc_line_count = 0
    alloc_count = 0
    if _enable_xml_tags:
        xml_summary_start = "<details><summary>"
        xml_summary_end = "</summary>"
        xml_details_end = "</details>"

    # sort files wrt line count
    _map_sorted = sorted(_map.items(), key=lambda kv: len(kv[1]), reverse=True)

    for el in _map_sorted: # 1. go over all files
        file_name = el[0]
        file_name_with_line_map = el[1]
        file_name_trimmed = file_name.split(_proj_path)
        if len(file_name_trimmed) > 1: # remove project parent folder from file path if file belogs to project
            file_name_trimmed = file_name_trimmed[1]
        else:
            file_name_trimmed = file_name
        # print file name and number of lines
        map_trace += xml_summary_start + file_name_trimmed + " : " + str(len(file_name_with_line_map)) + xml_summary_end  + "\n\n"
        alloc_line_count += len(file_name_with_line_map)
        for file_name_with_line,line_map in file_name_with_line_map.items(): # 2. go over all the lines of each file
            extracted_line = ""
            line_number = file_name_with_line.split(":")
            if len(line_number) > 1:
                sed_cmd = "sed " + line_number[1]+ "!d " + file_name_trimmed
                line_number = "#" + line_number[1]
                if CONFIG_EXTRACT_LINE and _detail_level > DETAIL_LEVEL_1:
                    proc = subprocess.run(sed_cmd.split(), capture_output=True, text=True) # try to extract reported line from source file
                    if proc.returncode == 0:
                        extracted_line = " : " + proc.stdout.strip() + "\n"
            else:
                line_number = file_name_with_line
            map_trace += "    " + line_number + extracted_line + "\n" # print line number
            alloc_count += len(line_map.items())
            for line,displayed in line_map.items(): # 3. go over all allocations of each line
                format_displayed = displayed[0]
                if len(displayed[0].split(" at ")) > 1:
                    format_displayed = (displayed[0].split(" at ")[0]).strip()
                else:
                    if len(line.split(" at ")) > 1:
                        format_displayed = (line.split(" at ")[0]).strip()
                if _detail_level > DETAIL_LEVEL_4:
                     map_trace += "        " + displayed[1].replace("\n", "\n        ") + "\n" # print call stack
                elif _detail_level > DETAIL_LEVEL_2:
                    map_trace += "        " + format_displayed + "\n\n" # print interested allocation row from the stack
                if _detail_level < DETAIL_LEVEL_4:
                       break
        map_trace += xml_details_end
    return map_trace, alloc_line_count, alloc_count

def storeInFile(_fileName : str, _summary : str, _alloc_line_count : int, _alloc_count : int, _enable_xml_tags : bool):
    '''
    stores the given summary in the given file
    _fileName         : file name
    _summary          : summary to be stored
    _alloc_line_count : number of lines that at least 1 allocation occurs
    _alloc_count      : count of distinct allocations
    '''
    bold = ""
    if _enable_xml_tags:
        bold = "**"
    with open(CONFIG_LOGS_FOLDER + '/' + _fileName, 'w') as f:
        if _enable_xml_tags:
            f.write("## Heap Allocation Report\n")
        f.write(bold + "Locations where memory is allocated dynamically    : " + str(_alloc_line_count) + bold + "\n")
        f.write(bold + "Total distinct allocation count in these locations : " + str(_alloc_count) + bold + "\n\n")
        if len(_summary) > 0:
            if _enable_xml_tags:
                f.write("<details><summary><b>Detailed Heap Allocation report</b></summary>\n")
            else:
                f.write("------------------------------------------------------------------------------------------\n")
            f.write(_summary)
            if _enable_xml_tags:
                f.write("</details>")


class HeapLogSummarizer():
    '''
    creates a summary of given human-readable heap logs
    '''
    internal_callstack_map = dict() # holds summary of allocations in project files (file:line number:call:allocation call to report)
    external_callstack_map = dict() # holds summary of allocations outside project files
    unresolved_callstack_map = dict() # holds summary of unresolved allocations
    proj_path = "<< UNINITIALIZED >>" # the project's home directory on the machine where the logs are generated

    def is_in_project(self, _file_name : str()):
        '''
        checks if the given file is located in project folders
        _file_name : path of the file as read from the logs

        :return : true if file is in project
        '''
        self.resolve_project_path(_file_name)

        if(self.proj_path in _file_name):
            relative_path = _file_name[len(self.proj_path):]
            return os.path.exists(relative_path)
        return False

    def resolve_project_path(self, _file_name : str()):
        '''
        resolves the project's home directory on the machine where the logs are generated
        _file_name : path of the file as read from the logs
        '''
        if self.proj_path == "<< UNINITIALIZED >>": # do not repeat if already resolved
            for path in Path('.').rglob(os.path.basename(_file_name)):
                if _file_name.endswith(str(path)):
                    self.proj_path = _file_name[:-len(str(path))]
                    break

    def process_call_stack(self, _line_to_be_added : str, _line_to_be_displayed : str, _last_line : str, _call_stack : str):
        '''
        processes read call stack and stores information in callstack maps
        _line_to_be_added : interested stack row
        _line_to_be_displayed : stack row to be reported
        _last_line : last element of call stack (top level)
        '''
        if len(_line_to_be_added) > 0: # if any interested row in stack
            call_info = _line_to_be_added.strip().split(" at ")
            if len(call_info) > 1: # should always be true
                file_name_with_line = call_info[1].split(" ")[0]
                file_name = file_name_with_line.split(":")[0]

                if(self.is_in_project(file_name)): # if file is inside project
                    self.internal_callstack_map = insertToMap(file_name, file_name_with_line, _line_to_be_added, (_line_to_be_displayed, _call_stack), self.internal_callstack_map)
                else: # file is outside the project
                    self.external_callstack_map = insertToMap(file_name, file_name_with_line, _line_to_be_added, (_line_to_be_displayed, _call_stack), self.external_callstack_map)
        elif len(_last_line) > 0: # unresolved stack, so use top level (last line)
            self.unresolved_callstack_map = insertToMap(_last_line, _last_line, _last_line, (_last_line, _call_stack), self.unresolved_callstack_map)

    def print_maps_with_detail(self, _enable_xml_tags : bool, _detail_level : int):
        '''
        converts all maps to summary text
        _map             : nested map
        _proj_path       : the project's home directory on the machine where the logs are generated
        _enable_xml_tags : determines if to add xml tags into output text
        _detail_level    : specifies the information detail to be represented in output text

        :return : generated text output, number of lines where at least 1 allocation occurs, count of distinct allocations
        '''
        alloc_line_count = 0
        alloc_count = 0
        map_trace = ""

        for mp in self.internal_callstack_map, self.external_callstack_map, self.unresolved_callstack_map:
            if len(mp) > 0:
                _trace, _alloc_line_count, _alloc_count = print_callstack_map(mp, self.proj_path, _enable_xml_tags, _detail_level)
                map_trace += _trace
                alloc_line_count += _alloc_line_count
                alloc_count += _alloc_count

        return map_trace, alloc_line_count, alloc_count

    def print_all_maps(self):
        '''
        generates summary text from all maps and stores the summaries in files
        '''
        alloc_line_count = 0
        alloc_count = 0
        map_trace = ""
        detail = MAX_DETAIL_LEVEL

        #generate report for pipeleine artifacts with max detail
        if CONFIG_GEN_PLAIN_REPORT:
            map_trace, alloc_line_count, alloc_count = self.print_maps_with_detail(False, MAX_DETAIL_LEVEL)
            storeInFile(CONFIG_PLAIN_REPORT_FILE_NAME, map_trace, alloc_line_count, alloc_count, False)

        if CONFIG_GEN_PR_REPORT:
            map_trace = ""
            #generate report for pull request with optimum detail
            while detail > 0: # decrese the detail until text fits into API limits
                map_trace, alloc_line_count, alloc_count = self.print_maps_with_detail(True, detail)
                if len(map_trace) < CONFIG_MAX_TEXT_LEN:
                    break
                detail -= 1
                map_trace = ""

            storeInFile(CONFIG_PR_REPORT_FILE_NAME, map_trace, alloc_line_count, alloc_count, True)

    def summarize_file(self, _file: Path):
        '''
        parses given heap log file and fills maps with information to be reported
        _file : human-readable heap log file
        '''
        started = False # has first stack been started to read
        added = False # is the interested row of current call stack determined (added to map)
        line_to_be_added = "" # interested stack row
        line_to_be_displayed = "" # stack row to be reported
        last_line = "" # last element of call stack (top level)
        call_stack = ""
        for line in _file:
            if line.startswith("====#"): # current call stack is complete, new starts
                if started: # wait until symbol above is seen the first time
                    self.process_call_stack(line_to_be_added, line_to_be_displayed, last_line, call_stack)
                # get initialized for new call stack
                started = True
                added = False
                last_line = ""
                line_to_be_added = ""
                line_to_be_displayed = ""
                call_stack = ' '.join(line.split()[2:]) + "\n"
            else:
                # stack row selection priority:
                #   1. the last touch to project files
                #   2. first touch to exteral files
                #   3. top level of unresolved stacks
                if(not added and " at " in line): # continue to parse until an interested row in found
                    call_info = line.strip().split(" at ") # a candidate interested row if contains "at" keyword
                    if len(call_info) > 1:
                        line_to_be_added = line
                        line_to_be_displayed = last_line
                        file_name_with_line = call_info[1].split(" ")[0]
                        file_name = file_name_with_line.split(":")[0]

                        if(self.is_in_project(file_name)): # interested row if the file belongs to the project
                            added = True
                last_line = line
                call_stack = call_stack + (line.lstrip().rsplit(' ', 1)[0]) + "\n"

        # process the last call stack
        if started:
            self.process_call_stack(line_to_be_added, line_to_be_displayed, last_line, call_stack)

    def summarize_files(self, _path : Path):
        '''
        parses given heap log files and create a summary
        _path : list of human-readable logs
        '''
        # collect information and fill maps
        for file in _path:
            with open(file, "r") as file:
                self.summarize_file(file)

        # print collected information
        self.print_all_maps()

# main
if __name__ == "__main__":
    '''
    calls all the steps needed to summarize human-readable heap logs
    '''
    summarizer = HeapLogSummarizer()
    summarizer.summarize_files(Path(CONFIG_LOGS_FOLDER + '/').rglob('heap.log*'))
