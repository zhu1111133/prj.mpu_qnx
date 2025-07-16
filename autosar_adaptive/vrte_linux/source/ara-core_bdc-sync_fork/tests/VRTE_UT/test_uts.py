import pytest
import random
from funtatoo.utils import *
from funtatoo.globals import *


def get_tests():
    tests = find_in(ut_bin_dir)
    random.shuffle(tests)

    return tests


@pytest.mark.parametrize("test", get_tests())
def test_ut(connect_to_target, test):
    name = test

    client, env, path, report_dir = connect_to_target
    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml", ""]
    exit_status, _, _ = run_test(client, env=env, path=path, name=name, args=args)

    assert exit_status == 0
