# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

import sys
import os.path
import pathlib
from argparse import ArgumentParser
from timeit import default_timer as timer
import datetime


########################################################################################################################

## Parse the command line
#  -i -I --input  -- Directory where rb-dm.log file is searched and where the shortened logfile rb-dm-short.log is written
#  -n -N --name  -- Filename within input directory (which shall be analyzed)
#
# @return parsed command line object
def __parse_arguments( ):
  parser = ArgumentParser()
  parser.add_argument("-i", "-I", "--input",
                       dest="INPUT_DIR",
                       help="Directory where rb-dm1.log and rb-dm2.log files (which shall be analyzed) are searched and where the shortened logfile rb-dm-short.log is written",
                       metavar="InputDir")
  parser.add_argument("-f", "-F", "--name1",
                       default="rb_dm1.log",
                       dest="FIRST_INPUT_FILENAME", help="Filename within input directory (which shall be analyzed for errors and fatals). If this parameter is not set, rb_dm1.log is used.",
                       metavar="FirstInputFile")
  parser.add_argument("-m", "-M", "--name2",
                       default="rb_dm2.log",
                       dest="MAIN_INPUT_FILENAME", help="Filename within input directory (which shall be analyzed completely). If this parameter is not set, rb_dm2.log is used.",
                       metavar="MainInputFile")
  parser.add_argument("-e", "-E", "--errorFileName",
                       dest="INPUT_ERROR_FILENAME", help="Filename within input directory (which shall be analyzed for asserts and segmentation violations). This parameter is optional. If it is not set, nothing will be done.",
                       metavar="InputErrorFile")
  parser.add_argument("-V", "-v", "--version",
                       help="Show program version",
                       action="store_true")

  return parser

########################################################################################################################
# if calling script with option -O, __debug__ is not active and everything is printed in black/white style
# e.g. python -O testPlugins.py -i d:/temp -n rb-dm.log
# if calling script without option -O, __debug__ is active and everything is printed in coloured style
# e.g. python testPlugins.py -i d:/temp -n rb-dm.log
def printRed(text, bold=False):
    if __debug__:
        if (bold):
            print ("\033[91m{}\033[00m" .format(text))
        else:
            print ("\033[31m{}\033[00m" .format(text))
    else:
        print (text)

    tmpVector.append("\t\t\t\t{}" .format(text))


########################################################################################################################
def printGreen(text, bold=False):
    if __debug__:
        if (bold):
            print ("\033[92m{}\033[00m" .format(text))
        else:
            print ("\033[32m{}\033[00m" .format(text))
    else:
        print (text)

    tmpVector.append("\t\t\t\t{}" .format(text))


########################################################################################################################
def createNewFileWithRelevantTraceInformation(sourceFile, targetFile, listOfSearchStrings):
    '''
    Open sourceFile and write all lines where any of listOfStrings is present into the targetFile.
    If the targetFile already exists, it is overwritten, otherwise it is newly created.
    If several searchStrings are found in the same line, this line is written to the targetFile only once.
    The files are closed at the end of this function.
    The function returns False if the sourceFile did not exist and True otherwise
    '''
    retVal = True
    start = timer()
    currListIndex = len(tmpVector)
    tmpVector.append("\t\t\t<system-out>")

    if not os.path.exists(sourceFile):
        retVal = False
        printRed(f'trace file does not exist at location {sourceFile}')
    else:
        tmpVector.append("\t\t\t\ttrace file is existing at given location as expected")
    tmpVector.append("\t\t\t</system-out>\n\t\t</testcase>")

    if retVal:
        targetHndl = open(targetFile, 'w', encoding='utf-8')
        sourceHndl = open(sourceFile, 'r')
        sourceHndl.seek(0)
        for line in sourceHndl:
            for searchString in listOfSearchStrings:
                if searchString in line:
                    targetHndl.write(line)
                    # break inner loop because we do not want to have the line several times if more than one searchString fits
                    break
        targetHndl.close()
        sourceHndl.close()

    duration = timer() - start
    tmpVector.insert(currListIndex, f"\t\t<testcase classname=\"CT.DIA_LogFileAnalyzer.test_LogFiles\" name=\"CheckTraceFileExistence\" time=\"{duration:.3f}\">")
    if not retVal:
        tmpVector.insert(currListIndex+1, f"\t\t\t<failure message=\"trace file does not exist at location {sourceFile}\" type=\"failure\"/>")

    return retVal


