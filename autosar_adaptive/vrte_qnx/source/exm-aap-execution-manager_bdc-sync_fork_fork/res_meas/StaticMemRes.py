
#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================
# @file      StaticMemRes.py
# @brief     Script for acquiring static resource measurements
# @author    Christian Granzin
#=============================================================================

############################################
# Imports
############################################

import argparse
import getpass
import os
import re
import subprocess
import sys


############################################
# Global Vars
############################################

# ... best kept empty ;-)


############################################
# Classes
############################################

class BinaryStat:
    Headers   = ("Name", "Variant", "Build", "File [kB]", "Stripped [kB]", "Segment RE [kB]", "Segment RW [kB]")
    ColFormats = ("{:>40}", "{:>15}", "{:>15}", "{:>15}", "{:>15}", "{:>20}", "{:>20}")

    def __init__(self, name, variant, buildDescription, filePath):
        self.name = name
        self.variant = variant
        self.buildDescription = buildDescription
        self.filePath = filePath
        self.fileSize = 0
        self.strippedFileSize = 0
        self.segmentRESize = 0
        self.segmentRWSize = 0

    def parse(self, compilerTools):
        # File size
        self.fileSize = os.path.getsize(self.filePath)
        
        # Stripped file size
        strippedFileName = "tmp_stripped"
        args = ((compilerTools.strip, self.filePath,"-s", "-o", strippedFileName))
        subprocess.run(args)
        self.strippedFileSize = os.path.getsize(strippedFileName)
        os.remove(strippedFileName)

        # Segment Sizes
        args = ((compilerTools.readelf, self.filePath, "--segments", "-W"))
        result = subprocess.run(args, stdout=subprocess.PIPE)
        for line in result.stdout.decode().splitlines():
            lineSplit = line.split()
            if ("LOAD") in line:
                size = lineSplit[5]
                if (lineSplit[6] == "R"):
                    self.segmentRESize = int(size, 16)
                elif (lineSplit[6] == "RW"):
                    self.segmentRWSize = int(size, 16)
                else:
                    raise ValueError("Found LOAD segment but couldn't parse.")
        

    @staticmethod
    def GetHeaderString():
        outputString = ""
        for i,header in enumerate(BinaryStat.Headers):
            outputString += BinaryStat.ColFormats[i].format(header)
        return outputString


    def getOutputString(self):
        return ("".join((BinaryStat.ColFormats[0].format(self.name),
                         BinaryStat.ColFormats[1].format(self.variant),
                         BinaryStat.ColFormats[2].format(self.buildDescription),
                         BinaryStat.ColFormats[3].format(str(self.fileSize//1024)),
                         BinaryStat.ColFormats[4].format(str(self.strippedFileSize//1024)),
                         BinaryStat.ColFormats[5].format(str(self.segmentRESize//1024)),
                         BinaryStat.ColFormats[6].format(str(self.segmentRWSize//1024)))))


class CompilerToolsQnx:
    QnxPath = "/home/"+ getpass.getuser() +"/qnx700/host/linux/x86_64/usr/bin" # Folder with the QNX binaries
    ArchBindings = {"aarch64": "ntoaarch64-", # Bindings from VRTE output folder suffix to QNX binary prefix
                    "x86_64": "ntox86_64-"}
    
    def __init__(self, architecture):
        self.strip = ""
        self.readelf = ""
        
        if (architecture not in CompilerToolsQnx.ArchBindings):
            raise ValueError("Unknown architecture: " + architecture)
        self.strip = os.path.join(CompilerToolsQnx.QnxPath, CompilerToolsQnx.ArchBindings[architecture] + "strip")
        self.readelf = os.path.join(CompilerToolsQnx.QnxPath, CompilerToolsQnx.ArchBindings[architecture] + "readelf")



############################################
# Script implementation
############################################

class StaticMemRes:
    
    def __init__(self, argv):
        # Parse arguments
        parser = argparse.ArgumentParser(description="StaticMemRes - Basic static resource measurements of binaries")
        parser.add_argument("--i", default=os.path.join(os.path.dirname(__file__), ".."),
                                   help="Input path, e.g. the repo ('../' if not given)")
        parser.add_argument("--m", default="analyze",
                                   help="Operating mode, can be 'analyze' to analyze existing binaries (default) " +
                                        "or 'rebuild' to build a couple of build variants and analyze all of them")
        args = parser.parse_args(argv)
        self.path = args.i
        self.mode = args.m
        
        binaryStats = []
        if (self.mode == "analyze"):
            binaryStats += self._parse("N/A")
        elif (self.mode == "rebuild"):
            print("Building and analyzing all build types...")
            buildTypes = [("Default (O1)", "-A R1911 -t qnx_aarch64 rebuild"),
                          ("Default (O1)", "-A R1911 -t qnx_x86_64 rebuild"),
                          ("RELEASE (Os)", "-A R1911 -t qnx_aarch64 -B RELEASE rebuild"),
                          ("RELEASE (Os)", "-A R1911 -t qnx_x86_64 -B RELEASE rebuild")]
            build_arg = "./do_build_qnx.sh"
            for buildType in buildTypes:
                print(" - build type: " + buildType[1])
                args = [build_arg] + buildType[1].split()
                subprocess.run(args, stdout=subprocess.PIPE)
                binaryStats += self._parse(buildType[0])
        else:
            raise ValueError("Unknown operating mode: " + self.mode)

        # Print to console & save to _log/res_meas.log
        outputString = BinaryStat.GetHeaderString() + "\n"
        for binaryStat in binaryStats:
            outputString += binaryStat.getOutputString() + "\n"
        print("\nRESULTS:\n" + outputString)
        with open(os.path.join(self.path, "_log/res_meas.log"), "w") as outputFile:
            outputFile.write(outputString)


    def _parse(self, buildDescription):
        # Find the _bin directories
        tmp = os.listdir(self.path)
        dirs = []
        for val in tmp:
            if (os.path.isdir(val)) and (val.startswith("_bin")):
                dirs.append(os.path.join(self.path, val))

        # Process all files of interest
        binaryStats = []
        for dir in dirs:
            variant = re.search("bin_(.*)", os.path.basename(os.path.normpath(dir))).group(1)
            arch = variant[variant.find("_")+1:]
            ct = CompilerToolsQnx(arch)
            for root, dir, files in os.walk(dir):
                for file in files:
                    filePath = os.path.join(root, file)
                    if (file.endswith(".so")) or (os.access(filePath, os.X_OK)):
                        binaryStats.append(BinaryStat(file, variant, buildDescription, filePath))
                        binaryStats[-1].parse(ct)
        return binaryStats



if __name__ == "__main__":
    resourceStats = StaticMemRes(sys.argv[1:])