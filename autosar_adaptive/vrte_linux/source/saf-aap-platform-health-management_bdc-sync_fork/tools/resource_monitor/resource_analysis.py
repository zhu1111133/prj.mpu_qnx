"""
Analysis of resource monitor data
"""
import logging
import scp as SCP
import paramiko
import time
import os

def analyze_resmo_cpu_load(testPath: str):
    """
    Read raw cpu load data from resource monitor and calculate cpu load
    """
    # common variables
    logger = logging.getLogger()
    file_cpu_load_raw = open(testPath + "_cpu_load_raw.log", "r")
    file_cpu_load_result = open(testPath + "_cpu_load_result.csv", "w")
    variant = ""
    timestampMilliSecList = []
    timestampMilliSecPlot = []
    cpuUtilPlot = []
    
    # constants
    NS_PER_MS = 1000000.0
    MS_PER_SEC = 1000.0

    file_cpu_load_raw_lines = file_cpu_load_raw.readlines()

    variant = get_target(file_cpu_load_raw_lines[0])
    
    if variant == "Linux":
        # build list of utime, stime and timestamp
        utimeTicksList = []
        stimeTicksList = []
        clockTicksPerSecond = 0

        if "ClockTicksPerSecond:" in file_cpu_load_raw_lines[1]:
            tokens = file_cpu_load_raw_lines[1].split()
            if len(tokens)==2:
                clockTicksPerSecond = int(tokens[1])

        for line in file_cpu_load_raw_lines:
            line = line.replace("(","")
            line = line.replace(")","")
            tokens = line.split()

            if "Timestamp" in line:
                if len(tokens)==2:
                    timestampMilliSecList.append(int(tokens[1])) 

            if len(tokens)>14:
                utimeTicksList.append(int(tokens[13]))
                stimeTicksList.append(int(tokens[14]))

        # compute cpu load
        file_cpu_load_result.write("Timestamp(ms),CpuUtil(%)\n")
        for index in range (1, len(timestampMilliSecList)):
            utimeDiffSec = float(utimeTicksList[index] - utimeTicksList[index-1])/float(clockTicksPerSecond)
            stimeDiffSec = float(stimeTicksList[index] - stimeTicksList[index-1])/float(clockTicksPerSecond)
            timestampDiffSec = float(timestampMilliSecList[index] - timestampMilliSecList[index-1])/MS_PER_SEC

            timestampMilliSecPlot.append(timestampMilliSecList[index])
            cpuUtilPlot.append(100.0*float(utimeDiffSec+stimeDiffSec)/timestampDiffSec)
            file_cpu_load_result.write(str(timestampMilliSecPlot[-1]) + "," + str(cpuUtilPlot[-1]) + "\n")

    elif variant == "QNX":
        # build list of sutime and timestamp
        sutimeNanoSecList = []

        for line in file_cpu_load_raw_lines:
            tokens = line.split()

            if "Timestamp" in line:
                if len(tokens)==2:
                    timestampMilliSecList.append(int(tokens[1])) 

            if "sutime" in line:
                sutimeNanoSecList.append(int(tokens[1]))

        # compute cpu load
        file_cpu_load_result.write("Timestamp(ms),CpuUtil(%)\n")
        for index in range (1, len(timestampMilliSecList)):
            sutimeDiffNanoSec = float(sutimeNanoSecList[index] - sutimeNanoSecList[index-1])
            timestampDiffNanoSec = float(timestampMilliSecList[index] - timestampMilliSecList[index-1])*NS_PER_MS

            timestampMilliSecPlot.append(timestampMilliSecList[index])
            cpuUtilPlot.append(max(0.0, 100.0*float(sutimeDiffNanoSec)/float(timestampDiffNanoSec)))
            file_cpu_load_result.write(str(timestampMilliSecPlot[-1]) + "," + str(cpuUtilPlot[-1]) + "\n")
    else:
        logger.error("Resource monitor: ERROR: Unsupported target.")

    file_cpu_load_raw.close()
    file_cpu_load_result.close()

