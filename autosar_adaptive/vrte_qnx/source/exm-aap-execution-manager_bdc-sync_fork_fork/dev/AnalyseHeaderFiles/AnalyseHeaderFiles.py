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
import json
import logging
import os
import re
import subprocess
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

def find_common_suffix(s1, s2) -> str:
    '''
    '''

    numCharsInCommon = 0
    for charPos in range(len(s2), 0, -1):
        if len(remove_suffix(s1, s2[charPos-1:])) < len(s1):
            numCharsInCommon += 1
        else:
            break

    if numCharsInCommon > 0:
        return s2[-numCharsInCommon:]
    else:
        return ""

###############################################################################
###############################################################################
###############################################################################

class AnalyseHeaderFiles:
    '''
    Analyse the header files used in the EXM repository and determine which ones
    are exported for other function clusters' use. Optionally, analyse other
    function clusters' repositories to see which EXM files are actually being used.
    '''

###############################################################################

    def __init__(self) -> None:
        '''
        Construction of the object.
        '''

        # These constants must match with the layout of an "inclusion entry" defined in make_new_include_entry().
        self.PRIMARY_ROOT_DIR_POS = 0              # The 'deliverables' directory containing the file
        self.PRIMARY_EXPORTED_DIR_POS = 1          # The '_bin' directory containing the file
        self.PRIMARY_FILENAME_POS = 2              # The filename associated with this file
        self.PRIMARY_INCLUSION_LIST_POS = 3        # A list of the header files that this file *directly* includes
        self.PRIMARY_ALL_INCLUSIONS_ABOVE_POS = 4  # A list of all header files that are included by this file
        self.PRIMARY_ALL_INCLUSIONS_BELOW_POS = 5  # A list of all header files that include this file
        self.PRIMARY_INCLUDED_BY_FC_POS = 6        # The position of the entries included by other function clusters
        self.PRIMARY_LAST_INDEX = 6                # Set this to the highest of the numbers above
        self.IL_DIR_POS = 0                        # The 'directory' element of the filename
        self.IL_NAME_POS = 1                       # The 'name' element of the filename
        self.SPECIAL_EXPORTED_ALREADY_AND_ALL_PARENTS_EXPORTED = "### EXPORTED_ALREADY_AND_ALL_PARENTS_EXPORTED ###"
        self.SPECIAL_EXPORTED_ALREADY_AND_USED = "### EXPORTED_ALREADY_AND_USED ###"
        self.SPECIAL_EXPORTED_ALREADY_AND_APPEARS_UNUSED = "### EXPORTED_ALREADY_AND_APPEARS_UNUSED ###"
        self.SPECIAL_EXPORTED_ALREADY_BUT_PARENT_FILES_MISSING = "### EXPORTED_ALREADY_BUT_PARENT_FILES_MISSING ###"
        self.SPECIAL_EXPORTED_NOT_YET = "### EXPORTED_NOT_YET ###"
        self.SPECIAL_EXPORTED_NOT_YET_AND_NEEDED = "### EXPORTED_NOT_YET_AND_NEEDED ###"
        self.SPECIAL_EXPORTED_NOT_YET_BUT_UNNECESSARY = "### EXPORTED_NOT_YET_BUT_UNNECESSARY ###"
        self.INCLUDE_FILE_REGEX = "#\s*include\s+[<\"](\S+)[\">]"

        # These are used to store straight lists of files (i.e. the information stored does NOT conform to the structure outlined above)
        self.specialTags =  [ self.SPECIAL_EXPORTED_ALREADY_AND_ALL_PARENTS_EXPORTED,
                              self.SPECIAL_EXPORTED_ALREADY_AND_USED,
                              self.SPECIAL_EXPORTED_ALREADY_AND_APPEARS_UNUSED,
                              self.SPECIAL_EXPORTED_ALREADY_BUT_PARENT_FILES_MISSING,
                              self.SPECIAL_EXPORTED_NOT_YET,
                              self.SPECIAL_EXPORTED_NOT_YET_AND_NEEDED,
                              self.SPECIAL_EXPORTED_NOT_YET_BUT_UNNECESSARY
                            ]

        self.hierarchyFunctionExecuted = False # Remember if the structure has been analysed yet
        self.problemCount = 0                  # A count of the number of problems encountered (to report to the user)
        self.inclusionsDict = {}               # The main 'database' (containing all the information)
        self.recursiveSearchTrapList = []      # A collection of files being processed (to trap circular dependencies)
        for tag in self.specialTags:
            self.inclusionsDict[tag] = []

