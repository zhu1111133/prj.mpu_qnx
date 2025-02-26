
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
# @file      DynamicMemRes.py
# @brief     Script for measuring dynamic resource data
# @author    Christian Granzin
#=============================================================================

#=============================================================================
# FURTHER INSTRUCTIONS:
#
# The script doesn't work if the ssh command asks for a password, you will need to set up a
# SSH authentication key as described here: #https://www.digitalocean.com/community/tutorials/how-to-set-up-ssh-keys-2
#
#
#=============================================================================


# TODOs:
# - Possible improvements:
# -> we pipe one ssh shell, this could be a lot faster

############################################
# Imports
############################################

from abc import ABC, abstractmethod
import argparse
import csv
from enum import Enum, IntFlag
import os
import re
import shutil
import subprocess
import sys


############################################
# Global Vars
############################################

# ... best kept empty ;-)


############################################
# Classes
############################################

class Visibility(Enum):
    SHARED = 1
    PRIVATE = 2

    @staticmethod
    def GetVisibility(value):
        if (value & 0x00000001):
            return Visibility.SHARED
        elif (value & 0x00000002):
            return Visibility.PRIVATE
        else:
            raise ValueError("Unknown visibility in value: " + hex(value))


class Mode(IntFlag):
    NONE = 0
    READ = 1
    WRITE = 2
    EXECUTE = 4

    @staticmethod
    def GetMode(value):
        mode = Mode.NONE
        if (value & 0x00000001):
            mode |= Mode.READ
        if (value & 0x00000002):
            mode |= Mode.WRITE
        if (value & 0x00000004):
            mode |= Mode.EXECUTE
        return mode


class PMapEntry:
    def __init__(self, row):
        self.size = int(row[1], 16) // 1024
        self.reservedSize = int(row[-5], 16) // 1024
        self.visibility = Visibility.GetVisibility(int(row[2], 16))
        self.mode = Mode.GetMode(int(row[3], 16))
        self.path = row[-1]

    def getOutputString(self):
        return(", ".join((self.path, str(self.size), str(self.reservedSize), str(self.visibility), str(self.mode))))


class Stat(ABC):
    Headers = ()
    ColFormats = ()

    @abstractmethod
    def _getMemberStrings(self):
        return ["IMPLEMENT ME"]

    def getOutputString(self):
        outputString = ""
        for i, item in enumerate(self._getMemberStrings()):
            outputString += self.ColFormats[i].format(item)
        return outputString

    def getCsvValues(self):
        return "\t".join(self._getMemberStrings())

    @classmethod
    def GetHeaderString(cls):
        outputString = ""
        for i,header in enumerate(cls.Headers):
            outputString += cls.ColFormats[i].format(header)
        return outputString

    @classmethod
    def GetCsvHeaders(cls):
        outputString = "\t".join(cls.Headers)
        return outputString


class FileStat(Stat):
    Headers   = ("Path", "Users", "Owner", "Size [kB]")
    ColFormats = ("{:>60}", "{:>6}", "{:>60}", "{:>15}")
    
    def __init__(self, path, size=0):
        self.path = path
        self.size = size
        self.users = [] # List of processes using the file

    def addPMapEntry(self, entry):
        self.size += entry.size

    def addProcessdevShMemStat(self, processStat):
        self.users.append(processStat)
    
    @classmethod
    def ParseFindListing(cls, filePath):
        files = {}
        with open(filePath) as inputFile:
            for line in inputFile:
                lineSplit = line.split()
                size = int(lineSplit[1])
                if (size > 0):
                    path = cls.GetDemangledPath(lineSplit[0])
                    if (path not in files):
                        files[path] = FileStat(path, 0)
                    files[path].size += size
        return files

    def _getMemberStrings(self):
        owner = "Shared"
        numUsers = len(self.users)
        if (numUsers == 1):
            owner = self.users[0].path
        return (self.path,
                str(numUsers),
                owner,
                str(self.size))

    # Function for any required path pre-processing
    @staticmethod
    def GetDemangledPath(filePath):
        path = filePath
        # For slogger2-related files, strip everything after the dot
        if ("/slogger2" in filePath):
            path = re.match(r"(.*)\.\d*", path).group(1)
        return path

