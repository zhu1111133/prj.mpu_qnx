#!/usr/bin/env python3

#
# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# **********************************************************************************************************************
#
# convert output of both QNX and Linux versions of "ldpreload_callstack"
#

import sys
import os

QnxAddr2Line = "x86_64-pc-nto-qnx7.1.0-addr2line"

convertLinuxLine = "addr2line"
QnxHost = os.getenv("QNX_HOST")
if QnxHost != None :
    convertQnxLine = QnxHost + "/usr/bin/" + QnxAddr2Line
else :
    #fallback if convertQnxLine is not set
    print("warning : QNX_HOST not set, using tools at ~/qnx710/host/linux/x86_64/usr/bin")
    convertQnxLine = "~/qnx710/host/linux/x86_64/usr/bin/" + QnxAddr2Line

if os.system(convertQnxLine + " --version >/dev/null") != 0:
    print("warning : x86_64-pc-nto-qnx7.1.0-addr2line does not work, please set QNX_HOST if you want QNX support")
if os.system(convertLinuxLine + " --version >/dev/null") != 0:
    print("warning : addr2line tool of gcc does not work, please set your path")


if len(sys.argv) != 3:
    print(f'usage : ', sys.argv[0], '<log> <exe(full path)>');
    sys.exit()

#eliminate path and extension
ExeName = os.path.splitext(os.path.basename(sys.argv[2]))[0]

file1 = open(sys.argv[1], 'r')
for line in file1.readlines():
    # clear addtitional string from last result
    additionalString = ""
    # unset convertLine command tool
    convertLine = ""
    if ExeName in line:
        #try to find offset qnx line
        position = line.find(":offset=0x")
        if position != -1 :
            #use qnx target tool
            convertLine = convertQnxLine
            position += 8
        else :
            #try to find offset linux line
            position = line.find("(+0x")
            if position != -1 :
                #use linux target tool
                convertLine = convertLinuxLine
                position += 2
        if convertLine != "" :
            # convertLine is set, position is valid
            offsetHexstring = line[position : len(line)]
            endpos = offsetHexstring.find(")")
            if endpos != -1 :
                offsetHexstring = offsetHexstring[0: endpos]
            command = convertLine + " -e " + sys.argv[2] + " " + offsetHexstring + " 2>/dev/null"
            stream = os.popen(command)
            output = stream.read()
            if output != "" :
                additionalString = output.strip()
    print(line.strip(), additionalString)
