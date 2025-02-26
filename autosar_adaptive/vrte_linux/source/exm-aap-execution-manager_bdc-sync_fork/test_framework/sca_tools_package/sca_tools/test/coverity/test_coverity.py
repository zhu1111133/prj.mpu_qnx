""" Tests for coverity/coverity.py """

import os

from unittest import TestCase, mock
from unittest.mock import patch
from coverity import coverity


class TestCoverity(TestCase):
    """ TestCoverity class """
    def setUp(self):
        self.config = mock.Mock(compiler_list=None,
                                translation_units_blacklist=None,
                                coverity_project_path='foo/bar',
                                webapi_view_name='test')

    def test_coverity_create(self):
        """ Test coverity_create """
        with patch('coverity.coverity.LOGGER'), \
                patch.object(coverity, 'git_rev_parse'), \
                patch.object(coverity, 'create_coverity_config_for_compiler') \
                as mock_create_coverity_config_for_compiler, \
                patch.object(coverity, 'check_return_code') \
                as mock_check_return_code, \
                patch.object(coverity, 'run_coverity_build') \
                as mock_run_coverity_build, \
                patch.object(coverity, 'list_translation_units') \
                as mock_list_translation_units:

            self.config.compiler_list = ["--gcc"]
            mock_create_coverity_config_for_compiler.return_value = [
                'Output', 0
            ]
            mock_run_coverity_build.return_value = ['Output', 0]
            coverity.coverity_create(self.config)
            mock_create_coverity_config_for_compiler.assert_called_with(
                self.config, self.config.compiler_list[0])
            mock_check_return_code.assert_called_with(0)
            mock_run_coverity_build.assert_called_with(self.config)
            mock_list_translation_units.assert_called_with(self.config)

    def test_coverity_analyze(self):
        """ Test coverity_create """
        with patch('coverity.coverity.LOGGER'), \
                patch.object(coverity, 'coverity_filter_translation_unit') \
                as mock_coverity_filter_translation_unit, \
                patch.object(coverity, 'list_translation_units') \
                as list_translation_units, \
                patch.object(coverity, 'run_coverity_analyze') \
                as mock_run_coverity_analyze, \
                patch.object(coverity, 'check_return_code') \
                as mock_check_return_code:

            with patch.object(coverity, 'log_and_exit') as mock_log_and_exit:
                mock_run_coverity_analyze.return_value = ['Output', 0]
                coverity.coverity_analyze(self.config)
                mock_coverity_filter_translation_unit.assert_not_called()
                list_translation_units.assert_called_with(self.config)
                mock_log_and_exit.assert_not_called()
                mock_run_coverity_analyze.assert_called_with(self.config)
                mock_check_return_code.assert_called_with(0)
                mock_run_coverity_analyze.reset_mock()
                mock_check_return_code.reset_mock()

                self.config.translation_units_blacklist = ['foo', 'bar']
                mock_coverity_filter_translation_unit.return_value = [
                    'Output', 2
                ]
                coverity.coverity_analyze(self.config)
                mock_coverity_filter_translation_unit.assert_called()
                mock_log_and_exit.assert_not_called()
                mock_run_coverity_analyze.assert_called_with(self.config)
                mock_run_coverity_analyze.reset_mock()

            mock_coverity_filter_translation_unit.return_value = ['Output', 5]
            with self.assertRaises(SystemExit) as expected_exception:
                coverity.coverity_analyze(self.config)
                self.assertEqual(expected_exception.exception.code, 5)
                mock_run_coverity_analyze.assert_not_called()

    def test_coverity_export(self):
        """ Test coverity_export """
        with patch('coverity.coverity.LOGGER'), \
                patch.object(coverity, 'create_dirs_if_neccesary') \
                as mock_create_dirs_if_neccesary, \
                patch.object(coverity, 'coverity_export_errors') \
                as mock_coverity_export_errors, \
                patch.object(coverity, 'check_return_code'), \
                patch.object(coverity, 'cov_format_errors_export') \
                as mock_cov_format_errors_export:

            coverity_json_filepath = os.path.join(
                self.config.coverity_project_path, 'export',
                'cov-format-errors', 'json-output.json')
            mock_create_dirs_if_neccesary.return_value = coverity_json_filepath
            mock_coverity_export_errors.return_value = ['Output', 0]
            coverity.coverity_export(self.config)
            mock_create_dirs_if_neccesary.assert_called_with(
                coverity_json_filepath)
            mock_coverity_export_errors.assert_called_with(
                self.config, coverity_json_filepath)
            mock_cov_format_errors_export.assert_called_with(
                self.config, coverity_json_filepath)

    def test_coverity_preview_report(self):
        """ Test coverity_preview_report """
        with patch('coverity.coverity.LOGGER'), \
                patch.object(coverity,
                             'show_credentials_environment_variables_hints'), \
                patch.object(coverity, 'create_dirs_if_neccesary') \
                as mock_create_dirs_if_neccesary, \
                patch.object(coverity, 'cov_commit_defects') \
                as mock_cov_commit_defects, \
                patch.object(coverity, 'check_return_code'), \
                patch.object(coverity, 'cov_commit_defects_export') \
                as mock_cov_commit_defects_export:

            export_file = os.path.join(self.config.coverity_project_path,
                                       'export', 'cov_commit_defects',
                                       'preview-report.json')
            mock_create_dirs_if_neccesary.return_value = export_file
            mock_cov_commit_defects.return_value = ['Output', 0]
            coverity.coverity_preview_report(self.config)
            mock_create_dirs_if_neccesary.assert_called_with(export_file)
            mock_cov_commit_defects.assert_called_with(self.config,
                                                       export_file)
            mock_cov_commit_defects_export.assert_called_with(
                self.config, export_file)

    def test_coverity_upload(self):
        """ Test coverity_upload """
        with patch.object(coverity,
                          'show_credentials_environment_variables_hints'), \
                patch.object(coverity, 'cov_commit_defects') \
                as mock_cov_commit_defects, \
                patch.object(coverity, 'check_return_code'):

            mock_cov_commit_defects.return_value = ['Output', 0]
            coverity.coverity_upload(self.config)
            mock_cov_commit_defects.assert_called_with(self.config)

    def test_coverity_webapi_export(self):
        """ Test coverity_webapi_export """
        with patch.object(coverity,
                          'show_credentials_environment_variables_hints'), \
                patch.object(coverity, 'create_dirs_if_neccesary') \
                as mock_create_dirs_if_neccesary, \
                patch.object(coverity, 'coverity_connect_webapi_export') \
                as mock_coverity_connect_webapi_export:

            export_file = os.path.join(self.config.coverity_project_path,
                                       'export', 'viewContentsV1',
                                       'viewContentsV1_test.json')
            mock_create_dirs_if_neccesary.return_value = export_file
            coverity.coverity_webapi_export(self.config)
            mock_coverity_connect_webapi_export.assert_called_with(
                self.config, mock_create_dirs_if_neccesary.return_value)

    @patch('coverity.coverity.LOGGER')
    @patch('os.path.exists')
    def test_coverity_show_build_log_metrics(self, mock_path_exists, logger):
        """ Test coverity_show_build_log_metrics """

        mock_path_exists.return_value = False
        build_log_content = ""
        with patch('coverity.coverity.open',
                   new=mock.mock_open(read_data=build_log_content)) \
                as mocked_open:
            with self.assertRaises(SystemExit) as expected_exception:
                coverity.coverity_show_build_log_metrics(self.config)
                self.assertEqual(expected_exception.exception.code, 1)
                mocked_open.assert_not_called()

        mock_path_exists.return_value = True
        build_log_content = "foo\n"
        build_log_content += "Emit for file 'foo.cpp' complete.\n"
        build_log_content += "[WARNING] something went wrong\n"
        build_log_content += "[ERROR] boom\n"
        self.config.translation_units_blacklist = [".*/modules/.*"]
        with patch('coverity.coverity.open_t',
                   new=mock.mock_open(read_data=build_log_content)) \
                as mocked_open:
            with self.assertRaises(SystemExit) as expected_exception:
                coverity.coverity_show_build_log_metrics(self.config)
                logger.error.assert_called()
                self.assertEqual(expected_exception.exception.code, 1)