########################################################################################################################
def stringsExistingInFile(file, listOfSearchStrings, exceptionStrings = []):
    '''
    This function returns True, if at least one element of listOfSearchStrings is found within file.
    If the element is found in a line which also includes one of the exceptionStrings, it is ignored
    If the file does not exist, also True is returned to indicate an error
    Otherwise False is returned.
    '''
    searchStringExistingInFile = False
    if not os.path.exists(file):
        printRed(f"    '{file}' does not exist")
    else:
        fileHndl = open(file, 'r')
        fileHndl.seek(0)
        for line in fileHndl:
            for searchString in listOfSearchStrings:
                if ((searchString in line) and (not stringContainsOneOfStrings(line, exceptionStrings))):
                    # string has been found, but no exceptionString found, i.e. it is a true positive
                    printRed(f"    found string '{searchString}' in line '{line.rstrip()}' in file '{file}' and it is none of the exception strings in the same line")
                    searchStringExistingInFile = True
        '''
                    # we do not break because we want to show all occurrences
                    break
            if searchStringExistingInFile:
               break
        '''
        fileHndl.close()
        return searchStringExistingInFile


########################################################################################################################
def fileIsExistingAndEmpty(file):
    '''
    This function returns True, if file exists and if it is empty.
    Otherwise False is returned.
    '''
    fileIsEmpty = True
    if not os.path.exists(file):
        printRed(f"    '{file}' does not exist")
        fileIsEmpty = False
    else:
        fileHndl = open(file, 'r')
        fileHndl.seek(0)
        for line in fileHndl:
            fileIsEmpty = False
            # print the unexpected information which is within the file
            printRed(f"    unexpected line '{line.rstrip()}' in file '{file}'")
        fileHndl.close()

    return fileIsEmpty


########################################################################################################################
def stringContainsOneOfStrings(testString, listOfSearchStrings):
    '''
    This function returns True, if at least one element of listOfSearchStrings is found within testString.
    Otherwise False is returned.
    '''
    searchStringExisting = False
    for searchString in listOfSearchStrings:
        if searchString in testString:
#            print (f"found string '{searchString}' in '{testString}'")
            searchStringExisting = True
            break

    return searchStringExisting


