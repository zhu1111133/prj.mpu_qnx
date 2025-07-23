#!/usr/bin/env python3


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
import argparse
import logging
import os
import re
import sys

###############################################################################

_rootLogger = logging.getLogger(__name__)

def logger():
    '''
    Get the logger object to use.
    '''

    return _rootLogger

###############################################################################

def remove_prefix(text, prefix) -> str:
    '''
    Remove the ``prefix`` text from the beginning of ``text`` if it is present and return the string,
    otherwise, return the original string.
    '''

    return text[len(prefix):] if text.startswith(prefix) else text

###############################################################################

def remove_suffix(text, suffix) -> str:
    '''
    Remove the ``suffix`` text from the end of ``text`` if it is present and return the string,
    otherwise, return the original string.
    '''

    return text[:-len(suffix)] if len(suffix) > 0 and text.endswith(suffix) else text

###############################################################################
###############################################################################
###############################################################################

class AnalyseUTFiles:

    '''
    Provide a directory name and an RST file and this script will process the
    contents of the directory, checking the unit tests.

    The script looks for various special tags in the file(s) and checks to see if the
    values after the tags are consistent and conforming with the naming guidelines.

    Note that there is no logic to check *where* the tags appear in the file!
    '''

###############################################################################

    def __init__(self) -> None:
        '''
        Construction of the object.
        '''

        self.problemCount = 0
        self.localCppInMakeFileList = []
        self.localCppInDirectoryList = []
        self.directoryName = ""

###############################################################################

    def perform_task(self):
        '''
        Take the information provided on the command line and check the contents of
        the directory, looking for special tags in special places.
        Match up the information with the information in the RST file.
        '''

        # Open the unit-tests.rst file and read it in
        if os.path.isfile(self.args.rstFiles[0]):
            self.process_rst_file()
        else:
            logger().error(f"{self.args.rstFiles[0]} is not a file.")
            sys.exit(1)

        # Open the unit-test-results.rst file and read it in
        if os.path.isfile(self.args.rstFiles[1]):
            self.process_rst_results_file()
        else:
            logger().error(f"{self.args.rstFiles[1]} is not a file.")
            sys.exit(1)

        # Get a list of files in the directory
        if os.path.isdir(self.args.directoryName):
            logger().debug(f"{self.args.directoryName} is a directory.")
            for root, dirList, fileList in os.walk(self.args.directoryName):
                logger().debug(f"root={root}, dirList={dirList}, fileList={fileList}")

                # Work out the directory name
                root = remove_suffix(root, os.path.sep)
                absPath = os.path.abspath(root)
                self.directoryName = absPath.split(os.path.sep)[-1]
                if not self.directoryName.endswith("_UT"):
                    self.report_problem(None, f"The directory name '{self.directoryName}' does not end with '_UT'.")

                # Check for the directory name in the results RST file
                foundReportId = None
                expectedReportName = self.directoryName + "_report"
                for reportEntry in self.foundValuesResultsRst:
                    if reportEntry[0] != reportEntry[1]:
                        self.report_problem(self.args.rstFiles[1], f"Found mis-matched report entries '{reportEntry[0]}' and '{reportEntry[1]}'.")
                    elif reportEntry[0] == expectedReportName:
                        foundReportId = reportEntry[2]
                if foundReportId:
                    expectedReportId = self.directoryName.upper()
                    if foundReportId != expectedReportId:
                        self.report_problem(self.args.rstFiles[1], f"The ID for entry '{expectedReportName}' was expected to be '{expectedReportId}' but was instead '{foundReportId}'.")
                else:
                    self.report_problem(self.args.rstFiles[1], f"Did not find '{expectedReportName}' in the correct format.")

                # Run through all the files
                for fileEntry in fileList:
                    if fileEntry.endswith(".cpp"):
                        logger().debug(f"Found a CPP file: {fileEntry}")
                        self.process_cpp_file(root, fileEntry)
                    if fileEntry == "CMakeLists.txt":
                        logger().debug(f"Found a CMakeLists.txt file: {fileEntry}")
                        self.process_cmake_file(root, fileEntry)
                # We're only interested in the top-level directory
                break
        else:
            logger().error(f"{self.args.directoryName} is not a directory.")
            sys.exit(1)

        # Check the local files match the files in the CMakeLists.txt file
        if len(self.localCppInMakeFileList) != len(self.localCppInDirectoryList):
            self.report_problem(None, f"The number of CPP files in the CMakeLists.txt file ({len(self.localCppInMakeFileList)}) does not appear to match the number of CPP files in the directory ({len(self.localCppInDirectoryList)}).")
        for makeFile in self.localCppInMakeFileList:
            if makeFile not in self.localCppInDirectoryList:
                self.report_problem(None, f"The file '{makeFile}' is in the CMakeLists.txt file but not in the local directory.")
        for directoryFile in self.localCppInDirectoryList:
            if directoryFile not in self.localCppInMakeFileList:
                self.report_problem(None, f"The file '{directoryFile}' is in the local directory but not in the CMakeLists.txt file.")

        # Write out the end information
        logger().info(f"Found a total of {self.problemCount} problem(s)...")
        if self.problemCount == 0:
            logger().info(f"Remember to perform a build of the UTs before pushing the changes!!!")

