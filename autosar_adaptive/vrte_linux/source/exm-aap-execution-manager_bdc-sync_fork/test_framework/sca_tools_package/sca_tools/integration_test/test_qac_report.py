import os
from unittest import TestCase
from common.logger import LOGGER

import qac.qac as qac

from . import test_common
from .test_common import QAC_BIN_PATH

_CURRENT_PATH = os.getcwd()


class TestQACHelper(TestCase):
    def setUp(self):
        os.environ["QAC_PATH"] = QAC_BIN_PATH
        _CURRENT_PATH = os.getcwd()
        self.create_conf = test_common.get_config(_CURRENT_PATH,
                                                  "test_buildlog.json",
                                                  QAC_BIN_PATH, "create")
        self.analyze_conf = test_common.get_config(_CURRENT_PATH,
                                                   "test_buildlog.json",
                                                   QAC_BIN_PATH, "analyze")
        self.report_conf = test_common.get_config(_CURRENT_PATH,
                                                  "test_buildlog.json",
                                                  QAC_BIN_PATH, "report")
        print("self.create_conf.qac_project_path= ",
              self.create_conf.qac_project_path)
        self.project_name = os.path.basename(
            os.path.normpath(self.create_conf.qac_project_path))
        self.expected_report_path = os.path.join(_CURRENT_PATH,
                                                 "integration_test",
                                                 "testdata", "expected")

        if not os.path.exists(self.create_conf.qac_project_path):
            LOGGER.info("------- create new project")
            os.chdir(_CURRENT_PATH)
            actual_return_value = qac.create_new_project(self.create_conf)
            expected_return_value = 0
            msg = " Create actual_return_value: {}".format(
                str(actual_return_value))
            self.assertEqual(expected_return_value, actual_return_value, msg)

            LOGGER.info("------- synchronize project")
            os.chdir(_CURRENT_PATH)
            actual_return_value = qac.sync_project(self.create_conf)
            expected_return_value = 0
            msg = " Synchronize actual_return_value:  {}".format(
                str(actual_return_value))
            self.assertEqual(expected_return_value, actual_return_value, msg)

            LOGGER.info("------- analyze new project")
            os.chdir(_CURRENT_PATH)
            actual_return_value = qac.analyze_project(self.analyze_conf)
            expected_return_value = [0, 9]
            msg = " Analyze actual_return_value:  {}".format(
                str(actual_return_value))
            self.assertTrue(actual_return_value in expected_return_value, msg)

    def test_project_report(self):
        LOGGER.info("=========== TEST REPORTS ==============")

        LOGGER.info("------- create code review report")
        os.chdir(_CURRENT_PATH)
        actual_report_path = qac.report(self.report_conf, "CRR")
        report_file_name = "{}{}".format(self.project_name, "_CRR_")
        LOGGER.info('self.expected_report_path: %s', self.expected_report_path)
        LOGGER.info('self.project_name: %s', report_file_name)
        self.assertTrue(
            test_common.compare_files_by_pattern(actual_report_path,
                                                 self.expected_report_path,
                                                 report_file_name))

        LOGGER.info("------- create HIS Metrics Report")
        os.chdir(_CURRENT_PATH)
        actual_report_path = qac.report(self.report_conf, "HMR")
        self.assertTrue(
            test_common.compare_files_by_pattern(actual_report_path,
                                                 self.expected_report_path,
                                                 self.project_name + "_HMR_"))

        LOGGER.info("------- create Metrics Data Report")
        os.chdir(_CURRENT_PATH)
        actual_report_path = qac.report(self.report_conf, "MDR")
        self.assertTrue(
            test_common.compare_files_by_pattern(actual_report_path,
                                                 self.expected_report_path,
                                                 self.project_name + "_MDR_"))

        LOGGER.info("------- create Rule Compliance Report")
        os.chdir(_CURRENT_PATH)
        actual_report_path = qac.report(self.report_conf, "RCR")
        self.assertTrue(
            test_common.compare_files_by_pattern(actual_report_path,
                                                 self.expected_report_path,
                                                 self.project_name + "_RCR_"))

        LOGGER.info("------- create Supression Report")
        os.chdir(_CURRENT_PATH)
        actual_report_path = qac.report(self.report_conf, "SUR")
        self.assertTrue(
            test_common.compare_files_by_pattern(actual_report_path,
                                                 self.expected_report_path,
                                                 self.project_name + "_SUR_"))
