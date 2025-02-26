# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	test_config_json.py
# Author(s): 	Claudia Chehade (CC-AD/ESW4)
# ----------------------------------------------------------------------------

from unittest import TestCase
import subprocess
import os

import qac.qac as qac

from . import test_common
from .test_common import QAC_BIN_PATH

_CURRENT_PATH = os.getcwd()


class TestConfigJson(TestCase):
    def setUp(self):
        os.environ["QAC_PATH"] = QAC_BIN_PATH
        self.create_conf = test_common.get_config(_CURRENT_PATH,
                                                  "test_json.json",
                                                  QAC_BIN_PATH, "create")
        self.analyze_conf = test_common.get_config(_CURRENT_PATH,
                                                   "test_json.json",
                                                   QAC_BIN_PATH, "analyze")

    def test_project_json(self):
        # building the json file
        print('dirpath: ', _CURRENT_PATH)
        print('current dir: ', os.getcwd())
        subprocess.call(
            os.path.join(_CURRENT_PATH, 'integration_test', 'testdata', 'src',
                         'compile_commands_entrypoint.bat'))

        # check newly created test project
        os.chdir(_CURRENT_PATH)
        actual_return_value = qac.create_new_project(self.create_conf)
        expected_return_value = 0
        msg = " Create actual_return_value: {}".format(
            str(actual_return_value))
        self.assertEqual(expected_return_value, actual_return_value, msg)

        # synchronize project
        os.chdir(_CURRENT_PATH)
        actual_return_value = qac.sync_project(self.create_conf)
        expected_return_value = 0
        msg = " Synchronize actual_return_value: {}".format(
            str(actual_return_value))
        self.assertEqual(expected_return_value, actual_return_value, msg)

        # analyze project using the JSON file for synchonizing
        os.chdir(_CURRENT_PATH)
        actual_return_value = qac.analyze_project(self.analyze_conf)
        expected_return_values = [0, 9]
        msg = " Analyze actual_return_value: {}".format(
            str(actual_return_value))
        self.assertTrue(actual_return_value in expected_return_values, msg)
