from collector import CollectHelper
from test_helper import RunTestHelper
import sys
import os
import time

# ip = "10.161.149.134"
ip = "10.161.147.179"
username = "root"
password = "e51ff056dd52e675e0"

script_path = os.path.abspath(__file__)
script_dir = os.path.dirname(script_path)

testcases_dir = "testcases/"
# testcases_dir = "tmp/"
testcase_name_prefix = "TestCase"
testmethod_name_prefix = "test_"
cmdline_executable_path = "/cache/update/alan/lcm_tester_cmdline"

collector = CollectHelper()
full_testcases_dir = script_dir + "/" + testcases_dir
# print(full_testcases_dir)
testcase_suite = collector.CollectTestcases(full_testcases_dir, testcase_name_prefix)

run_tests_helper = RunTestHelper(cmdline_executable_path, ip, username, password)
result = False
try:
    result = run_tests_helper.RunTestCases(testcase_suite, testmethod_name_prefix)
except KeyboardInterrupt:
    sys.exit(-1)
    
sys.exit(0 if result else -1)
