# @copyright 2023 ETAS GmbH. All rights reserved.

import os
from enum import Enum

version = 'v0.1'

class ErrorTypes(Enum):
    kNoError = 0
    kInvalidTidError = -1
    kRmatFileHeaderMismatchError = -2
    kAllocationFoundError = -3
    kMemoryError = -4

SignalError= {1  : "SIGHUP: Hangup.",
              2  : "SIGINT: Interactive attention signal.",
              3  : "SIGQUIT: Quit.",
              4  : "SIGILL: Illegal instruction.",
              5  : "SIGTRAP: Trace/breakpoint trap.",
              6  : "SIGABRT: Abnormal termination.",
              8  : "SIGFPE: Erroneous arithmetic operation.",
              9  : "SIGKILL: Killed.",
              10 : "SIGBUS: Bus Error.",
              11 : "SIGSEGV: Invalid access to storage.",
              12 : "SIGSYS: Bad system call.",
              13 : "SIGPIPE: sBroken pipe.",
              14 : "SIGALRM: Alarm clock.",
              15 : "SIGTERM: Termination request.",
              16 : "SIGURG: Urgent data is available at a socket.",
              17 : "SIGSTOP: Unblockable stop.",
              18 : "SIGTSTP: Keyboard stop.",
              19 : "SIGCONT: Continue.",
              20 : "SIGCHLD: Child terminated or stopped.",
              21 : "SIGTTIN: Background read from control terminal.",
              22 : "SIGTTOU: Background write to control terminal.",
              23 : "SIGPOLL: Pollable event occurred (System V).",
              24 : "SIGXCPU: CPU time limit exceeded.",
              25 : "SIGXFSZ: File size limit exceeded.",
              26 : "SIGVTALRM: Virtual timer expired.",
              27 : "SIGPROF: Profiling timer expired.",
              28 : "SIGWINCH: Window size change.",
              30 : "SIGUSR1: User-defined signal 1.",
              31 : "SIGUSR2: User-defined signal 2."}

rmat_header = 'APPSTREAM={ver='
rmat_event= 'EV={'
rmat_TestAppName = "/opt/vrte/apps/RbdiagSafeExecutionTestApp/bin/RbdiagSafeExecutionTestApp"

def analyzeRmat(inputfilename: str) -> ErrorTypes:
    ''' opens the input file, reads line by line, each line being an array entry in the returned list '''
    if not file_exists(inputfilename):
        print('ERROR: File \"' + inputfilename + '\" no found!')
        raise FileNotFoundError

    rmatfile = open(inputfilename, 'r', encoding='ascii', errors='replace')

    lineno = 0
    validTid = False
    while True:
        lineno = lineno + 1
        line = rmatfile.readline()
        
        if (line == ''):
            if(not validTid):
                return ErrorTypes.kInvalidTidError 
            else:
                return ErrorTypes.kNoError          
        if (lineno == 1):
            if not rmat_header in line:
                return ErrorTypes.kRmatFileHeaderMismatchError
            
        elif (line.startswith(rmat_event)):
            left = line.find(rmat_event) + len(rmat_event)
            right = line.rfind('}')
            event = line[left:right]
            if(not validTid):
                if rmat_TestAppName in event:
                    Tid = extractTid(event)
                    if(None != Tid):
                        validTid = True
                    else:
                        print("Unable To extract Tid from rmat file.")
                else:
                    print("No test App found. Line : " + line)
            else:
                retVal = checkForAllocations(Tid, event)
                if(retVal != ErrorTypes.kNoError):
                    return retVal

def extractTid(event : str) -> str :
    left = event.find(",")+1
    if(left<0):
        return None
    right = event[left :].find(",")
    if(right<0):
        return None
    tid = event[left : (left + right)]
    #print("TID : "+tid)
    return tid

def checkForAllocations(Tid : str, event : str) -> ErrorTypes:
    TidForEvent = extractTid(event)
    if(None == TidForEvent):
        return ErrorTypes.kInvalidTidError
    if(TidForEvent == Tid):
        if("ALLOC" in event or "FREE" in event):
            print("Memory allocation found for Tid : " + Tid + " Line:")
            print(event)
            return ErrorTypes.kAllocationFoundError
        elif(",ERR," in event):
            print("Memory Error found for Tid : " + Tid + " Line:")
            print(event)
            sigIdStart = event.find("signo=")
            if(sigIdStart >= 0):
                sigIdStart += len("signo=")
                sigIdend = event[sigIdStart:].find(",")
                sigId = event[sigIdStart : (sigIdStart+sigIdend)]
                if(sigId.isdigit()):
                    if(None != SignalError.get(int(sigId))):
                        print("Signal: "+sigId+" :" + SignalError.get(int(sigId)))
                    else:
                        print("Unknown signal Captured. Singal : " + sigId)
                else:
                    print("Unable to extract Signal ID.")
            else:
                print("Unable to extract Signal Number.")
            return ErrorTypes.kMemoryError
    return ErrorTypes.kNoError

def file_exists(filename: str) -> bool:
    return os.path.isfile(filename)

def printError(errNo : ErrorTypes) -> str:
    if (errNo == ErrorTypes.kInvalidTidError):
        return " InvalidTidError: Unable to extract Tid from rmat file "
    elif(errNo == ErrorTypes.kRmatFileHeaderMismatchError):
        return " InputFileHeaderMismatchError: Invalid rmat header file format "
    elif(errNo == ErrorTypes.kAllocationFoundError):
        return " kAllocationFoundError: Allocation found in rmat file"
    elif(errNo == ErrorTypes.kMemoryError):
        return " kMemoryError: Memory Error found in rmat file"
    else:
        return " Unknown Error found in rmat file"