###############################################################################

    def process_rst_file(self):
        '''
        Read in the RST file provided at the command line and store the contents.
        Look for the 'doxygenpage' tags.
        '''

        logger().debug(f"Reading in {self.args.rstFiles[0]}")
        with open(self.args.rstFiles[0], "r") as inFile:
            self.rstFileContents = inFile.read()
        expression = re.compile("\.\. doxygenpage:: (\w+)\n\s*:project: exm_aap_execution_manager")
        self.foundValuesRst = expression.findall(self.rstFileContents)
        logger().debug(f"Found {len(self.foundValuesRst)} entries of doxygenpage in {self.args.rstFiles[0]}")

###############################################################################

    def process_rst_results_file(self):
        '''
        Read in the RST results file provided at the command line and store the contents.
        Look for the 'test-file' and 'file' tags.
        '''

        logger().debug(f"Reading in {self.args.rstFiles[1]}")
        with open(self.args.rstFiles[1], "r") as inFile:
            self.rstResultsFileContents = inFile.read()
        expression = re.compile("\.\. test-file:: (\w+)\.xml\n\s*:file: \S*/(\S*)\.xml\n\s*:id: (\w+)")
        self.foundValuesResultsRst = expression.findall(self.rstResultsFileContents)
        logger().debug(f"Found {len(self.foundValuesResultsRst)} entries of 'test-file...file...' in {self.args.rstFiles[1]}")

###############################################################################

    def process_cmake_file(self, root, cmakeFileName):
        '''
        Read in the file ``cmakeFileName`` from the ``root`` directory.
        Count the number of local CPP files found (i.e. in this directory) and look for main.cpp.
        '''

        # The directory separator is always "/" in CMakeLists.txt
        combinedFile = root + "/" + cmakeFileName
        logger().debug(f"Processing: {combinedFile}")

        with open(combinedFile, "r") as inFile:
            combinedFileContents = inFile.readlines()
        mainCppFound = False
        for line in combinedFileContents:
            line = str.strip(line)
            # Look for the main.cpp line
            if line == "main.cpp":
                mainCppFound = True
            # Work out if the line is a local cpp file
            tempLine = line.split("/")[-1]
            if tempLine == line and tempLine.endswith(".cpp"):
                self.localCppInMakeFileList.append(tempLine)

        if mainCppFound == False:
            self.report_problem(combinedFile, f"Did not find main.cpp.")