###############################################################################

    def determine_export_files(self):
        '''
        Scan through all the files in the database and find out if they are exported.
        '''

        logger().info(f"Determining the export status of files")

        for primaryFileList in self.inclusionsDict.items():
            key = primaryFileList[0]
            inclusionEntry = primaryFileList[1]
            # Ignore the special markers
            if key in self.specialTags:
                continue

            if self.args.showFile:
                showFileParts = os.path.split(self.args.showFile)
                if not self.does_entry_match(showFileParts[0], showFileParts[1], primaryFileList[1]):
                    continue

            if self.args.localPath:
                usePos = self.PRIMARY_ROOT_DIR_POS
            else:
                usePos = self.PRIMARY_EXPORTED_DIR_POS
            thisFilename = os.path.join(inclusionEntry[usePos], inclusionEntry[self.PRIMARY_FILENAME_POS])
            logger().debug(f"Calculating include hierarchy for {thisFilename}")

            # For every file, get a list of all files which are included in it - directly or indirectly
            filesAbove = self.get_hierarchy_of_files(inclusionEntry, False)
            filesAbove.sort()
            inclusionEntry[self.PRIMARY_ALL_INCLUSIONS_ABOVE_POS] = filesAbove
            # For every file, get a list of all files which it includes - directly or indirectly
            filesBelow = self.get_hierarchy_of_files(inclusionEntry, True)
            filesBelow.sort()
            inclusionEntry[self.PRIMARY_ALL_INCLUSIONS_BELOW_POS] = filesBelow

            # Categorise the file in one of the areas
            if self.get_exported_status_from_filename(inclusionEntry[self.PRIMARY_ROOT_DIR_POS], inclusionEntry[self.PRIMARY_FILENAME_POS]):
                allParentFilesAreExported = True
                for includedFile in filesAbove:
                    if self.get_exported_status_from_filename(os.path.dirname(includedFile), os.path.basename(includedFile)) == False:
                        allParentFilesAreExported = False

                if allParentFilesAreExported:
                    self.inclusionsDict[self.SPECIAL_EXPORTED_ALREADY_AND_ALL_PARENTS_EXPORTED].append(thisFilename)
                else:
                    self.inclusionsDict[self.SPECIAL_EXPORTED_ALREADY_BUT_PARENT_FILES_MISSING].append(thisFilename)
            else:
                self.inclusionsDict[self.SPECIAL_EXPORTED_NOT_YET].append(thisFilename)

###############################################################################

    def does_entry_match(self, partPrefixPath, fileName, inclusionsEntry):
        '''
        Look in the ``inclusionsEntry`` to determine if the ``partPrefixPath`` and
        the ``fileName`` combined match with the details in the structure.
        '''

        stillMatches = True

        # Make sure the list of items (not just the filename) has been passed in
        if len(inclusionsEntry) != self.PRIMARY_LAST_INDEX + 1:
            self.report_problem(None, f"Script error; it appears an invalid parameter has been passed in: {inclusionsEntry}")
            stillMatches = False
            return stillMatches

        # Check to see if the filename matches
        if fileName != inclusionsEntry[self.PRIMARY_FILENAME_POS]:
            stillMatches = False
            return stillMatches

        if partPrefixPath:
            combinedFile = os.path.join(partPrefixPath, fileName)
            exportedSuffix = os.path.join(inclusionsEntry[self.PRIMARY_EXPORTED_DIR_POS], inclusionsEntry[self.PRIMARY_FILENAME_POS])
            deliverablesSuffix = os.path.join(inclusionsEntry[self.PRIMARY_ROOT_DIR_POS], inclusionsEntry[self.PRIMARY_FILENAME_POS])
            commonExportedSuffix = remove_prefix(find_common_suffix(exportedSuffix, combinedFile), os.path.sep)
            commonDeliverablesSuffix = remove_prefix(find_common_suffix(deliverablesSuffix, combinedFile), os.path.sep)
            if not os.path.dirname(commonDeliverablesSuffix) and not os.path.dirname(commonExportedSuffix):
                stillMatches = False

        return stillMatches

