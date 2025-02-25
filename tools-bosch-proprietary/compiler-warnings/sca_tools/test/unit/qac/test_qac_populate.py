# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_qac_populate.py
# ----------------------------------------------------------------------------
"""Tests for qac/populate.py"""

from os import path
from unittest import TestCase, mock
from unittest.mock import patch
from swq.common.return_codes import RC_BUILD_ERROR, RC_SYNC_ERROR
from swq.qac import populate as qac_populate_module
from swq.qac.constants import PROJECT_GENERATION_FAILED_MESSAGE, \
    PROJECT_SYNCHRONIZATION_FAILED_MESSAGE
from swq.qac.populate import apply_json_sync_filter, filter_build_log, \
    filter_build_log_populating_file, filter_compile_commands, \
    filter_json_populating_file, filter_project_populating_input_file, \
    fix_cl_specific_chars, generate_project_populating_input_file, \
    populate_files_to_qac_project, run_build_command, \
    suppress_files_in_compile_commands, remove_files_from_qac_project, \
    log_populating_input_file_issues, check_filepaths_in_json


class TestQacPopulate(TestCase):
    """Tests class for QAC Populate"""
    def setUp(self):
        self.config = mock.Mock(sync_type='JSON',
                                sync_build_log_file='some_build_log',
                                actual_sync_json='actual_sync_json',
                                actual_build_log='actual_build_log',
                                via_path='path/to/via',
                                compiler_extra_options=[])

    def test_generate_project_populating_input_file(self):
        """Tests generate_project_populating_input_file()"""
        with patch.object(qac_populate_module, 'run_build_command') \
            as mocked_run_build_command, \
            patch.object(qac_populate_module,
                         'check_if_filepath_exists_and_exit_if_not') \
                as mocked_check_if_filepath_exists_and_exit_if_not, \
            patch.object(qac_populate_module,
                         'check_if_return_code_in_skip_list') \
                as mocked_check_if_return_code_in_skip_list:
            # sync_build_command was not defined, sync_type was set to MONITOR
            self.config.sync_build_command = ''
            self.config.sync_type = 'MONITOR'

            generate_project_populating_input_file(self.config)

            mocked_run_build_command.assert_not_called()
            mocked_check_if_return_code_in_skip_list.assert_not_called()
            mocked_check_if_filepath_exists_and_exit_if_not.assert_not_called()

            # sync_build_command was not defined, sync_type was set to JSON
            self.config.sync_build_command = ''
            self.config.sync_type = 'JSON'

            generate_project_populating_input_file(self.config)

            mocked_run_build_command.assert_not_called()
            mocked_check_if_return_code_in_skip_list.assert_not_called()
            mocked_check_if_filepath_exists_and_exit_if_not.assert_not_called()

            # sync_build_command was defined, sync_type was set to JSON
            return_code = 0

            self.config.sync_build_command = 'build.extension'
            self.config.sync_type = 'JSON'
            mocked_run_build_command.return_value = return_code

            generate_project_populating_input_file(self.config)

            mocked_run_build_command.assert_called_once_with(self.config)
            mocked_check_if_return_code_in_skip_list.assert_called_once_with(
                self.config, return_code, PROJECT_GENERATION_FAILED_MESSAGE,
                RC_BUILD_ERROR)
            mocked_check_if_filepath_exists_and_exit_if_not.\
                assert_called_once()

            # reset mocks
            mocked_run_build_command.reset_mock()
            mocked_check_if_return_code_in_skip_list.reset_mock()
            mocked_check_if_filepath_exists_and_exit_if_not.reset_mock()

            # sync_build_command was defined, sync_type was set to BUILD_LOG
            return_code = 0

            self.config.sync_type = 'BUILD_LOG'
            self.config.sync_build_command = 'build.extension'
            mocked_run_build_command.return_value = return_code

            generate_project_populating_input_file(self.config)

            mocked_run_build_command.assert_called_once_with(self.config)
            mocked_check_if_return_code_in_skip_list.assert_called_once_with(
                self.config, return_code, PROJECT_GENERATION_FAILED_MESSAGE,
                RC_BUILD_ERROR)
            mocked_check_if_filepath_exists_and_exit_if_not.\
                assert_called_once()

    def test_run_build_command(self):
        """Tests run_build_command()"""
        with patch.object(qac_populate_module, 'qac_commands') \
            as mocked_qac_commands:

            return_code = 0
            message = ''
            mocked_qac_commands.build_project_with_shell.return_value = \
                [message, return_code]
            mocked_qac_commands.build_project_without_shell.return_value = \
                [message, return_code]

            # use_python_build_shell was not set
            self.config.use_python_build_shell = False

            run_build_command(self.config)

            mocked_qac_commands.build_project_without_shell.\
                assert_called_once_with(
                    self.config)
            mocked_qac_commands.build_project_with_shell.assert_not_called()

            # reset mocks
            mocked_qac_commands.reset_mock()

            # use_python_build_shell was set
            self.config.use_python_build_shell = True

            run_build_command(self.config)
            mocked_qac_commands.build_project_without_shell.assert_not_called()
            mocked_qac_commands.build_project_with_shell.\
                assert_called_once_with(
                    self.config)

    def test_filter_project_populating_input_file(self):
        """Tests filter_project_populating_input_file()"""
        with patch.object(qac_populate_module, 'filter_json_populating_file') \
            as mocked_filter_json_populating_file, \
            patch.object(qac_populate_module,
                         'filter_build_log_populating_file') \
                as mocked_filter_build_log_populating_file, \
            patch.object(qac_populate_module, 'check_filepaths_in_json') \
                as mocked_check_filepaths_in_json:

            # sync_type was set to JSON
            self.config.sync_type = 'JSON'

            filter_project_populating_input_file(self.config)

            mocked_filter_json_populating_file.assert_called_once_with(
                self.config)
            mocked_filter_build_log_populating_file.assert_not_called()
            mocked_check_filepaths_in_json.assert_called_once_with(self.config)

            # reset_mocks
            mocked_filter_json_populating_file.reset_mock()
            mocked_filter_build_log_populating_file.reset_mock()
            mocked_check_filepaths_in_json.reset_mock()

            # sync_type was set to BUILD_LOG
            self.config.sync_type = 'BUILD_LOG'

            filter_project_populating_input_file(self.config)

            mocked_filter_json_populating_file.assert_not_called()
            mocked_check_filepaths_in_json.assert_not_called()
            mocked_filter_build_log_populating_file.assert_called_once_with(
                self.config)

    def test_check_filepaths_in_json(self):
        """ Tests check_filepaths_in_json """
        with patch.object(qac_populate_module, 'path') as mocked_path, \
            patch.object(qac_populate_module, 'access') as mocked_access, \
            patch.object(qac_populate_module,
                         'get_list_of_files_from_compile_commands') \
                as mocked_get_list, \
            patch.object(qac_populate_module,
                         'log_populating_input_file_issues') as mocked_log, \
            patch.object(qac_populate_module, 'log_and_exit') as mocked_exit:

            mocked_path.normpath.side_effect = lambda x: x
            mocked_access.return_value = True

            mocked_get_list.return_value = []
            self.config.project_root = '/path/to/project'
            self.config.ignore_path_validation = False
            check_filepaths_in_json(self.config)
            mocked_log.assert_not_called()
            mocked_exit.assert_not_called()
            mocked_exit.reset_mock()
            mocked_log.reset_mock()

            mocked_get_list.return_value = ['/path/to/project/file1']
            check_filepaths_in_json(self.config)
            mocked_exit.assert_not_called()
            mocked_exit.reset_mock()

            mocked_get_list.return_value = [
                '/path/to/project/file1', '/path/to/file2'
            ]
            check_filepaths_in_json(self.config)
            mocked_exit.assert_called()
            mocked_exit.reset_mock()

            mocked_access.return_value = False
            mocked_get_list.return_value = ['/path/to/project/file1']
            check_filepaths_in_json(self.config)
            mocked_exit.assert_called()
            mocked_exit.reset_mock()

            self.config.ignore_path_validation = True
            mocked_get_list.return_value = ['/path/to/project/file1']
            check_filepaths_in_json(self.config)
            mocked_log.assert_called()
            mocked_exit.assert_not_called()

    # pylint: disable=R0201
    def test_log_populating_input_file_issues(self):
        """ Tests log_populating_input_file_issues() """
        with patch.object(qac_populate_module, 'LOGGER') as mocked_logger:
            ignore = False
            access_failures = []
            project_root_failures = []
            parameter_name = 'PARAM1'
            log_populating_input_file_issues(ignore, access_failures,
                                             project_root_failures,
                                             parameter_name)
            mocked_logger.error.assert_not_called()
            mocked_logger.reset_mock()

            access_failures = ['file1']
            project_root_failures = []
            log_populating_input_file_issues(ignore, access_failures,
                                             project_root_failures,
                                             parameter_name)
            mocked_logger.error.assert_called()
            mocked_logger.reset_mock()

            access_failures = []
            project_root_failures = ['file1']
            log_populating_input_file_issues(ignore, access_failures,
                                             project_root_failures,
                                             parameter_name)
            mocked_logger.error.assert_called()
            mocked_logger.reset_mock()

            ignore = True
            access_failures = ['file1']
            project_root_failures = ['file1']
            log_populating_input_file_issues(ignore, access_failures,
                                             project_root_failures,
                                             parameter_name)
            mocked_logger.error.assert_called()
            mocked_logger.reset_mock()

    def test_filter_json_populating_file(self):
        """Tests filter_json_populating_file()"""
        with patch.object(qac_populate_module, 'copy_file') \
            as mocked_copy_file, \
            patch.object(qac_populate_module, 'filter_compile_commands') \
                as mocked_filter_compile_commands:

            filter_json_populating_file(self.config)
            mocked_copy_file.assert_called_once_with(
                self.config.sync_build_log_file, self.config.actual_sync_json)
            mocked_filter_compile_commands.assert_called_once_with(self.config)

    def test_filter_build_log_populating_file(self):
        """Tests filter_build_log_populating_file()"""
        with patch.object(qac_populate_module, 'copy_file') \
            as mocked_copy_file, \
            patch.object(qac_populate_module, 'filter_build_log') \
                as mocked_filter_build_log:

            filter_build_log_populating_file(self.config)
            mocked_copy_file.assert_called_once_with(
                self.config.sync_build_log_file, self.config.actual_build_log)
            mocked_filter_build_log.assert_called_once_with(self.config)

    def test_filter_compile_commands(self):
        """Tests filter_compile_commands()"""
        with patch.object(qac_populate_module, 'fix_cl_specific_chars') \
            as mocked_fix_cl_specific_chars, \
            patch.object(qac_populate_module, 'apply_json_sync_filter') \
                as mocked_apply_json_sync_filter, \
            patch.object(qac_populate_module,
                         'suppress_files_in_compile_commands') \
                as mocked_suppress_files_in_compile_commands:

            filter_compile_commands(self.config)

            mocked_fix_cl_specific_chars.assert_called_once_with(self.config)
            mocked_apply_json_sync_filter.assert_called_once_with(self.config)
            mocked_suppress_files_in_compile_commands.assert_called_once_with(
                self.config)

    def test_filter_build_log(self):
        """Tests filter_build_log()"""
        with patch.object(qac_populate_module,
                          'suppress_file_in_static_list_s_build_log') \
            as mocked_suppress_file_in_static_list_s_build_log:

            # helper_suppress_file_list_s was not set
            self.config.helper_suppress_file_list_s = ''

            filter_build_log(self.config)

            mocked_suppress_file_in_static_list_s_build_log.assert_not_called()

            # helper_suppress_file_list_s was set
            helper_suppress_file_list_s = 'filepath'
            self.config.helper_suppress_file_list_s = \
                helper_suppress_file_list_s

            filter_build_log(self.config)

            mocked_suppress_file_in_static_list_s_build_log.\
                assert_called_once_with(
                    self.config.actual_build_log,
                    helper_suppress_file_list_s, self.config.actual_build_log
                )

    def test_apply_json_sync_filter(self):
        """Tests apply_json_sync_filter()"""
        with patch.object(qac_populate_module,
                          'use_json_sync_filter') \
            as mocked_use_json_sync_filter:

            # sync_type_json_path_pattern was not set
            self.config.sync_type_json_path_pattern = ''

            apply_json_sync_filter(self.config)

            mocked_use_json_sync_filter.assert_not_called()

            # sync_type_json_path_pattern was set
            sync_type_json_path_pattern = 'filepath'
            self.config.sync_type_json_path_pattern = \
                sync_type_json_path_pattern

            apply_json_sync_filter(self.config)

            mocked_use_json_sync_filter.\
                assert_called_once_with(
                    sync_type_json_path_pattern,
                    self.config.actual_sync_json,
                    self.config.actual_sync_json
                )

    def test_fix_cl_specific_chars(self):
        """Test fix_cl_specific_chars()"""
        with patch.object(qac_populate_module,
                          'file_contains_cl_specific_chars') \
            as mocked_file_contains_cl_specific_chars, \
            patch.object(qac_populate_module,
                          'apply_fix_to_cl_compile_commands') \
            as mocked_apply_fix_to_cl_compile_commands:
            # file does not contain cl specific chars
            mocked_file_contains_cl_specific_chars.return_value = False

            fix_cl_specific_chars(self.config)

            mocked_apply_fix_to_cl_compile_commands.assert_not_called()

            # file contains cl specific chars
            mocked_file_contains_cl_specific_chars.return_value = True

            fix_cl_specific_chars(self.config)

            mocked_apply_fix_to_cl_compile_commands.assert_called_once_with(
                self.config.actual_sync_json)

    def test_suppress_files_in_compile_commands(self):
        """Tests suppress_files_in_compile_commands()"""
        with patch.object(qac_populate_module,
                          'suppress_file_in_static_list_s') \
            as mocked_suppress_file_in_static_list_s:

            # helper_suppress_file_list_s was not set
            self.config.helper_suppress_file_list_s = ''

            suppress_files_in_compile_commands(self.config)

            mocked_suppress_file_in_static_list_s.assert_not_called()

            # helper_suppress_file_list_s was set
            helper_suppress_file_list_s = 'filepath'
            self.config.helper_suppress_file_list_s = \
                helper_suppress_file_list_s

            suppress_files_in_compile_commands(self.config)

            mocked_suppress_file_in_static_list_s.\
                assert_called_once_with(
                    self.config.actual_sync_json,
                    helper_suppress_file_list_s,
                    self.config.actual_sync_json
                )

    def test_populate_files_to_qac_project(self):
        """Test populate_files_to_qac_project()"""
        with patch.object(qac_populate_module, 'qac_commands') \
            as mocked_qac_commands, \
            patch.object(qac_populate_module,
                         'check_if_return_code_in_skip_list') \
                as mocked_check_if_return_code_in_skip_list:
            return_code = 0
            message = ''
            mocked_qac_commands.sync_project_json.return_value = [
                message, return_code
            ]
            mocked_qac_commands.sync_project_build_log.return_value = [
                message, return_code
            ]
            mocked_qac_commands.sync_project_monitor.return_value = [
                message, return_code
            ]

            # sync_type was set to JSON
            self.config.sync_type = 'JSON'
            populate_files_to_qac_project(self.config)

            mocked_qac_commands.sync_project_json.assert_called_once_with(
                self.config)
            mocked_check_if_return_code_in_skip_list.assert_called_once_with(
                self.config, return_code,
                PROJECT_SYNCHRONIZATION_FAILED_MESSAGE, RC_SYNC_ERROR)

            mocked_qac_commands.sync_project_build_log.assert_not_called()
            mocked_qac_commands.sync_project_monitor.assert_not_called()

            # reset mocks
            mocked_qac_commands.reset_mock()
            mocked_check_if_return_code_in_skip_list.reset_mock()

            # sync_type was set to BUILD_LOG
            self.config.sync_type = 'BUILD_LOG'
            populate_files_to_qac_project(self.config)

            mocked_qac_commands.sync_project_build_log.assert_called_once_with(
                self.config)
            mocked_check_if_return_code_in_skip_list.assert_called_once_with(
                self.config, return_code,
                PROJECT_SYNCHRONIZATION_FAILED_MESSAGE, RC_SYNC_ERROR)

            mocked_qac_commands.sync_project_json.assert_not_called()
            mocked_qac_commands.sync_project_monitor.assert_not_called()

            # reset mocks
            mocked_qac_commands.reset_mock()
            mocked_check_if_return_code_in_skip_list.reset_mock()

            # sync_type was set to MONITOR
            self.config.sync_type = 'MONITOR'
            populate_files_to_qac_project(self.config)

            mocked_qac_commands.sync_project_monitor.assert_called_once_with(
                self.config)
            mocked_check_if_return_code_in_skip_list.assert_called_once_with(
                self.config, return_code,
                PROJECT_SYNCHRONIZATION_FAILED_MESSAGE, RC_SYNC_ERROR)

            mocked_qac_commands.sync_project_json.assert_not_called()
            mocked_qac_commands.sync_project_build_log.assert_not_called()

    def test_remove_files_from_qac_project(self):
        """Tests remove_files_from_qac_project()"""
        with patch.object(qac_populate_module, 'qac_commands') \
            as mocked_qac_commands, \
            patch.object(qac_populate_module, 'write_lines_to_file'), \
            patch.object(qac_populate_module, 'makedirs'):

            _via_file = path.join(self.config.via_path, 'remove_file_list.via')
            mocked_qac_commands.remove_files_from_project.return_value = \
                ['', 0]
            # helper_remove_file_list is not set
            self.config.helper_remove_file_list = ''
            remove_files_from_qac_project(self.config)

            mocked_qac_commands.remove_files_from_project.assert_not_called()

            # helper_remove_file_list is set
            self.config.helper_remove_file_list = 'file'
            remove_files_from_qac_project(self.config)
            mocked_qac_commands.remove_files_from_project.\
                assert_called_once_with(
                    self.config, _via_file)
            mocked_qac_commands.remove_files_from_project.reset_mock()

            # return code is non-zero
            mocked_qac_commands.remove_files_from_project.return_value = \
                ['', 2]
            remove_files_from_qac_project(self.config)
            mocked_qac_commands.remove_files_from_project.\
                assert_called_once_with(
                    self.config, _via_file)

    def test_populate(self):
        """Tests populate()"""
        with patch.object(qac_populate_module,
                          'ensure_qac_project_directory_tree_created') \
                as mocked_qac_directory_tree, \
            patch.object(qac_populate_module,
                         'retrieve_validate_baseline_file') \
                    as mocked_retrieve_validate_baseline_file, \
            patch.object(
                qac_populate_module,
                'generate_project_populating_input_file') \
                as mocked_generate_populating_input_file, \
            patch.object(
                qac_populate_module, 'filter_project_populating_input_file') \
                as mocked_filter_populating_input_file, \
            patch.object(qac_populate_module, 'set_baseline') \
                as mocked_set_baseline, \
            patch.object(qac_populate_module,
                         'populate_files_to_qac_project') \
                as mocked_populate_files_to_qac_project, \
            patch.object(qac_populate_module,
                         'remove_files_from_qac_project') \
                as mocked_remove_files_from_qac_project:

            qac_populate_module.populate(self.config)

            mocked_qac_directory_tree.assert_called_once_with(self.config)
            mocked_retrieve_validate_baseline_file.assert_called_once_with(
                self.config)
            mocked_generate_populating_input_file.assert_called_once_with(
                self.config)
            mocked_filter_populating_input_file.assert_called_once_with(
                self.config)
            mocked_set_baseline.assert_called_once_with(self.config)
            mocked_populate_files_to_qac_project.assert_called_once_with(
                self.config)
            mocked_remove_files_from_qac_project.assert_called_once_with(
                self.config)

    @patch('swq.qac.populate.QacVersion')
    def test_set_compiler_extra_options(self, mock_qac_version):
        """Test set_compiler_extra_options"""
        self.config.compiler_extra_options = [{
            'target': ['option1', 'option2']
        }]
        self.config.cli_version_string = '2021.2'
        mock_qac_version.return_value.major_minor.return_value = (2021, 2)

        with patch('swq.qac.populate.path') as mock_path, \
             patch('swq.qac.populate.open_t') as mock_open_t, \
             patch('swq.qac.qac_commands.project_files') as mock_project_files:

            qac_populate_module.set_compiler_extra_options(
                self.config)

            self.config.mock_qac_version = '2022.1'
            self.config.qac_modules = ['module1', 'module2']

            mock_qac_version.return_value.major_minor.return_value = (2022, 1)

            mock_path.assert_not_called()
            mock_open_t.assert_not_called()
            mock_project_files.assert_not_called()

            compiler_options = [
                "%s\n" % option
                for option in self.config.compiler_extra_options[0]['target']
            ]
            mock_path.join.return_value = 'options-0.lst'
            mock_open_t().__enter__().writelines.return_value = None
            qac_populate_module.set_compiler_extra_options(self.config)

            mock_path.join.assert_called_with(self.config.analysis_path,
                                              'options-0.lst')
            mock_open_t().__enter__().writelines.assert_called_with(
                compiler_options)

            expected_calls = [
                mock.call(self.config, 'module1', 'options-0.lst', 'target'),
                mock.call(self.config, 'module2', 'options-0.lst', 'target')
            ]
            mock_project_files.assert_has_calls(expected_calls)