###############################################################################

    def process_cpp_file(self, root, cppFileName):
        '''
        Load the contents of the ``cppFileName`` in the ``root`` directory and process it.
        Use regular expressions to search for special tags in the file.
        '''

        combinedFile = root + os.path.sep + cppFileName
        logger().debug(f"Processing: {combinedFile}")
        self.localCppInDirectoryList.append(cppFileName)

        with open(combinedFile, "r") as inFile:
            sourceFileContents = inFile.read()

        # If there is a corresponding local header file with the same base filename, load that too.
        headerFile = remove_suffix(combinedFile, ".cpp") + ".hpp"
        headerFileContents = ""
        if os.path.exists(headerFile):
            logger().debug(f"Found a corresponding header file: {headerFile}")
            with open(headerFile, "r") as inFile:
                headerFileContents = inFile.read()
        combinedFileContents = headerFileContents + sourceFileContents

        # This is a vague attempt at looking for a file header block
        expression = re.compile("///\s*@file\s+(\w+)")
        foundValuesAtFile = expression.findall(combinedFileContents)
        logger().debug(f"Found {len(foundValuesAtFile)} entries of @file in {combinedFile}")

        expression = re.compile("///\s*:id:\s+(\w+)")
        foundValuesColonId = expression.findall(combinedFileContents)
        logger().debug(f"Found {len(foundValuesColonId)} entries of :id: in {combinedFile}")

        expression = re.compile("///\s*@class\s+(\w+)")
        foundValuesAtClass = expression.findall(combinedFileContents)
        logger().debug(f"Found {len(foundValuesAtClass)} entries of @class in {combinedFile}")

        expression = re.compile("(\s*///\s*@class\s+\w+)")
        startOfFoundAtClass = expression.findall(combinedFileContents)
        logger().debug(f"The start of the line with @class is: {startOfFoundAtClass}")

        expression = re.compile("///\s*@page\s+(\w+)")
        foundValuesAtPage = expression.findall(combinedFileContents)
        logger().debug(f"Found {len(foundValuesAtPage)} entries of @page in {combinedFile}")

        expression = re.compile("///\s*.. test_spec::\s+(\w+)")
        foundValuesTestSpec = expression.findall(combinedFileContents)
        logger().debug(f"Found {len(foundValuesTestSpec)} entries of test_spec in {combinedFile}")

        expression = re.compile("///\s*.. doxygenpage::\s+(\w+)")
        foundValuesDoxygenPage = expression.findall(combinedFileContents)
        logger().debug(f"Found {len(foundValuesDoxygenPage)} entries of doxygenpage in {combinedFile}")

        expression = re.compile("///\s*.. doxygenpage::\s+(\w+)\s*\n///\s*:project:\s+exm_aap_execution_manager")
        foundValuesDoxygenPagePlusProject = expression.findall(combinedFileContents)
        logger().debug(f"Found {len(foundValuesDoxygenPagePlusProject)} entries of doxygenpage+project in {combinedFile}")

        expression = re.compile("class\s+(\w+)\s*:\s*public")
        foundValuesClassName = expression.findall(combinedFileContents)
        logger().debug(f"Found {len(foundValuesClassName)} entries of 'class XXX :' in {combinedFile}")

        expression = re.compile("(\s*class\s+\w+\s*:\s*public)")
        startOfFoundClassName = expression.findall(combinedFileContents)
        logger().debug(f"The start of the line with 'class XXX :' is: {startOfFoundClassName}")

        expression = re.compile(r"\\test ")
        foundValuesSlashTest = expression.findall(combinedFileContents)
        logger().debug(f"Found {len(foundValuesSlashTest)} entries of \\test in {combinedFile}")

        expression = re.compile("@test ")
        foundValuesAtTest = expression.findall(combinedFileContents)
        logger().debug(f"Found {len(foundValuesAtTest)} entries of @test in {combinedFile}")

        if len(foundValuesSlashTest) > 0 or len(foundValuesAtTest) > 0:
            self.report_problem(combinedFile, f"Found {len(foundValuesSlashTest)} instances of '\\test' and {len(foundValuesAtTest)} instances of '@test'.")

        expression = re.compile("TEST\((\w+),.*\)")
        foundValuesTestBaseMacro = expression.findall(combinedFileContents)
        logger().debug(f"Found {len(foundValuesTestBaseMacro)} entries of TEST(...) in {combinedFile}")

        expression = re.compile("TEST_F\((\w+),.*\)")
        foundValuesTestFixtureMacro = expression.findall(combinedFileContents)
        logger().debug(f"Found {len(foundValuesTestFixtureMacro)} entries of TEST_F(...) in {combinedFile}")

        # This is the combined TEST() and TEST_F() macros
        foundValuesTestMacro = foundValuesTestBaseMacro + foundValuesTestFixtureMacro

        # File-specific operations

        if cppFileName == "main.cpp":
            expression = re.compile("int (main)\(int argc, char\* argv\[\]\)")
            foundValuesMain = expression.findall(combinedFileContents)
            logger().debug(f"Found {len(foundValuesMain)} entries of 'int main(...)' in {combinedFile}")
            if len(foundValuesMain) != 1:
                self.report_problem(combinedFile, f"Found {len(foundValuesMain)} entries of 'int main(...)', but expected exactly 1.")

            expression = re.compile("TEST_START\(\"(\w+)\"\)")
            foundValuesTestStart = expression.findall(combinedFileContents)
            logger().debug(f"Found {len(foundValuesTestStart)} entries of TEST_START in {combinedFile}")
            if len(foundValuesTestStart) == 1:
                if foundValuesTestStart[0] != self.directoryName:
                    self.report_problem(combinedFile, f"Value passed to 'TEST_START' ('{foundValuesTestStart[0]}') is not the same as the directory '{self.directoryName}'.")
            else:
                self.report_problem(combinedFile, f"Found {len(foundValuesTestStart)} entries of 'TEST_START', but expected exactly 1.")
        else:
            baseFileName = remove_suffix(cppFileName, ".cpp")
            expectedPageValue = remove_suffix(baseFileName, "_UT") + "_TestCases"

            # General file checks...

            if not baseFileName.endswith("_UT"):
                self.report_problem(combinedFile, f"The filename is expected to end with '_UT'. Please fix this problem first!")

            if len(foundValuesClassName) == 1:
                if foundValuesClassName[0] != baseFileName:
                    self.report_problem(combinedFile, f"The class name '{foundValuesClassName[0]}' and the filename '{baseFileName}' should be the same.")

            # File header checks...

            if len(foundValuesClassName) == 1 and len(foundValuesTestSpec) == 1:
                if foundValuesClassName[0] != foundValuesTestSpec[0]:
                    self.report_problem(combinedFile, f"The class name '{foundValuesClassName[0]}' and the 'test_spec' value '{foundValuesTestSpec[0]}' should be the same.")

            if len(foundValuesColonId) == 1:
                expectedIdName = "TS_UT_" + remove_suffix(baseFileName, "_UT")
                if expectedIdName != foundValuesColonId[0]:
                    self.report_problem(combinedFile, f":id: entry '{foundValuesColonId[0]}' does not match the expected ID '{expectedIdName}'.")
            else:
                self.report_problem(combinedFile, f"Found {len(foundValuesColonId)} entries of ':id:', but expected exactly 1.")

            if len(foundValuesTestSpec) == 1:
                if baseFileName != foundValuesTestSpec[0]:
                    self.report_problem(combinedFile, f"The 'test_spec' entry '{foundValuesTestSpec[0]}' in the file header does not match the expected value '{baseFileName}'.")
            else:
                self.report_problem(combinedFile, f"Found {len(foundValuesTestSpec)} entries of 'test_spec', but expected exactly 1.")

            if len(foundValuesDoxygenPage) == 1:
                if expectedPageValue != foundValuesDoxygenPage[0]:
                    self.report_problem(combinedFile, f"The 'doxygenpage' entry '{foundValuesDoxygenPage[0]}' does not match the expected value '{expectedPageValue}'.")
            else:
                self.report_problem(combinedFile, f"Found {len(foundValuesDoxygenPage)} entries of 'doxygenpage', but expected exactly 1.")

            if len(foundValuesDoxygenPage) != len(foundValuesDoxygenPagePlusProject):
                self.report_problem(combinedFile, f"Not all 'doxygenpage' tags are followed by the correct ':project:' tag.")

            if len(foundValuesAtFile) > 0:
                if len(foundValuesAtFile) == 1:
                    if baseFileName != foundValuesAtFile[0]:
                        self.report_problem(combinedFile, f"@file entry '{foundValuesAtFile[0]}' does not match the base filename '{baseFileName}'.")
                else:
                    self.report_problem(combinedFile, f"Found {len(foundValuesAtFile)} entries of '@file', but expected either 0 or 1.")

            expectedNumberOfAtClass = 0
            if len(foundValuesTestFixtureMacro) > 0:
                expectedNumberOfAtClass = 1
            if len(foundValuesAtClass) == expectedNumberOfAtClass:
                if len(foundValuesAtClass) > 0 and baseFileName != foundValuesAtClass[0]:
                    self.report_problem(combinedFile, f"@class entry '{foundValuesAtClass[0]}' does not match the base filename '{baseFileName}'.")
            else:
                self.report_problem(combinedFile, f"Found {len(foundValuesAtClass)} entries of '@class', but expected exactly {expectedNumberOfAtClass}.")

            if len(foundValuesTestFixtureMacro) > 0 and len(foundValuesTestBaseMacro) > 0:
                self.report_problem(combinedFile, f"Scanning TEST(xxx) and TEST_F(xxx) in the same file is not supported.")

            # Test header checks...

            nameToSearchFor = None
            if len(foundValuesClassName) == 1 and len(foundValuesAtClass) == 1:
                if foundValuesClassName[0] != foundValuesAtClass[0]:
                    self.report_problem(combinedFile, f"The @class name '{foundValuesAtClass[0]}' and the class declaration '{foundValuesClassName[0]}' do not match.")
                else:
                    nameToSearchFor = foundValuesClassName[0]

                    # Make sure there is no break between the /// file header block and the class declaration
                    if len(startOfFoundAtClass) == 1 and len(startOfFoundClassName) == 1:
                        startOfFoundAtClass = startOfFoundAtClass[0].strip()
                        startOfFoundClassName = startOfFoundClassName[0].strip()
                        combinedFileContentsInList = combinedFileContents.splitlines(keepends=True)
                        # Look for the two lines of interest
                        atClassLine = 0
                        classNameLine = 0
                        blankLineBetween = False
                        for lineNum, lineContent in enumerate(combinedFileContentsInList):
                            lineContent = lineContent.strip()
                            if lineContent.startswith(startOfFoundAtClass):
                                atClassLine = lineNum
                            if lineContent.startswith(startOfFoundClassName):
                                classNameLine = lineNum
                            if atClassLine > 0 and classNameLine == 0 and len(lineContent) == 0:
                                blankLineBetween = True
                        if blankLineBetween:
                            if len(headerFileContents) > 0:
                                self.report_problem(combinedFile + "/.hpp", f"There appears to be a blank line between '{startOfFoundAtClass}' and '{startOfFoundClassName}'.")
                            else:
                                self.report_problem(combinedFile, f"There appears to be a blank line between '{startOfFoundAtClass}' on line {atClassLine + 1} and '{startOfFoundClassName}' on line {classNameLine + 1}.")

            else:
                nameToSearchFor = baseFileName

            if nameToSearchFor and len(foundValuesTestMacro) > 0:
                # See if they are all the same
                commonValue = None
                for value in foundValuesTestMacro:
                    if value != commonValue:
                        if not commonValue:
                            commonValue = value
                        else:
                            commonValue = None
                            break
                if commonValue:
                    if commonValue != nameToSearchFor:
                        self.report_problem(combinedFile, f"The first parameter of the TEST[_F] macros do not match the name of the file/class '{nameToSearchFor}'.")
                else:
                    self.report_problem(combinedFile, f"The first parameter of the TEST[_F] macros do not match each other.")

            if len(foundValuesAtPage) == len(foundValuesTestMacro) + 1:
                # The first one found (in the file header) should be one value and
                # all the rest should be the same as the doxygenpage tag in the file header.
                if len(foundValuesAtPage) > 0:
                    # Check the @page in the file block is correct
                    expectedFileHeaderPageValue = remove_suffix(baseFileName, "_UT") + "_UnitTest"
                    if foundValuesAtPage[0] != expectedFileHeaderPageValue:
                        self.report_problem(combinedFile, f"The '@page' entry '{foundValuesAtPage[0]}' in the file header does not match the expected value '{expectedFileHeaderPageValue}'.")
                    elif foundValuesAtPage[0] not in self.foundValuesRst:
                        self.report_problem(combinedFile, f"The '@page' entry '{foundValuesAtPage[0]}' in the file header does not appear correctly in the '{self.args.rstFiles[0]}' file.")

                if len(foundValuesAtPage) > 1:
                    # Check the @page in the individual tests are correct
                    foundValuesAtPage = foundValuesAtPage[1:]
                    # See if they are all the same
                    commonValue = None
                    for value in foundValuesAtPage:
                        if value != commonValue:
                            if not commonValue:
                                commonValue = value
                            else:
                                commonValue = None
                                break
                    if commonValue:
                        if commonValue != expectedPageValue:
                            self.report_problem(combinedFile, f"The '@page' entries found in the TEST[_F] macros do not match the expected value '{expectedPageValue}'.")
                    else:
                        self.report_problem(combinedFile, f"The {len(foundValuesAtPage)} @page entries in the TEST[_F] macros do not match each other.")
            else:
                self.report_problem(combinedFile, f"Found {len(foundValuesAtPage)} entries of '@page', but expected exactly {len(foundValuesTestMacro)+1} (one more than the number of TEST[_F] macros).")