###############################################################################

    def find_include_entry(self, partPrefixPath, fileName, createEntry = False):
        '''
        Search for the entry described with the ``partPrefixPath`` and ``fileName`` in the database.
        If ``createEntry`` is True and the object was not found, then create and store it.
        If ``createEntry`` is False and the object was not found, then return a 'dummy' entry.
        '''

        secondInstanceSuffix = "_SECOND_INSTANCE"
        combinedFile = os.path.abspath(os.path.normpath(os.path.join(partPrefixPath, fileName)))

        # Look for the filename in the exported directory (there may be more than one).
        # Only necessary when creating the database in the first place. If readJson was specified,
        # the database must already exist, so this step can be skipped.
        if createEntry:
            if self.args.readJson:
                self.report_problem(None, "Script error; conflict between creating/reading the database")
                return
            else:
                exportedDirToStore = ""
                for root, dirList, fileList in os.walk(self.args.exportedDirectory):
                    logger().debug(f"export: root={root}, dirList={dirList}, fileList={fileList}")
                    for fileEntry in fileList:
                        exportedSuffix = find_common_suffix(os.path.join(root, fileEntry), combinedFile)
                        exportedDir = remove_prefix(os.path.dirname(exportedSuffix), os.path.sep)
                        if exportedDir:
                            exportedDirToStore = exportedDir

            if partPrefixPath:
                tempPathPrefix = os.path.abspath(os.path.normpath(self.args.rootDirectory + "/deliverables"))
                currentFileSuffix = remove_prefix(combinedFile, tempPathPrefix + "/")
                currentFilePath = os.path.dirname(currentFileSuffix)
            else:
                currentFilePath = ""

        firstKey = fileName
        secondKey = f"{fileName}{secondInstanceSuffix}"
        retValKey = ""
        retValEntry = []
        if createEntry:
            newEntry = self.make_new_include_entry(currentFilePath, exportedDirToStore, fileName)
            retValKey = firstKey
            retValEntry = self.inclusionsDict.get(retValKey, newEntry)

            if retValEntry == newEntry:
                # This is the first entry for filename

                self.inclusionsDict[retValKey] = retValEntry
            else:
                # Entry already existed for fileName
                retValKey = secondKey
                self.inclusionsDict[retValKey] = newEntry
                retValEntry = newEntry

        else:
            firstEntry = self.inclusionsDict.get(firstKey, [])
            secondEntry = self.inclusionsDict.get(secondKey, [])
            if firstEntry and self.does_entry_match(partPrefixPath, fileName, firstEntry):
                retValKey = firstKey
                retValEntry = firstEntry
            elif secondEntry and self.does_entry_match(partPrefixPath, fileName, secondEntry):
                retValKey = secondKey
                retValEntry = secondEntry
            else:
                # Create a "throw away" entry that is not stored
                retValEntry = self.make_new_include_entry("", "", "")

        return ( retValKey, retValEntry )

###############################################################################

    def get_exported_status_from_entry(self, inclusionEntry):
        '''
        Return True if the ``inclusionEntry`` shows the file is exported.
        '''

        retVal = False

        if inclusionEntry[self.PRIMARY_EXPORTED_DIR_POS]:
            retVal = True

        return retVal

###############################################################################

    def get_exported_status_from_filename(self, prefixPath, primaryFile):
        '''
        Return True if the file described by ``prefixPath`` and ``primaryFile`` appears in
        the directory containing the exported files.
        '''

        _, entry = self.find_include_entry(prefixPath, primaryFile)
        retVal = self.get_exported_status_from_entry(entry)

        return retVal

###############################################################################

    def get_hierarchy_of_files(self, inclusionEntry, searchDown):
        '''
        Look for the hierarchy of header file inclusions, starting from the file in ``inclusionEntry``.
        If ``searchDown`` is True, look for files that INCLUDE the file.
        If ``searchDown`` is False, look for files that this file INCLUDES.
        The list ALSO CONTAINS the file described by ``inclusionEntry`` (if it was found).
        '''

        # Some operations need to know if this has been called before (in this invocation of the script)
        self.hierarchyFunctionExecuted = True

        resultFilesList = []

        # Mechanism for preventing "meltdown" in the event of a header file circular inclusion
        itemToRemember = self.get_path_and_filename(inclusionEntry)
        if itemToRemember in self.recursiveSearchTrapList:
            self.report_problem(None, f"{itemToRemember} is already being processed; it is likely to mean there is a recursive dependency with one (or more) of the other files in this list! {self.recursiveSearchTrapList}")
        else:
            self.recursiveSearchTrapList.append(itemToRemember)

            found, includedByList, includesList = self.get_inclusion_lists(inclusionEntry[self.PRIMARY_ROOT_DIR_POS], inclusionEntry[self.PRIMARY_FILENAME_POS])
            if searchDown:
                listToUse = includedByList
            else:
                listToUse = includesList

            for itemPair in listToUse:
                tempItem = self.make_new_include_entry(itemPair[0], "", itemPair[1])
                if (not searchDown) or (not self.does_entry_match(itemPair[0], itemPair[1], inclusionEntry)):
                    resultFilesList.extend(self.get_hierarchy_of_files(tempItem, searchDown))

            if found:
                resultFilesList.append(os.path.join(inclusionEntry[self.PRIMARY_ROOT_DIR_POS], inclusionEntry[self.PRIMARY_FILENAME_POS]))

        try:
            self.recursiveSearchTrapList.remove(itemToRemember)
        except Exception:
            # If there is an exception, it means the entry had not been added (due to a circular inclusion) and
            # the situation has already been notified to the user. Therefore, there is nothing more to do.
            pass

        # Remove duplicates from the list
        retVal = list(set(resultFilesList))

        return retVal

