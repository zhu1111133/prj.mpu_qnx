# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: shared_mocks.py
# ----------------------------------------------------------------------------
"""Module with mocked QAC commands and config"""

from os import path
from unittest import mock
from collections import namedtuple

from swq.common.command.command_runner import ProcessOptions


# pylint: disable=R0902,R0903
class SharedMocks():
    """Class with mocked SCA Tools config and
    QAC commands"""
    def __init__(self):
        self.source_root = 'source/root'
        self.config = mock.Mock(
            qacli='qacli',
            license_servers=[
                "5065@rb-lic-rlm-prqa-gl.de.bosch.com",
                "5065@rb-lic-rlm-prqa-cc.de.bosch.com",
                "5065@rb-lic-rlm-prqa2.de.bosch.com"
            ],
            verbose=True,
            max_parallel_workers=8,
            qac_logging_level='ERROR',
            compiler_list=['gcc', 'msvc'],
            qac_modules=['qacpp-4.5.0'],
            module_toolchain='C_CPP',
            acf_file=mock.MagicMock(get_result_filepath=mock.Mock(
                return_value='config/acf.xml')),
            vcf_file='vcf.file',
            via_path='path/to/via',
            ncf_file=mock.MagicMock(get_result_filepath=mock.Mock(
                return_value='config/ncf.xml')),
            rcf_file=mock.MagicMock(get_result_filepath=mock.Mock(
                return_value='config/rcf.xml')),
            user_messages=mock.MagicMock(get_result_filepath=mock.Mock(
                return_value='messages.xml')),
            project_root='/path/to/project',
            custom_help_path='/custom_help',
            qac_project_path='qac/project/path',
            qacli_post_create_commands=[
                'post-create --foo 1', 'post-create --bar 2'
            ],
            c_files_analyzed_as_c=False,
            qac_sync_settings_include_path=['-isystem'],
            project_sync_path_blacklist=['foo/bar'],
            qac_analysis_path_blacklist=['foo/bar'],
            analysis_filter_filepath='analysis_filter.txt',
            helper_suppress_c_header=True,
            helper_suppress_file_list_a=['foo'],
            sync_type='JSON',
            sync_build_command='build.sh',
            sync_build_log_file='compile_commands.json',
            use_python_build_shell=False,
            target_baseline_folder='path/to/baseline',
            actual_sync_json='compile_commands.json',
            actual_build_log='build_log.txt',
            helper_remove_file_list=['a.cpp', 'b.cpp'],
            analyze_params="analyze_params",
            analyze_file="path/to/analyze_file",
            qacli_view_extra_args=["ExtraArg"],
            helper_create_baseline=True,
            use_vscode_integration=True,
            analysis_path="path/to/analysis",
            qac_log_path="path/to/log/dirs",
            actual_analyze_list="actual/analyze/file",
            reuse_analyze_list=False,
            analyze_list="path/to/analyzelist",
            compiler_extra_options=[{
                "target": ["option"]
            }])

    def get_mocked_calls(self):
        """Method which returns list of calls for
        testing QAC commands"""
        _vscode_output_common = [
            self.config.qacli, 'view', '--qaf-project',
            self.config.qac_project_path, '--format', '%F:%l:%c: %p-%N-%r %t',
            '-m'
        ]
        _output_log_fn = "output_log_filename"
        _source_root = '${PROJECT_ROOT}' + self.source_root
        _via_file = path.join(self.config.via_path, 'suppress_h.via')
        _remove_file_list = path.join(self.config.via_path,
                                      'remove_file_list.via')
        _compiler_options_filepath = path.join(self.config.analysis_path,
                                               'options-0.lst')
        _compiler_extra_options_target = list(
            self.config.compiler_extra_options[0].keys())[0]
        _mocked_calls_mapping = {
            "set_debug_level": [
                mock.call([
                    self.config.qacli, 'admin', '--debug-level',
                    self.config.qac_logging_level
                ])
            ],
            "create_qac_project": [
                mock.call(self.config.qacli +
                          ' admin --qaf-project-config -P ' +
                          self.config.qac_project_path + ' --cct ' +
                          self.config.compiler_list[0] + ' --cct ' +
                          self.config.compiler_list[1] + ' --acf ' +
                          self.config.acf_file.get_result_filepath() +
                          ' --rcf ' +
                          self.config.rcf_file.get_result_filepath() +
                          ' --vcf ' + self.config.vcf_file + ' --ncf ' +
                          self.config.ncf_file.get_result_filepath() +
                          ' --user-messages ' +
                          self.config.user_messages.get_result_filepath())
            ],
            "set_license_server": [
                mock.call([
                    self.config.qacli, "admin", "--set-license-server",
                    server_url
                ]) for server_url in self.config.license_servers
            ],
            "list_license_servers": [
                mock.call(
                    [self.config.qacli, "admin", "--list-license-servers"])
            ],
            "check_license":
            [mock.call([self.config.qacli, "admin", "--check-license"])],
            "set_cpus": [
                mock.call([
                    self.config.qacli, 'admin', '--set-cpus',
                    self.config.max_parallel_workers
                ])
            ],
            "post_create_commands": [
                mock.call('{} {}'.format(self.config.qacli, command),
                          ProcessOptions(cwd=self.config.qac_project_path))
                for command in self.config.qacli_post_create_commands
            ],
            "set_default_config": [
                mock.call([
                    self.config.qacli, "admin", "--qaf-project",
                    self.config.qac_project_path, "--set-default-config",
                    "--config", "Initial"
                ])
            ],
            "set_source_root": [
                mock.call([
                    self.config.qacli, "admin", "--qaf-project",
                    self.config.qac_project_path, "--set-project-root",
                    "SOURCE_ROOT", "--path", _source_root, "--project-level"
                ])
            ],
            "setup_c_as_cpp_extensions": [
                mock.call([
                    self.config.qacli, 'admin', '--qaf-project',
                    self.config.qac_project_path, '--target-language', 'C',
                    '--remove-source-extension', '.c'
                ]),
                mock.call([
                    self.config.qacli, 'admin', '--qaf-project',
                    self.config.qac_project_path, '--target-language', 'C',
                    '--remove-source-extension', '.C'
                ]),
                mock.call([
                    self.config.qacli, 'admin', '--qaf-project',
                    self.config.qac_project_path, '--target-language', 'C++',
                    '--add-source-extension', '.c'
                ]),
                mock.call([
                    self.config.qacli, 'admin', '--qaf-project',
                    self.config.qac_project_path, '--target-language', 'C++',
                    '--add-source-extension', '.C'
                ]),
            ],
            "apply_sync_settings": [
                mock.call([
                    self.config.qacli, 'pprops', '-P',
                    self.config.qac_project_path, '--sync-setting',
                    'INCLUDE_PATH', '--set', option
                ]) for option in self.config.qac_sync_settings_include_path
            ],
            "apply_sync_filter": [
                mock.call([
                    self.config.qacli, "pprops", "--qaf-project",
                    self.config.qac_project_path, "--sync-setting",
                    "FILE_FILTER", "--set", sync_filter
                ]) for sync_filter in self.config.project_sync_path_blacklist
            ],
            "apply_path_blacklist": [
                mock.call([
                    self.config.qacli, "pprops", "--qaf-project",
                    self.config.qac_project_path, "-c", module, "-O",
                    self.config.analysis_filter_filepath, "--set-options",
                    "--toolchain", self.config.module_toolchain
                ]) for module in self.config.qac_modules
            ],
            "suppress_c_header": [
                mock.call([
                    self.config.qacli, "pprops", "--qaf-project",
                    self.config.qac_project_path, "-c", module, "-O",
                    _via_file, "--set-options"
                ], ProcessOptions(fail_fast=False))
                for module in self.config.qac_modules
            ],
            "suppress_file_in_static_list_a": [
                mock.call([
                    self.config.qacli, "pprops", "--qaf-project",
                    self.config.qac_project_path, "-c", module, "-O",
                    _via_file, "--set-options"
                ], ProcessOptions(fail_fast=False))
                for module in self.config.qac_modules
            ],
            "build_project_without_shell": [
                mock.call(
                    self.config.sync_build_command,
                    ProcessOptions(fail_fast=False,
                                   shell=False,
                                   cwd=self.config.project_root))
            ],
            "build_project_with_shell": [
                mock.call(
                    self.config.sync_build_command,
                    ProcessOptions(fail_fast=False,
                                   shell=True,
                                   cwd=self.config.project_root))
            ],
            "setup_baseline": [
                mock.call([
                    self.config.qacli, "baseline", "-P",
                    self.config.qac_project_path, "--baseline-type", "LOCAL",
                    "--set-baseline", "--local-source",
                    self.config.target_baseline_folder
                ])
            ],
            "sync_project_json": [
                mock.call([
                    self.config.qacli, 'sync', '--qaf-project',
                    self.config.qac_project_path, '--type', 'JSON',
                    self.config.actual_sync_json
                ], ProcessOptions(fail_fast=False))
            ],
            "sync_project_build_log": [
                mock.call([
                    self.config.qacli, 'sync', '--qaf-project',
                    self.config.qac_project_path, '--type', 'BUILD_LOG',
                    self.config.actual_build_log
                ], ProcessOptions(fail_fast=False))
            ],
            "sync_project_monitor": [
                mock.call([
                    self.config.qacli, 'sync', '--qaf-project',
                    self.config.qac_project_path, '--type', 'MONITOR',
                    self.config.sync_build_command
                ], ProcessOptions(fail_fast=False,
                                  cwd=self.config.project_root))
            ],
            "remove_files_from_project": [
                mock.call([
                    self.config.qacli, "admin", "--qaf-project",
                    self.config.qac_project_path, "-D", _remove_file_list
                ], ProcessOptions(cwd=self.config.project_root,
                                  fail_fast=False))
            ],
            "analyze_file": [
                mock.call(
                    "{} analyze -P {} --output-progress {} {} {}".format(
                        self.config.qacli, self.config.qac_project_path,
                        _output_log_fn, self.config.analyze_params,
                        self.config.analyze_file),
                    ProcessOptions(fail_fast=False,
                                   cwd=self.config.project_root))
            ],
            "analyze_whole_project": [
                mock.call(
                    "{} analyze -P {} --output-progress {} {} ".format(
                        self.config.qacli, self.config.qac_project_path,
                        _output_log_fn, self.config.analyze_params),
                    ProcessOptions(fail_fast=False,
                                   cwd=self.config.project_root))
            ],
            "create_baseline": [
                mock.call([
                    self.config.qacli, "baseline", "-P",
                    self.config.qac_project_path, "--baseline-type", "LOCAL",
                    "--generate-baseline"
                ])
            ],
            "vscode_output": [
                mock.call(
                    _vscode_output_common + [
                        'STDOUT', self.config.analyze_file,
                        *self.config.qacli_view_extra_args
                    ],
                    ProcessOptions(fail_fast=False,
                                   use_logger=False,
                                   cwd=self.config.project_root))
            ],
            "analyze_files_from_list": [
                mock.call(
                    "{} analyze -P {} --output-progress {} {} {}".format(
                        self.config.qacli, self.config.qac_project_path,
                        _output_log_fn, self.config.analyze_params,
                        '-F  {}'.format(self.config.actual_analyze_list)),
                    ProcessOptions(fail_fast=False,
                                   cwd=self.config.project_root))
            ],
            "vscode_output_analyze_list": [
                mock.call(
                    _vscode_output_common + [
                        'STDOUT', '--files', self.config.actual_analyze_list,
                        *self.config.qacli_view_extra_args
                    ],
                    ProcessOptions(fail_fast=False,
                                   use_logger=False,
                                   cwd=self.config.project_root))
            ],
            "vscode_output_empty_analyze_files": [
                mock.call(
                    _vscode_output_common +
                    ['STDOUT', *self.config.qacli_view_extra_args],
                    ProcessOptions(fail_fast=False,
                                   use_logger=False,
                                   cwd=self.config.project_root))
            ],
            "export_project_summary": [
                mock.call([
                    self.config.qacli,
                    'view',
                    '--qaf-project',
                    self.config.qac_project_path,
                    '-t',
                    'SUMMARY',
                    '-m',
                    'XML',
                    '-o',
                    self.config.project_reports_path,
                    *self.config.qacli_view_extra_args,
                ],
                          ProcessOptions(fail_fast=False,
                                         use_logger=False,
                                         silent=True,
                                         cwd=self.config.project_root))
            ],
            "enable_project_logging": [
                mock.call(
                    [self.config.qacli, 'log', '--project-logging', 'enable'])
            ],
            "project_files": [
                mock.call([
                    self.config.qacli, 'project', 'files', '-P',
                    self.config.qac_project_path, '-s', '-c', module, '-O',
                    _compiler_options_filepath, '--',
                    _compiler_extra_options_target
                ], ProcessOptions(cwd=self.config.project_root))
                for module in self.config.qac_modules
            ]
        }
        MockedCalls = namedtuple('MockedCalls', _mocked_calls_mapping.keys())
        mocked_calls = MockedCalls(**_mocked_calls_mapping)

        return mocked_calls