########################################################################################################################
def analysePluginStartupAndShutdown(file, warningsFoundInTargetFile):
    '''
    This function returns True, if order of plugin handling is correct.
    It is required that at least one plugin has been (tried to be) added
    Otherwise False is returned.
    '''
    start = timer()

    currListIndex = len(tmpVector)
    tmpVector.append("\t\t\t<system-out>")

    orderCorrect = True
    fileHndl = open(file, 'r')
    fileHndl.seek(0)

    # search strings which are used for the following checks
    searchString = 'for stage --'
    offerString1 = 'offering service'
    offerString2 = 'OfferEventService'

    # counters for certain strings which are used to check correct program order
    toResolveCnt = 0
    toSetupCnt = 0
    toInstallCnt = 0
    toActivateCnt = 0
    successfulActivationCnt = 0
    offeringCnt = 0
    deactivationCnt = 0
    deinstallationCnt = 0
    shutdownCnt = 0
    minNbofRequiredPlugins = 14
    maxNumberOfActivePluginsAtSameTime = 0
    secondStepLoadingObserved = False   # indicating if new plugins have been loaded in a second iteration
    for line in fileHndl:
        if searchString in line:
            # check information behind 'for stage --'
            if ('for stage -- resolve dependencies' in line):
                toResolveCnt += 1
                if (toSetupCnt > 0):
                    secondStepLoadingObserved = True
                    print(f"Reloading of plugins observed after '{toSetupCnt}' plugins have already been setup before")
                if ((toSetupCnt != toInstallCnt) or (toSetupCnt != toActivateCnt)):
                    printRed('Order error with resolve dependencies')
                    orderCorrect = False
            elif ('for stage -- setup' in line):
                toSetupCnt += 1
                if ((toSetupCnt > toResolveCnt) or (toInstallCnt != toActivateCnt)):
                    printRed('Order error with setup')
                    orderCorrect = False
            elif ('for stage -- installation' in line):
                toInstallCnt += 1
                if ((toInstallCnt > toSetupCnt) or (toResolveCnt != toSetupCnt)):
                    printRed('Order error with installation')
                    orderCorrect = False
            elif ('for stage -- activation' in line):
                toActivateCnt += 1
                if ((toActivateCnt > toInstallCnt) or (toInstallCnt != toSetupCnt) or (toResolveCnt != toSetupCnt)):
                    printRed('Order error with activation')
                    orderCorrect = False
        elif (('Activation of plugin ' in line) and ('SUCCESSFUL' in line)):
            successfulActivationCnt  += 1
            if (successfulActivationCnt - deactivationCnt > maxNumberOfActivePluginsAtSameTime):
                maxNumberOfActivePluginsAtSameTime = successfulActivationCnt - deactivationCnt
            if ((successfulActivationCnt > toActivateCnt) or (toActivateCnt != toInstallCnt) or (toInstallCnt != toSetupCnt) or (toResolveCnt != toSetupCnt)):
                printRed('Order error with successful activation')
                orderCorrect = False
            if (successfulActivationCnt == toActivateCnt):
                print (f"\n{toResolveCnt} to resolve, {toSetupCnt} to setup, {toInstallCnt} to install, {toActivateCnt} to activate and {successfulActivationCnt} successfully activated plugins found in file '{file}'\n")

        elif ((offerString1 in line) or (offerString2 in line)):
            if (successfulActivationCnt > deactivationCnt):
                offeringCnt += 1
            else:
                printRed("\nError: Offering of service is done before activating any plugin or after all activated plugins have already been deactivated\n")

                # After fixing, remove next line and add back orderCorrect = False
                printRed("\nError is not tracked, until VRTE DEM Plugin is refactored.")
                #orderCorrect = False

        elif ('Deactivation of plugin SUCCESSFUL' in line):
            if ((0 == deactivationCnt) and (successfulActivationCnt < toActivateCnt)):
                # print information about startup which has not been printed before
                print (f"\n{toResolveCnt} to resolve, {toSetupCnt} to setup, {toInstallCnt} to install, {toActivateCnt} to activate and {successfulActivationCnt} successfully activated plugins found in file '{file}'\n")
            deactivationCnt += 1
            if (deactivationCnt > successfulActivationCnt):
                printRed(f"Order error with deactivation: {deactivationCnt} plugins deactivated, but only {successfulActivationCnt} plugins activated")
                orderCorrect = False
        elif ('Deinstallation of plugin SUCCESSFUL' in line):
            deinstallationCnt += 1
            if ((deinstallationCnt > toActivateCnt) or (deinstallationCnt > deactivationCnt)):
                # Note that in principle (deinstallationCnt > deactivationCnt) is possible, if some plugins have been installed, but not activated
                # Nevertheless we test this here, as long as we require that activation phase has been run completely
                printRed(f"Order error with deinstallation: {deinstallationCnt} plugins deinstalled, but only {toActivateCnt} plugins installed and {deactivationCnt} plugins deactivated")
                orderCorrect = False
        elif ('Shutdown of plugin SUCCESSFUL' in line):
            shutdownCnt += 1
            if ((shutdownCnt > toInstallCnt) or (shutdownCnt > deinstallationCnt)):
                # Note that in principle (shutdownCnt > deinstallationCnt) is possible, if some plugins have been setup, but not installed
                # Nevertheless we test this here, as long as we require that activation phase has been run completely
                printRed(f"Order error with shutdown: {shutdownCnt} plugins shutdown, but only {toInstallCnt} plugins setup and {deinstallationCnt} plugins deinstalled")
                orderCorrect = False
            elif ((shutdownCnt == toInstallCnt) or (shutdownCnt == deinstallationCnt)):
                print (f"\n{deactivationCnt} deactivated, {deinstallationCnt} deinstalled, {shutdownCnt} shutdowned plugins found in file '{file}'\n")

    if (minNbofRequiredPlugins > maxNumberOfActivePluginsAtSameTime):
        printRed(f"Error: {maxNumberOfActivePluginsAtSameTime} which is less than {minNbofRequiredPlugins} plugins (which is minimum setup) have been added successfully")
        orderCorrect = False
    else:
        printGreen(f"{maxNumberOfActivePluginsAtSameTime} plugins have been active at the same time which is >= the minimum required {minNbofRequiredPlugins}")

    if (offeringCnt > 0):
        printGreen(f"{offeringCnt} services and/or eventServices had been offered after activation of plugins")
    elif (successfulActivationCnt > 0):
        # although plugins have been activated, no services have been offered
        printRed('Error: No services have been offered after successful activation of plugins')
        orderCorrect = False

    if (shutdownCnt < toInstallCnt):
        printRed(f"Error: Only {shutdownCnt} plugins shutdown, although {toInstallCnt} plugins had been setup.")
        orderCorrect = False

    if (deinstallationCnt < toActivateCnt):
        printRed(f"Error: Only {deinstallationCnt} plugins deinstalled, although {toActivateCnt} plugins had been installed.")
        orderCorrect = False

    if (deactivationCnt < successfulActivationCnt):
        printRed(f"Error: Only {deactivationCnt} plugins deactivated, although {successfulActivationCnt} plugins had been activated.")
        orderCorrect = False

    if not secondStepLoadingObserved:
        # The test should initially load some plugins and after a while have a reloading phase where (at least one) further plugin(s) is added
        printRed('Note: No reloading of plugins observed, because the feature is not yet implemented.')
        # printRed('Error: No reloading of plugins observed, but that should occur in the test (Currently not supported). NEVERTHELESS, FOR THE TIME BEING THE TEST WILL NOT FAIL BECAUSE OF THIS')