###############################################################################

    def get_inclusion_lists(self, searchPath, searchFile):
        '''
        Generate a list of files that are included in relation to this file.
        Return a tuple of three items:
        ``retEntryFound`` is True if the file being searched was found
        ``retIncludedByList`` is a list of files that include this file
        ``retThisIncludesList`` is a list of files that this file includes (PLUS this file)
        '''

        logger().debug(f"Searching for {searchPath} - {searchFile}")
        thisEntryFound = False
        retEntryFound = False
        retIncludedByList = []
        retThisIncludesList = []

        for primaryFileList in self.inclusionsDict.items():
            key = primaryFileList[0]
            inclusionEntry = primaryFileList[1]

            # Ignore the special markers
            if key in self.specialTags:
                continue

            thisEntryFound = self.does_entry_match(searchPath, searchFile, inclusionEntry)
            if thisEntryFound:
                retEntryFound = True

            for inclusionsList in inclusionEntry[self.PRIMARY_INCLUSION_LIST_POS]:
                # Add to the list containing files included by this entry
                if thisEntryFound:
                    retThisIncludesList.append((inclusionsList[self.IL_DIR_POS], inclusionsList[self.IL_NAME_POS]))

                tempEntry = self.make_new_include_entry(inclusionsList[self.IL_DIR_POS], "", inclusionsList[self.IL_NAME_POS])
                if self.does_entry_match(searchPath, searchFile, tempEntry):
                    retIncludedByList.append((searchPath, searchFile))

        return (retEntryFound, retIncludedByList, retThisIncludesList)

###############################################################################

    def get_path_and_filename(self, inclusionEntry) -> tuple:
        '''
        Extract the details from the ``inclusionEntry`` and return a tuple of ``directory`` and ``filename``.
        '''

        return ( inclusionEntry[self.PRIMARY_ROOT_DIR_POS], inclusionEntry[self.PRIMARY_FILENAME_POS] )

###############################################################################

    def is_entry_valid(self, entryToCheck):
        '''
        Return True if the ``entryToCheck`` contains valid data.
        '''

        retVal = False
        if entryToCheck and (len(entryToCheck) == self.PRIMARY_LAST_INDEX + 1) and entryToCheck[self.PRIMARY_FILENAME_POS]:
            retVal = True

        return retVal

###############################################################################

    def make_new_include_entry(self, deliverablesDir, exportedDir, fileName):
        '''
        Create a new 'object' with the required structure. This is a simple (cheat) way of
        implementing a data object. The structure must follow the layout defined in the
        self.PRIMARY_* constants.
        The ``deliverablesDir`` is the path to the file under 'deliverables'.
        The ``exportedDir`` is the path to the file under '_bin'.
        The ``fileName`` is the base filename (no path).
        '''

        return [ deliverablesDir, exportedDir, fileName, [], [], [], {} ]

###############################################################################

    def make_repo_fields_from_name(self, repoName) -> tuple:
        '''
        Return a tuple of the (supplied) empty directory and the directory to contain the repository called ``repoName``.
        '''

        return (self.args.scanRepos[1], os.path.join(self.args.scanRepos[1],repoName))

###############################################################################

    def make_repo_fields_from_path(self, repoPath) -> tuple:
        '''
        Return a tuple of the function cluster name and the directory path to the checkout based on ``repoPath``.
        '''

        afterCloneDir = remove_prefix(repoPath, self.args.scanRepos[1])
        functionClusterName = afterCloneDir.split("/")[1]
        functionClusterPath =  remove_prefix(afterCloneDir, "/" + functionClusterName + "/")

        return (functionClusterName, functionClusterPath)

