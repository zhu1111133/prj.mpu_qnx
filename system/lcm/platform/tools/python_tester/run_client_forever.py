from collector import CollectHelper
from test_helper import RunTestHelper
import sys
import os
import time
from datetime import datetime

ip = "10.161.149.134"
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
result = True
i = 0
while True:
    i = i + 1
    start = datetime.now()
    start_repr = start.strftime("%H:%M:%S")
    print(f'======= run {i} times begin: {start_repr}')
    try:
        result = run_tests_helper.RunTestCases(testcase_suite, testmethod_name_prefix)
        if result == False:
            break
    except KeyboardInterrupt:
        sys.exit(-1)

    end = datetime.now()
    end_repr = end.strftime("%H:%M:%S")

    cost_seconds = (end - start).total_seconds()
    print(f'======= run {i} times end: {end_repr}, cost: {cost_seconds:0.1f} seconds')