def analyze_resmo_memory_data(testPath: str):
    """
    Read raw memory data from resource monitor and calculate memory usage
    """
    # common variables
    flagSuccess = True
    logger = logging.getLogger()
    file_memory_data_raw = open(testPath + "_memory_data_raw.log", "r")
    file_memory_data_result = open(testPath + "_memory_data_result.csv", "w")

    # constants
    BYTE_PER_KILOBYTES = 1024.0

    file_memory_data_lines = file_memory_data_raw.readlines()

    variant = get_target(file_memory_data_lines[0])

    binarypath = ""
    if "BinaryPath:" in file_memory_data_lines[1]:
        tokens = file_memory_data_lines[1].split()
        if len(tokens)==2:
            binarypath = tokens[1]
        else:
            logger.error("ERROR: Binary path is not found.")
            flagSuccess = False

    if flagSuccess == True:
        if variant == "Linux":
            file_memory_data_result.write("Timestamp(ms),Lib(kB),Heap(kB),Stack(kB),Shmem(kB),Other(kB),Code(kB),Data(kB),Total(kB)\n")

            countSample = 0
            timestampMilliSec = ""
            indexOffsetRssLine = 0
            indexOffsetTypeLine = 0
            flagRssLineDetd = False
            flagTypeLineDetd = False

            for index, line in enumerate(file_memory_data_lines):
                tokens = line.split()
                if "Timestamp" in line:
                    timestampMilliSec = tokens[1]
                    memoryDataLibRss = 0.0
                    memoryDataHeapRss = 0.0
                    memoryDataStackRss = 0.0
                    memoryDataShmemRss = 0.0
                    memoryDataOtherRss = 0.0
                    memoryDataCodeRss = 0.0
                    memoryDataDataRss = 0.0
                    memoryDataTotalRss = 0.0
                if "VmFlags:" in line:
                    # detect Rss and type data and validate syntax (for one sample)
                    if countSample == 0:
                        indexDetect = index - 1
                        indexDetectEnd = max(0, index - 31)
                        while indexDetect > indexDetectEnd:
                            if ("VmFlags:" in file_memory_data_lines[indexDetect]):
                                break
                            elif (len(file_memory_data_lines[indexDetect].split()) >= 5):
                                indexOffsetTypeLine = index - indexDetect
                                flagTypeLineDetd = True
                            elif ("Rss:" in file_memory_data_lines[indexDetect]):
                                indexOffsetRssLine = index - indexDetect
                                flagRssLineDetd = True   
                            indexDetect -= 1

                    rssLine = file_memory_data_lines[index - indexOffsetRssLine]
                    typeLine = file_memory_data_lines[index - indexOffsetTypeLine]

                    if flagRssLineDetd and flagTypeLineDetd:
                        tokensRss = rssLine.split()
                        if ".so" in typeLine:
                            memoryDataLibRss += int(tokensRss[1])
                        elif "[heap]" in typeLine:
                            memoryDataHeapRss += int(tokensRss[1])
                        elif "[stack]" in typeLine:
                            memoryDataStackRss += int(tokensRss[1])
                        elif "/dev/shm" in typeLine:
                            memoryDataShmemRss += int(tokensRss[1])
                        elif "[vsyscall]" in typeLine:
                            memoryDataOtherRss += int(tokensRss[1])
                        elif "[vdso]" in typeLine:
                            memoryDataOtherRss += int(tokensRss[1])
                        elif "[vvar]" in typeLine:
                            memoryDataOtherRss += int(tokensRss[1])
                        elif "r-xp" in typeLine:
                            if binarypath in typeLine:
                                memoryDataCodeRss += int(tokensRss[1])
                            else:
                                memoryDataOtherRss += int(tokensRss[1])
                        elif "rw-p" in typeLine:
                            if binarypath in typeLine:
                                memoryDataDataRss += int(tokensRss[1])
                            else:
                                memoryDataOtherRss += int(tokensRss[1])
                        elif "r--p" in typeLine:
                            if binarypath in typeLine:
                                memoryDataCodeRss += int(tokensRss[1])
                            else:
                                memoryDataOtherRss += int(tokensRss[1])
                        elif "---p" in typeLine:
                            memoryDataOtherRss += int(tokensRss[1])
                        else:
                            logger.error("ERROR: memory type is unknown")
                            break
                    else:
                        logger.error("ERROR: Unable to parse Rss and memory type data due to syntax changes")
                        break
                if "SAMPLE_END_MARKER" in line:
                    memoryDataTotalRss = (memoryDataLibRss + memoryDataHeapRss + memoryDataStackRss + memoryDataShmemRss +\
                        memoryDataOtherRss + memoryDataCodeRss + memoryDataDataRss)
                    file_memory_data_result.write(timestampMilliSec + ",")
                    file_memory_data_result.write(str(int(memoryDataLibRss))   + ",")
                    file_memory_data_result.write(str(int(memoryDataHeapRss))  + ",")
                    file_memory_data_result.write(str(int(memoryDataStackRss)) + ",")
                    file_memory_data_result.write(str(int(memoryDataShmemRss)) + ",")
                    file_memory_data_result.write(str(int(memoryDataOtherRss)) + ",")
                    file_memory_data_result.write(str(int(memoryDataCodeRss))  + ",")
                    file_memory_data_result.write(str(int(memoryDataDataRss))  + ",")
                    file_memory_data_result.write(str(int(memoryDataTotalRss)) + "\n")
                    countSample = countSample + 1

        elif variant == "QNX":
            file_memory_data_result.write("Timestamp(ms),Lib(kB),Heap(kB),Stack(kB),Shmem(kB),Other(kB),Code(kB),Data(kB),Total(kB)\n")

            countSample = 0
            timestampMilliSec = ""
            indexRsv = 0
            indexSize = 0
            indexProt = 0
            indexPath = 0

            for index, line in enumerate(file_memory_data_lines):
                tokens = line.split()
                tokensComma = line.split(",")
                if "Timestamp" in line:
                    timestampMilliSec = tokens[1]
                    memoryDataLibRss = 0.0
                    memoryDataHeapRss = 0.0
                    memoryDataStackRss = 0.0
                    memoryDataShmemRss = 0.0
                    memoryDataOtherRss = 0.0
                    memoryDataCodeRss = 0.0
                    memoryDataDataRss = 0.0
                    memoryDataTotalRss = 0.0
                    tempRsv = 0.0
                    tempSize = 0.0
                    tempProt = 0
                    tempPath = ""
                    lastPath = ""
                    # detect data and validate syntax (for one sample)
                    if countSample == 0:
                        validStr = "vaddr,size,flags,prot,maxprot,dev,ino,offset,rsv,guardsize,refcnt,mapcnt,path"
                        if validStr in file_memory_data_lines[index + 1]:
                            indexRsv = 8
                            indexSize = 1
                            indexProt = 3
                            indexPath = 12
                        else:
                            logger.error("ERROR: Unable to parse data due to syntax changes")
                            break

                elif "vaddr" in line:
                    continue

                elif (index > 1) and (len(tokensComma) > 10):
                    tempRsv = int(tokensComma[indexRsv],16)
                    tempSize = int(tokensComma[indexSize],16)
                    tempProt = int(tokensComma[indexProt],16)
                    tempPath = tokensComma[indexPath]
                    if binarypath in tempPath:
                        READ_EXEC_PROT = 0x00000005
                        READ_WRITE_PROT = 0x00000003
                        READ_PROT = 0x00000001
                        if tempRsv > 0:
                            if (tempProt & READ_WRITE_PROT):
                                memoryDataDataRss += tempRsv
                            elif (tempProt & READ_PROT):
                                memoryDataCodeRss += tempRsv
                            else:
                                logger.error("ERROR: Unexpected memory permission combination")
                        elif (tempProt & READ_EXEC_PROT):
                            memoryDataCodeRss += tempSize
                        else:
                            logger.error("ERROR: Unexpected memory permission combination")

                    elif "{stack}" in tempPath:
                        memoryDataStackRss += tempRsv
                    elif "{heap}" in tempPath:
                        memoryDataHeapRss += tempRsv
                    elif "{bss}" in tempPath:
                        if binarypath in lastPath:
                            memoryDataDataRss += tempRsv
                        elif ".so" in lastPath:
                            memoryDataLibRss += tempRsv
                    elif "/dev/shmem" in tempPath:
                        memoryDataShmemRss += tempSize
                    elif ".so" in tempPath:
                        if tempRsv == 0:
                            memoryDataLibRss += tempSize
                        else:
                            memoryDataLibRss += tempRsv
                    elif (("/dev/mem" in tempPath) or ("/dev/fs0" in tempPath)):
                        pass
                    else:
                        logger.error("ERROR: memory type is unknown")
                        break
                    
                    if tempPath != "{bss}":
                        lastPath = tempPath

                elif (index > 1) and ("SAMPLE_END_MARKER" in line):
                    memoryDataTotalRss = (memoryDataLibRss + memoryDataHeapRss + memoryDataStackRss + memoryDataShmemRss +\
                        memoryDataOtherRss + memoryDataCodeRss + memoryDataDataRss)
                    file_memory_data_result.write(timestampMilliSec + ",")
                    file_memory_data_result.write(str(int(float(memoryDataLibRss/BYTE_PER_KILOBYTES)))   + ",")
                    file_memory_data_result.write(str(int(float(memoryDataHeapRss/BYTE_PER_KILOBYTES)))  + ",")
                    file_memory_data_result.write(str(int(float(memoryDataStackRss/BYTE_PER_KILOBYTES))) + ",")
                    file_memory_data_result.write(str(int(float(memoryDataShmemRss/BYTE_PER_KILOBYTES))) + ",")
                    file_memory_data_result.write(str(int(float(memoryDataOtherRss/BYTE_PER_KILOBYTES))) + ",")
                    file_memory_data_result.write(str(int(float(memoryDataCodeRss/BYTE_PER_KILOBYTES)))  + ",")
                    file_memory_data_result.write(str(int(float(memoryDataDataRss/BYTE_PER_KILOBYTES)))  + ",")
                    file_memory_data_result.write(str(int(float(memoryDataTotalRss/BYTE_PER_KILOBYTES))) + "\n")
                    countSample = countSample + 1
        else:
            logger.error("Resource monitor: ERROR: Unsupported target.")

    file_memory_data_raw.close()
    file_memory_data_result.close()

