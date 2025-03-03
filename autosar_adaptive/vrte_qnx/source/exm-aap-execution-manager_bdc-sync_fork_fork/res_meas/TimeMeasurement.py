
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
# @file      TimeMeasurement.py
# @brief     Script for acquiring time measurements
# @author    Yohan Pistor
#=============================================================================

############################################
# Imports
############################################

import argparse
import os
import re
import sys
import datetime


############################################
# Global Vars
############################################

# ... best kept empty ;-)


############################################
# Classes
############################################

# Class defining a measurement
class Measurement:

    # startMessage: Log message where the measurement should start
    # endMessage:   Log message where the measurement should end
    # desc:         Description of the measured time period (used in script output).
    def __init__(self, startMessage:str,endMessage:str,description:str):
        self.start = startMessage
        self.end = endMessage
        self.desc = description





############################################
# Script implementation
############################################

class TimeMeasurement:
    # Component for which the mesaurement is performed / String must be equal to the component name printed within log message
    MeasuredComponent = 'EXM-'

    # Declaration of Measurements
    MainExecTime = Measurement(
        startMessage=   "[Logger is ready / Continue with initialization]", 
        endMessage=     "[Initialization completed: Now waiting for /FunctionGroups/MachineFG/Startup to be reached]",
        description=    "main() execution time: ")

    StartupStateTransition = Measurement(
        startMessage=   "[State transition request to /FunctionGroups/MachineFG/Startup]",
        endMessage=     "[Successful state transition request to /FunctionGroups/MachineFG/Startup]",
        description=    "StartupState transition time: ")

    FullStartup = Measurement(
        startMessage=   "[Logger is ready / Continue with initialization]",
        endMessage=     "[Successful state transition request to /FunctionGroups/MachineFG/Startup]",
        description=    "Full startup execution time (main()->StartupState): ")

    # Tuple containing all Measurements to be performed
    Measurements = (MainExecTime,StartupStateTransition,FullStartup)

    # Some offsets inside the splitted log message needed for the measurement
    LogComponentOffset = 5
    LogMessageOffset = 11
    
    def __init__(self, argv):
        # Parse arguments
        parser = argparse.ArgumentParser(description="TimeMeasurement - Basic time measurement")
        parser.add_argument("--i", help="Input log file path", required=True)
        args = parser.parse_args(argv)
        self.path = args.i

        # For the sake of simplicity, we handle each tuple separately
        for measurement in self.Measurements:
            ts_0_found, ts_1_found = False, False
            with open(self.path, "r") as logFile:
                # Gather the corresponding time stamps
                for line in logFile:
                    if(self.isCompLogMessage(self.MeasuredComponent,line)):
                        if(self.checkLogMessageEquality(line,measurement.start)):
                            ts_0 = self.getLogMessageTimeStamp(line)
                            ts_0_found = True
                        if(self.checkLogMessageEquality(line,measurement.end)):
                            ts_1 = self.getLogMessageTimeStamp(line)
                            ts_1_found = True
                        # Calculate time period and print result
                        if(ts_0_found and ts_1_found):
                            ts_delta = ts_1 - ts_0
                            print("[" + self.MeasuredComponent + "] " + measurement.desc + str(ts_delta))
                            break
                # If for loop has no early break, we have not found the log messages
                else:
                    print("[" + self.MeasuredComponent + "] " + measurement.desc + "Not found")

    def isCompLogMessage(self,component:str,line:str)->bool:
        line_split = line.split()
        if(len(line_split) < self.LogComponentOffset):
            return False
        date_matcher = re.compile(r'(\d{4}\/\d{1,2}\/\d{1,2})')
        time_matcher = re.compile(r'(\d{1,2}:\d{2}:\d{2}\.\d{6})')
        return date_matcher.match(line_split[0]) and time_matcher.match(line_split[1]) and component == line_split[self.LogComponentOffset]
    
    def checkLogMessageEquality(self,line:str,message:str)->bool:
        line_split = line.split()
        message_split = message.split()
        if(len(line_split) < (len(message_split)+self.LogMessageOffset)):
            return False
        index = self.LogMessageOffset
        for substring in message_split:
            if(substring != line_split[index]):
                return False
            index += 1
        return True

    def getLogMessageTimeStamp(self,line:str)->datetime:
        line_split = line.split()
        date_time_str = '0000-00-00 00:00:00.000000'
        if(len(line_split) < 2):
            return date_time_str
        date_time_str = line_split[0] + " " + line_split[1]
        return datetime.datetime.strptime(date_time_str, '%Y/%m/%d %H:%M:%S.%f')


if __name__ == "__main__":
    resourceStats = TimeMeasurement(sys.argv[1:])