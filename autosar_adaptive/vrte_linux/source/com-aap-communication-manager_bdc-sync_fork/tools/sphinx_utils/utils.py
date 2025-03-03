

# TODO: If things get too complicated, it's probably better to use existing tools.
# Check out docutils.parsers.rst and probably also how sphinx uses it
# It doesn't seem to provide a way to write an RST file again, maybe check this: https://github.com/sphinx-contrib/restbuilder
#

from enum import Enum, Flag, auto
import os
import re


class ParserState(Enum):
    DEFAULT = 0
    SWS_REQ = 1


# Used for additional checks for the correct chapter depth
DepthTokens = {"=":1, "-":2, "^":3, "\"":4}
DepthRegex = r"^=+$|^-+$|^\^+$|^\"+$"


# Insert tags for a complete file and store the result in a modified file
# Not needed for now
def tagInserter(filePath, newFilePath, tag):
    state = ParserState.DEFAULT
    tagsFound = False
    with open(filePath, "r") as inputFile:
        outputString = ""
        for lineNr,line in enumerate(inputFile):
            if (state == ParserState.DEFAULT):
                outputString += line
                if (line.startswith(".. sw_req::")):
                    state = ParserState.SWS_REQ
            elif (state == ParserState.SWS_REQ):
                if (line.startswith("   :tags: ")):
                    outputString += line[:-1] + ", " + tag + "\n"
                    tagsFound = True
                else:
                    if not (line.startswith("   :")):
                        state = ParserState.DEFAULT
                        if (tagsFound is False):
                            outputString += "   :tags: " + tag + "\n"
                        tagsFound = False
                    outputString += line
    with open(newFilePath, "w") as outputFile:
        outputFile.write(outputString)


# ParserStates to mark of we are in a SWS_REQ and if the tags attribute is present
class ParserStates(Flag):
    SWS_REQ = auto()
    TAGS_ATTR_FOUND = auto()


# Info on a chapter with tag and status modifications
class Chapter:
    def __init__(self, name, tag, status):
        self.name = name
        self.tag = tag
        self.status = status

# Info on a Chapter file
class ChapterFile:
    def __init__(self, nr, name, path=None):
        # Chapter as a list of scalarss
        self.nr = nr
        # Name of the chapter
        self.name = name
        # Path on the file system
        if (path is None):
            tmp = self.name.lower().replace(" ", "_")
            nrStrings = list()
            for nr in self.nr:
                nrStrings.append(str(nr))
            self.path = "_".join(nrStrings) + "_" + tmp +".rst"
        else:
            self.path = path
        # Chapters which are hierarchically under this one
        self.subChapters = list()


# Process tag and status modifications in a rst file
def processRstFile(filePath, newFilePath, chapters):
    states = ParserStates(False)
    tagsAttrFound = False
    chapter = ""
    lastLine = ""
    tag = None
    status = None
    i = 0
    with open(filePath, "r") as inputFile:
        outputString = ""
        for lineNr,line in enumerate(inputFile):
            if not (states & ParserStates.SWS_REQ):
                outputString += line
                if (line.startswith(".. sw_req::")):
                    states |= ParserStates.SWS_REQ
                else:
                    match = re.match(DepthRegex, line)
                    if (match) and (len(match.group(0)) >= len(lastLine[:-1])):
                        chapterName = lastLine[:-1]
                        if (i < len(chapters)):
                            if (chapterName != chapters[i].name):
                                raise ValueError("line " + str(lineNr) + ": wrong chapter (expected " + chapters[i].name + ", got " + chapterName + ")")
                            tag = chapters[i].tag
                            status = chapters[i].status
                            i += 1
            elif (states & ParserStates.SWS_REQ):
                if (line.startswith("   :")):
                    if (line.startswith("   :tags: ")):
                        states &= ParserStates.TAGS_ATTR_FOUND
                        if (tag is not None):
                            outputString += line[:-1] + ", " + tag + "\n"
                        else:
                            outputString += line
                    elif (line.startswith("   :status: ")):
                        if (status is not None):
                            outputString += "   :status: " + status + "\n"
                        else:
                            outputString += line
                    else:
                        outputString += line
                else:
                    if (tag is not None) and not (states & ParserStates.TAGS_ATTR_FOUND):
                        outputString += "   :tags: " + tag + "\n"
                    states &= ~ParserStates.SWS_REQ
                    states &= ~ParserStates.TAGS_ATTR_FOUND
                    outputString += line
            lastLine = line
    with open(newFilePath, "w") as outputFile:
        outputFile.write(outputString)




# Split an rst file based on first level chapters
# Optionally append a toctree in the main file
def splitRstFile(filePath, outputDir, maxDepth=1, createTocs=True):
    if (maxDepth > 2):
        raise ValueError("maxDepth only up to 2 implemented!")
    chapterFiles = list()
    # The first file shall correspond to the input file name
    chapterFiles.append(ChapterFile(len(chapterFiles), "N/A", os.path.split(filePath)[1]))
    chapterLines = list()
    currentDepth = 1
    activeChapter = chapterFiles[0]
    with open(filePath, "r") as inputFile:
        for lineNr,line in enumerate(inputFile):
            chapterLines.append(line)
            # Check if we have a new chapter and adjust accordingly
            match = re.match(DepthRegex, line)
            if (match) and (len(match.group(0)) >= len(chapterLines[-2][:-1])):
                depth = DepthTokens[match.group(0)[0]]
                # Check whether we need to create a new chapter file
                if (depth <= maxDepth):
                    outputPath = os.path.join(outputDir, activeChapter.path)
                    with open (outputPath, "w") as outputFile:
                        outputFile.write("".join(chapterLines[:-2]))
                    chapterLines = chapterLines[-2:]
                    newName = chapterLines[0][:-1]
                    if (depth == 1):
                        chapters = chapterFiles
                        chapters.append(ChapterFile((len(chapters),), newName))
                    # depth == 2
                    else:
                        parentNr = chapterFiles[-1].nr[0]
                        chapters = chapterFiles[-1].subChapters
                        chapters.append(ChapterFile((parentNr, len(chapters)+1), newName))
                    activeChapter = chapters[-1]
    outputPath = os.path.join(outputDir, chapterFiles[-1].path)
    with open (outputPath, "w") as outputFile:
        outputFile.write("".join(chapterLines))
    if (createTocs is True):
        tocStringBase = """
**Further Chapters**

.. toctree::

"""
        # First file with references to level 1 depth
        tocString = tocStringBase
        for chapterFile in chapterFiles[1:]:
            tocString += "   " + chapterFile.path + "\n"
        with open (os.path.join(outputDir, chapterFiles[0].path), "a") as outputFile:
            outputFile.write(tocString)

        # For all level 2 depth files we need to do the same
        for chapterFile in chapterFiles[1:]:
            tocString = tocStringBase
            if (len(chapterFile.subChapters) > 0):
                for subChapterFile in chapterFile.subChapters:
                    tocString += "   " + subChapterFile.path + "\n"
                with open (os.path.join(outputDir, chapterFile.path), "a") as outputFile:
                    outputFile.write(tocString)