#TODO: Comment in as soon as this is supported        orderCorrect = False

    fileHndl.close()

    tmpVector.append("\t\t\t</system-out>\n\t\t</testcase>")
    duration = timer() - start
    tmpVector.insert(currListIndex, f"\t\t<testcase classname=\"CT.DIA_LogFileAnalyzer.test_LogFiles\" name=\"CheckOrderOfPluginTraces\" time=\"{duration:.3f}\">")
    if not orderCorrect:
        if warningsFoundInTargetFile:
            # The order error could have a root cause which can be easily found when looking at errors or warnings of the target file.
            tmpVector.insert(currListIndex+1, "\t\t\t<failure message=\"Plugin traces are in wrong order. The reason might be found when checking errors or warnings in test case CheckPluginTracesForWarnings.\" type=\"failure\"/>")
        else:
            tmpVector.insert(currListIndex+1, "\t\t\t<failure message=\"Plugin traces are in wrong order.\" type=\"failure\"/>")

    return orderCorrect


########################################################################################################################
def isInputDirectoryExisting(args):
    '''
    This function returns True, if the input directory has been defined and exists.
    Otherwise False is returned.
    '''
    inputDirOk = False
    if args.INPUT_DIR is None:
        printRed("Error: Input-Directory has not been defined.")
    else:
        if os.path.isdir( args.INPUT_DIR ):
            print( "Input-Directory:  " + args.INPUT_DIR + " exists." )
            inputDirOk = True
        else:
            printRed( "Input-Directory:  " + args.INPUT_DIR + " does not exist." )

    if not inputDirOk:
        parser.print_help( sys.stderr )
        printRed("\n#################################################################################", True)
        printRed("---------------------------------- TEST FAILED ----------------------------------", True)
        printRed("#################################################################################", True)

    return inputDirOk


########################################################################################################################
def isErrorFoundInErrorFile(errorFile):
    '''
    This function returns True, if an error file is defined and an error is found in it.
    Otherwise False is returned.
    '''
    start = timer()
    errorFound = False
    currListIndex = len(tmpVector)
    tmpVector.append("\t\t\t<system-out>")
    if stringsExistingInFile(errorFile, ['SIGSEGV', 'assert', 'Assert', 'ASSERT']):
        printRed("--------------------------- Error file contains SIGSEGV or assert ---------------------------", True)
        printRed("#############################################################################################", True)
        errorFound = True
    else:
        printGreen("------------------------------ Error file is free of problems ------------------------------", True)
        printGreen("############################################################################################", True)
    print ("")
    # delete the line with all the ############################################################################################
    # from the tmpVector from where the xml report is generated
    tmpVector.pop()

    tmpVector.append("\t\t\t</system-out>\n\t\t</testcase>")
    duration = timer() - start
    tmpVector.insert(currListIndex, f"\t\t<testcase classname=\"CT.DIA_LogFileAnalyzer.test_LogFiles\" name=\"CheckErrorFile\" time=\"{duration:.3f}\">")
    if errorFound:
        tmpVector.insert(currListIndex+1, "\t\t\t<failure message=\"Error file contains SIGSEGV or assert\" type=\"failure\"/>")

    return errorFound


