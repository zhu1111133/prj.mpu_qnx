"""Tests for qac/exporters/state_exporter.py"""

import os
from datetime import datetime
from unittest.mock import patch
from unittest import TestCase, mock
from common.export.sheet import Sheet
from common.return_codes import RC_CONFIG_PARSING_ERROR
from qac.exporters.state_exporter import export_view_summary, \
    export_view_html_summary, filter_csv_values_for_serverity_8_and_9, \
    export_analysis_report, export_html_analysis_report, export_reports


class TestStateExporter(TestCase):
    """Test State exporter methods"""
    class MockZipf:
        """Mocked ZIP class"""
        def __init__(self):
            self.files = [
                mock.Mock(filename='foo.csv'),
                mock.Mock(filename='bar.csv')
            ]

        def __iter__(self):
            return iter(self.files)

        def __enter__(self):
            return self

        def __exit__(self, exc_type, exc_val, exc_tb):
            return True

    def setUp(self):
        self.config = mock.Mock(export_format="xlsx",
                                qac_project_path="path/to/qac",
                                project_root="path/to/project/root",
                                compiler_list=[],
                                rcf_file="path/to/rct/file",
                                cli_version_string="0.0.1",
                                project_git_commit="commit",
                                local_baseline_cache_dir_path="baseline",
                                local_baseline_path="baseline",
                                generate_html=True)

    @patch("qac.exporters.state_exporter._get_open_closed_issues_from_all")
    @patch("qac.exporters.state_exporter.XlsxExporter")
    @patch("qac.exporters.state_exporter.CsvExporter")
    def test_create_exporter(self, csv, xlsx, get_open_closed):
        """Test _create_exporter() method"""
        xlsx.return_value = mock.Mock(create_sheet=Sheet, append_rows=0)

        csv.return_value = mock.Mock(create_sheet=Sheet, append_rows=0)

        get_open_closed.return_value = ["key", "value"]

        export_view_summary(self.config, "")
        xlsx.assert_called()

        self.config.export_format = "csv"
        export_view_summary(self.config, "")
        csv.assert_called()

    @patch("qac.exporters.state_exporter._create_exporter")
    @patch("qac.exporters.state_exporter.count_number_of_issues")
    def test_get_open_closed_issues_from_all(self, count_number,
                                             create_exporter):
        """Test _get_open_closed_issues_from_alls() method"""

        create_exporter.return_value = mock.Mock(create_sheet=Sheet,
                                                 append_rows=mock.Mock())
        csv_values = {"key": "value"}
        count_number.return_value = csv_values

        export_view_summary(self.config, csv_values)
        count_number.assert_called_with(csv_values)

    @patch("qac.exporters.state_exporter._create_exporter")
    @patch("qac.exporters.state_exporter._get_open_closed_issues_from_all")
    def test_export_view_summary(self, get_open_closed, create_exporter):
        """Test export_view_summarys() method"""
        get_open_closed.return_value = 1
        instance = create_exporter.return_value

        csv_values = {"key": "value"}

        export_view_summary(self.config, csv_values)

        get_open_closed.assert_called_with(csv_values)
        instance.create_sheet.assert_called_with('summary')
        instance.create_sheet.return_value.append_rows.assert_called_with(1)
        instance.save.assert_called()

    @patch("qac.exporters.state_exporter.path")
    @patch("qac.exporters.state_exporter._get_open_closed_issues_from_all")
    @patch("qac.exporters.state_exporter.create_html_from_list_of_lists")
    def test_export_view_html_summary(self, create, get_open_closed, path):
        """Test export_view_html_summarys() method"""
        get_open_closed.return_value = 1
        create.return_value = 2
        path.join.return_value = os.path.join(self.config.qac_project_path,
                                              "qacli-view-summary.html")
        path.join.return_value = path.join.return_value.replace('\\', '/')
        path.basename.return_value = 0

        csv_values = {"key": "value"}

        # pylint: disable=W0622
        with patch("qac.exporters.state_exporter.LOGGER") as logger, \
            patch("builtins.open", new_callable=mock.mock_open,
                  read_data="data") as mocked_open:
            export_view_html_summary(self.config, csv_values)
            logger.info.assert_called()
            mocked_open.assert_called_with(
                "path/to/qac/qacli-view-summary.html",
                mode='w+t',
                buffering=mock.ANY,
                encoding='utf-8',
                errors=mock.ANY,
                newline=mock.ANY,
                closefd=mock.ANY,
                opener=mock.ANY)
            mocked_open.return_value.write.assert_called_with(2)

        get_open_closed.assert_called_with(csv_values)
        path.join.assert_called_with(self.config.qac_project_path,
                                     "qacli-view-summary.html")

    @patch("qac.exporters.state_exporter.DEPRECATED_CSV_HEADER_WITH_FILENAME",
           "key")
    def test_filter_csv_values_for_serverity_8_and_9(self):
        """Test filter_csv_values_for_serverity_8_and_9s() method"""
        csv_values = ["key", "value80"]
        return_value = filter_csv_values_for_serverity_8_and_9(csv_values)
        self.assertEqual(return_value, csv_values)

        csv_values = ["key", "value11"]
        return_value = filter_csv_values_for_serverity_8_and_9(csv_values)
        self.assertEqual(return_value, [csv_values[0]])

    @patch("qac.exporters.state_exporter.path")
    @patch("qac.exporters.state_exporter.datetime")
    @patch("qac.exporters.state_exporter.LICENSE_WARNING", "license")
    @patch("qac.exporters.state_exporter._create_exporter")
    @patch("qac.exporters.state_exporter._get_open_closed_issues_from_all")
    def test_export_analysis_report(self, get_open_closed, create_exporter,
                                    dt_mock, path):
        """Test export_analysis_report() method"""
        dt_mock.now.return_value = datetime(2020, 2, 1, 10, 9, 8)
        get_open_closed.return_value = 1
        csv_values = ["key", "value80"]

        instance = create_exporter.return_value.create_sheet
        path.exists = mock.Mock(return_value=False)
        export_analysis_report(self.config, self.config.project_git_commit,
                               csv_values)
        instance.assert_any_call("info")
        instance.assert_any_call("summary")
        instance.assert_any_call("view")

        create_exporter.assert_called_with(self.config, 'qacli', 'view')

        append_rows = instance.return_value.append_rows
        append_rows.assert_any_call(1)
        append_rows.assert_any_call(csv_values)
        print(append_rows.mock_calls)
        append_rows.assert_any_call([['License', 'license'],
                                     ['Date', '01/02/2020 10:09:08'],
                                     ['Git Commit', 'commit'],
                                     ['QAC version', '0.0.1'],
                                     ['Project root', 'path/to/project/root'],
                                     ['RCF', mock.ANY], ['CCT', mock.ANY],
                                     ['Cache Baseline path', 'baseline'],
                                     ['Local Baseline path', 'baseline'],
                                     ['Local Baseline sha', '']])
        instance.return_value.enable_filters.assert_called()

    @patch("qac.exporters.state_exporter.create_html_from_list_of_lists")
    @patch("qac.exporters.state_exporter.path")
    def test_create_html_file_from_list_of_lists(self, path, create_html):
        """Test _create_html_file_from_list_of_lists() method"""
        csv_values = ["key", "value80"]
        create_html.return_value = 2

        path.join.return_value = os.path.join(self.config.qac_project_path,
                                              "open-8-and-9-qacli-view.html")
        path.join.return_value = path.join.return_value.replace('\\', '/')
        path.basename.return_value = 0

        # pylint: disable=W0622
        with patch('qac.exporters.state_exporter.LOGGER') as logger, \
            patch("builtins.open", new_callable=mock.mock_open,
                  read_data="data") as mocked_open:
            export_html_analysis_report(self.config,
                                        self.config.project_git_commit,
                                        csv_values)
            logger.info.assert_called()
            # mocked_open.assert_called_with("path/to/qac/qacli-view-summary.html",
            # mode='w+t',
            # buffering=mock.ANY,
            # encoding='utf-8',
            # errors=mock.ANY,
            # newline=mock.ANY,
            # closefd=mock.ANY,
            # opener=mock.ANY)
            # mocked_open.return_value.write.assert_called_with(2)
            mocked_open.assert_called_with(
                "path/to/qac/open-8-and-9-qacli-view.html",
                mode='w+t',
                buffering=mock.ANY,
                encoding='utf-8',
                errors=mock.ANY,
                newline=mock.ANY,
                closefd=mock.ANY,
                opener=mock.ANY)
            mocked_open.return_value.write.assert_called_with(2)

        path.join.assert_has_calls(
            [mock.call("path/to/qac", "open-8-and-9-qacli-view.html")])
        path.basename.assert_called_with("path/to/rct/file")

    @patch("qac.exporters.state_exporter._create_html_file_from_list_of_lists")
    def test_export_html_analysis_report(self, create_html):
        """Test export_html_analysis_report() method"""
        csv_values = ["key", "value80"]
        create_html.return_value = 0
        html_file = os.path.join('path/to/qac', 'open-8-and-9-qacli-view.html')
        export_html_analysis_report(self.config,
                                    self.config.project_git_commit, csv_values)
        create_html.assert_called_with(
            self.config, 'commit',
            '- Open Severity 8 and 9 issues' + ' from qacli-view', html_file,
            ['key', 'value80'])

    @patch("qac.exporters.state_exporter._create_html_file_from_list_of_lists")
    def test_export_html_analysis_report_without_generate(self, create_html):
        """Test export_html_analysis_report() method"""
        csv_values = ["key", "value80"]
        create_html.return_value = 0
        self.config.generate_html = False
        export_html_analysis_report(self.config,
                                    self.config.project_git_commit, csv_values)
        create_html.assert_not_called()

    @patch("qac.exporters.state_exporter._convert_state_to_severity_summary")
    @patch("qac.exporters.state_exporter._convert_state_to_file_metrics")
    @patch("qac.exporters.state_exporter._convert_state_to_file_analysis")
    @patch("qac.exporters.state_exporter.ZipFile")
    def test_export_reports(self, zipfile, file_analysis, file_metrics,
                            serverity_summary):
        """Test export_reports() method"""
        serverity_summary.return_value = 0
        file_metrics.return_value = 0
        file_analysis.return_value = 0
        mock_open_fn = mock.mock_open(read_data='{"analysis":"sample"}')
        zipfile.return_value = TestStateExporter.MockZipf()
        zipfile.return_value.open = mock_open_fn
        with patch('qac.exporters.state_exporter.LOGGER') as logger, \
                patch("builtins.open", mock_open_fn):
            export_reports(self.config, metrics=False)
            logger.info.assert_called()

        serverity_summary.assert_called_with(self.config, None, 'sample', True)
        file_metrics.assert_not_called()
        file_analysis.assert_called_with(self.config, None, 'sample')

    @patch("qac.exporters.state_exporter._convert_state_to_severity_summary")
    @patch("qac.exporters.state_exporter._convert_state_to_file_metrics")
    @patch("qac.exporters.state_exporter._convert_state_to_file_analysis")
    @patch("qac.exporters.state_exporter.ZipFile")
    def test_export_reports_metrics_true(self, zipfile, file_analysis,
                                         file_metrics, serverity_summary):
        """Test export_reports() method"""
        serverity_summary.return_value = 0
        file_metrics.return_value = 0
        file_analysis.return_value = 0
        mock_open_fn = mock.mock_open(read_data='{"analysis":"sample"}')
        zipfile.return_value = TestStateExporter.MockZipf()
        zipfile.return_value.open = mock_open_fn
        with patch('qac.exporters.state_exporter.LOGGER') as logger, \
                patch("builtins.open", mock_open_fn):
            export_reports(self.config, metrics=True)
            logger.info.assert_called()

        serverity_summary.assert_called_with(self.config, None, 'sample', True)
        file_metrics.assert_called_with(self.config, None, 'sample')
        file_analysis.assert_called_with(self.config, None, 'sample')

    @patch("qac.exporters.state_exporter._convert_state_to_severity_summary")
    @patch("qac.exporters.state_exporter._convert_state_to_file_metrics")
    @patch("qac.exporters.state_exporter._convert_state_to_file_analysis")
    @patch("qac.exporters.state_exporter.ZipFile")
    def test_export_reports_metrics_non_analysis(self, zipfile, file_analysis,
                                                 file_metrics,
                                                 serverity_summary):
        """Test export_reports() method"""
        serverity_summary.return_value = 0
        file_metrics.return_value = 0
        file_analysis.return_value = 0
        mock_open_fn = mock.mock_open(read_data='{"non-analysis":"sample"}')
        zipfile.return_value = TestStateExporter.MockZipf()
        zipfile.return_value.open = mock_open_fn

        with patch('qac.exporters.state_exporter.LOGGER') \
            as logger, \
                patch("builtins.open", mock_open_fn), \
                patch("qac.exporters.state_exporter.log_and_exit") \
                as mock_log_and_exit:
            mock_log_and_exit.return_value = 0
            export_reports(self.config, metrics=True)
            mock_log_and_exit.assert_called_with(RC_CONFIG_PARSING_ERROR)
            logger.info.assert_called()

    @patch("qac.exporters.state_exporter._convert_state_to_file_metrics")
    @patch("qac.exporters.state_exporter._convert_state_to_file_analysis")
    @patch("qac.exporters.state_exporter.ZipFile")
    @patch("qac.exporters.state_exporter._create_exporter")
    def test_convert_state_to_severity_summary(self, create_exporter, zipfile,
                                               file_analysis, file_metrics):
        """Test _convert_state_to_severity_summary() method"""
        file_metrics.return_value = 0
        file_analysis.return_value = 0
        mock_open_fn = mock.mock_open(
            read_data='{"analysis":{"path":' + '{"summary":{"severities"' +
            ':{"0":1, "1":0,"2":0,"3":0,' + '"4":0,"5":1, "6":1, "7":1,' +
            '"8":1, "9":1},' + '"analysis_error_count":1,' +
            '"analysis_exit_status":"1",' + '"severities_total":"6",' +
            '"analysis_log":[{"module":' + '"sample1", "analysis_code":' +
            '"0"},{"module":"sample2",' + '"analysis_code":"0"}],' +
            '"item1":"1", "item2":"2"},' + '"filename":"file"}},' +
            '"git_commit":"1234"}')
        zipfile.return_value = TestStateExporter.MockZipf()
        zipfile.return_value.open = mock_open_fn
        self.config.generate_html = True
        instance = create_exporter.return_value.create_sheet
        append_rows = instance.return_value.append_rows

        with patch('qac.exporters.state_exporter.LOGGER') \
            as logger, \
                patch("qac.exporters.state_exporter." +
                      "_create_html_file_from_list_of_lists") \
                as create_html, \
                patch("qac.exporters.state_exporter.LICENSE_WARNING",
                      "warn"), \
                patch("builtins.open", mock_open_fn):
            export_reports(self.config, metrics=True)
            logger.info.assert_called()
            create_html.assert_called_with(
                self.config, '1234',
                'Static Code Analysis ' + 'Summary Report', mock.ANY,
                [[
                    'filename', 'analysis_error_count', 'analysis_exit_status',
                    'severities_total', 'module_outputs', 'module_error_count',
                    'severity0', 'severity1', 'severity2', 'severity3',
                    'severity4', 'severity5', 'severity6', 'severity7',
                    'severity8', 'severity9'
                ], ['Total', 1, '-', 6, '-', 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1],
                 [
                     'path', 1, '1', '6', 'sample1:0,sample2:0', 0, 1, 0, 0, 0,
                     0, 1, 1, 1, 1, 1
                 ]], 'warn')

        instance.assert_called_with('summary')
        create_exporter.assert_called_with(self.config, "report", "summary")
        append_rows.assert_called_with([[
            'filename', 'analysis_error_count', 'analysis_exit_status',
            'severities_total', 'module_outputs', 'module_error_count',
            'severity0', 'severity1', 'severity2', 'severity3', 'severity4',
            'severity5', 'severity6', 'severity7', 'severity8', 'severity9'
        ], ['Total', 1, '-', 6, '-', 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1],
                                        [
                                            'path', 1, '1', '6',
                                            'sample1:0,sample2:0', 0, 1, 0, 0,
                                            0, 0, 1, 1, 1, 1, 1
                                        ]])

        create_exporter.return_value.save.assert_called()

    @patch("qac.exporters.state_exporter._convert_state_to_file_metrics")
    @patch("qac.exporters.state_exporter._convert_state_to_file_analysis")
    @patch("qac.exporters.state_exporter.ZipFile")
    @patch("qac.exporters.state_exporter._create_exporter")
    def test_convert_state_to_severity_summary_non_analysis(
            self, create_exporter, zipfile, file_analysis, file_metrics):
        """Test _convert_state_to_severity_summary() method"""
        file_metrics.return_value = 0
        file_analysis.return_value = 0
        mock_open_fn = mock.mock_open(
            read_data='{"analysis":{"path":' + '{"summary":{"severities"' +
            ':{"0":1, "1":0,"2":0,"3":0,' + '"4":0,"5":1, "6":1, "7":1,' +
            '"8":1, "9":1},' + '"analysis_error_count":1,' +
            '"analysis_exit_status":"1",' + '"severities_total":"6",' +
            '"item1":"1", "item2":"2"},' + '"filename":"file"}},' +
            '"git_commit":"1234"}')
        zipfile.return_value = TestStateExporter.MockZipf()
        zipfile.return_value.open = mock_open_fn
        self.config.generate_html = True
        instance = create_exporter.return_value.create_sheet
        append_rows = instance.return_value.append_rows

        with patch('qac.exporters.state_exporter.LOGGER') \
            as logger, \
                patch("qac.exporters.state_exporter." +
                      "_create_html_file_from_list_of_lists") \
                as create_html, \
                patch("qac.exporters.state_exporter.LICENSE_WARNING",
                      "warn"), \
                patch("builtins.open", mock_open_fn):
            export_reports(self.config, metrics=True, summary_details=False)
            logger.info.assert_called()
            create_html.assert_called_with(
                self.config, '1234',
                'Static Code Analysis ' + 'Summary Report', mock.ANY, [[
                    'filename', 'analysis_error_count', 'analysis_exit_status',
                    'severities_total', 'module_outputs', 'module_error_count',
                    'severity0', 'severity1', 'severity2', 'severity3',
                    'severity4', 'severity5', 'severity6', 'severity7',
                    'severity8', 'severity9'
                ], ['Total', 1, '-', 6, '-', 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1]],
                '')

        instance.assert_called_with('summary')
        create_exporter.assert_called_with(self.config, "report", "summary")
        append_rows.assert_called_with([[
            'filename', 'analysis_error_count', 'analysis_exit_status',
            'severities_total', 'module_outputs', 'module_error_count',
            'severity0', 'severity1', 'severity2', 'severity3', 'severity4',
            'severity5', 'severity6', 'severity7', 'severity8', 'severity9'
        ], ['Total', 1, '-', 6, '-', 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1]])

        create_exporter.return_value.save.assert_called()

    @patch("qac.exporters.state_exporter._convert_state_to_file_metrics")
    @patch("qac.exporters.state_exporter._convert_state_to_file_analysis")
    @patch("qac.exporters.state_exporter.ZipFile")
    @patch("qac.exporters.state_exporter._create_exporter")
    def test_convert_state_to_severity_summary_no_generate(
            self, create_exporter, zipfile, file_analysis, file_metrics):
        """Test _convert_state_to_severity_summary() method"""
        file_metrics.return_value = 0
        file_analysis.return_value = 0
        mock_open_fn = mock.mock_open(
            read_data='{"analysis":{"path":' + '{"summary":{"severities"' +
            ':{"0":1, "1":0,"2":0,"3":0,' + '"4":0,"5":1, "6":1, "7":1,' +
            '"8":1, "9":1},' + '"analysis_error_count":1,' +
            '"analysis_exit_status":"1",' + '"severities_total":"6",' +
            '"item1":"1", "item2":"2"},' + '"filename":"file"}},' +
            '"git_commit":"1234"}')
        zipfile.return_value = TestStateExporter.MockZipf()
        zipfile.return_value.open = mock_open_fn
        self.config.generate_html = False
        instance = create_exporter.return_value.create_sheet
        append_rows = instance.return_value.append_rows

        with patch('qac.exporters.state_exporter.LOGGER') \
            as logger, \
                patch("qac.exporters.state_exporter." +
                      "_create_html_file_from_list_of_lists") \
                as create_html, \
                patch("qac.exporters.state_exporter.LICENSE_WARNING",
                      "warn"), \
                patch("builtins.open", mock_open_fn):
            export_reports(self.config, metrics=True, summary_details=False)
            logger.info.assert_called()
            create_html.assert_not_called()

        instance.assert_called_with('summary')
        create_exporter.assert_called_with(self.config, "report", "summary")
        append_rows.assert_called_with([[
            'filename', 'analysis_error_count', 'analysis_exit_status',
            'severities_total', 'module_outputs', 'module_error_count',
            'severity0', 'severity1', 'severity2', 'severity3', 'severity4',
            'severity5', 'severity6', 'severity7', 'severity8', 'severity9'
        ], ['Total', 1, '-', 6, '-', 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1]])

        create_exporter.return_value.save.assert_called()
