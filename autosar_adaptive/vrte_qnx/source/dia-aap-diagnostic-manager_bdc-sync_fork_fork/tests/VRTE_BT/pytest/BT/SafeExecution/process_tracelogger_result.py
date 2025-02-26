# @copyright 2023 ETAS GmbH. All rights reserved.

import os
from enum import Enum

version = 'v0.1'

class ErrorTypes(Enum):
    kNoError = 0
    kInvalidLog = -1
    kFileHeaderMismatchError = -2
    kInvalidPid = -3
    kThreadCreationFoundError = -4

testAppName = 'name:opt/vrte/apps/RbdiagSafeExecutionTestApp/bin/RbdiagSafeExecutionTestApp'
logger_header = 'TRACEPRINTER version'
def analyzeTraceloggerResult(inputfilename: str) -> ErrorTypes:
    trace_start = "Safe Execution Test Start"
    if not file_exists(inputfilename):
        print('ERROR: File \"' + inputfilename + '\" no found!')
        raise FileNotFoundError
    global loggerFile
    loggerFile = open(inputfilename, 'r', encoding='ascii', errors='replace')
    
    lineNo = 0
    global processId
    processFound = False
    while True:
        lineNo = lineNo + 1
        line = loggerFile.readline()

        # if trace_start is not found and end of the file is reached then log shall be considered invalid
        if(line==''):
            return ErrorTypes.kInvalidLog

        if(lineNo == 1):
            if not logger_header in line:
                return ErrorTypes.kFileHeaderMismatchError
            
        if(not processFound):
            if(line.__contains__(testAppName)):
                processId = extract_pid(line)
                if(None == processId):
                    print("Unable to extract process id")
                    return ErrorTypes.kInvalidPid
                processFound = True
            else:
                continue
        if trace_start in line:
            print("The USREVENT " + trace_start + " found at line " + f'{lineNo}')
            return analyseForThreadCreation(lineNo)


def analyseForThreadCreation(start_lineno : int) -> ErrorTypes:
    trace_stop = "Safe Execution Test Stop"
    threadCreateFound = False
    lineNumList = []
    while True:
        line = loggerFile.readline()
                
        # trace_stop is not found and end of the file is reached then log shall be considered invalid
        if(line==''):
            return ErrorTypes.kInvalidLog

        start_lineno = start_lineno + 1
        if((line.__contains__(":THCREATE") and line.__contains__(processId)) or line.__contains__(trace_stop)):
            if(line.__contains__(":THCREATE") and line.__contains__(processId)):
                threadCreateFound = True
                lineNumList.append(start_lineno)
            elif(line.__contains__(trace_stop)):
                if(threadCreateFound):
                    print ("FAILURE: Found THCREATE event for thread creation in the log at following line numbers: ") 
                    print(lineNumList)
                    return ErrorTypes.kThreadCreationFoundError
                else:
                    return ErrorTypes.kNoError
          
        
def extract_pid(line: str) -> str:
    if(line.find(' pid:') < 0  or line.find('name:') < 0):
        return None
    left = line.find(' pid:') + len(' pid:')
    right = line.find('name:') - 1
    pid = line[left:right]
    print("The process ID for the Safe Execution process is: " + pid)
    return pid

def file_exists(filename: str) -> bool:
    return os.path.isfile(filename)

def printError(errNo : ErrorTypes) -> str:
    if (errNo == ErrorTypes.kInvalidLog):
        return " InvalidLog: Trceprinter log does not have useful informations "
    elif(errNo == ErrorTypes.kFileHeaderMismatchError):
        return " InputFileHeaderMismatchError: Invalid traceprinter log header file format "
    elif(errNo == ErrorTypes.kInvalidPid):
        return " InvalidPid: The extracted process id is not a valid one "
    elif(errNo == ErrorTypes.kThreadCreationFoundError):
        return " ThreadCreationFoundError: Thread creation found for the test window in the traceprinter output file "
    else:
        return " Unknown Error found in file "
