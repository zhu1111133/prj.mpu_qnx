from bs4 import BeautifulSoup
import re
import textwrap

DEFAULT_EXPECTED_RESULT = "positive"

class Parser:
    def __init__(self, filename):
        self.file = filename
        self.class_name = None
        self.func_names = []
        self.testID = []
        self.expectedResult = []
        self.steps = []
        self.requirementIDs = []
        self.testDescriptions = []
        self.companyName = 'Robert Bosch GmbH'
        if not self.extractTests():
            raise TypeError("\"%s\": file extention must be a .py or .xml file", filename)

    def extractRequirementID(slef, line):
        reqIDList = []
        rIDs = re.findall(r"\s*@tests\((.*)\)\s*", line)[0].split(',')
        for id in rIDs:
            if id:
                reqIDList.append(id.replace("'", "").replace(" ", "").replace("\"", ""))

        return reqIDList


    def extractTests(self) -> bool:
    ## extracts the tests and their values (steps, expected result) from the given file
    # a test in a .xml file is constructed as followed: testgroup (name of the test), testcase (steps of the test)
    # a test in a .py file is constructed as followed: rqm_id (ID of the test), function definition (name of the test), test_step (steps of the test)
    #@param self class object
        if self.file.endswith('.xml'):
            print("XML parser")
            with open(self.file) as f:
                soup = BeautifulSoup(f, "html.parser")

            self.testgroups = soup.find_all("testgroup")
            self.extractTestInformationXML()
            return True

        elif self.file.endswith('.py'):
            print("Python parser")
            self.testgroups = []
            testgroup = []

            # the python script is parsed backwards, this makes it easier to assign the steps and results to the correct test
            with open(self.file) as f:
                f = f.readlines()
                for i in range(len(f) - 1, 0, -1):
                    copyrightPos = f[i].find("opyright")
                    cPos = f[i].find("(c)")
                    allRightReservedPos = f[i].find("ll rights reserved")
                    if (copyrightPos > 0) and (cPos > 0) and (allRightReservedPos > 0) and (allRightReservedPos > copyrightPos) and (cPos > copyrightPos):
                        currPos = cPos+3
                        while (currPos < allRightReservedPos) and ((f[i][currPos] == ' ') or (f[i][currPos] == '-') or (f[i][currPos].isdigit())):
                            currPos += 1
                        # remove "a" or "A" and then all blanks and "." before "ll rights reserved"
                        allRightReservedPos -= 2
                        while ((f[i][allRightReservedPos] == ' ') or (f[i][allRightReservedPos] == '.')):
                            allRightReservedPos -= 1
                        # require that name is sensible, otherwise do not overwrite the default value "Robert Bosch GmbH"
                        if allRightReservedPos > currPos+3:
                            self.companyName = f[i][currPos:allRightReservedPos+1]
                    if re.match(r"\s*class (.*)\s*\(.*\):", f[i]):
                        self.class_name = (re.findall(r"\s*class (.*)\s*\(.*\):", f[i])[0])
                    if re.match(r"\s*def test_\S*", f[i]):
                        self.func_names.append(re.findall(r"\s*def ([\S^\(\)]*)\([\S\s]*\)", f[i])[0])
                        self.testgroups.append(testgroup)
                        testgroup = []

                        if re.match(r"\s*@rqm_id\(\d+\)\s*", f[i - 1]):
                            self.testID.append(re.findall(r"\s*@rqm_id\((\d+)\)\s*", f[i - 1])[0])
                        elif re.match(r"\s*@rqm_id\(\d+\)\s*", f[i - 2]):
                            self.testID.append(re.findall(r"\s*@rqm_id\((\d+)\)\s*", f[i - 2])[0])
                        else:
                            self.testID.append(0)

                        if re.match(r"\s*@tests\(.*\)\s*", f[i - 1]):
                            self.requirementIDs.append(self.extractRequirementID(f[i - 1]))
                        elif re.match(r"\s*@tests\(.*\)\s*", f[i - 2]):
                            self.requirementIDs.append(self.extractRequirementID(f[i - 2]))
                        else:
                            self.requirementIDs.append("")

                        testDescription = []
                        begin_match = re.match(r"(\s*)'''\s*$", f[i + 1])
                        if begin_match:
                            indent = begin_match[1]
                            for line in range(i+2, len(f)):
                                if re.match(r"\s*'''\s*$", f[line]):
                                    break

                                if f[line] == '\n':
                                    testDescription.append('')
                                    continue

                                line_match = re.match(indent+r"(.*)$", f[line])
                                if line_match:
                                    testDescription.append(line_match[1])
                                else:
                                    raise SyntaxError(f'"{self.file}:{line+1}": Wrong indentation!')

                        self.testDescriptions.append('\n'.join(testDescription))

                    else:
                        testgroup.append(f[i])

            self.func_names.reverse()
            self.testID.reverse()
            self.requirementIDs.reverse()
            self.testDescriptions.reverse()
            self.extractTestInformationPy()
            return True

        elif self.file.endswith('.can'):
            print("Canoe parser")
            self.testgroups = []
            testgroup = []

            with open(self.file) as f:
                f = f.readlines()
                for i in range(len(f) - 1, -1, -1):
                    if re.match(r"\s*testcase\s.+\(.*\)", f[i]):
                        #testcase_name = "DIA_" + re.findall(r"\s*testcase\s(.+)\(.*\)", f[i])[0] + "_UT"
                        self.func_names.append(re.findall(r"\s*testcase\s(.+)\(.*\)", f[i])[0])
                        self.testgroups.append(testgroup)
                        testgroup = []
                    else:
                        testgroup.append(f[i])

            self.func_names.reverse()
            self.extractTestInformationCanoe()
            return True

        else:
            return False

    def extractTestInformationXML(self):
    ## for each testgroup the steps as well as the expected result is extracted
    #@param self class object
        for tg in self.testgroups:
            if(tg != "\n"):
                self.func_names.append(tg["title"])
                testcases = tg.findChildren("testcase")
                teststeps = []
                results = []
                for tc in testcases:
                    teststeps.append(tc["title"])
                    if tc.has_attr("expectedresult"):
                        results.append(tc["expectedresult"])
                    else:
                        results.append(DEFAULT_EXPECTED_RESULT)

                self.steps.append(teststeps)
                self.expectedResult.append(results)
        return

    def extractTestInformationPy(self):
    ## for each testgroup the steps as well as the expected result is extracted
    #@param self class object
        for group in self.testgroups:
            teststeps = []
            results = []
            r = ""

            for line in group:
                if re.match(r"\s*expected_result\s*=\s*\S*", line):
                    r = re.findall(r"\s*expected_result\s*=\s*\'(\S*)\'", line)[0]

                # decomment to insert a new RegEx to extract more information from the python file
                #elif re.match(r"RegEx", line):
                #    newVariable = re.findall(r"RegEx", line)[0])

                # append all attributes of the current testcase to the corresponding array
                elif re.match(r"\s*test_step\s*=\s*[\'|\"]([\S\-\s*]*)[\'|\"]\s*", line):
                    teststeps.append(re.findall(r"\s*test_step\s*=\s*[\'|\"]([\S\-\s*]*)[\'|\"]\s*", line)[0])
                    if not r == "":
                        results.append(r)
                        r = ""
                    else:
                        results.append(DEFAULT_EXPECTED_RESULT)

            teststeps.reverse()
            results.reverse()
            self.steps.append(teststeps)
            self.expectedResult.append(results)

        self.steps.reverse()
        self.expectedResult.reverse()
        return

    def extractTestInformationCanoe(self):
        for group in self.testgroups:
            teststeps = []
            testID_exists = False
            results = []
            line_number = 0

            for line in group:
                #if re.match(r"\s*testReportAddExternalRef\(\"url\"\, \"Test case\s*[0-9]+\s*", line):
                    #self.testID.append(re.findall(r"\s*testReportAddExternalRef\(\"url\"\, \"Test case ([0-9]+)\s*", line)[0])
                    #testID_exists = True
                if re.match(r"\s*testStep\(.+\)", line):
                    teststeps.append(re.findall(r"\s*testStep\(\".*\"\s*\,\s*\"(.*)\"\s*\)\;", line)[0])
                    if re.match(r"\s*\/[\*|\/]\s*step\s*[0-9]+\s*\:\s*.*", group[line_number + 1], re.IGNORECASE):
                        results.append(re.findall(r"\s*\/[\*|\/]\s*step\s*[0-9]+\s*\:\s*(.*) \s*|\*\/", group[line_number + 1], re.IGNORECASE)[0])
                    else:
                        results.append(DEFAULT_EXPECTED_RESULT)

                line_number += 1

            #if not testID_exists:
            #    self.testID.append(0)
            teststeps.reverse()
            results.reverse()
            self.steps.append(teststeps)
            self.expectedResult.append(results)

        self.steps.reverse()
        self.testID.reverse()
        self.expectedResult.reverse()
        return

    def get_Class(self):
        return self.class_name

    def getClassnames(self):
        return self.func_names

    def getSteps(self):
        return self.steps

    def getExpectedResults(self):
        return self.expectedResult

    def getTestIDs(self):
        return self.testID

    def getRequirementIDs(self):
        return self.requirementIDs

    def getTestDescriptions(self):
        return self.testDescriptions

    def getCompanyName(self):
        return self.companyName
