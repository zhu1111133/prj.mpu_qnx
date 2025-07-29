# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	test_qac_buildlog.py
# Author(s): 	Claudia Chehade (CC-AD/ESW4)
# ----------------------------------------------------------------------------

import os
from unittest import TestCase

import qac.qac as qac
from common.logger import LOGGER

from . import test_common
from .test_common import QAC_BIN_PATH

_CURRENT_PATH = os.getcwd()


class TestQACHelper(TestCase):
    def setUp(self):
        os.environ["QAC_PATH"] = QAC_BIN_PATH
        self.create_conf = test_common.get_config(_CURRENT_PATH,
                                                  "test_buildlog.json",
                                                  QAC_BIN_PATH, "create")
        self.analyze_conf = test_common.get_config(_CURRENT_PATH,
                                                   "test_buildlog.json",
                                                   QAC_BIN_PATH, "analyze")

    def test_project_monitor(self):
        os.chdir(_CURRENT_PATH)
        LOGGER.info("# --------------- check newly created test project %s",
                    os.getcwd())
        actual_return_value = qac.create_new_project(self.create_conf)
        expected_return_value = 0
        msg = " Create actual_return_value: {}".format(
            str(actual_return_value))
        self.assertEqual(expected_return_value, actual_return_value, msg)

        os.chdir(_CURRENT_PATH)
        LOGGER.info("# --------------- synchronize project %s", os.getcwd())
        actual_return_value = qac.sync_project(self.create_conf)
        expected_return_value = 0
        msg = " Synchronize actual_return_value: {}".format(
            str(actual_return_value))
        self.assertEqual(expected_return_value, actual_return_value, msg)

        os.chdir(_CURRENT_PATH)
        LOGGER.info(
            "# --------------- analyze project with running build MONITOR %s",
            os.getcwd())
        actual_return_value = qac.analyze_project(self.analyze_conf)
        expected_return_values = [0, 9]
        msg = " Analyze actual_return_value: {}".format(
            str(actual_return_value))
        self.assertTrue(actual_return_value in expected_return_values, msg)
