#!/usr/bin/env python3
# =============================================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =============================================================================================

import glob
import os
import pytest
import random
import subprocess
import globals as cfg
import testkit
from pytatoo import SshClient
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pathlib import Path
DEBUG = True

def get_tests():
    tests = testkit.find_in(cfg.ut_bin_dir)
    random.shuffle(tests) 
    return tests

@pytest.mark.parametrize("test", get_tests())
def test_ut(test):
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = test

    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml", ""]
    exit_status, stdout, stderr = testkit.run_tests_app(name, test_path, args, env, connection_details)

    assert exit_status == 0