###############################################################################

    def report_problem(self, fileName, message):
        '''
        Write the ``message`` to the WARNING logging channel and increment the number of problems.
        '''

        messageToLog = ""
        if fileName:
            messageToLog += f"In {fileName} - "
        messageToLog += message
        logger().warning(messageToLog)
        self.problemCount += 1

###############################################################################

    def setup_args(self):
        '''
        Set up logging and the command line arguments expected.
        '''

        logging.basicConfig(level=logging.INFO)

        parser = argparse.ArgumentParser(description=self.__doc__)
        parser.add_argument("-d", "--directoryName", dest="directoryName", required=True,
                            help="Provide the name of the directory containing the unit test source files.")
        parser.add_argument("-r", "--rstFiles", dest="rstFiles", required=True, nargs=2,
                            help="Provide the names of the 'unit-tests.rst' and 'unit-test-results.rst' files containing the items.")
        parser.add_argument("-v", "--verbose", dest="verbose", action="store_true",
                            help="Provide extra logging.")
        self.args = parser.parse_args()
        if self.args.verbose:
            logger().setLevel(logging.DEBUG)

###############################################################################

if __name__ == '__main__':
    task = AnalyseUTFiles()
    task.setup_args()
    if task.args:
        task.perform_task()
        sys.exit(task.problemCount)

