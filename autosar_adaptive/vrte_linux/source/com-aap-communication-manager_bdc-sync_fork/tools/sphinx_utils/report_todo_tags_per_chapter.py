import os

from utils import *

class ChapterTodo:
    def __init__(self, name):
        self.name = name
        self.todo_404 = 0
        self.todo_chili = 0
        self.todo_const = 0


# Go through an rst file and report todo tags per chapter
def reportTodoTags(filePath, outputDir):
    states = ParserStates(False)
    lastLine = ""
    tag = None
    status = None
    chapterName = "<prefix>"
    chapterTodos = [ChapterTodo("<prefix>")]
    with open(filePath, "r") as inputFile:
        for lineNr,line in enumerate(inputFile):
            # Check for new chapter
            match = re.match(DepthRegex, line)
            if (match) and (len(match.group(0)) >= len(lastLine[:-1])):
                chapterName = lastLine[:-1]
                chapterTodos.append(ChapterTodo(chapterName))
            # Check for todo tags
            if (line.startswith("   :tags: ")):
                chapterTodo = chapterTodos[-1]
                if ("todo_404" in line):
                    chapterTodo.todo_404 += 1
                elif ("todo_chili" in line):
                    chapterTodo.todo_chili += 1
                elif ("todo_const" in line):
                    chapterTodo.todo_const += 1
                elif ("todo_" in line):
                    raise ValueError("Line " + str(lineNr) + ": Unknown todo tag")
            lastLine = line

    outputPath = os.path.join(outputDir, "report.txt")
    outputString = "Chapter\ttodo_404\ttodo_chili\ttodo_const\n"
    for chapterTodo in chapterTodos:
        outputString += "\t".join((chapterTodo.name, str(chapterTodo.todo_404), str(chapterTodo.todo_chili), str(chapterTodo.todo_const))) + "\n"
    with open(outputPath, "w") as outputFile:
        outputFile.write(outputString)


# script start
if __name__ == "__main__":
    scriptDir = os.path.dirname(os.path.realpath(__file__))
    outputDir = os.path.join(scriptDir, "tmp")
    os.makedirs(outputDir, exist_ok=True)
    
    # Split the rst files
    reportTodoTags(
        "tools/sphinx_utils/AUTOSAR_SWS_CommunicationManagement_before_split.rstx",
        "tools/sphinx_utils/tmp"
        )