###############################################################################

    def perform_task(self):
        '''
        Process the job asked by the user.
        '''

        # Make sure the user has requested something sensible to do
        if not self.args.readJson and not self.args.jsonOutput and not self.args.scanRepos:
            logger().error("There has been no request for an action to perform.")
            sys.exit(1)

        # Load the initial data file in if required
        if not self.args.readJson and not self.args.jsonOutput:
            logger().error("The JSON file has not been specified, but you have requested to read it in.")
            sys.exit(1)

        # Load the initial data file in if required
        if self.args.readJson and not self.args.jsonOutput:
            logger().error("The JSON file has not been specified, but you have requested to read it in.")
            sys.exit(1)

        if self.args.jsonOutput:
            if self.args.readJson:
                try:
                    logger().info(f"Loading {self.args.jsonOutput[0]} as the initial data file")
                    with open(self.args.jsonOutput[0], "r") as initialFile:
                        initialData = initialFile.read()
                        self.inclusionsDict = json.loads(initialData)
                except Exception as error:
                    self.report_problem(None, error)
            else:
                # The root directory must be specified
                if not self.args.rootDirectory:
                    logger().error("The root directory has not been specified, and for the requested operation it is mandatory.")
                    sys.exit(1)

                # Work out the sub-directories
                self.args.deliverablesDirectory = self.args.rootDirectory + os.path.sep + "deliverables"
                self.args.exportedDirectory = self.args.rootDirectory + os.path.sep + "_bin" + os.path.sep + "include"

                # Confirm a build has been done
                if not os.path.isdir(self.args.exportedDirectory):
                    logger().error(f"{self.args.exportedDirectory} is not a directory.")
                    sys.exit(1)

                # Get a list of files in the directory
                if os.path.isdir(self.args.deliverablesDirectory):
                    logger().debug(f"{self.args.deliverablesDirectory} is a directory.")
                    for root, dirList, fileList in os.walk(self.args.deliverablesDirectory):
                        logger().debug(f"deliverables: root={root}, dirList={dirList}, fileList={fileList}")

                        # Run through all the files
                        for fileEntry in fileList:
                            interestingExtensions = [".h", ".hpp"]
                            _, fileExtension = os.path.splitext(fileEntry)
                            if fileExtension in interestingExtensions:
                                logger().debug(f"Found a header file: {fileEntry}")
                                self.process_header_file(root, fileEntry)
                else:
                    logger().error(f"{self.args.deliverablesDirectory} is not a directory.")
                    sys.exit(1)

                # Work out which files are linked to which other files
                self.determine_export_files()

        # Scan other repositories for instances of header files
        if self.args.scanRepos:
            self.scan_other_repositories()

        # Write out the graphviz and picture data
        # Make sure there was no extension specified (or if there was strip it off)
        if self.args.pictureOutput:
            self.args.pictureOutput, _ = os.path.splitext(self.args.pictureOutput[0])
            self.write_graphviz_output()
            self.write_picture_output()

        # Write out the json data
        if self.args.jsonOutput:
            try:
                logger().info(f"Writing {self.args.jsonOutput[0]}")
                with open(self.args.jsonOutput[0], "w") as outHandle:
                    json.dump(self.inclusionsDict, outHandle, indent=3)
            except Exception as error:
                self.report_problem(None, str(error))

        # Write out the end information
        logger().info(f"Found a total of {self.problemCount} problem(s)...")

###############################################################################

    def process_function_cluster_repository(self, repoName, repoURL):
        '''
        Clone the repository with the name ``repoName`` and the URL of ``repoURL``.
        Scan through all the files in it looking for EXM header file includes.
        '''

        # Skip repositories that are not of interest (i.e. EXM ones)
        if repoName not in [ "exm-aap-execution-manager" ]:
            logger().debug(f"Processing: {repoURL}")

            repoBaseDir, repoFullDir = self.make_repo_fields_from_name(repoName)
            # Clone the repository
            try:
                logger().debug(f"Emptying the directory: {self.args.scanRepos[1]}")
                subprocess.call(f"find {repoBaseDir} -mindepth 1 -delete".split())
                subprocess.call(f"git clone {repoURL} {repoFullDir}".split())
            except Exception as error:
                self.report_problem(None, str(error))

            # Scan the files looking for the EXM header files
            for root, dirList, fileList in os.walk(repoFullDir):
                logger().debug(f"fc repo: root={root}, dirList={dirList}, fileList={fileList}")

                # Run through all the files
                for fileEntry in fileList:
                    interestingExtensions = [".h", ".hpp", ".c", ".cpp"]
                    _, fileExtension = os.path.splitext(fileEntry)
                    if fileExtension in interestingExtensions:
                        logger().debug(f"Found a source file: {fileEntry}")
                        self.process_function_cluster_source_file(root, fileEntry)

            # Empty the directory (ready for the next run)
            try:
                logger().debug(f"Emptying the directory: {self.args.scanRepos[1]}")
                subprocess.call(f"find {repoBaseDir} -mindepth 1 -delete".split())
            except Exception as error:
                self.report_problem(None, str(error))

