#!/usr/bin/env python3

__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

'''
Helper functions for test configuration generation.
'''

import logging
import subprocess
import os
import sys
from pathlib import Path

def execute(cmd):
    '''
    Run command and print stdout and stderror into logging.
    '''
    logging.info(' '.join(cmd))

    res = subprocess.run(cmd, capture_output=True, text=True)
    if (res.returncode != 0):
        logging.error(res.stdout)
        raise subprocess.CalledProcessError(res.returncode, cmd, res.stderr, res.stdout)

def vrte_fs(arg, base_dir, out_dir, dsls, fcs = []):
    '''
    If no dsl files are given, the vrte_fs internal dsl is used.
    '''

    binary_path = os.getenv('VRTEB_FS_PROCESSOR_CLI_HOME') + '/vrte_fs'

    dsl_args = []
    for dsl in dsls:
        dsl_args.append('-dsl')
        dsl_args.append(dsl)

    if fcs:
        for fc in fcs:
            dsl_args.extend(['-fc', fc])

    if arg == 'flatc':
        execute([binary_path, '-b', str(base_dir), '-fp', '**.arxml', arg, '-bin'] + dsl_args + ['-o', str(os.path.abspath(out_dir))])
    else:
        execute([binary_path, '-b', str(base_dir), '-fp', '**.arxml', arg] + dsl_args + ['-o', str(os.path.abspath(out_dir))])

def vrte_fs_m2m_diag(base_dir, out_dir, communcation_deployment_generator_file, dsls = []):
    '''
    Run Diag M2M in order to generate explicitIPC arxml files needed for the DiagnosticMonitor 
    from the configured FunctionGroups in each configset.
    Please note, that the generated ARXML is needed as input file for the next generation steps
    like flatbuffers
    '''

    # Note that the output 'z' is needed in order to force the vrte_fs in the next step to a certain sequence. Looks like a bug in the vrte_fs.
    result = os.system('$VRTEB_FS_PROCESSOR_CLI_HOME/vrte_fs --sortElementsDuringSave -b {arxml_path} -fp **.arxml modelupdate -j {communication_deployment_file} -o {out_folder}/z'.format(
            arxml_path = str(base_dir),
            out_folder = str(os.path.abspath(out_dir)),
            communication_deployment_file = communcation_deployment_generator_file
        ))
    if 0!= result:
            print('VRTEB_FS_PROCESSOR_CLI_HOME returned value:', result)
            raise RuntimeError('Failed to generate flatbuffers M2M Diag config. Please check tool output.')
       

def vrte_fs_flatbuffer(base_dir, out_dir, dsls = []):
    vrte_fs('flatbuffers', base_dir, out_dir, dsls)

def vrte_fs_dsomeip(base_dir, out_dir, dsls = []):
    vrte_fs('dsomeip', base_dir, out_dir, dsls)

def vrte_fs_flatc(base_dir, out_dir, dsls, fcs = []):
    vrte_fs('flatc', base_dir, out_dir, dsls, fcs)

def flatc(schema, data, out_dir):
    ''' Compile flatconfig '''
    execute(['flatc', '-o', str(os.path.abspath(out_dir)), '--binary', str(os.path.abspath(schema)), '--vrte-extension', str(os.path.abspath(data))])

def generate_log_channel(dest, name, log_app_id, swcl):
    ''' Generate a log configuration data file. '''
    #NOTE: Always ensure latest version are used for versionMajor, versionMinor. If not, DLT logs will not be shown

    os.makedirs(dest, exist_ok=True)
    filepath = dest/f'log_{name}__{swcl}_flatcfg.json'
    with open(filepath, 'w') as file:
        file.write(f'''
            {{
            "functionCluster" : "LOG",
            "versionMajor" : 2,
            "versionMinor" : 1,
            "dltSinksUser" : [ {{
                "ruleContextKey" : "/RB/VRTE/Machines/FlexibleSafety_LogAndTraceInstantiation_{name}_DLTLogChannel",
                "category" : 8,
                "defaultLogLevel" : 6,
                "nonVerboseMode" : false,
                "context" : "$.dltContext[0]"
            }} ],
            "dltContext" : [ {{
                "ruleContextKey" : "/RB/VRTE/Machines/DltContext_{log_app_id}",
                "id" : "",
                "description" : "FileLogging {log_app_id}"
            }} ],
            "userConfig" : [ {{
                "ruleContextKey" : "/RB/VRTE/Machines/DltApplication_{log_app_id}Torb_eappMapping",
                "sessionIdSupport" : false,
                "defaultChannelContextId" : "XXXC",
                "defaultChannelContextDescription" : "ERROR: Unconfigured log channel",
                "defaultLibQueueSize" : 50000,
                "defaultApplicationId" : "XXXA",
                "defaultApplicationDescription" : "ERROR: Unconfigured application",
                "receiverThreadName" : "RbLogControl",
                "ipcPath" : "/opt/vrte/dev-aap-dlt/data/dlt-sockets",
                "ipcUserDirPath" : "/dltpipes",
                "fifoWaitMillisec" : 100,
                "fifoAgainWait" : 100,
                "application" : "$.dltApplication[0]"
            }} ],
            "dltApplication" : [ {{
                "ruleContextKey" : "/RB/VRTE/Machines/FlexibleSafety_FlexibleSafety_LogAndTraceInstantiation_DltEcu/DltApplication_{log_app_id}",
                "id" : "{log_app_id}",
                "description" : "STM Test Apps"
            }} ]
            }}
            ''')

    return filepath
