# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_analyze.py
# ----------------------------------------------------------------------------
"""Tests for qac analyze module integration"""

from os import path
from unittest import TestCase
from unittest.mock import patch
from test.module_integration.qac.shared_mocks import \
    SharedMocks

from swq.qac import qac_analyze as analyze_module
from swq.qac import qac_utils as qac_utils_module


class TestModuleQacAnalyze(TestCase):
    """Tests class for QAC Analyze module"""
    def setUp(self):
        self.shared_mocks = SharedMocks()

    def test_qac_analyze(self):
        """Method for testing qac analyze"""
        with patch.object(path, 'join') \
            as mocked_join, \
            patch.object(path, 'exists') \
            as mocked_path_exists, \
            patch.object(analyze_module,
                         'write_lines_to_file'), \
            patch.object(analyze_module, 'write_analysis_failures_to_file') \
            as mocked_write_analysis_failure, \
            patch('swq.qac.qac_commands.run_command') \
            as mock_run_command, \
            patch.object(analyze_module, 'has_summary_export') \
            as mock_has_summary_export_in_analyze, \
            patch.object(qac_utils_module, 'has_summary_export') \
            as mock_has_summary_export_in_utils, \
            patch.object(analyze_module, 'open_t'), \
            patch.object(analyze_module, 'safe_remove_file'), \
            patch.object(qac_utils_module, 'safe_load_xml'), \
            patch.object(qac_utils_module, 'log_and_exit'), \
            patch.object(analyze_module, 'get_files_from_analyze_list') \
            as mocked_files_from_analyze_list, \
            patch.object(analyze_module,
                         'get_list_of_files_from_compile_commands') \
            as mocked_files_from_compile_commands:
            relevant_files = ['file1', 'file2']
            mocked_write_analysis_failure.return_value = \
                "analysis_fails"
            mocked_join.return_value = "output_log_filename"
            mock_run_command.return_value = ('', 0)
            mocked_path_exists.return_value = True
            mock_has_summary_export_in_analyze.return_value = True
            mock_has_summary_export_in_utils.return_value = True
            mocked_files_from_analyze_list.return_value = relevant_files
            mocked_files_from_compile_commands.return_value = relevant_files

            mocked_calls = self.shared_mocks.get_mocked_calls()

            # test with analyze_file, analyze_list and
            # helper_create_baseline, use_vscode_integration are
            # set to True

            expected_calls = []
            expected_calls.extend(mocked_calls.export_project_summary)
            expected_calls.extend(mocked_calls.analyze_files_from_list)
            expected_calls.extend(mocked_calls.create_baseline)
            expected_calls.extend(mocked_calls.vscode_output_analyze_list)

            analyze_module.qac_analyze(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # test with analyze_file, analyze_list and
            # helper_create_baseline is False, use_vscode_integration is True

            self.shared_mocks.config.helper_create_baseline = False
            expected_calls = []
            expected_calls.extend(mocked_calls.export_project_summary)
            expected_calls.extend(mocked_calls.analyze_files_from_list)
            expected_calls.extend(mocked_calls.vscode_output_analyze_list)

            analyze_module.qac_analyze(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # test with analyze_file only and
            # helper_create_baseline is False, use_vscode_integration is True

            self.shared_mocks.config.use_vscode_integration = True
            self.shared_mocks.config.analyze_list = None
            expected_calls = []
            expected_calls.extend(mocked_calls.analyze_file)
            expected_calls.extend(mocked_calls.vscode_output)

            analyze_module.qac_analyze(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # test with analyze list only and
            # helper_create_baseline is False, use_vscode_integration is True

            self.shared_mocks.config.analyze_list = "path/to/analyzelist"
            self.shared_mocks.config.analyze_file = None
            expected_calls = []
            expected_calls.extend(mocked_calls.export_project_summary)
            expected_calls.extend(mocked_calls.analyze_files_from_list)
            expected_calls.extend(mocked_calls.vscode_output_analyze_list)

            analyze_module.qac_analyze(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # test without analyze list or analyze file and
            # helper_create_baseline is False, use_vscode_integration is True

            self.shared_mocks.config.analyze_list = None
            expected_calls = []
            expected_calls.extend(mocked_calls.analyze_whole_project)
            expected_calls.extend(
                mocked_calls.vscode_output_empty_analyze_files)

            analyze_module.qac_analyze(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

    def test_qac_analyze_specific_files(self):
        """Method for testing qac analyze
        only with analyze file or list"""
        with patch.object(path, "join") \
            as mocked_join, \
            patch.object(path, "exists") \
            as mocked_path_exists, \
            patch.object(analyze_module,
                         "get_relevant_files_for_analysis_and_exit_if_none"),\
            patch.object(analyze_module,
                         "write_lines_to_file"), \
            patch.object(analyze_module, "write_analysis_failures_to_file") \
            as mocked_write_analysis_failure, \
            patch('swq.qac.qac_commands.run_command') \
            as mock_run_command, \
            patch.object(analyze_module, 'open_t'), \
            patch.object(analyze_module, 'safe_remove_file'), \
            patch.object(analyze_module, 'has_summary_export'), \
            patch.object(analyze_module, 'get_files_from_analyze_list'), \
            patch.object(analyze_module,
                         'get_list_of_files_from_severity_summary_xml'):
            mocked_write_analysis_failure.return_value = \
                "analysis_fails"
            mocked_join.return_value = "output_log_filename"
            mock_run_command.return_value = ('', 0)
            mocked_path_exists.return_value = True

            mocked_calls = self.shared_mocks.get_mocked_calls()

            # test with analyze_file, analyze_list and
            # helper_create_baseline is False, use_vscode_integration is False

            self.shared_mocks.config.use_vscode_integration = False
            self.shared_mocks.config.helper_create_baseline = False
            expected_calls = []
            expected_calls.extend(mocked_calls.analyze_files_from_list)

            analyze_module.qac_analyze(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # test with analyze list and
            # helper_create_baseline is False, use_vscode_integration is False
            self.shared_mocks.config.helper_create_baseline = False
            self.shared_mocks.config.use_vscode_integration = False
            self.shared_mocks.config.analyze_file = None
            self.shared_mocks.config.analyze_list = "path/to/analyzelist"
            expected_calls = []
            expected_calls.extend(mocked_calls.analyze_files_from_list)

            analyze_module.qac_analyze(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # test with analyze file and
            # helper_create_baseline is False, use_vscode_integration is False

            self.shared_mocks.config.analyze_file = "path/to/analyze_file"
            self.shared_mocks.config.analyze_list = None
            expected_calls = []
            expected_calls.extend(mocked_calls.analyze_file)

            analyze_module.qac_analyze(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # test without any setting

            self.shared_mocks.config.analyze_file = None
            self.shared_mocks.config.analyze_list = None
            expected_calls = []
            expected_calls.extend(mocked_calls.analyze_whole_project)

            analyze_module.qac_analyze(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()