###############################################################################

    def process_function_cluster_source_file(self, sourceRoot, sourceFile):
        '''
        Read in the file located by the path ``sourceRoot`` and filename ``sourceFile``.
        Scan for any header #include lines and look for each file to see if it is an EXM header file.
        '''

        combinedFile = os.path.join(sourceRoot, sourceFile)
        logger().debug(f"Processing: {combinedFile}")

        # Load in the file and look for header includes
        with open(combinedFile, "r") as inFile:
            combinedFileContents = inFile.read()

            expression = re.compile(self.INCLUDE_FILE_REGEX)
            foundIncludeLines = expression.findall(combinedFileContents)
            logger().debug(f"Found {len(foundIncludeLines)} entries of #include in {combinedFile}")

            # Look to see if each #include matches an EXM header file
            for inclusion in foundIncludeLines:
                includeDir, includeFile = os.path.split(inclusion)
                _, exmFileIfFoundDict = self.find_include_entry(includeDir, includeFile)
                if self.is_entry_valid(exmFileIfFoundDict):
                    logger().debug(f"Found a *POTENTIAL* EXM header file ({includeFile}) in {combinedFile}")

                    # There is an element of guesswork here, because this assumes/relies on the source file
                    # including the header file by specifying the path that we export. The source file may have
                    # included the header without a path (by using the -I compiler option) or it may have
                    # included a file (local to the other FC) that happens to have the same name as an EXM file.
                    if exmFileIfFoundDict[self.PRIMARY_EXPORTED_DIR_POS] == includeDir:
                        logger().debug(f"Found a *PROBABLE* (?) EXM header file ({includeFile}) in {combinedFile}")

                        # Add the details to the FCs using the header file
                        fcName, fcPath = self.make_repo_fields_from_path(combinedFile)
                        if not exmFileIfFoundDict[self.PRIMARY_INCLUDED_BY_FC_POS].get(fcName, {}):
                            exmFileIfFoundDict[self.PRIMARY_INCLUDED_BY_FC_POS][fcName] = []
                        data = exmFileIfFoundDict[self.PRIMARY_INCLUDED_BY_FC_POS][fcName]
                        if fcPath not in data:
                            data.append(fcPath)
                            data.sort()

                        # Determine if it is a header file that EXM exports and probably should do
                        # (assuming it really is an EXM header file)
                        if not self.get_exported_status_from_entry(exmFileIfFoundDict):
                            if not inclusion in self.inclusionsDict[self.SPECIAL_EXPORTED_NOT_YET_AND_NEEDED]:
                                self.inclusionsDict[self.SPECIAL_EXPORTED_NOT_YET_AND_NEEDED].append(inclusion)

###############################################################################

    def process_header_file(self, rootPath, fileName):
        '''
        Read in the header file ``fileName`` from the directory ``rootPath`` and add the information to the database.
        '''

        # Look for excluded directories
        if isinstance(self.args.excludeDirectory, list):
            for excluded in self.args.excludeDirectory:
                if excluded in rootPath:
                    logger().debug(f"Excluding {rootPath} because it contains {excluded}.")
                    return

        # Process the file
        combinedFile = os.path.join(rootPath, fileName)
        logger().debug(f"Processing: {combinedFile}")
        _, inclusionEntry = self.find_include_entry(rootPath, fileName, True)

        # Load in the file and look for header includes
        with open(combinedFile, "r") as inFile:
            combinedFileContents = inFile.read()

            expression = re.compile(self.INCLUDE_FILE_REGEX)
            foundIncludeLines = expression.findall(combinedFileContents)
            logger().debug(f"Found {len(foundIncludeLines)} entries of #include in {combinedFile}")

            # Add the header includes to the collection
            for inclusion in foundIncludeLines:
                includeDir, includeFile = os.path.split(inclusion)
                inclusionEntry[self.PRIMARY_INCLUSION_LIST_POS].append((includeDir, includeFile))
            pass