########################################################################################################################
def shutdownFileIsExistingAndEmpty(inputDir):
    '''
    Check shutdown file after shutdown call to rb-dm
    This function returns True, if the shutdown file is existing and empty.
    Otherwise False is returned.
    '''
    start = timer()
    isFileExistingAndEmpty = True

    currListIndex = len(tmpVector)
    tmpVector.append("\t\t\t<system-out>")

    shutdownFile = pathlib.Path( inputDir + "/rb_dm_shutdown.log").resolve()
    if (fileIsExistingAndEmpty(shutdownFile)):
        printGreen("---------------------------- Shutdown file is empty as expected ----------------------------", True)
        printGreen("############################################################################################", True)
    else:
        printRed("- Shutdown file contains rb-dm threads or does not exist. Shutdown did not work as expected -", True)
        printRed("#############################################################################################", True)
        isFileExistingAndEmpty = False
    print ("")
    # delete the line with all the #############################################################################################
    # from the tmpVector from where the xml report is generated
    tmpVector.pop()

    tmpVector.append("\t\t\t</system-out>\n\t\t</testcase>")
    duration = timer() - start
    tmpVector.insert(currListIndex, f"\t\t<testcase classname=\"CT.DIA_LogFileAnalyzer.test_LogFiles\" name=\"CheckShutdown\" time=\"{duration:.3f}\">")
    if not isFileExistingAndEmpty:
        tmpVector.insert(currListIndex+1, "\t\t\t<failure message=\"Shutdown file not empty or does not exist. Shutdown did not work as expected\" type=\"failure\"/>")

    return isFileExistingAndEmpty


########################################################################################################################
def overallFileContainsErrors(sourceFile, outputstring='overall'):
    '''
    This function returns True, if the overall sourceFile contains at least one error or fatal trace where certain exceptions are allowed.
    Otherwise False is returned.
    '''
    # search fatal or error messages.
    errorStringFound = False

    start = timer()

    currListIndex = len(tmpVector)
    tmpVector.append("\t\t\t<system-out>")

    errorSearchStrings = ['log fatal verbose', 'log error verbose', ' log fatal ', ' log error ', '[FAT]', '[ERR]']
    overallExceptionStrings = ['dia::ukernel::ApplicationStateManagementAdapterVRTE::onRunningStateEntered() >>  Could not report DM State as Running to ExM', 'Find service yielded an empty list', 'Negative response received while reading VIN from application.']
    # TODO: temporarily: Take out as soon as ara::per has changed this from error to warning
    if len(overallExceptionStrings) > 0:
        printRed (f'NOTE THAT WE ALLOW {len(overallExceptionStrings)} DEVIATION(S) FOR DETECTION OF ERROR-TRACES IN THE {outputstring.upper()} FILE.')
        print (f'Following strings on level error have been allowed in this test for the {outputstring} file:')
        for elem in overallExceptionStrings:
            print (f"    {elem}")
    if stringsExistingInFile(sourceFile, errorSearchStrings, overallExceptionStrings):
        printRed(f'--------------- {outputstring.capitalize()} trace file contains at least one fatal or error trace ---------------', True)
        printRed("#############################################################################################", True)
        errorStringFound = True
    else:
        printGreen(f'------------------- {outputstring.capitalize()} traces are free of fatals or errors -------------------', True)
        printGreen("###################################################################################", True)
    print ("")
    # delete the line with all the ############################################################################################
    # from the tmpVector from where the xml report is generated
    tmpVector.pop()

    tmpVector.append("\t\t\t</system-out>\n\t\t</testcase>")
    duration = timer() - start
    tmpVector.insert(currListIndex, f"\t\t<testcase classname=\"CT.DIA_LogFileAnalyzer.test_LogFiles\" name=\"Check{outputstring.capitalize()}FileForErrors\" time=\"{duration:.3f}\">")
    if errorStringFound:
        tmpVector.insert(currListIndex+1, f'\t\t\t<failure message=\"{outputstring.capitalize()} trace file contains at least one fatal or error trace\" type=\"failure\"/>')

    return errorStringFound


