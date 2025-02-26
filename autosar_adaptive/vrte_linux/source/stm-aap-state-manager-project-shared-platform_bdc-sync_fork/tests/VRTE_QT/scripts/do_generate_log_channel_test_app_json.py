#!/usr/bin/env python3
#**********************************************************************************************************************
#*                                                                                                                    *
#* COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
#* The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
#* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
#* All rights reserved in the event of the grant of a patent, utility model or design.                                *
#*                                                                                                                    *
#**********************************************************************************************************************
from re import sub
import sys

templateLogChannel = '''
{
  "functionCluster" : "LOG",
  "versionMajor" : 3,
  "versionMinor" : 0,
  "dltSinksUser" : [ {
    "ruleContextKey" : "/RB/VRTE/Machines/FlexibleSafety_LogAndTraceInstantiation_$1_DLTLogChannel",
    "category" : 8,
    "defaultLogLevel" : 6,
    "nonVerboseMode" : false,
    "context" : "$.dltContext[0]"
  } ],
  "dltContext" : [ {
    "ruleContextKey" : "/RB/VRTE/Machines/DltContext_$2",
    "id" : "",
    "description" : "FileLogging $2"
  } ],
  "userConfig" : [ {
    "ruleContextKey" : "/RB/VRTE/Machines/DltApplication_$2Torb_eappMapping",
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
  } ],
  "dltApplication" : [ {
    "ruleContextKey" : "/RB/VRTE/Machines/FlexibleSafety_FlexibleSafety_LogAndTraceInstantiation_DltEcu/DltApplication_$2",
    "id" : "$2",
    "description" : "STM Test Apps"
  } ]
}
'''

def replace_content(dict_replace, target):
    for check, replacer in list(dict_replace.items()):
        target = target.replace(check, replacer)
    return target

dict_replace = {}
dict_replace['$1'] = sys.argv[1]  # process identifier e.g example_app
dict_replace['$2'] = sys.argv[2]  # application id e.g EAPP

output_path = sys.argv[3]  # output path
json_file_name = output_path + '/' + 'log_' + sys.argv[1] + '__prp_class1_SWCL_flatcfg.json'
json_file = open(json_file_name, 'w')
template_content = replace_content(dict_replace, templateLogChannel)
json_file.write(template_content)
json_file.close()
print(" #### Generate the JSON files successfully ####")