class LibraryStat(Stat):
    Headers   = ("Path", "Users", "Owner", "Code [kB]", "Data [kB]")
    ColFormats = ("{:>60}", "{:>6}", "{:>60}", "{:>15}", "{:>15}")

    def __init__(self, path):
        self.path = path
        self.code = 0 # Max. of referenced code by one or all processes
        self.data = 0 # Total amount of data used in one or all processes
        self.users = [] # List of processes using the lib

    def addPMapEntry(self, entry):
        # Library code
        if (entry.mode == Mode.EXECUTE|Mode.READ):
            self.code += entry.size
        # Library data
        elif (((entry.mode & Mode.READ) or (entry.mode & Mode.WRITE)) and not (entry.mode & Mode.EXECUTE)):
            self.data += entry.size
        # Check for unexpected entries, which must not be ignored
        elif (entry.reservedSize > 0):
            raise ValueError(" Couldn't assign PMap entry for library: " + entry.getOutputString())

    def addProcessLibraryStat(self, processStat, libraryStat):
        self.code = max(self.code, libraryStat.code)
        self.data += libraryStat.data
        self.users.append(processStat)

    def _getMemberStrings(self):
        owner = "Shared"
        numUsers = len(self.users)
        if (numUsers == 1):
            owner = self.users[0].path
        return (self.path,
                str(numUsers),
                owner,
                str(self.code),
                str(self.data))


class ProcessStat(Stat):
    Headers   = ("Path", "Code [kB]", "Data [kB]", "Lib Code PSS [kB]", "Lib Data [kB]", "Stack [kB]", "Heap [kB]", "dev/shmem PSS [kB]")
    ColFormats = ("{:>60}", "{:>15}", "{:>15}", "{:>20}", "{:>15}", "{:>15}", "{:>15}", "{:>20}")
    
    def __init__(self, path):
        self.path = path
        self.code = 0
        self.data = 0
        self.libCodePss = 0  # Value for PSS of lib code, needs to be set from outside
                             # after all processes have been parsed
        self.devShMemPss = 0 # Value for PSS of shared memory files, needs to be set from outside
                             # after all processes have been parsed
        self.stack = 0
        self.heap = 0
        self.libraryStats = {} # Sub statistic about referenced libs
        self.devShMemStats = {} # Sub statistic about referenced devmem files

    def addPMapEntry(self, entry, lastPath):
        # Process-related static data
        if (self.path == entry.path):
            # Normal use case
            if (entry.reservedSize > 0):
                # Read and/or write, but no execute
                if (entry.mode & Mode.READ) or (entry.mode & Mode.WRITE):
                    self.data += entry.reservedSize
                # Check whether Mode.EXECUTE was set, this is not expected
                if (entry.mode & Mode.EXECUTE):
                    #raise ValueError(" Unexpected Mode.EXECUTE flag")
                    print(" Info: Unexpected Mode.EXECUTE flag in entry: " + entry.getOutputString())
            # Exception for binary code, where reserved is 0 but we need to count it anyway
            elif (entry.mode == Mode.EXECUTE|Mode.READ):
                    self.code += entry.size
            else:
                print(" Info: Unknown PMap Entry, but no reserved size: " + entry.getOutputString())
                #raise ValueError(" Couldn't assign PMap entry for process: " + entry.getOutputString())
        # Process-related stack
        elif (entry.path == "{stack}"):
            self.stack += entry.reservedSize
        # Process-related heap
        elif (entry.path == "{heap}"):
            self.heap += entry.reservedSize
        # Library-related static data
        elif (".so" in entry.path):
            if (entry.path not in self.libraryStats):
                self.libraryStats[entry.path] = LibraryStat(entry.path)
            self.libraryStats[entry.path].addPMapEntry(entry)
        # Shared memory-related files
        elif (entry.path.startswith("/dev/shmem")):
            path = FileStat.GetDemangledPath(entry.path)
            if (path not in self.devShMemStats):
                self.devShMemStats[path] = FileStat(path)
            self.devShMemStats[path].addPMapEntry(entry)
        # Unrelated bss data, which needs to be assigned to the last path
        elif (entry.path == "{bss}"):
            # Process-related data
            if (lastPath == self.path):
                self.data += entry.reservedSize
            # Library-related data
            elif (".so" in lastPath):
                self.libraryStats[lastPath].addPMapEntry(entry)
            elif (entry.reservedSize == 0):
                print(" Unknown PMap Entry: " + entry.getOutputString())
            else:
                raise ValueError(" Unknown PMap Entry: " + entry.getOutputString())
        # Pages which can be ignored
        elif (entry.path.startswith("/dev/mem")   # /dev/mem is probably just a mapping to I/O registers
           or entry.path.startswith("/dev/fs0")): # /dev/fs0 is the flash array
            pass
        # Rank remaining entries without reserved size down to a warning
        elif (entry.reservedSize == 0):
            print(" Info: Unknown PMap Entry, but no reserved size: " + entry.getOutputString())
        # All other cases must probably be considered, raise an error
        else:
            raise ValueError(" Unknown PMap Entry with reserved size: " + entry.getOutputString())

    def _getMemberStrings(self):
        # Sum up all library-related data
        libData = 0
        for libraryStat in self.libraryStats.values():
            libData += libraryStat.data
        return (self.path,
                str(self.code),
                str(self.data),
                str(self.libCodePss),
                str(libData),
                str(self.stack),
                str(self.heap),
                str(self.devShMemPss))