########################################################################################################################
def pluginTracesContainWarnings(targetFile):
    '''
    This function returns True, if the targetFile contains at least one warning, error or fatal trace where certain exceptions are allowed.
    Otherwise False is returned.
    '''
    # search fatal or error or warning messages.
    errorStringFound = False

    start = timer()

    currListIndex = len(tmpVector)
    tmpVector.append("\t\t\t<system-out>")

    # search fatal, error or warning messages in the context of plugin handling
    # note that we only test for such message in the target file. We could also
    # do it in the source file if required.
    errorSearchStrings = ['log fatal verbose', 'log error verbose', '[FAT]', '[ERR]']
    errorSearchStrings.append('log warn verbose')
    errorSearchStrings.append('[WRN]')
    # allow the following errors as excceptions until they are fixed
    exceptionStrings = ['Find service yielded an empty list', 'Negative response received while reading VIN from application.']
    if len(exceptionStrings) > 0:
        printRed (f'NOTE THAT WE ALLOW {len(exceptionStrings)} DEVIATION(S) FOR DETECTION OF WARNING-TRACES IN THE SHORTENED FILE. THIS SHOULD BE SOLVED SOME DAY IF POSSIBLE!')
        print ('Following strings on level warning have been allowed in this test for the shortened file:')
        for elem in exceptionStrings:
            print (f"    {elem}")
    if stringsExistingInFile(targetFile, errorSearchStrings, exceptionStrings):
        printRed("------------- Plugin traces contain at least one fatal, error or warning trace --------------", True)
        printRed("#############################################################################################", True)
        errorStringFound = True
    else:
        printGreen("------------------- Plugin traces are free of fatals, errors or warnings -------------------", True)
        printGreen("############################################################################################", True)
    print ("")
    # delete the line with all the ############################################################################################
    # from the tmpVector from where the xml report is generated
    tmpVector.pop()

    tmpVector.append("\t\t\t</system-out>\n\t\t</testcase>")
    duration = timer() - start
    tmpVector.insert(currListIndex, f"\t\t<testcase classname=\"CT.DIA_LogFileAnalyzer.test_LogFiles\" name=\"CheckPluginTracesForWarnings\" time=\"{duration:.3f}\">")
    if errorStringFound:
        tmpVector.insert(currListIndex+1, "\t\t\t<failure message=\"Plugin traces contain at least one fatal, error or warning trace\" type=\"failure\"/>")

    return errorStringFound


########################################################################################################################
def ErrorFilesContainFatals(inputDir):
    '''
    Check all files within inputDir which have name *-err.log
    This function returns True, if at least one these files contains fatal information and prints out the fatal traces.
    Otherwise False is returned.
    '''
    # search fatal messages.
    errorStringFound = False

    start = timer()

    currListIndex = len(tmpVector)
    tmpVector.append("\t\t\t<system-out>")

    # 'ldd:FATAL' is covered by FATAL. If it turns out that FATAL is too general, it should be replaced by the more specific ldd:FATAL
    errorSearchStrings = ['fatal', 'Fatal', 'FATAL']
    overallExceptionStrings = []
    if len(overallExceptionStrings) > 0:
        printRed (f'NOTE THAT WE ALLOW {len(overallExceptionStrings)} DEVIATION(S) FOR DETECTION OF FATAL-TRACES IN THE ERROR FILE. THIS SHOULD BE SOLVED SOME DAY IF POSSIBLE!')
        print (f'Following strings on level fatal have been allowed in this test for the -err.log files:')
        for elem in overallExceptionStrings:
            print (f"    {elem}")

    for errFile in pathlib.Path(inputDir).glob('*-err.log'):
        print(f"examine error file {errFile.name}")
        if stringsExistingInFile(errFile, errorSearchStrings, overallExceptionStrings):
            printRed(f'--------------- {errFile} trace file contains at least one fatal trace ---------------', True)
            printRed("#############################################################################################", True)
            errorStringFound = True
        else:
            printGreen(f'------------------- {errFile} traces are free of fatals -------------------', True)
            printGreen("###################################################################################", True)
    else:
        printGreen(f'------------------- No error file present to check for fatals -------------------', True)
        printGreen("###################################################################################", True)

    print ("")
    # delete the line with all the ############################################################################################
    # from the tmpVector from where the xml report is generated
    tmpVector.pop()

    tmpVector.append("\t\t\t</system-out>\n\t\t</testcase>")
    duration = timer() - start
    tmpVector.insert(currListIndex, f"\t\t<testcase classname=\"CT.DIA_LogFileAnalyzer.test_LogFiles\" name=\"CheckErrorFilesForFatals\" time=\"{duration:.3f}\">")
    if errorStringFound:
        tmpVector.insert(currListIndex+1, f'\t\t\t<failure message=\"One of the -err.log trace files contains at least one fatal trace\" type=\"failure\"/>')

    return errorStringFound