###############################################################################

    def scan_other_repositories(self):
        '''
        Use a JSON file containing details of other function clusters' repositories.
        For each repo, clone it and scan for header files.
        '''

        attemptWork = True
        if attemptWork and not os.path.isfile(self.args.scanRepos[0]):
            self.report_problem(None, f"{self.args.scanRepos[0]} does not appear to be a valid file.")
            attemptWork = False
        if attemptWork and not os.path.isdir(self.args.scanRepos[1]):
            self.report_problem(None, f"{self.args.scanRepos[1]} does not appear to be a valid directory.")
            attemptWork = False
        if attemptWork and len(os.listdir(self.args.scanRepos[1])) > 0:
            self.report_problem(None, f"{self.args.scanRepos[1]} does not appear to be an empty directory.")
            attemptWork = False

        reposDict = {}
        if attemptWork:
            self.args.scanRepos[1] = os.path.abspath(os.path.normpath(self.args.scanRepos[1]))
            try:
                logger().info(f"Loading {self.args.scanRepos[0]} looking for repositories to scan")
                with open(self.args.scanRepos[0], "r") as reposFile:
                    reposData = reposFile.read()
                    reposDict = json.loads(reposData)
            except Exception as error:
                self.report_problem(None, error)
                attemptWork = False

        if attemptWork and reposDict:
            for functionClusterName, functionClusterDict in reposDict.items():
                for repoName, repoURL in functionClusterDict.items():
                    logger().info(f"Processing FC: {functionClusterName}; repo name: {repoName}, repo URL: {repoURL}")
                    self.process_function_cluster_repository(repoName, repoURL)

            # Work out which files are actually used by other function clusters
            for primaryFileList in self.inclusionsDict.items():
                key = primaryFileList[0]
                inclusionEntry = primaryFileList[1]
                if key not in self.specialTags:
                    if self.args.localPath:
                        usePos = self.PRIMARY_ROOT_DIR_POS
                    else:
                        usePos = self.PRIMARY_EXPORTED_DIR_POS
                    pathAndFile = os.path.join(inclusionEntry[usePos], inclusionEntry[self.PRIMARY_FILENAME_POS])
                    numClustersUsingTheFile = len(inclusionEntry[self.PRIMARY_INCLUDED_BY_FC_POS])
                    numFilesIncludingThisOne = len(inclusionEntry[self.PRIMARY_ALL_INCLUSIONS_BELOW_POS])

                    if numClustersUsingTheFile > 0:
                        self.inclusionsDict[self.SPECIAL_EXPORTED_ALREADY_AND_USED].append(pathAndFile)
                    elif numClustersUsingTheFile == 0 and \
                         numFilesIncludingThisOne <= 1 and \
                         self.get_exported_status_from_entry(inclusionEntry):
                        # The 'files it includes' list (usually) includes itself (so the count is compared to <=1)
                        self.inclusionsDict[self.SPECIAL_EXPORTED_ALREADY_AND_APPEARS_UNUSED].append(pathAndFile)

                    if pathAndFile in self.inclusionsDict[self.SPECIAL_EXPORTED_NOT_YET]:
                        if pathAndFile not in self.inclusionsDict[self.SPECIAL_EXPORTED_NOT_YET_AND_NEEDED]:
                            self.inclusionsDict[self.SPECIAL_EXPORTED_NOT_YET_BUT_UNNECESSARY].append(pathAndFile)

            # Sort the special key lists
            for primaryFileList in self.inclusionsDict.items():
                key = primaryFileList[0]
                value = primaryFileList[1]
                if key in self.specialTags:
                    value.sort()

