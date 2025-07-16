#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================

from dataclasses import dataclass
from posixpath import dirname
import os
from subprocess import Popen, PIPE
from pytatoo import SshClient
import globals as cfg
import testkit

@dataclass
class HeapTracerState:
    bt_name: str
    bt_path: str
    report_dir: str
    disable_on_startup: bool
    connection_details: any


def start(bt_name, connection_details, bt_path, report_dir, disable_on_startup = True) -> HeapTracerState:
    state = HeapTracerState(bt_name, bt_path, report_dir, disable_on_startup, connection_details)
    # delete old report, otherwise the report name will not match since reports are not 
    # overwritten by the heap-tracer shared object. Instead, numbers are appended to the file name
    delete_remote_report(state)
    return state

def get_env(state: HeapTracerState):
    """ prepare and return heaptracer env dictionary. """
    heaptrace_env = {}

    heap_trace_enabled_flag = os.environ.get("LOG_ENABLE_BT_HEAP_TRACER");

    if heap_trace_enabled_flag == "1" or heap_trace_enabled_flag == "TRUE" or heap_trace_enabled_flag == "ON":
        heaptrace_lib_path = dirname(dirname(state.bt_path)) + "/lib/libheap_trace.so"
        heaptrace_log_path = f"{state.report_dir}{state.bt_name}_heaptrace.log"

        heaptrace_env["LD_PRELOAD"] = f"{heaptrace_lib_path}"
        heaptrace_env["HEAP_TRACE"] = heaptrace_log_path
        # the value assigned to this env var does not matter. if it exists, logging has
        # to be enabled by the C++ test code itself
        if state.disable_on_startup == True:
            heaptrace_env["HEAP_TRACE_ENABLED_LATER"] = "0"

    return heaptrace_env

def get_empty_env():
    """return empty heaptracer env dictionary. """
    empty_env = {}

    empty_env["LD_PRELOAD"] = ""
    empty_env["HEAP_TRACE"] = ""

    return empty_env

def get_report_file_name(state: HeapTracerState):
    return f"{state.bt_name}_heaptrace.log"

def get_local_report_name(state: HeapTracerState):
    heap_trace_log_file_name = get_report_file_name(state) 

    return f"{cfg.test_rep_dir_bt}/{heap_trace_log_file_name}"

def get_remote_report_name(state: HeapTracerState):
    heap_trace_log_file_name = get_report_file_name(state) 
    return f"{state.report_dir}{heap_trace_log_file_name}"

def delete_remote_report(state: HeapTracerState):
    _, _, _ = testkit.exec_cmd_on_target(state.connection_details, "unlink " + get_remote_report_name(state))
    

def download_report(state: HeapTracerState):
    ssh_client = SshClient(state.connection_details)
    ssh_client.connect()
    ftp_client = ssh_client.get_sftp_client()
    try:
        ftp_client.get(get_remote_report_name(state), get_local_report_name(state), None)
    except:
        try:
            os.remove(get_local_report_name(state))
        except:
            pass
    finally:
        ssh_client.close()

def convert_report(state: HeapTracerState):
    if(os.path.isfile(get_local_report_name(state))):
        proc = Popen(["python3", "tools/heap_trace/heap_convert.py", get_local_report_name(state), "."], shell=False, stdout=PIPE, stderr=PIPE)
        sout, _ = proc.communicate();
        with open(get_local_report_name(state), 'w') as f:
            f.write(sout.decode())

def finish(state: HeapTracerState) -> {}:
    download_report(state)
    convert_report(state)
    return get_empty_env()