########################################################################################################################
def logContainEventMemoryWithoutDTCWarnings(targetFile):
    '''
    This function returns True, if the targetFile contains warnings about event memory has no DTC.
    Otherwise False is returned.
    '''
    # search warning messages.
    warningStringFound = False

    start = timer()

    currListIndex = len(tmpVector)
    tmpVector.append("\t\t\t<system-out>")

    # search warning for no DTC is configured for event memory case
    # note that we only test for such message in the target file.
    errorSearchStrings = ['has no EventRecords']
    # allow the following errors as excceptions until they are fixed
    exceptionStrings = []
    if len(exceptionStrings) > 0:
        printRed (f'NOTE THAT WE ALLOW {len(exceptionStrings)} DEVIATION(S) FOR DETECTION OF WARNING-TRACES IN THE SHORTENED FILE. THIS SHOULD BE SOLVED SOME DAY IF POSSIBLE!')
        print ('Following strings on level warning have been allowed in this test for the shortened file:')
        for elem in exceptionStrings:
            print (f"    {elem}")
    if stringsExistingInFile(targetFile, errorSearchStrings, exceptionStrings):
        printGreen("--------------------- log contains event memory has no DTC warning --------------------------", True)
        printGreen("#############################################################################################", True)
        warningStringFound = True
    else:
        printRed("----------------------- log does not contain event memory has no DTC warning ---------------", True)
        printRed("############################################################################################", True)
    print ("")
    # delete the line with all the ############################################################################################
    # from the tmpVector from where the xml report is generated
    tmpVector.pop()

    tmpVector.append("\t\t\t</system-out>\n\t\t</testcase>")
    duration = timer() - start
    tmpVector.insert(currListIndex, f"\t\t<testcase classname=\"CT.DIA_LogFileAnalyzer.test_LogFiles\" name=\"CheckLogForWarnings\" time=\"{duration:.3f}\">")
    if not warningStringFound:
        tmpVector.insert(currListIndex+1, "\t\t\t<failure message=\"Log does not contain event memory has no DTC warning \" type=\"failure\"/>")

    return warningStringFound