def analyze_resmo_config_data(testPath: str):
    """
    Read raw config data from resource monitor and calculate config size
    """
    # common variables
    logger = logging.getLogger()
    file_config_data_raw = open(testPath + "_config_data_raw.log", "r")
    file_config_data_result = open(testPath + "_config_data_result.csv", "w")

    # constants
    BYTE_PER_KILOBYTES = 1024.0

    file_config_data_result.write("ConfigurationFile,Size(kB)\n")
    for line in file_config_data_raw:
        tokens = line.split()
        if ".bin" in line:
            if len(tokens)==9:
                fileName = tokens[8]
                fileSize = int(float(int(tokens[4])/BYTE_PER_KILOBYTES))
                file_config_data_result.write(fileName + "," + str(fileSize) + "\n")

    file_config_data_raw.close()
    file_config_data_result.close()

def get_target(first_line: str) -> str:
    """
    detect target platform (QNX / Yocto Linux)
    """
    variant = "UNKNOWN"
    if "Target: QNX" in first_line:
        variant = "QNX"
    elif "Target: Linux" in first_line:
        variant = "Linux"
    return variant

def execute_resource_analysis(testfolder : str, testname: str, ssh: paramiko.SSHClient):
    """
    execute resource analysis from raw data of resource monitor
    """
    if not os.path.exists("./_bt/pytest/Performance/stress_test/" + testfolder):
        os.makedirs("./_bt/pytest/Performance/stress_test/" + testfolder)

    basePath = "./_bt/pytest/Performance/stress_test/" + testfolder + "/resmo_"
    testPath = basePath + testname
    # fetch raw measurements from target to host
    scp_get("/tmp/resmo_cpu_load_raw.log", (testPath + "_cpu_load_raw.log"), ssh)
    scp_get("/tmp/resmo_memory_data_raw.log", (testPath + "_memory_data_raw.log"), ssh)
    scp_get("/tmp/resmo_config_data_raw.log", (testPath + "_config_data_raw.log"), ssh)
    # start analysis
    analyze_resmo_cpu_load(testPath)
    analyze_resmo_memory_data(testPath)
    analyze_resmo_config_data(testPath)

def scp_get(source: str, destination: str, ssh: paramiko.SSHClient):
    """
    Copy file from target to host
    """
    scp = SCP.SCPClient(ssh.get_transport())
    scp.get(source, destination)

def ssh_exec_command(command: str):
    """
    Execute ssh command
    """
    ssh = paramiko.SSHClient()
    ssh.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    ssh_timeout = 30.0
    ssh.connect("127.0.0.1", "2210", "root", "root", timeout=ssh_timeout, auth_timeout=ssh_timeout, banner_timeout=ssh_timeout)
    ssh.exec_command(f"{command}")