###############################################################################

    def report_problem(self, fileName, message):
        '''
        Write the ``message`` to the WARNING logging channel (prefixed by ``fileName``) and increment the number of problems.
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
        parser.add_argument("-rd", "--rootDirectory", dest="rootDirectory",
                            help="Provide the base directory of the (EXM) clone.")
        parser.add_argument("-jo", "--jsonOutput", dest="jsonOutput", nargs=1,
                            help="Provide the file containing the data obtained (by default the file is written, but specifying --readJson will read the file in instead to continue from a previous run).")
        parser.add_argument("-po", "--pictureOutput", dest="pictureOutput", nargs=1,
                            help="Provide the file to write containing the picture of the data (no extension). A data file (with the same base name) will automatically be created.")
        parser.add_argument("-sr", "--scanRepos", dest="scanRepos", nargs=2,
                            help="Provide two parameters. (1) The JSON file containing the repositories to scan for cases of EXM files being included (a dictionary of dictionaries). (2) An empty directory to use for (temporarily) holding the clone of the repositories.")
        parser.add_argument("-sf", "--showFile", dest="showFile", nargs=1,
                            help="Provide the header file to be the focus in the output (default is to show all files).")
        parser.add_argument("-xd", "--eXcludeDirectory", dest="excludeDirectory", nargs="+",
                            help="Exclude if the specified text appears in the directory name.")
        parser.add_argument("-rj", "--readJson", dest="readJson", action="store_true",
                            help="Read the specified JSON file (use a file created previously) before processing.")
        parser.add_argument("-lp", "--localPath", dest="localPath", action="store_true",
                            help="Show the LOCAL path in the diagram (the default is to show the EXPORTED path).")
        parser.add_argument("-v", "--verbose", dest="verbose", action="store_true",
                            help="Provide extra logging.")
        self.args = parser.parse_args()
        if self.args.verbose:
            logger().setLevel(logging.DEBUG)

        if self.args.showFile:
            self.args.showFile = self.args.showFile[0]

###############################################################################

    def write_graphviz_output(self):
        '''
        Create a data file containing the information of all the header files of interest (optionally restricted by the showFile option).
        '''

        self.graphvizOutputFile = self.args.pictureOutput + ".dot"
        logger().info(f"Writing {self.graphvizOutputFile}")

        showFileEntry = None
        if self.args.showFile:
            _, showFileEntry = self.find_include_entry(os.path.dirname(self.args.showFile), os.path.basename(self.args.showFile))
            filesOfInterest = self.get_hierarchy_of_files(showFileEntry, False)
            if len(filesOfInterest) == 0:
                self.report_problem(None, f"Restricting to {self.args.showFile} failed because no such file was found (case sensitive).")
        else:
            # If the hierarchy function has not been called yet (and the flag to read the JSON file was not specified),
            # call it for each entry
            callHierarchyFirst = (not self.hierarchyFunctionExecuted) and (not self.args.readJson)
            if callHierarchyFirst:
                logger().info("Analysing the files")

            # Get a list of files to process
            filesOfInterest = []
            for primaryFileList in self.inclusionsDict.items():
                key = primaryFileList[0]
                inclusionEntry = primaryFileList[1]
                if key not in self.specialTags:
                    if callHierarchyFirst:
                        self.get_hierarchy_of_files(inclusionEntry, False)
                    filesOfInterest.append(os.path.join(inclusionEntry[self.PRIMARY_ROOT_DIR_POS], inclusionEntry[self.PRIMARY_FILENAME_POS]))

        dotFileContents = 'digraph X {\n'
        for fileToInclude in filesOfInterest:
            dirOfFileToInclude = os.path.dirname(fileToInclude)
            nameOfFileToInclude = os.path.basename(fileToInclude)
            fileFound, includedByList, thisIncludesList = self.get_inclusion_lists(dirOfFileToInclude, nameOfFileToInclude)
            if fileFound:
                if showFileEntry and self.does_entry_match(dirOfFileToInclude, nameOfFileToInclude, showFileEntry):
                    itemColor = "crimson"
                elif len(includedByList) > 0:
                    itemColor = "seagreen"
                else:
                    itemColor = "royalblue"

                # Colour in the node if it is exported
                exported = self.get_exported_status_from_filename(dirOfFileToInclude, nameOfFileToInclude)
                if exported:
                    fillColour = itemColor
                    edgeColour = itemColor
                    textColour = "black"
                else:
                    fillColour = "grey90"
                    edgeColour = itemColor
                    textColour = itemColor

                # Work out the label for the node
                fileDictKey, fileDictEntry = self.find_include_entry(dirOfFileToInclude, nameOfFileToInclude)
                if self.args.localPath:
                    usePos = self.PRIMARY_ROOT_DIR_POS
                else:
                    usePos = self.PRIMARY_EXPORTED_DIR_POS
                nodeLabel = remove_prefix(f"{fileDictEntry[usePos]}/{nameOfFileToInclude}", "/")
                # Add the count of instances (if applicable)
                if fileDictEntry[self.PRIMARY_INCLUDED_BY_FC_POS]:
                    countOfFCs = len(fileDictEntry[self.PRIMARY_INCLUDED_BY_FC_POS])
                    countOfFiles = 0
                    for functionCluster in fileDictEntry[self.PRIMARY_INCLUDED_BY_FC_POS].items():
                        countOfFiles += len(functionCluster[1])
                    nodeLabel += f" ({countOfFCs}/{countOfFiles})"

                dotFileContents += f'  "{fileDictKey}" [ label="{nodeLabel}", style="filled", fillcolor="{fillColour}", color="{edgeColour}", fontcolor="{textColour}"]\n'

                for includePair in thisIncludesList:
                    includeKey, _ = self.find_include_entry(includePair[0], includePair[1])
                    if not includeKey:
                        # Generate a text entry for files that are not known
                        includeKey = remove_prefix(f"{includePair[0]}/{includePair[1]}", "/")
                    dotFileContents += f'  "{includeKey}" -> "{fileDictKey}"\n'

            dotFileContents += '\n'
        dotFileContents += '}\n'

        try:
            with open(self.graphvizOutputFile, "w") as outHandle:
                outHandle.writelines(dotFileContents)
        except Exception as error:
            self.report_problem(None, str(error))

        pass

###############################################################################

    def write_picture_output(self):
        '''
        Generate the picture (based on the information file already created)
        '''

        outputFormat = "png"
        self.pictureOutputFile = self.args.pictureOutput + "." + outputFormat
        logger().info(f"Writing {self.pictureOutputFile}")
        try:
            subprocess.call(f"dot -o {self.pictureOutputFile} -T{outputFormat} {self.graphvizOutputFile}".split())
        except Exception as error:
            self.report_problem(None, str(error))
        pass

###############################################################################

if __name__ == '__main__':
    task = AnalyseHeaderFiles()

    task.setup_args()
    if task.args:
        task.perform_task()
        sys.exit(task.problemCount)
