# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_qac_commands.py
# ----------------------------------------------------------------------------
""" Tests for qac/qac_commands.py """

import os

from unittest import TestCase, mock
from unittest.mock import patch
from swq.common.command.command_runner import ProcessOptions
from swq.qac import qac_commands, qac_utils
from swq.common.constants import IS_WINDOWS


def _noop(argument):
    return argument


# pylint: disable=too-many-public-methods
@patch('swq.qac.qac_commands.run_command')
class TestQacCommands(TestCase):
    """ TestQacCommands class """
    def setUp(self):
        self.config = mock.Mock(
            qacli='qacli',
            qagui='qagui',
            qac_logging_level=None,
            qac_project_path='qac/project/path',
            analyze_params=None,
            project_root='/project_root',
            project_reports_path='reports/',
            disable_optimization=False,
            optimization='--optimize',
            helper_remove_file_list='file',
            sync_build_command='build.bat',
            analyze_file=None,
            project_sync_path_blacklist=None,
            qav_project_name='test',
            qav_project_snapshot='test',
            qav_upload_source='source',
            qav_server_url='localhost',
            qav_username='user',
            qav_password='password',
            ncf_file=mock.MagicMock(),
            get_absolute_path_or_relative_to_project_root=_noop,
            build_log_file=None,
            sync_json_file=None,
            target_baseline_filepath='target/baseline/path',
            qacli_view_extra_args=[],
            qacli_view_ignore_failures=False,
            actual_analyze_list='path/to/actual/analyze_list.txt',
            reuse_analyze_list=False,
            analyze_list=None)
        self.fast_fail = True
        self.build_shell = False
        self.use_logger = True
        self.silent = False
        self.output_filepath = None
        self.cwd = None

        self.config.ncf_file.get_result_filepath.return_value = 'ncf_file.ncf'

    def _assert_command_is_run_with_default_parameters(self, mock_run_command,
                                                       command):
        mock_run_command.assert_called_with(command)

    def test_set_license_server(self, mock_run_command):
        """ Test set_license_server """
        server_url = 'localhost'
        command = [
            self.config.qacli, 'admin', '--set-license-server', server_url
        ]
        qac_commands.set_license_server(self.config, server_url)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

    def test_list_license_server(self, mock_run_command):
        """ Test list_license_server """
        command = [self.config.qacli, 'admin', '--list-license-servers']
        qac_commands.list_license_server(self.config)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

    def test_check_license_server(self, mock_run_command):
        """ Test check_license_server """
        command = [self.config.qacli, 'admin', '--check-license']
        qac_commands.check_license_server(self.config)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

    def test_set_debug_level(self, mock_run_command):
        """ Test set_debug_level """
        self.config.qac_logging_level = "ERROR"
        command = [
            self.config.qacli, 'admin', '--debug-level',
            self.config.qac_logging_level
        ]
        qac_commands.set_debug_level(self.config)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

    def test_analyze_file(self, mock_run_command):
        """ Test analyze_file """
        self.fast_fail = False
        filepath = 'non/existing/path'
        output_log_file = 'output.csv'

        process_options = ProcessOptions(fail_fast=False,
                                         cwd=self.config.project_root)

        self.config.analyze_params = '--file-based-analysis'
        command = "{} analyze -P {} --output-progress {} {} {}".format(
            self.config.qacli, self.config.qac_project_path, output_log_file,
            self.config.analyze_params, filepath)
        qac_commands.analyze_file(self.config, filepath, output_log_file)
        self.cwd = self.config.project_root

        mock_run_command.assert_called_once_with(command, process_options)

    def test_set_default_config(self, mock_run_command):
        """ Test set_default_config """
        command = [
            self.config.qacli, 'admin', '--qaf-project',
            self.config.qac_project_path, '--set-default-config', '--config',
            'Initial'
        ]
        qac_commands.set_default_config(self.config)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

    def test_set_source_code_root(self, mock_run_command):
        """ Test set_source_code_root """
        command = [
            self.config.qacli, 'admin', '--qaf-project',
            self.config.qac_project_path, '--set-source-code-root',
            self.config.project_root
        ]
        qac_commands.set_source_code_root(self.config)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

    def test_list_config_files(self, mock_run_command):
        """ Test list_config_files """
        command = [
            self.config.qacli, 'admin', '--qaf-project',
            self.config.qac_project_path, '--list-config-files'
        ]
        qac_commands.list_config_files(self.config)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

    @patch('swq.qac.qac_commands.cpu_count')
    def test_export_report(self, mock_cpu_count, mock_run_command):
        """ Test export_report """
        mock_cpu_count.return_value = 4
        report_type = 'MDR'
        parallel = False
        ignore_dependencies = False
        command = [
            self.config.qacli, 'report', '-P', self.config.qac_project_path,
            '--type', report_type
        ]
        qac_commands.export_report(self.config,
                                   report_type,
                                   parallel=parallel,
                                   ignore_dependencies=ignore_dependencies)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

        parallel = True
        ignore_dependencies = False
        command = [
            self.config.qacli, 'report', '-j', '4', '-P',
            self.config.qac_project_path, '--type', report_type
        ]
        qac_commands.export_report(self.config,
                                   report_type,
                                   parallel=parallel,
                                   ignore_dependencies=ignore_dependencies)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

        ignore_dependencies = True
        command = [
            self.config.qacli, 'report', '--ignore', '-j', '4', '-P',
            self.config.qac_project_path, '--type', report_type
        ]
        qac_commands.export_report(self.config,
                                   report_type,
                                   parallel=parallel,
                                   ignore_dependencies=ignore_dependencies)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

        self.config.reuse_analyze_list = False
        self.config.analyze_list = 'path/to/analyze_list.txt'
        command = [
            self.config.qacli, 'report', '--ignore', '-j', '4', '-P',
            self.config.qac_project_path, '--type', report_type,
            '--files', self.config.analyze_list
        ]
        qac_commands.export_report(self.config,
                                   report_type,
                                   parallel=parallel,
                                   ignore_dependencies=ignore_dependencies)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

        self.config.reuse_analyze_list = True
        self.config.analyze_list = 'path/to/analyze_list.txt'
        command = [
            self.config.qacli, 'report', '--ignore', '-j', '4', '-P',
            self.config.qac_project_path, '--type', report_type,
            '--files', self.config.actual_analyze_list
        ]
        qac_commands.export_report(self.config,
                                   report_type,
                                   parallel=parallel,
                                   ignore_dependencies=ignore_dependencies)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

    def test_set_up_project(self, mock_run_command):
        """ Test set_up_project """
        compiler_list = '--gcc'
        appendix = ['appendix']
        command = [
            self.config.qacli, 'admin', '--qaf-project-config', '-P',
            self.config.qac_project_path, compiler_list, appendix[0]
        ]
        qac_commands.set_up_project(self.config, compiler_list, appendix)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

    def test_export_project_summary(self, mock_run_command):
        """ Test export_project_summary """
        self.fast_fail = False
        with patch.object(qac_utils, 'has_summary_export') as \
                mock_has_summary_export:
            mock_has_summary_export.return_value = False
            command = [
                self.config.qacli, 'view', '--qaf-project',
                self.config.qac_project_path, '-m', 'XML', '-o',
                self.config.project_reports_path
            ]
            qac_commands.export_project_summary(self.config)

            process_options = ProcessOptions(silent=True,
                                             use_logger=False,
                                             cwd=self.config.project_root,
                                             fail_fast=False)
            mock_run_command.assert_called_once_with(command, process_options)
            mock_run_command.reset_mock()

            mock_has_summary_export.return_value = True
            command = [
                self.config.qacli, 'view', '--qaf-project',
                self.config.qac_project_path, '-t', 'SUMMARY', '-m', 'XML',
                '-o', self.config.project_reports_path
            ]
            qac_commands.export_project_summary(self.config)

            mock_run_command.assert_called_once_with(command, process_options)

    def test_export_formatted_project_analysis(self, mock_run_command):
        """ Test export_formatted_project_analysis """
        process_options = ProcessOptions(silent=True,
                                         use_logger=False,
                                         cwd=self.config.project_root,
                                         fail_fast=False)
        format_sequence = [
            '%u', '%F', '%l', '%c', '%p:%N', '\\"%t\\"', '%Y', '%S',
            '\\"%j\\"', '\\"%G\\"', '\\"%r\\"'
        ]
        command = [
            self.config.qacli, 'view', '--qaf-project',
            self.config.qac_project_path, '--suppressed-messages', '--rules',
            '--medium', 'STDOUT', '--format', ','.join(format_sequence)
        ]
        qac_commands.export_formatted_project_analysis(self.config)
        self.cwd = self.config.project_root
        mock_run_command.assert_called_once_with(command, process_options)

    def test_export_native_html_report(self, mock_run_command):
        """ Test export_native_html_report """
        process_options = ProcessOptions(fail_fast=False,
                                         use_logger=False,
                                         silent=True,
                                         cwd=self.config.project_root)
        command = [
            self.config.qacli, 'view', '--qaf-project',
            self.config.qac_project_path, '-a', '-n', '-m', 'HTML', '-o',
            self.config.project_diagnostics_path
        ]
        qac_commands.export_native_html_report(self.config)
        mock_run_command.assert_called_once_with(command, process_options)
        mock_run_command.reset_mock()

        self.config.reuse_analyze_list = True
        self.config.analyze_list = 'analyze/list.txt'
        command = [
            self.config.qacli, 'view', '--qaf-project',
            self.config.qac_project_path, '-a', '-n', '-m', 'HTML', '-o',
            self.config.project_diagnostics_path, '--files',
            self.config.actual_analyze_list
        ]
        qac_commands.export_native_html_report(self.config)
        mock_run_command.assert_called_once_with(command, process_options)
        mock_run_command.reset_mock()

        self.config.reuse_analyze_list = False
        self.config.analyze_list = 'analyze/list.txt'
        command = [
            self.config.qacli, 'view', '--qaf-project',
            self.config.qac_project_path, '-a', '-n', '-m', 'HTML', '-o',
            self.config.project_diagnostics_path, '--files',
            self.config.analyze_list
        ]
        qac_commands.export_native_html_report(self.config)
        mock_run_command.assert_called_once_with(command, process_options)
        mock_run_command.reset_mock()

        self.config.reuse_analyze_list = False
        self.config.analyze_list = None
        self.config.analyze_file = 'path/file.cpp'
        command = [
            self.config.qacli, 'view', '--qaf-project',
            self.config.qac_project_path, '-a', '-n', '-m', 'HTML', '-o',
            self.config.project_diagnostics_path, self.config.analyze_file
        ]
        qac_commands.export_native_html_report(self.config)
        mock_run_command.assert_called_once_with(command, process_options)

    def test_qac_suppress(self, mock_run_command):
        """ Test qac_suppress """
        process_options = ProcessOptions(fail_fast=False,
                                         cwd=None,
                                         use_logger=True,
                                         silent=False,
                                         shell=False,
                                         output_filepath=None)
        module = 'module_name'
        filepath = 'path/to/file'
        command = [
            self.config.qacli, 'pprops', '--qaf-project',
            self.config.qac_project_path, '-c', module, '-O', filepath,
            '--set-options'
        ]
        qac_commands.qac_suppress(self.config, module, filepath)

        mock_run_command.assert_called_once_with(command, process_options)

    def test_sync_project_json(self, mock_run_command):
        """ Test sync_project_json """
        process_options = ProcessOptions(fail_fast=False)
        self.config.actual_sync_json = 'path/to/file'

        command_with_optimization = [
            self.config.qacli, 'sync', '--qaf-project',
            self.config.qac_project_path, self.config.optimization, '--type',
            'JSON', self.config.actual_sync_json
        ]

        command_without_optimization = [
            self.config.qacli, 'sync', '--qaf-project',
            self.config.qac_project_path, '--type', 'JSON',
            self.config.actual_sync_json
        ]
        qac_commands.sync_project_json(self.config)
        mock_run_command.assert_called_once_with(command_with_optimization,
                                                 process_options)
        mock_run_command.reset_mock()

        self.config.disable_optimization = True
        qac_commands.sync_project_json(self.config)
        mock_run_command.assert_called_once_with(command_without_optimization,
                                                 process_options)

    def test_sync_project_build_log(self, mock_run_command):
        """ Test sync_project_build_log """
        process_options = ProcessOptions(fail_fast=False)
        self.config.actual_build_log = 'path/to/file'
        command_with_optimization = [
            self.config.qacli, 'sync', '--qaf-project',
            self.config.qac_project_path, self.config.optimization, '--type',
            'BUILD_LOG', self.config.actual_build_log
        ]
        command_without_optimization = [
            self.config.qacli, 'sync', '--qaf-project',
            self.config.qac_project_path, '--type', 'BUILD_LOG',
            self.config.actual_build_log
        ]
        qac_commands.sync_project_build_log(self.config)
        mock_run_command.assert_called_once_with(command_with_optimization,
                                                 process_options)
        mock_run_command.reset_mock()

        self.config.disable_optimization = True
        qac_commands.sync_project_build_log(self.config)
        mock_run_command.assert_called_once_with(command_without_optimization,
                                                 process_options)

    def test_remove_files_from_project(self, mock_run_command):
        """ Test remove_files_from_project """
        process_options = ProcessOptions(fail_fast=False,
                                         cwd=self.config.project_root)
        _via_file = 'remove_file_list.via'
        command = [
            self.config.qacli, 'admin', '--qaf-project',
            self.config.qac_project_path, '-D', _via_file
        ]

        qac_commands.remove_files_from_project(self.config, _via_file)
        mock_run_command.assert_called_once_with(command, process_options)

    def test_sync_project_monitor(self, mock_run_command):
        """ Test sync_project_monitor """
        process_options = ProcessOptions(fail_fast=False,
                                         cwd=self.config.project_root)
        command = [
            self.config.qacli, 'sync', '--qaf-project',
            self.config.qac_project_path, '--optimize', '--type', 'MONITOR',
            self.config.sync_build_command
        ]
        qac_commands.sync_project_monitor(self.config)
        mock_run_command.assert_called_once_with(command, process_options)

    def test_s101_gen(self, mock_run_command):
        """ Test s101_gen """
        command = [
            self.config.qacli, 'upload', '--qaf-project',
            self.config.qac_project_path, '--s101-upload', '--upload-location',
            os.path.join(self.config.qac_project_path, "s101")
        ]
        qac_commands.s101_gen(self.config)
        mock_run_command.assert_called_once_with(command)

    def test_list_components(self, mock_run_command):
        """ Test list_components """
        command = [
            self.config.qacli, 'pprops', '--qaf-project',
            self.config.qac_project_path, '--list-components'
        ]
        qac_commands.list_components(self.config)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

    def test_vscode_output(self, mock_run_command):
        """ Test vscode_output """
        process_options = ProcessOptions(fail_fast=False,
                                         use_logger=False,
                                         cwd=self.config.project_root)

        command = [
            self.config.qacli, 'view', '--qaf-project',
            self.config.qac_project_path, '--format', '%F:%l:%c: %p-%N-%r %t',
            '-m', 'STDOUT'
        ]
        qac_commands.vscode_output(self.config)
        mock_run_command.assert_called_once_with(command, process_options)
        mock_run_command.reset_mock()

        self.config.analyze_list = 'analyze_list.txt'
        self.config.analyze_file = 'file'
        command = [
            self.config.qacli, 'view', '--qaf-project',
            self.config.qac_project_path, '--format', '%F:%l:%c: %p-%N-%r %t',
            '-m', 'STDOUT', '--files', self.config.actual_analyze_list
        ]
        qac_commands.vscode_output(self.config)
        mock_run_command.assert_called_once_with(command, process_options)
        mock_run_command.reset_mock()

        self.config.analyze_list = None
        command = [
            self.config.qacli, 'view', '--qaf-project',
            self.config.qac_project_path, '--format', '%F:%l:%c: %p-%N-%r %t',
            '-m', 'STDOUT', self.config.analyze_file
        ]
        qac_commands.vscode_output(self.config)
        mock_run_command.assert_called_once_with(command, process_options)

    def test_setup_baseline(self, mock_run_command):
        """ Test setup_baseline """
        baseline_path = 'some/path'
        command = [
            self.config.qacli, 'baseline', '-P', self.config.qac_project_path,
            '--baseline-type', 'LOCAL', '--set-baseline', '--local-source',
            baseline_path
        ]
        self.config.local_baseline_cache_filepath = baseline_path

        qac_commands.setup_baseline(self.config, baseline_path)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

    def test_create_baseline(self, mock_run_command):
        """ Test create_baseline """
        command = [
            self.config.qacli, 'baseline', '-P', self.config.qac_project_path,
            '--baseline-type', 'LOCAL', '--generate-baseline'
        ]
        qac_commands.create_baseline(self.config)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

    def test_apply_sync_filter(self, mock_run_command):
        """ Test apply_sync_filter """
        sync_filter = 'filter'
        command = [
            self.config.qacli, 'pprops', '--qaf-project',
            self.config.qac_project_path, '--sync-setting', 'FILE_FILTER',
            '--set', sync_filter
        ]
        qac_commands.apply_sync_filter(self.config, sync_filter)
        mock_run_command.assert_called_once_with(command)

    def test_apply_path_blacklist(self, mock_run_command):
        """ Test apply_path_blacklist """
        module = 'module_name'
        analysis_filters_file = 'filter_file'
        toolchain = 'C'
        command = [
            self.config.qacli, 'pprops', '--qaf-project',
            self.config.qac_project_path, '-c', module, '-O',
            analysis_filters_file, '--set-options', '--toolchain', toolchain
        ]
        qac_commands.apply_path_blacklist(self.config, module,
                                          analysis_filters_file, toolchain)
        mock_run_command.assert_called_once_with(command)

    def test_apply_sync_settings(self, mock_run_command):
        """ Test apply_sync_settings """
        sync_option = 'INCLUDE_PATH'
        option = '-isystem'
        command = [
            self.config.qacli, 'pprops', '-P', self.config.qac_project_path,
            '--sync-setting', sync_option, '--set', option
        ]
        qac_commands.apply_sync_settings(self.config, sync_option, option)
        mock_run_command.assert_called_once_with(command)

    def test_build_project_with_and_without_shell(self, mock_run_command):
        """ Test build_project_with_shell and build_project_without_shell"""
        with patch('os.chdir'):
            self.config.project_sync_path_blacklist = ["some/path"]
            qac_commands.build_project_with_shell(self.config)
            process_options = ProcessOptions(fail_fast=False,
                                             shell=True,
                                             cwd=self.config.project_root)
            mock_run_command.assert_called_once_with(
                self.config.sync_build_command, process_options)
            mock_run_command.reset_mock()

            qac_commands.build_project_without_shell(self.config)
            process_options = ProcessOptions(fail_fast=False,
                                             shell=False,
                                             cwd=self.config.project_root)
            mock_run_command.assert_called_once_with(
                self.config.sync_build_command, process_options)

    def test_launch_gui(self, mock_run_command):
        """ Test launch_gui """
        command = [
            self.config.qagui, "--qaf-project", self.config.qac_project_path
        ]
        if IS_WINDOWS:
            command = [
                self.config.qagui, '--qaf-project',
                self.config.qac_project_path
            ]
        with patch('swq.qac.qac_commands.Popen') \
                as mock_popen:
            qac_commands.launch_gui(self.config)
            mock_popen.assert_called_once_with(command)
            mock_run_command.assert_not_called()

    def test_upload_qaf_project(self, mock_run_command):
        """ Test upload_qaf_project """
        process_options = ProcessOptions(fail_fast=False)
        command = [
            self.config.qacli, "upload", "--qaf-project",
            self.config.qac_project_path, "--qav-upload", "--upload-project",
            self.config.qav_project_name, "--snapshot-name",
            self.config.qav_project_snapshot, "--upload-source",
            self.config.qav_upload_source, "--url", self.config.qav_server_url,
            "--username", self.config.qav_username, "--password",
            self.config.qav_password
        ]

        qac_commands.upload_qaf_project(self.config)
        mock_run_command.assert_called_once_with(command, process_options)

    def test_cli_version(self, mock_run_command):
        """ Test cli_version """
        command = [self.config.qacli, '--version']

        qac_commands.cli_version(self.config)
        mock_run_command.assert_called_once_with(command)

    def test_cli_config_folder(self, mock_run_command):
        """ Test cli_config_folder """
        process_options = ProcessOptions(fail_fast=False)
        command = [self.config.qacli, 'admin', '--get-user-data-location']
        qac_commands.cli_config_folder(self.config)
        mock_run_command.assert_called_once_with(command, process_options)

    def test_set_namerule_config(self, mock_run_command):
        """ Test set_namerule_config """
        command = [
            self.config.qacli, 'pprops', '--qaf-project',
            self.config.qac_project_path, '-c', 'namecheck-2.0.0', '-T', 'C++',
            '-o', 'nrf', '--set',
            self.config.ncf_file.get_result_filepath()
        ]
        qac_commands.set_namerule_config(self.config)
        self._assert_command_is_run_with_default_parameters(
            mock_run_command, command)

    def test_setup_c_as_cpp_extensions(self, mock_run_command):
        """ Test setup_c_as_cpp_extensions """
        extensions = '.c'
        language = 'C'
        command = [
            self.config.qacli, 'admin', '--qaf-project',
            self.config.qac_project_path, '--target-language', language,
            '--remove-source-extension', extensions
        ]
        qac_commands.setup_c_as_cpp_extensions(self.config)
        mock_called_commands = []
        for call in mock_run_command.call_args_list:
            args, _ = call
            mock_called_commands.append(args[0])
        self.assertIn(command, mock_called_commands)

    def test_export_diagnostics(self, mock_run_command):
        """ Test export_diagnostics """
        process_options = ProcessOptions(fail_fast=False,
                                         cwd=self.config.project_root)

        command = [
            self.config.qacli, 'view', '--qaf-project',
            self.config.qac_project_path, '--suppressed-messages', '-m', 'XML',
            '-o', self.config.project_diagnostics_path, '--xml-format',
            f'{qac_commands.DIAG_XML_FORMAT_SEQUENCE}', '--format', ''
        ]

        qac_commands.export_diagnostics(self.config)
        mock_run_command.assert_called_once_with(command, process_options)
        mock_run_command.reset_mock()

        self.config.qacli_view_ignore_failures = True
        qac_commands.export_diagnostics(self.config)
        mock_run_command.assert_called_once_with(command, process_options)

    def test_export_diagnostics_partial(self, mock_run_command):
        """ Test export_diagnostics for specified files"""
        process_options = ProcessOptions(fail_fast=False,
                                         cwd=self.config.project_root)

        self.config.reuse_analyze_list = True
        self.config.analyze_list = 'path/to/analyze_list.txt'
        command = [
            self.config.qacli, 'view', '--qaf-project',
            self.config.qac_project_path, '--suppressed-messages', '-m', 'XML',
            '-o', self.config.project_diagnostics_path, '--xml-format',
            f'{qac_commands.DIAG_XML_FORMAT_SEQUENCE}', '--format', '',
            '--files', self.config.actual_analyze_list
        ]

        qac_commands.export_diagnostics(self.config)
        mock_run_command.assert_called_once_with(command, process_options)
        mock_run_command.reset_mock()

        self.config.reuse_analyze_list = False
        self.config.analyze_list = 'path/to/analyze_list.txt'
        command = [
            self.config.qacli, 'view', '--qaf-project',
            self.config.qac_project_path, '--suppressed-messages', '-m', 'XML',
            '-o', self.config.project_diagnostics_path, '--xml-format',
            f'{qac_commands.DIAG_XML_FORMAT_SEQUENCE}', '--format', '',
            '--files', self.config.analyze_list
        ]

        qac_commands.export_diagnostics(self.config)
        mock_run_command.assert_called_once_with(command, process_options)
        mock_run_command.reset_mock()

        self.config.reuse_analyze_list = False
        self.config.analyze_list = None
        self.config.analyze_file = 'analyze/file.cpp'
        command = [
            self.config.qacli, 'view', '--qaf-project',
            self.config.qac_project_path, '--suppressed-messages', '-m', 'XML',
            '-o', self.config.project_diagnostics_path, '--xml-format',
            f'{qac_commands.DIAG_XML_FORMAT_SEQUENCE}', '--format', '',
            self.config.analyze_file
        ]

        qac_commands.export_diagnostics(self.config)
        mock_run_command.assert_called_once_with(command, process_options)
        mock_run_command.reset_mock()
