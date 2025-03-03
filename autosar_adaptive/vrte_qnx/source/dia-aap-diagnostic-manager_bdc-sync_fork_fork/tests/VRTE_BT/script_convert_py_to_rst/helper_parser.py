import ast
import pathlib
import re

DEFAULT_EXPECTED_RESULT = "positive"
MISSING_TEST_DESIGN_ERROR = "Error: Missing Test Design for:"
CANOE_CLASS = "dia_DoIPTests"
PLACEHOLDER_MISSING_TEST_DESIGN = 'tests/VRTE_BT/script_convert_py_to_rst/placeholderText.txt'
LAST_MODIFIED_PATH = "tests/VRTE_BT/script_convert_py_to_rst/lastModified.csv"
REQ_MATCHES = ["SWS", "DoIP"]

class Analyzer(ast.NodeVisitor):
    def __init__(self, file: pathlib.Path) -> None:
        self.file = file
        self.temp_teststeps = []
        self.temp_exp_result = []

        # dictionary with all relevant test case data
        self.testcase_data = {
            "functions": [],
            "testSteps": [],
            "status": [],
            "req_ids": [],
            "exp_result": [],
            "testDesign": [],
            "tags": [],
            "hasDecorator": [],
            "noDecorator": [],
            "hasDecorator_and_TestDesign": []
        }

        if self.file.suffix == ".py":
            with open(self.file, "r") as file_content:
                tree = ast.parse(file_content.read())

            self.visit(tree)

        if self.file.suffix == ".can":
            self.extract_CanoeData()

        return

    # extracts the class definition and recursively visits all child nodes
    def visit_ClassDef(self, node: ast.AST):
        self.classes = node.name
        self.generic_visit(node)
        return

    # extract all relevant information from the function definition and iterate over child nodes for test step and expected result information
    def visit_FunctionDef(self, node: ast.FunctionDef):
        if not node.name.startswith("test_"):
            return

        self.testcase_data["functions"].append((node.name, self.classes))

        # extract test design string and generate placeholder message if the format of the test design is not correct
        testDesign = ast.get_docstring(node, clean=True)
        correctFormat = False
        if not testDesign == None and re.search(r'\s*Test Design\s*\n\s*\-+', testDesign) and re.search(r'Goal\s*\n\s*~+', testDesign) and re.search(r'.*Procedure\s*\n\s*\~+.*', testDesign) and re.search(r'.*Verification\s*\n\s*\~+.*', testDesign):
            self.testcase_data["testDesign"].append(testDesign)
            correctFormat = True
        elif testDesign:
            self.testcase_data["testDesign"].append(self.generatePlaceholderMessage(self.classes, node.name) + "\n\n" + testDesign)
        else:
            self.testcase_data["testDesign"].append(self.generatePlaceholderMessage(self.classes, node.name))

        # extract the requirement ids from the decorator and check if a Test Design description is required
        needsTestDesign = True
        status = "accepted"
        for d in node.decorator_list:
            if hasattr(d, 'func') and hasattr(d.func, 'id'):
                if d.func.id == "tests" and len(d.args) > 0:
                    requirement_ids = [id.s for id in d.args]
                    self.testcase_data["req_ids"].append(" " + ', '.join(requirement_ids))
                    # if any SWS tests were detected, add "test_req_based" to @tags list
                    if(any(substring in item for substring in REQ_MATCHES for item in self.testcase_data["req_ids"])):
                        self.testcase_data["tags"].append("test_req_based")
                elif d.func.id == "MissingTestDesign":
                    needsTestDesign = False
                elif d.func.id == "draft":
                    status = "draft"
            elif hasattr(d, 'id'):
                if d.id == "MissingTestDesign":
                    needsTestDesign = False
        self.testcase_data["status"].append(status)

        # check if requirements were extracted, if not append an empty string
        if len(self.testcase_data["functions"]) > len(self.testcase_data["req_ids"]):
            self.testcase_data["req_ids"].append('')

        # check if the @MissingTestDesign decorator is correctly placed
        if not correctFormat and needsTestDesign:
            self.testcase_data["noDecorator"].append(node.name)
        elif not correctFormat and not needsTestDesign:
            self.testcase_data["hasDecorator"].append(node.name)
        elif correctFormat and not needsTestDesign:
            self.testcase_data["hasDecorator_and_TestDesign"].append(node.name)

        # recursively visit all child nodes to extract the test steps and expected results
        self.generic_visit(node)
        self.testcase_data["testSteps"].append(self.temp_teststeps)
        self.testcase_data["exp_result"].append(self.temp_exp_result)
        self.temp_teststeps = []
        self.temp_exp_result = []
        return


    # extracts all test steps and expected results (Assign nodes)
    def visit_Assign(self, node: ast.Assign):
        if hasattr(node.targets[0], 'id'):
            if node.targets[0].id == "test_step":
                self.temp_teststeps.append(node.value.s)
                self.temp_exp_result.append(DEFAULT_EXPECTED_RESULT)

            if node.targets[0].id == "expected_result":
                self.temp_exp_result[len(self.temp_teststeps) - 1] = node.value.s

        return

    # reads the placeholder message from the placeholderText.txt file
    def generatePlaceholderMessage(self, class_name: str, function_name: str):
        with open(pathlib.Path(PLACEHOLDER_MISSING_TEST_DESIGN), "r") as f:
            text = f.read()

        placeholder = text.format(class_name, function_name)

        return placeholder

    def extract_CanoeData(self):
        temp_teststeps = []
        temp_expectedresult = []
        with open(self.file) as f:
            f = f.readlines()
            for i in range(len(f) - 1, -1, -1):
                # append all attributes of the current testcase to the corresponding array
                if re.match(r"\s*testStep\(.+\)", f[i]):
                    temp_teststeps.append(re.findall(r"\s*testStep\(\".*\"\s*\,\s*\"(.*)\"\s*\)\;", f[i])[0])
                    if re.match(r"\s*\/[\*|\/]\s*step\s*[0-9]+\s*[a-z]*\s*\:\s*.*", f[i - 1], re.IGNORECASE):
                        temp_expectedresult.append(re.findall(r"\s*\/[\*|\/]\s*step\s*[0-9]+\s*[a-z]*\s*\:\s*([^\*/]*)\s*[\*/]*", f[i - 1], re.IGNORECASE)[0])
                    else:
                        temp_expectedresult.append(DEFAULT_EXPECTED_RESULT)

                # if a testcase definition is reached all important information (test steps, expected result etc.) about this testcase are added to the corresponding arrays
                elif re.match(r"\s*testcase\s.+\(.*\)", f[i]):
                    func_name = re.findall(r"\s*testcase\s(.+)\(.*\)", f[i])[0]
                    temp_teststeps.reverse()
                    temp_expectedresult.reverse()
                    self.testcase_data["functions"].append((func_name, CANOE_CLASS))
                    self.testcase_data["testSteps"].append(temp_teststeps)
                    self.testcase_data["exp_result"].append(temp_expectedresult)
                    temp_teststeps = []
                    temp_expectedresult = []

                    # get the requirement ids and Test Design from the text above the testcase definition
                    status = "accepted"
                    for j in range(1, 15):
                        if re.match(r"\/\*\s*\@tests\(.*\)\*\/", f[i - j]):
                            self.testcase_data["req_ids"].append(self.extractRequirementID(f[i - j]))
                            # if any SWS tests were detected, add "test_req_based" to @tags list
                            if(any(substring in item for substring in REQ_MATCHES for item in self.testcase_data["req_ids"])):
                                self.testcase_data["tags"].append("test_req_based")
                        elif re.match(r"\/\*\s*\@draft\(.*\)\*\/", f[i - j]):
                            status = "draft"
                        elif re.match(r"(.*[\d\s\S]*To\s*Verify[\d\s\S]*)|(.*[\d\s\S]*This test case verifies[\d\s\S]*)|(.*[\d\s\S]*Functional_Test[\d\s\S]*)|(.*[\d\s\S]*To test[\d\s\S]*)|(.*[\d\s\S]*This test case[\d\s\S]*)", f[i - j], re.IGNORECASE):
                            buffer_str = f[i - j].lstrip()
                            buffer_str = buffer_str[2:].lstrip()
                            n = 1
                            while not re.match(r"\/\*\s*\@tests\(.*\)\*\/", f[i - j + n]) and not re.match(r"\/\*+\/", f[i - j + n]):
                                buffer_str += f[i - j + n]
                                n += 1

                            self.testcase_data["testDesign"].append(buffer_str)

                    self.testcase_data["status"].append(status)

                    if len(self.testcase_data["functions"]) > len(self.testcase_data["req_ids"]):
                        self.testcase_data["req_ids"].append("")
                    if len(self.testcase_data["functions"]) > len(self.testcase_data["testDesign"]):
                        self.testcase_data["testDesign"].append("")

            self.testcase_data["functions"].reverse()
            self.testcase_data["exp_result"].reverse()
            self.testcase_data["testSteps"].reverse()
            self.testcase_data["req_ids"].reverse()
            self.testcase_data["status"].reverse()
            self.testcase_data["testDesign"].reverse()
            self.testcase_data["tags"].reverse()

        return

    def extractRequirementID(self, line: int) -> list:
        reqIDList = []
        rIDs = re.findall(r"\s*@tests\((.*)\)\s*", line)[0].split(',')
        if len(rIDs) > 0 and not rIDs[0] == "":
            for id in rIDs:
                if id:
                    reqIDList.append(id.replace("'", "").replace(" ", "").replace("\"", ""))

            return " " + ', '.join(reqIDList)

        return ""


    def getTestCaseData(self):
        return self.testcase_data