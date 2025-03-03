import sys

from collector import CollectHelper
from cmd_executor import CmdExecutor

class RunTestHelper:
    def __init__(self, executable_path, ip, username, password):
        self.executor = CmdExecutor(executable_path, ip, username, password)

    def RunTestCases(self, testcase_suite, name_prefix):
        collector = CollectHelper()
        for testcase in testcase_suite:
            module_name, class_name, cls = testcase
            test_objects = collector.CollectTestsFrom(cls, name_prefix)
            if not test_objects:
                continue
            # print(test_objects)

            result, method_name = self._run_tests(cls, test_objects)
            if result == False:
                print(f'::{module_name}.py: {class_name}.{method_name}() failed')
                return False
        return True

    def _run_tests(self, cls, method_names):
        object = cls()
        for method_name in method_names:
            method = getattr(object, method_name, None)
            if not callable(method):
                continue
            result = method(self.executor)
            if result == None:
                print(f'::{method_name}() has no bool return value, pls check')
                return False, method_name

            if result == False or result == None:
                return False, method_name
        return True, None