########################################################################################################################
## MAIN
#
# @return 0 on success, otherwise -1
if __name__ == '__main__':
    '''
    Open file rb-dm.log, search for relevant traces concerning plugins and check if order
    of plugin handling is correct and that there are no error traces written
    concerning plugin handling.
    It is by intention that the test script does not stop after the first error,
    because this enables the developer to see several errors and to solve them
    in parallel instead of fixing, running again, fixing, running again, etc.
    Since the test is quite fast, it does not harm to continue the test even in
    case of failure and to display several errors.
    '''
    # automatic test
    startTime = timer()

    # allow to print in a colored manner into the terminal
    if __debug__:
        os.system('color')

    # check arguments
    parser = __parse_arguments( )
    args = parser.parse_args( )

    tmpVector=["<?xml version=\"1.0\" encoding=\"utf-8\"?>"]
    tmpVector.append("<testsuites>")

    # check if input directory has been defined and if it is existing
    # Note that no xml error report is written in this case,
    # because there is no directory in which it could be created
    if (isInputDirectoryExisting(args)):
        inputDir = args.INPUT_DIR
    else:
        printRed("Exit now, because further tests cannot be applied!")
        sys.exit( 1 )

    # indicate that there is no error
    retcode = 0
    numberOfFailedTests = 0
    numberOfTests = 0

    # check error file
    if args.INPUT_ERROR_FILENAME is None:
        print("---------------------- Info: No error file name for analysis has been given! -----------------------")
        print("You can use option -e to specify an error log file. Please call script with -h for more information.")
        print("---------------------- Using the overall file for errors instead. ----------------------------------")
        print("####################################################################################################\n")
        inputErrorFileName = args.FIRST_INPUT_FILENAME
    else:
        inputErrorFileName = args.INPUT_ERROR_FILENAME
    errorFile = pathlib.Path( inputDir + "/" + inputErrorFileName).resolve()
    if isErrorFoundInErrorFile(errorFile):
        retcode = -1
        numberOfFailedTests += 1
    numberOfTests += 1

    # check shutdown file
    if not shutdownFileIsExistingAndEmpty(inputDir):
        retcode = -1
        numberOfFailedTests += 1
    numberOfTests += 1

    # check error files for linking fatals
    if ErrorFilesContainFatals(inputDir):
        retcode = -1
        numberOfFailedTests += 1
    numberOfTests += 1

    # determine file names where to read from and to write into
    inputFileName = args.MAIN_INPUT_FILENAME
    # add -Short to name in front of the .
    index = inputFileName.find('.')
    targetFileName = inputFileName[:index] + '-Short' + inputFileName[index:]

    sourceFile = pathlib.Path( inputDir + "/" + inputFileName).resolve()
    targetFile = pathlib.Path( inputDir + "/" + targetFileName).resolve()

    # check first file for errors and fatals
    firstInputFileName = args.FIRST_INPUT_FILENAME
    firstSourceFile = pathlib.Path( inputDir + "/" + firstInputFileName).resolve()
    if overallFileContainsErrors(firstSourceFile, outputstring='first'):
        retcode = -1
        numberOfFailedTests += 1
    numberOfTests += 1

    xmlFileName = 'Plugins_CT_report.xml'
    xmlFile = pathlib.Path( inputDir + "/" + xmlFileName).resolve()

    # check main input file
    # create a new file which only contains the relevant information
    # this makes searching faster
    numberOfTests += 1  # increase because of next function
    if not createNewFileWithRelevantTraceInformation(sourceFile, targetFile, ['plugin', 'Plugin', 'Offer', 'offer']):
        retcode = -1
        numberOfFailedTests += 1
    else:
        if overallFileContainsErrors(sourceFile):
            retcode = -1
            numberOfFailedTests += 1
        numberOfTests += 1

        # if there is a warning, error or fatal in the targetFile, this might cause succeeding errors in the order test case.
        warningsFoundInTargetFile = False
        if pluginTracesContainWarnings(targetFile):
            retcode = -1
            numberOfFailedTests += 1
            warningsFoundInTargetFile = True
        numberOfTests += 1

        if not analysePluginStartupAndShutdown(targetFile, warningsFoundInTargetFile):
            retcode = -1
            numberOfFailedTests += 1
        numberOfTests += 1

    if not logContainEventMemoryWithoutDTCWarnings(pathlib.Path( inputDir + "/rb_dm2.log").resolve()):
        retcode = -1
        numberOfFailedTests +=1
    numberOfTests +=1

    duration = timer() - startTime

    print (f"Test ran for {duration:.3f} seconds");

    allPossibleTests = 9
    if numberOfTests > allPossibleTests:
        printRed("allPossibleTests is smaller than numberOfTests. Probably at least one new test has been added and therefore allPossibleTests variable needs to be increased", True)
        # Pop this printed line from the vector to avoid its appearance in the xml file outside the <testcase> section
        tmpVector.pop()
        # Increase value allPossibleTests to avoid that a negative number of skipped tests is printed below
        allPossibleTests = numberOfTests

    if -1 == retcode:
        printRed("\n#################################################################################", True)
        printRed("---------------------------------- TEST FAILED ----------------------------------", True)
        printRed("#################################################################################", True)
    else:
        printGreen("\n####################################################################################", True)
        printGreen("---------------------------------- TEST SUCCEEDED ----------------------------------", True)
        printGreen("####################################################################################", True)

    # Pop last 3 elements because they do not belong to any test
    # Data is automatically written to tmpVector within the functions printGreen and printRed.
    # Mostly these printGreen/printRed functions are called within the 6 different test cases,
    # but the last 3 prints come after the latest test case. Therefore they would appear in the
    # xml file outside the <testcase> sections and this is avoided by deleting them now.
    tmpVector.pop()
    tmpVector.pop()
    tmpVector.pop()
    tmpVector.insert(2, f"\t<testsuite failures=\"{numberOfFailedTests}\" name=\"Plugins_CT\" skipped=\"{allPossibleTests-numberOfTests}\" tests=\"{numberOfTests}\" time=\"{duration:.3f}\" timestamp=\"{datetime.datetime.now()}\">")
    tmpVector.append("\t</testsuite>")
    tmpVector.append("</testsuites>")

    xmlFileHandle = open(xmlFile, 'w', encoding='utf-8')
    for elem in tmpVector:
        xmlFileHandle.write(f"{elem}\n")

    xmlFileHandle.close()

    sys.exit(retcode)
