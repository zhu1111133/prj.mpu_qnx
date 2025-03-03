# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_qac_export_analysis.py
# ----------------------------------------------------------------------------
""" Tests for qac/export_analysis.py """

from unittest import TestCase
from unittest.mock import Mock, MagicMock, patch, call
from swq.qac import export_analysis


# pylint: disable=R0902
class TestQacExportAnalysis(TestCase):
    """ TestQacExportAnalysis class """
    def setUp(self):
        def exporter_setup(name):
            """Side effect function for Report Exporter Mock"""
            if name == self.generic_report_name:
                return self.generic_report_exporter
            if name == self.report_summary_name:
                return self.summary_report_exporter
            if name == self.metrics_report_name:
                return self.metrics_report_exporter
            return Mock(name='Unhandled Case')

        def report_setup(name):
            if name == self.metrics_report_name:
                return self.metrics_report
            if name == self.summary_report_name:
                return self.summary_report
            if name == self.info_report_name:
                return self.info_report
            if name == self.analysis_report_name:
                return self.analysis_report
            if name == self.report_summary_name:
                return self.report_summary_report
            return Mock(name='Unhandled Report')

        self.config = Mock(from_state_file=None,
                           with_metrics=None,
                           with_native_html_report=None,
                           with_analysis=None,
                           with_summary=None,
                           reports_path='/path/to/reports',
                           export_formats=['xlsx', 'csv'])
        self.generic_report_name = 'qacli-view'
        self.report_summary_name = 'report-summary'
        self.metrics_report_name = 'metrics'
        self.info_report_name = 'info'
        self.summary_report_name = 'summary'
        self.analysis_report_name = 'analysis'

        self.state_content = Mock(name='state_content')

        self.metrics_report_exporter = MagicMock(name=self.metrics_report_name)
        self.generic_report_exporter = MagicMock(name=self.generic_report_name)
        self.summary_report_exporter = MagicMock(name=self.report_summary_name)

        self.metrics_report = MagicMock(name=self.metrics_report_name)
        self.info_report = MagicMock(name=self.info_report_name)
        self.summary_report = MagicMock(name=self.summary_report_name)
        self.analysis_report = MagicMock(name=self.analysis_report_name)
        self.report_summary_report = MagicMock(name=self.report_summary_name)

        self.common_exporter_expected_calls = [
            call.set_export_dir(self.config.reports_path),
            call.set_export_formats(self.config.export_formats),
            call.save()
        ]

        self.patcher_report_exporter = patch.object(
            export_analysis,
            'ReportExporter',
            new=Mock(side_effect=exporter_setup))
        self.patcher_report = patch.object(export_analysis,
                                           'Report',
                                           new=Mock(side_effect=report_setup))

        self.report_exporter = self.patcher_report_exporter.start()
        self.report = self.patcher_report.start()

    def tearDown(self) -> None:
        self.patcher_report_exporter.stop()
        self.patcher_report.stop()
        return super().tearDown()

    def test_qac_export_analysis_general(self):
        """ Test qac_export_analysis without extra reporting arguments.
            Only default and from_state_file behaviors testing"""
        with patch.object(export_analysis, 'create_state_file') \
                as mock_create_state, \
             patch.object(export_analysis, 'read_state') \
                as mock_read_state, \
             patch.object(export_analysis, 'export_native_html_report') \
                as mock_export_native_html_report, \
             patch.object(export_analysis, 'create_metrics_dataframe') \
                as mock_create_metrics_dataframe, \
             patch.object(export_analysis, 'create_summary_dataframe') \
                as mock_create_summary_dataframe, \
             patch.object(export_analysis, 'create_info_dataframe') \
                as mock_create_info_dataframe, \
             patch.object(export_analysis, 'create_analysis_dataframe') \
                as mock_create_analysis_dataframe, \
             patch.object(export_analysis, 'validate_analysis_results') \
                as mock_validate_results, \
             patch.object(export_analysis,
                          'create_summary_per_file_dataframe') \
                as mock_create_summary_per_file_dataframe:

            export_analysis.qac_export_analysis(self.config)
            mock_create_state.assert_called_once_with(self.config)
            mock_read_state.assert_not_called()
            self.report_exporter.assert_called()
            self.generic_report_exporter.assert_has_calls(
                self.common_exporter_expected_calls)
            mock_validate_results.assert_called_once()
            mock_create_state.reset_mock()
            self.generic_report_exporter.reset_mock()
            mock_validate_results.reset_mock()

            self.config.from_state_file = '/path/to/state.json'
            export_analysis.qac_export_analysis(self.config)
            mock_read_state.assert_called_once_with(
                self.config.from_state_file)
            mock_create_state.assert_not_called()
            self.report_exporter.assert_called()

            self.generic_report_exporter.assert_has_calls(
                self.common_exporter_expected_calls)
            self.assertEqual(self.metrics_report_exporter.mock_calls, [])
            self.assertEqual(self.summary_report_exporter.mock_calls, [])

            mock_validate_results.assert_not_called()
            mock_export_native_html_report.assert_not_called()
            mock_create_analysis_dataframe.assert_not_called()
            mock_create_info_dataframe.assert_not_called()
            mock_create_metrics_dataframe.assert_not_called()
            mock_create_summary_dataframe.assert_not_called()
            mock_create_summary_per_file_dataframe.assert_not_called()

    def test_qac_export_analysis_annsrc_html(self):
        """ Test qac_export_analysis without extra reporting arguments.
            Only default and from_state_file behaviors testing"""
        with patch.object(export_analysis, 'create_state_file') \
                as mock_create_state, \
             patch.object(export_analysis, 'read_state') \
                as mock_read_state, \
             patch.object(export_analysis, 'export_native_html_report') \
                as mock_export_native_html_report, \
             patch.object(export_analysis, 'create_metrics_dataframe') \
                as mock_create_metrics_dataframe, \
             patch.object(export_analysis, 'create_summary_dataframe') \
                as mock_create_summary_dataframe, \
             patch.object(export_analysis, 'create_info_dataframe') \
                as mock_create_info_dataframe, \
             patch.object(export_analysis, 'create_analysis_dataframe') \
                as mock_create_analysis_dataframe, \
             patch.object(export_analysis, 'validate_analysis_results'), \
             patch.object(export_analysis,
                          'create_summary_per_file_dataframe') \
                as mock_create_summary_per_file_dataframe:

            self.config.with_native_html_report = True

            export_analysis.qac_export_analysis(self.config)
            mock_create_state.assert_called_once_with(self.config)
            mock_read_state.assert_not_called()
            self.report_exporter.assert_called()
            self.generic_report_exporter.assert_has_calls(
                self.common_exporter_expected_calls)
            self.assertEqual(self.metrics_report_exporter.mock_calls, [])
            self.assertEqual(self.summary_report_exporter.mock_calls, [])

            mock_export_native_html_report.assert_called_once_with(self.config)
            mock_create_analysis_dataframe.assert_not_called()
            mock_create_info_dataframe.assert_not_called()
            mock_create_metrics_dataframe.assert_not_called()
            mock_create_summary_dataframe.assert_not_called()
            mock_create_summary_per_file_dataframe.assert_not_called()

    def test_qac_export_analysis_with_metrics(self):
        """ Test qac_export_analysis with metrics report enabled """
        with patch.object(export_analysis, 'create_state_file') \
                as mock_create_state, \
             patch.object(export_analysis, 'export_native_html_report') \
                as mock_export_native_html_report, \
             patch.object(export_analysis, 'create_metrics_dataframe') \
                as mock_create_metrics_dataframe, \
             patch.object(export_analysis, 'create_summary_dataframe') \
                as mock_create_summary_dataframe, \
             patch.object(export_analysis, 'create_info_dataframe') \
                as mock_create_info_dataframe, \
             patch.object(export_analysis, 'create_analysis_dataframe') \
                as mock_create_analysis_dataframe, \
             patch.object(export_analysis, 'validate_analysis_results'), \
             patch.object(export_analysis,
                          'create_summary_per_file_dataframe') \
                as mock_create_summary_per_file_dataframe:

            mock_create_state.return_value = self.state_content
            self.config.with_metrics = True

            expected_metrics_calls = [call.add_report(self.metrics_report)]
            expected_metrics_calls.extend(self.common_exporter_expected_calls)

            export_analysis.qac_export_analysis(self.config)
            mock_create_state.assert_called_once_with(self.config)
            mock_create_metrics_dataframe.assert_called_once_with(
                self.config, self.state_content)
            self.report_exporter.assert_called()
            self.generic_report_exporter.assert_has_calls(
                self.common_exporter_expected_calls)
            self.metrics_report_exporter.assert_has_calls(
                expected_metrics_calls, any_order=True)
            self.assertEqual(self.summary_report_exporter.mock_calls, [])

            mock_export_native_html_report.assert_not_called()
            mock_create_analysis_dataframe.assert_not_called()
            mock_create_info_dataframe.assert_not_called()
            mock_create_summary_dataframe.assert_not_called()
            mock_create_summary_per_file_dataframe.assert_not_called()

    def test_qac_export_analysis_with_analysis(self):
        """ Test qac_export_analysis with analysis report enabled """
        with patch.object(export_analysis, 'create_state_file') \
                as mock_create_state, \
             patch.object(export_analysis, 'export_native_html_report') \
                as mock_export_native_html_report, \
             patch.object(export_analysis, 'create_metrics_dataframe') \
                as mock_create_metrics_dataframe, \
             patch.object(export_analysis, 'create_summary_dataframe') \
                as mock_create_summary_dataframe, \
             patch.object(export_analysis, 'create_info_dataframe') \
                as mock_create_info_dataframe, \
             patch.object(export_analysis, 'create_analysis_dataframe') \
                as mock_create_analysis_dataframe, \
             patch.object(export_analysis, 'validate_analysis_results'), \
             patch.object(export_analysis,
                          'create_summary_per_file_dataframe') \
                as mock_create_summary_per_file_dataframe:

            mock_create_state.return_value = self.state_content
            self.config.with_analysis = True

            expected_analysis_calls = [
                call.add_report(self.info_report),
                call.add_report(self.analysis_report)
            ]
            expected_analysis_calls.extend(self.common_exporter_expected_calls)

            export_analysis.qac_export_analysis(self.config)
            mock_create_state.assert_called_once_with(self.config)
            mock_create_info_dataframe.assert_called_once_with(
                self.state_content)
            mock_create_analysis_dataframe.assert_called_once_with(
                self.config, self.state_content)
            self.report_exporter.assert_called()
            mock_create_summary_per_file_dataframe.assert_not_called()
            mock_create_summary_dataframe.assert_not_called()
            mock_create_metrics_dataframe.assert_not_called()
            mock_export_native_html_report.assert_not_called()

            self.generic_report_exporter.assert_has_calls(
                expected_analysis_calls, any_order=True)
            self.assertEqual(self.metrics_report_exporter.mock_calls, [])
            self.assertEqual(self.summary_report_exporter.mock_calls, [])

    def test_qac_export_analysis_with_summary(self):
        """ Test qac_export_analysis with summary report enabled """
        with patch.object(export_analysis, 'create_state_file') \
                as mock_create_state, \
             patch.object(export_analysis, 'export_native_html_report') \
                as mock_export_native_html_report, \
             patch.object(export_analysis, 'create_metrics_dataframe') \
                as mock_create_metrics_dataframe, \
             patch.object(export_analysis, 'create_summary_dataframe') \
                as mock_create_summary_dataframe, \
             patch.object(export_analysis, 'create_info_dataframe') \
                as mock_create_info_dataframe, \
             patch.object(export_analysis, 'create_analysis_dataframe') \
                as mock_create_analysis_dataframe, \
             patch.object(export_analysis, 'validate_analysis_results'), \
             patch.object(export_analysis,
                          'create_summary_per_file_dataframe') \
                as mock_create_summary_per_file_dataframe:

            mock_create_state.return_value = self.state_content
            self.config.with_summary = True

            expected_analysis_calls = [
                call.add_report(self.info_report),
                call.add_report(self.summary_report)
            ]
            expected_analysis_calls.extend(self.common_exporter_expected_calls)

            expected_report_summary_calls = [
                call.add_report(self.report_summary_report)
            ]
            expected_report_summary_calls.extend(
                self.common_exporter_expected_calls)

            export_analysis.qac_export_analysis(self.config)
            mock_create_state.assert_called_once_with(self.config)
            mock_create_summary_dataframe.assert_called_once()
            mock_create_info_dataframe.assert_called_once_with(
                self.state_content)
            mock_create_analysis_dataframe.assert_called_once_with(
                self.config, self.state_content)
            mock_create_summary_per_file_dataframe.assert_called_once_with(
                self.state_content)
            self.report_exporter.assert_called()
            mock_create_metrics_dataframe.assert_not_called()
            mock_export_native_html_report.assert_not_called()

            self.generic_report_exporter.assert_has_calls(
                expected_analysis_calls, any_order=True)
            self.summary_report_exporter.assert_has_calls(
                expected_report_summary_calls, any_order=True)
            self.assertEqual(self.metrics_report_exporter.mock_calls, [])

    def test_qac_export_analysis_with_analysis_and_summary(self):
        """ Test qac_export_analysis with
            analysis and summary report enabled """
        with patch.object(export_analysis, 'create_state_file') \
                as mock_create_state, \
             patch.object(export_analysis, 'export_native_html_report') \
                as mock_export_native_html_report, \
             patch.object(export_analysis, 'create_metrics_dataframe') \
                as mock_create_metrics_dataframe, \
             patch.object(export_analysis, 'create_summary_dataframe') \
                as mock_create_summary_dataframe, \
             patch.object(export_analysis, 'create_info_dataframe') \
                as mock_create_info_dataframe, \
             patch.object(export_analysis, 'create_analysis_dataframe') \
                as mock_create_analysis_dataframe, \
             patch.object(export_analysis, 'validate_analysis_results'), \
             patch.object(export_analysis,
                          'create_summary_per_file_dataframe') \
                as mock_create_summary_per_file_dataframe:

            mock_create_state.return_value = self.state_content
            self.config.with_summary = True
            self.config.with_analysis = True

            expected_analysis_calls = [
                call.add_report(self.info_report),
                call.add_report(self.summary_report),
                call.add_report(self.analysis_report)
            ]
            expected_analysis_calls.extend(self.common_exporter_expected_calls)

            expected_report_summary_calls = [
                call.add_report(self.report_summary_report)
            ]
            expected_report_summary_calls.extend(
                self.common_exporter_expected_calls)

            export_analysis.qac_export_analysis(self.config)
            mock_create_state.assert_called_once_with(self.config)
            mock_create_summary_dataframe.assert_called_once()
            mock_create_info_dataframe.assert_called_once_with(
                self.state_content)
            mock_create_analysis_dataframe.assert_called_once_with(
                self.config, self.state_content)
            mock_create_summary_per_file_dataframe.assert_called_once_with(
                self.state_content)
            self.report_exporter.assert_called()
            mock_create_metrics_dataframe.assert_not_called()
            mock_export_native_html_report.assert_not_called()

            self.generic_report_exporter.assert_has_calls(
                expected_analysis_calls, any_order=True)
            self.summary_report_exporter.assert_has_calls(
                expected_report_summary_calls, any_order=True)
            self.assertEqual(self.metrics_report_exporter.mock_calls, [])
