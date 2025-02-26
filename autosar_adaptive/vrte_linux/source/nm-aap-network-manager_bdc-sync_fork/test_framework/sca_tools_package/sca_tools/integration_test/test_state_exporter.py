# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename:     test_state_exporter.py
# Author(s):     Claudia Chehade (CC-AD/ESW4)
# ----------------------------------------------------------------------------

from unittest import TestCase
import os

from common.logger import LOGGER
import qac.qac as qac
from qac.project_state import ProjectState
import qac.exporters.state_exporter as state_exporter

from . import test_common
from .test_common import QAC_BIN_PATH

_CURRENT_PATH = os.getcwd()


class TestState_exporter(TestCase):
    @classmethod
    def setUpClass(cls):
        os.environ["QAC_PATH"] = QAC_BIN_PATH

        cls.expected_testdata = os.path.join(_CURRENT_PATH, "integration_test",
                                             "testdata", "expected")

        cls.state_conf = test_common.get_config(_CURRENT_PATH,
                                                "test_buildlog.json",
                                                QAC_BIN_PATH, "state")
        cls.state_no_metrics_conf = test_common.get_config(
            _CURRENT_PATH, "test_buildlog.json", QAC_BIN_PATH,
            "state_no_metrics")

        cls.report_conf = test_common.get_config(_CURRENT_PATH,
                                                 "test_buildlog.json",
                                                 QAC_BIN_PATH, "report")

        cls.project_name = os.path.basename(
            os.path.normpath(cls.report_conf.qac_project_path))

        cls.create_conf = test_common.get_config(_CURRENT_PATH,
                                                 "test_buildlog.json",
                                                 QAC_BIN_PATH, "create")

        cls.analyze_conf = test_common.get_config(_CURRENT_PATH,
                                                  "test_buildlog.json",
                                                  QAC_BIN_PATH, "analyze")
        LOGGER.info("------- create new project")
        cls.actual_return_value = qac.create_new_project(cls.create_conf)
        if cls.actual_return_value != 0:
            LOGGER.error('Creating new project failed')
            return

        LOGGER.info("------- synchronize project")
        os.chdir(_CURRENT_PATH)
        cls.actual_return_value = qac.sync_project(cls.create_conf)
        if cls.actual_return_value != 0:
            LOGGER.error('Syncing new project failed')
            return

        LOGGER.info("------- analyze new project")
        os.chdir(_CURRENT_PATH)
        cls.actual_return_value = qac.analyze_project(cls.analyze_conf)
        if cls.actual_return_value != 0:
            LOGGER.error('Analyzing new project failed')
            return

        LOGGER.info("------- create HIS Metrics Report")
        cls.actual_report_path = qac.report(cls.report_conf, "HMR")

        # test wether reports exist
        LOGGER.info("=========== TEST WITH METRICS ==============")
        cls.state_filepath = qac.state(cls.state_conf)
        LOGGER.info("state_filepath: {}".format(cls.state_filepath))

        LOGGER.info("=========== TEST WITHOUT METRICS ==============")
        cls.state_filepath = qac.state_no_metrics(cls.state_no_metrics_conf)
        LOGGER.info("state_filepath: {}".format(cls.state_filepath))

        LOGGER.info('Get the csv_values from the reports')
        cls.csv_values = ProjectState(cls.state_conf).get_analysis_csv_values()

    def setUp(self, _init=None):
        expected_return_value = 0
        msg = " Create actual_return_value: {}".format(
            str(self.__class__.actual_return_value))
        self.assertEqual(expected_return_value,
                         self.__class__.actual_return_value, msg)

    def test_export_view_summary(self):
        LOGGER.info('test_export_view_summary')
        actual_path_qacli_view_summary = state_exporter.export_view_summary(
            self.__class__.state_conf, self.__class__.csv_values)
        expected_path_qacli_view_summary = os.path.join(
            self.__class__.expected_testdata,
            "expected_qacli-view-summary.xlsx")
        self.assertTrue(
            test_common.compare_xlsx_files(actual_path_qacli_view_summary,
                                           expected_path_qacli_view_summary),
            "qacli view summary is not as expected")

    def test_convert_qacli_view_to_summary(self):
        LOGGER.info('-------test_convert_qacli_view_to_summary')
        os.chdir(_CURRENT_PATH)
        expected_check_qaview_html_filepath = os.path.join(
            self.__class__.expected_testdata,
            "expected_qacli-view-summary.html")
        actual_check_qaview_path = state_exporter.export_view_html_summary(
            self.__class__.state_conf, self.csv_values)
        self.assertTrue(
            test_common.compare_files(actual_check_qaview_path,
                                      expected_check_qaview_html_filepath),
            "html summary is not as expected")

    def test_export_analysis_report(self):
        LOGGER.info('-------test_export_analysis_report')
        os.chdir(_CURRENT_PATH)
        git_commit = 'dbbf596b36595e24896f5ec24f339d20db22ce04'
        actual_xls_file_path = state_exporter.export_analysis_report(
            self.__class__.state_conf, git_commit, self.csv_values)
        LOGGER.info('actual_xls_file_path {}: '.format(actual_xls_file_path))

        expected_xls_file_path = os.path.join(self.__class__.expected_testdata,
                                              'expected_qacli-view.xlsx')
        self.assertTrue(
            test_common.compare_xlsx_files(actual_xls_file_path,
                                           expected_xls_file_path))

    def test_export_html_analysis_report(self):
        LOGGER.info('-------test_export_html_analysis_report')
        os.chdir(_CURRENT_PATH)
        # TODO (lac2pl) is this changing every time?
        git_commit = 'dbbf596b36595e24896f5ec24f339d20db22ce04'
        actual_html_file_path = state_exporter.export_html_analysis_report(
            self.__class__.state_conf, git_commit, self.csv_values)
        expected_html_file_path = os.path.join(
            self.__class__.expected_testdata, 'open-8-and-9-qacli-view.html')
        self.assertTrue(
            test_common.compare_files(actual_html_file_path,
                                      expected_html_file_path))
