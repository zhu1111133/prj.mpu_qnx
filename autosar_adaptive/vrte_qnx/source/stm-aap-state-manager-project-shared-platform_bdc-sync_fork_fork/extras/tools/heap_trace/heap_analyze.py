#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2024"

#
# heap analyze tool to remove double entries an cathegorisize heap allocations
# has to be run at <project_root> and after running the BTs
#

import os
import subprocess
import re
import glob

finding_table = {}
pipc_finding_table = {}
regex_finding_table = {}
diag_finding_table = {}
exm_finding_table = {}
fgm_finding_table = {}
create_state_finding_table = {}
execution_error_finding_table = {}
promise_finding_table = {}
parse_finding_table = {}

def process(output, fullpath):
    '''
    Split each output file into it seperate callstacks.
    Try to categorize the callstack to different dicts.
    The dics meachnism will eliminate double entries
    '''
    entries = output.split('====')
    for entry in entries:
        #remove hex addresses to make callstacks comparable
        new_entry = re.sub('base=0x[0-9a-fA-F]+', '', entry)
        new_entry = re.sub('addr:0x[0-9a-fA-F]+', '', new_entry)
        new_entry = new_entry.replace('at ', '\n  at ')
        result = new_entry.find('\n')
        if result != -1:
            operator = new_entry[:result] + '; ' + fullpath
            new_entry = new_entry[result:]

            if 'librb-sm-plugin-if-fg-foobarfg.so' in new_entry:
                continue
            if 'librb-sm-plugin-if-fg-barfg.so' in new_entry:
                continue
            if 'librb-sm-plugin-if-fg-foofg.so' in new_entry:
                continue
            if 'bosch::vrte::stm::fgm::CFunctionGroupProject::createState' in new_entry:
                create_state_finding_table[new_entry] = operator
                continue
            if 'ara::core::Promise' in new_entry:
                promise_finding_table[new_entry] = operator
                continue
            if 'ara::exec::StateClient::GetExecutionError' in new_entry:
                execution_error_finding_table[new_entry] = operator
                continue
            if 'bosch::vrte::exm::ThreadAttrParser::parseAttr' in new_entry:
                parse_finding_table[new_entry] = operator
                continue
            if '::basic_regex' in new_entry:
                regex_finding_table[new_entry] = operator
                continue
            if 'bosch::vrte::stm::fgm::' in new_entry:
                fgm_finding_table[new_entry] = operator
                continue
            if 'diagnosticmonitorimpl.cpp:144' in new_entry:
                diag_finding_table[new_entry] = operator
                continue
            if 'strevent' in new_entry:
                finding_table[new_entry] = operator
                continue
            if 'vrte::diag' in new_entry:
                diag_finding_table[new_entry] = operator
                continue
            if 'pipc::' in new_entry:
                pipc_finding_table[new_entry] = operator
                continue
            if 'make_unique<ara::diag::Monitor' in new_entry:
                diag_finding_table[new_entry] = operator
                continue
            if 'bosch::vrte::exm::' in new_entry:
                exm_finding_table[new_entry] = operator
                continue
            finding_table[new_entry] = operator

def write_result(filename, dictionary):
    with open(filename, "w") as f:
        f.write(f'number of logs : {len(dictionary)}\n')
        for key, value in dictionary.items():
            f.write(f'\n%{value}:{key}')


def main():
    '''
    find the heap logs, convert it ro readable form
    hand them over to "process"
    write the logs
    '''
    heap_log = os.getcwd() + "/logs/heap_collection.txt"
    files = glob.glob(heap_log + '*')
    for file in files:
            if file.startswith(heap_log):
                os.remove(file)
    for root, dirs, files in os.walk("logs"):

        heap_convert = os.getcwd() + "/extras/tools/heap_trace/heap_convert.py"
        qnx_build_path = os.getcwd() + "/_build/qnx";
        for file in files:
            if file.startswith("heap.log"):
                fullpath = os.path.join(root, file);
                print(fullpath)
                cmd = heap_convert + " " + os.path.join(root, file) + " " + qnx_build_path
                proc = subprocess.run(cmd.split(), capture_output=True, text=True)
                output = proc.stdout
                # exclude first line with "#qnx:\n"
                offset = output.find("\n");
                if offset != -1:
                    process(output[offset+1:], fullpath);
                print("own : ", len(finding_table) + len(diag_finding_table) + len(fgm_finding_table))
                print("overall :", len(fgm_finding_table) + len(diag_finding_table) + len(regex_finding_table) + len(diag_finding_table)+len(pipc_finding_table) + len(pipc_finding_table) + len(exm_finding_table) + len(finding_table));

        write_result(heap_log, finding_table)
        write_result(heap_log + "_pipc", pipc_finding_table)
        write_result(heap_log + "_regex", regex_finding_table)
        write_result(heap_log + "_diag", diag_finding_table)
        write_result(heap_log + "_exm", exm_finding_table)
        write_result(heap_log + "_fgm", fgm_finding_table)
        write_result(heap_log + "_create_state", create_state_finding_table)
        write_result(heap_log + "_exec_err", execution_error_finding_table)
        write_result(heap_log + "_promise", promise_finding_table)
        write_result(heap_log + "_parse", parse_finding_table)

if __name__ == '__main__':
    main()