class DataFetcher:
    def __init__(self, target, outputFolder):
        basePath = outputFolder
        sshPathExport = "export PATH=$PATH:/bin:/usr/bin:/proc/boot; " # Workaround for SSH non-interactive mode to find executables

        # Clear and re-make the base directory
        try:
            shutil.rmtree(basePath)
        except:
            pass
        os.makedirs(basePath)

        # Find all dev/mem files and print their sizes to a text file
        #args = ["ssh", target, "-p" , "22", "/proc/boot/find /dev/shmem -printf \"%p %k\n\""] source /etc/profile;
        args = ["ssh", target, "-p" , "22", sshPathExport + "find /dev/shmem -printf \"%p %k\n\""] 
        result = subprocess.run(args, stdout=subprocess.PIPE)
        targetFilePath = os.path.join(basePath, "dev_shmem.lst")
        with open(targetFilePath, "w") as outputFile:
            outputFile.write(result.stdout.decode())

        # Find all pmap files of interest
        args = ["ssh", target, "-p" , "22", sshPathExport + "find /proc/ -name 'pmap'"]
        result = subprocess.run(args, stdout=subprocess.PIPE)
        copyPaths = result.stdout.decode().splitlines()

        # Exclude 'self' and '1'
        copyPaths = []
        for line in result.stdout.decode().splitlines():
            if not (line.startswith("/proc/1/")) and not (line.startswith("/proc/self")):
                copyPaths.append(line)

        # Copy them over (scp doesn't work for some reason, the files are empty)
        errors = 0
        for copyPath in copyPaths:
            targetFilePath = basePath + copyPath
            targetPath = os.path.dirname(targetFilePath)
            if not (os.path.exists(targetPath)):
                os.makedirs(targetPath)
            catCmd = sshPathExport + "cat " + copyPath
            args = ["ssh", target, "-p" , "22", catCmd]
            result = subprocess.run(args, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            if (result.returncode == 0):
                with open (os.path.join(targetFilePath), "w") as outputFile:
                    outputFile.write(result.stdout.decode())
            else:
                errors += 1
                try:
                    shutil.rmtree(targetPath)
                except:
                    pass
        if (errors > 0):
            print(" Info: " + str(errors) + " processes were closed before they could be parsed")


############################################
# Script implementation
############################################

class DynamicMemRes:    
    def __init__(self, argv):
        processStats = {}
        libraryStats = {}
        fileStats = {}
        scriptPath = os.path.dirname(__file__)
        tmpPath = os.path.join(scriptPath, "_tmp")
        # Parse arguments
        parser = argparse.ArgumentParser(description="DynamicMemRes - Basic dynamic resource measurements of processes & shared memory")
        parser.add_argument("--t", default="root@192.168.56.51", # VM
                                   help="Target address for ssh connection (default: root@192.168.56.51).\n"
                                       +"Set to 'none' if you want to analyze given files under scriptPath/_tmp")
        args = parser.parse_args(argv)
        self.target = args.t

        # Connect to the target and fetch the required files
        if (self.target != "none"):
            print("Fetching data from target...")
            DataFetcher(self.target, tmpPath)

        # Parse the acquired procfs data
        print("Parsing procfs data...")
        for root, dirs, files in os.walk(os.path.join(tmpPath, "proc")):
            for dir in dirs:
                dirPath = os.path.join(root, dir)
                procPath = DynamicMemRes.GetProcPathFromPMapFile(os.path.join(dirPath, "pmap"))
                print("Parsing proc: " + procPath + " (" + str(dir) + ")")
                processStats[procPath] = ProcessStat(procPath)
                processStat = processStats[procPath]
                with open(os.path.join(dirPath, "pmap")) as inputFile:
                    reader = csv.reader(inputFile)
                    next(reader) # headers, not needed
                    lastPath = procPath
                    for row in reader:
                        entry = PMapEntry(row)
                        # Add the PMapEntry for the Process statistics, redirect everything for library distributions
                        processStat.addPMapEntry(entry, lastPath)
                        # Check if we need to overwrite the last path
                        if ("{" not in entry.path) and ("}" not in entry.path):
                            lastPath = entry.path
        
        print("Parsing /dev/shmem data...")
        fileStats = FileStat.ParseFindListing(os.path.join(tmpPath, "dev_shmem.lst"))
        
        # Generate Library & dev/shmem Statistics out of the Process Statistics
        for processStat in processStats.values():
            # For libraries create a new separate dict to count no. of users and assume the max(code) is the total lib code
            for libraryStat in processStat.libraryStats.values():
                if (libraryStat.path not in libraryStats):
                    libraryStats[libraryStat.path] = LibraryStat(libraryStat.path)
                libraryStats[libraryStat.path].addProcessLibraryStat(processStat, libraryStat)
            for devShMemStat in processStat.devShMemStats.values():
                fileStats[devShMemStat.path].addProcessdevShMemStat(processStat)

        # Assign Lib Code & DevShMem PSS Stats to the processes
        for processStat in processStats.values():
            for path in processStat.libraryStats.keys():
                # Take the LibraryStats dict, as the total lib code could differ from what a proc has loaded
                libraryStat = libraryStats[path]
                processStat.libCodePss += (libraryStat.code // len(libraryStat.users))
            for path in processStat.devShMemStats.keys():
                # Take the FileStats dict, as the total lib code could differ from what a proc has loaded
                fileStat = fileStats[path]
                processStat.devShMemPss += (fileStat.size // len(fileStat.users))


        # Print and save all Stats
        items = (("Process Usage:", processStats, "proc_stat.csv"),
                 ("Library Usage:", libraryStats, "lib_stat.csv"),
                 ("dev/shmem Usage:", fileStats, "dev_shmem_stat.csv"))
        for item in items:
            outputString = ""
            print("\n" + item[0])
            firstStat = next(iter(item[1].values()))
            print(firstStat.GetHeaderString())
            outputString += firstStat.GetCsvHeaders() + "\n"
            for stat in item[1].values():
                print(stat.getOutputString())
                outputString += stat.getCsvValues() + "\n"
            with open(os.path.join(tmpPath, item[2]), "w") as outputFile:
                outputFile.write(outputString)

    @staticmethod
    def GetProcPathFromPMapFile(filePath):
        procPath = None
        with open(filePath) as inputFile:
            next(inputFile) # Skip the headers
            for line in inputFile:
                tmp = line.split(",")[-1].strip()
                if ("{stack}" not in tmp) and (".so" not in tmp) and ("{bss}" not in tmp) and ("{heap}" not in tmp):
                    procPath = tmp
                    break
        if not (procPath):
            raise ValueError("Couldn't parse process path")
        return procPath


if __name__ == "__main__":
    dynMemRes = DynamicMemRes(sys.argv[1:])
    os.system("pause")