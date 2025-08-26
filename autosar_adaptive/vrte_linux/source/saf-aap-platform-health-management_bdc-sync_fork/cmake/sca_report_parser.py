import argparse
import re
import os
import sys
from typing import NamedTuple

class colors:
    HEADER = '\033[95m'
    OKGREEN = '\033[92m'
    WARNING = '\033[93m'
    FAIL = '\033[91m'
    ENDC = '\033[0m'

def getViolationContent(reportFile):
    """
    Parse out only the content for violations from the report file.
    Strip everything else.
    Args:
        reportFile: The content of the complete SCA report file
    Returns:
        The violations text from the report file
    """
    doPrint=False
    result = []
    for line in reportFile: 
        if line.startswith("/* Checking coding rules on original C++ source files */"):
            doPrint=True
        if doPrint and line.startswith("***"):
            doPrint=False
        if not doPrint and line.startswith("/* Result summary */"):
            doPrint=False
        if doPrint:
            result.append(line.rstrip())
    return result

def splitViolationsByFile(lines):
    """
    Split Violation Content by file
    Args:
        lines: The violations text as list of lines
    Returns:
        Dictionary with key: filename, value: violation text for this file
    """
    violationsByFile = dict()
    currentFile = ""
    for line in lines:
        if re.match("^/.*: checking...", line):
            # New file starts here
            currentFile = line.split(":")[0]
            violationsByFile[currentFile] = []
        elif line.startswith("/*"):
            continue
        else:
            violationsByFile[currentFile].append(line)
    return violationsByFile

def parseViolations(violations):
    """
    Parse violations text for a single file
    Args:
        violations: Violations for a single file as list of lines
    Returns:
        List of parsed violations
    """
    currentViolation = []
    singleViolations = []
    for line in violations:
        if line.startswith("["):
            if len(currentViolation) != 0:
                singleViolations.append(currentViolation)
            currentViolation=[line]
        else:
            currentViolation.append(line)
    if len(currentViolation) != 0: 
        singleViolations.append(currentViolation)

    parsedViolations = []
    for violation in singleViolations:
        parsedViolations.append(parseSingleViolation(violation))
    return parsedViolations

class Violation(NamedTuple):
    # Description of the violated Rule (incl. comment)
    description : str
    # The actual error with source location
    error : str
    # True if already commented/categorized with RULECHECKER comments
    categorized : bool

def parseSingleViolation(violation):
    """
    Parse the text of a single violation
    Args:
        violation: Text of a single violation as list of lines
    Returns:
        Violation instance
    """
    description=parseDescription(violation)
    violationText = violation[len(description):]
    isCategorized=False

    description = '\n'.join(description)
    violationText = '\n'.join(violationText)
    if "TRUE" in description \
    or "FALSE" in description:
        isCategorized=True

    return Violation(description, violationText, isCategorized)

def parseDescription(violation):
    """
    Parse description from the text of a single violation
    Args:
        violation: Text of a single violation as list of lines
    Returns:
        Description text as list of lines
    """
    description = []
    for line in violation:
        if line.startswith(">"):
            break
        else:
            description.append(line)
    return description

def makeFilePathsAbsolute(filePaths):
    """
    Make file paths absolute.
    Assumes, that the scripts is executed from the base directory of those files paths.
    Arguments:
        filePaths: Newline separated string of relative file paths
    Returns:
        List of absolute file paths
    """
    absolutePaths=[]
    if filePaths:
        filePaths=filePaths.split("\n")
        for i in range(0, len(filePaths)):
            if not filePaths[i].startswith("/"):
                absolutePaths.append(os.getcwd() + "/" + filePaths[i])
    return absolutePaths


def main() -> int:
    parser = argparse.ArgumentParser(description='Process SCA report txt file.')
    parser.add_argument('--reportPath',  type=argparse.FileType('r', encoding='UTF-8'), required=True,
                    help='Path to the SCA report txt file')
    parser.add_argument('--compPrefix',  type=str, required=False,
                    help='Print only violations with this prefix. Used for limiting results to files in a specific folder.')
    parser.add_argument('--files', type=str, required=False,
                    help='Print only violations for specific files. List of newline separated file paths')
    args = parser.parse_args()
    limitResultToFiles=makeFilePathsAbsolute(args.files)
    lines = getViolationContent(args.reportPath)
    violationsPerFile = splitViolationsByFile(lines)

    for file in violationsPerFile.keys():
        # If results should be limited to specific files, we ignore violations for remaining files
        if (len(limitResultToFiles) != 0 and file not in limitResultToFiles) or \
            (args.compPrefix and not file.startswith(args.compPrefix)):
            continue

        print("\nUncategorized violations for ", file)

        # Skip any generated files that are in _build folder
        if "/_build/" in file:
            print(colors.WARNING + " -> Ignoring generated file" + colors.ENDC)
            continue

        violations = parseViolations(violationsPerFile[file])
        uncategorizedViolations = [v for v in violations if not v.categorized]
        if len(uncategorizedViolations) == 0:
            print(colors.OKGREEN + " -> None" + colors.ENDC)
        else:
            for violation in uncategorizedViolations:
                print(colors.HEADER + violation.description + colors.ENDC)
                print(colors.FAIL + violation.error + colors.ENDC)

    return 0

if __name__ == '__main__':
    sys.exit(main())