# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_qac_create.py
# ----------------------------------------------------------------------------
"""Tests for qac/create.py"""

import os

from unittest import TestCase, mock
from unittest.mock import patch
from swq.qac import create as qac_create_module
from swq.qac.create import \
    configure_exclude_filter_for_module, \
    configure_exclude_filter_for_modules, \
    configure_exclude_filter_for_sync, configure_files_suppression, \
    create_qac_project, generate_analysis_filter_file, \
    link_custom_help_pages, link_help_pages_to_warnings, \
    link_qac_builtin_help_pages, qac_create, \
    run_post_create_qacli_commands, set_include_path_sync_setting, \
    configure_qac_project, qac_setup, rerun_failed_configuration_scripts


class TestQacCreate(TestCase):
    """Tests class for QAC Create"""
    def setUp(self):
        self.testdata_folder = os.path.join(os.path.dirname(__file__),
                                            'testdata')
        self.config = mock.Mock(
            baseline_dirpath='path/to/baseline/dir',
            target_baseline_folder='path/to/target/baseline/dir',
            sync_type='JSON',
            max_parallel_workers=0,
            compiler_list=['gcc', 'msvc'],
            qac_home_path='qac/home',
            acf_file=mock.Mock(),
            vcf_file='vcf.file',
            ncf_file=mock.Mock(),
            rcf_file=mock.Mock(),
            user_messages=mock.Mock(),
            custom_help_path='custom_help',
            compiler_extra_options=[])

    def test_qac_create_entypoint(self):
        """Tests qac_create()"""
        with patch.object(qac_create_module, 'qac_setup') \
                 as mocked_qac_setup, \
            patch.object(qac_create_module, 'populate') \
                    as mocked_populate:

            qac_create(self.config)

            mocked_qac_setup.assert_called_once_with(self.config)
            mocked_populate.assert_called_once_with(self.config)

    def test_qac_setup_entypoint(self):
        """Tests qac_setup()"""
        with patch.object(qac_create_module, 'configure_qac_software') \
                 as mocked_configure_qac_software, \
            patch.object(qac_create_module, 'prepare_directory_tree') \
                    as mocked_prepare_directory_tree, \
            patch.object(
                qac_create_module, 'verify_components_compatibility') \
                as mocked_verify_components_compatibility, \
            patch.object(
                qac_create_module, 'ensure_configuration_file_exists') \
                as mocked_ensure_configuration_file_exists, \
            patch.object(
                qac_create_module, 'link_help_pages_to_warnings') \
                as mocked_link_help_pages_to_warnings, \
            patch.object(qac_create_module, 'create_qac_project') \
                as mocked_create_qac_project, \
            patch.object(qac_create_module, 'configure_qac_project') \
                as mocked_configure_qac_project, \
            patch.object(qac_create_module, 'configure_files_suppression') \
                as mocked_configure_files_suppression, \
            patch.object(qac_create_module, 'run_post_create_qacli_commands') \
                as mocked_run_post_create_qacli_commands:

            qac_setup(self.config)

            mocked_configure_qac_software.assert_called_once_with(self.config)
            mocked_prepare_directory_tree.assert_called_once_with(self.config)
            mocked_verify_components_compatibility.assert_called_once_with(
                self.config)
            mocked_ensure_configuration_file_exists.assert_called_once_with(
                self.config)
            mocked_link_help_pages_to_warnings.\
                assert_called_once_with(self.config)
            mocked_create_qac_project.assert_called_once_with(self.config)
            mocked_configure_qac_project.assert_called_once_with(self.config)
            mocked_configure_files_suppression.assert_called_once_with(
                self.config)
            mocked_run_post_create_qacli_commands.assert_called_once_with(
                self.config)

    def test_create_qac_project(self):
        """Tests create_qac_project()"""
        with patch.object(qac_create_module, 'qac_commands') \
            as mocked_qac_commands, \
            patch.object(qac_create_module,
                         'rerun_failed_configuration_scripts') \
            as mocked_rerun:

            expected_qacli_compiler_options = \
                ' '.join('--cct {}'.format(compiler)
                         for compiler in self.config.compiler_list)

            expected_config_files_pair = \
                [('acf', self.config.acf_file.get_result_filepath()),
                 ('rcf', self.config.rcf_file.get_result_filepath()),
                 ('vcf', self.config.vcf_file),
                 ('ncf', self.config.ncf_file.get_result_filepath()),
                 ('user-messages',
                  self.config.user_messages.get_result_filepath())]

            cmd_output = 'test string'
            mocked_qac_commands.create_qac_project.return_value = (cmd_output,
                                                                   0)
            create_qac_project(self.config)

            mocked_qac_commands.create_qac_project.assert_called_once_with(
                self.config, expected_qacli_compiler_options,
                expected_config_files_pair)
            mocked_rerun.assert_called_once_with(self.config, cmd_output)

    @patch('swq.qac.qac_commands.run_with_qac_python')
    @patch('swq.qac.create.log_and_exit')
    def test_rerun_failed_configuration_scripts(self, exit_mock,
                                                run_with_mock):
        """Tests parse_qac_project_create_output()"""
        testfile_path = os.path.join(self.testdata_folder,
                                     'qacli_cct_failure.txt')
        # pylint: disable=C0301
        filepaths = (
            'C:\\src\\demo\\build\\ifx\\prqa\\configs\\Initial\\config\\DATA\\GHS_IFX_201815_TC1V162_C++\\Script\\GHS_IFX_201815_TC1V162_C++.py',    # noqa
            'C:\\src\\demo\\build\\ifx\\prqa\\configs\\Initial\\config\\DATA\\GHS_IFX_201815_TC1V162_C\\Script\\GHS_IFX_201815_TC1V162_C.py'    # noqa
        )
        # pylint: enable=C0301
        expected_calls = [
            mock.call(self.config, filepaths[0]),
            mock.call(self.config, filepaths[1])
        ]
        with open(testfile_path, 'r') as testfile:
            content = testfile.read()

        run_with_mock.return_value = ('out', 0)
        rerun_failed_configuration_scripts(self.config, content)
        run_with_mock.assert_has_calls(expected_calls)
        exit_mock.assert_not_called()

        run_with_mock.reset_mock()
        run_with_mock.return_value = ('out', 1)
        rerun_failed_configuration_scripts(self.config, content)
        run_with_mock.assert_has_calls(expected_calls)
        exit_mock.assert_called_once()

    def test_set_include_path_sync_setting(self):
        """Tests set_include_path_sync_setting()"""
        with patch.object(qac_create_module, 'qac_commands') \
            as mocked_qac_commands:

            # qac_sync_settings_include_path is not set
            self.config.qac_sync_settings_include_path = []
            set_include_path_sync_setting(self.config)
            mocked_qac_commands.apply_sync_settings.assert_not_called()

            # qac_sync_settings_include_path is set
            qac_sync_settings_include_path = ['option1', 'option2']
            self.config.qac_sync_settings_include_path = \
                qac_sync_settings_include_path
            expected_apply_sync_settings_calls = [
                mock.call(self.config, 'INCLUDE_PATH',
                          qac_sync_settings_include_path[0]),
                mock.call(self.config, 'INCLUDE_PATH',
                          qac_sync_settings_include_path[1])
            ]

            set_include_path_sync_setting(self.config)
            mocked_qac_commands.apply_sync_settings.assert_has_calls(
                expected_apply_sync_settings_calls)

    def test_configure_qac_project(self):
        """Tests configure_qac_project()"""
        with patch.object(qac_create_module, 'qac_commands') \
            as mocked_qac_commands, \
            patch.object(qac_create_module, 'set_include_path_sync_setting') \
                as mocked_set_include_path_sync_setting, \
            patch.object(qac_create_module,
                         'configure_exclude_filter_for_modules') \
                as mocked_configure_exclude_filter_for_modules, \
            patch.object(qac_create_module,
                         'configure_exclude_filter_for_sync') \
                as mocked_configure_exclude_filter_for_sync:
            # c_files_analyzed_as_c is not set
            configure_qac_project(self.config)

            mocked_qac_commands.set_default_config.assert_called_once_with(
                self.config)
            mocked_qac_commands.setup_c_as_cpp_extensions.assert_not_called()
            mocked_configure_exclude_filter_for_sync.assert_called_once_with(
                self.config)
            mocked_configure_exclude_filter_for_modules.\
                assert_called_once_with(self.config)
            mocked_set_include_path_sync_setting.assert_called_once_with(
                self.config)

            # c_files_analyzed_as_c is set
            self.config.c_files_analyzed_as_c = False
            configure_qac_project(self.config)
            mocked_qac_commands.setup_c_as_cpp_extensions\
                .assert_called_once_with(
                    self.config)

    def test_configure_exclude_filter_for_sync(self):
        """ Test configure_exclude_filter_for_sync()"""
        with patch.object(qac_create_module, 'qac_commands') \
                as mocked_qac_commands:
            # project_sync_path_blacklist is set
            self.config.project_sync_path_blacklist = ['some/path']

            mocked_qac_commands.apply_sync_filter.return_value = \
                ['Command Output', 0]
            configure_exclude_filter_for_sync(self.config)
            mocked_qac_commands.apply_sync_filter.assert_called_with(
                self.config, self.config.project_sync_path_blacklist[0])

            # reset mocks
            mocked_qac_commands.reset_mock()

            # project_sync_path_blacklist is not set
            self.config.project_sync_path_blacklist = ''

            configure_exclude_filter_for_sync(self.config)
            mocked_qac_commands.apply_sync_filter.assert_not_called()

    def test_configure_files_suppression(self):
        """Tests configure_files_suppression()"""
        with patch.object(qac_create_module, 'suppress_c_header') \
            as mocked_suppress_c_header, \
            patch.object(qac_create_module, 'suppress_file_in_static_list_a') \
                as mocked_suppress_file_in_static_list_a:
            # helper_suppress_c_header and helper_suppress_file_list_a
            # are not set
            self.config.helper_suppress_c_header = ''
            self.config.helper_suppress_file_list_a = ''

            configure_files_suppression(self.config)

            mocked_suppress_c_header.assert_not_called()
            mocked_suppress_file_in_static_list_a.assert_not_called()

            # helper_suppress_c_header is set
            self.config.helper_suppress_c_header = 'file'

            configure_files_suppression(self.config)

            mocked_suppress_c_header.assert_called_once_with(self.config)
            mocked_suppress_file_in_static_list_a.assert_not_called()

            # reset mocks
            self.config.helper_suppress_c_header = ''
            mocked_suppress_c_header.reset_mock()

            # helper_suppress_file_list_a is set
            self.config.helper_suppress_file_list_a = 'file'

            configure_files_suppression(self.config)

            mocked_suppress_c_header.assert_not_called()
            mocked_suppress_file_in_static_list_a.assert_called_once_with(
                self.config, self.config.helper_suppress_file_list_a)

    def test_configure_exclude_filter_for_modules(self):
        """Tests configure_exclude_filter_for_modules()"""
        with patch.object(qac_create_module, 'generate_analysis_filter_file') \
            as mocked_generate_analysis_filter_file, \
            patch.object(qac_create_module,
                         'configure_exclude_filter_for_module') \
                as mocked_configure_exclude_filter_for_module:

            # qac_analysis_path_blacklist is not set
            self.config.qac_analysis_path_blacklist = []
            configure_exclude_filter_for_modules(self.config)

            mocked_generate_analysis_filter_file.assert_not_called()
            mocked_configure_exclude_filter_for_module.assert_not_called()

            # qac_analysis_path_blacklist is set with qac_modules
            blaclist_paths = ['path1', 'path2']
            qac_modules = ['qac', 'qacpp']

            self.config.qac_analysis_path_blacklist = blaclist_paths
            self.config.qac_modules = qac_modules

            configure_exclude_filter_for_modules(self.config)

            expected_configure_exclude_filter_for_module_calls = [
                mock.call(self.config, qac_modules[0]),
                mock.call(self.config, qac_modules[1])
            ]

            mocked_generate_analysis_filter_file.assert_called_once_with(
                self.config)
            mocked_configure_exclude_filter_for_module.assert_has_calls(
                expected_configure_exclude_filter_for_module_calls)

    def test_generate_analysis_filter_file(self):
        """Tests generate_analysis_filter_file()"""
        with patch.object(qac_create_module, 'write_lines_to_file') \
                as mocked_write_lines_to_file:
            analysis_filter_filepath = 'analysis_filter_filepath'

            self.config.analysis_filter_filepath = analysis_filter_filepath
            self.config.qac_analysis_path_blacklist = ['path1', 'path2']

            generate_analysis_filter_file(self.config)
            mocked_write_lines_to_file.assert_called_once()

    def test_configure_exclude_filter_for_module(self):
        """Tests configure_exclude_filter_for_module()"""
        with patch.object(qac_create_module, 'get_module_toolchain') \
            as mocked_get_module_toolchain, \
            patch.object(qac_create_module, 'qac_commands') \
                as mocked_qac_commands:
            module = 'qacpp'
            toolchain = 'toolchain'
            return_code = 0
            message = ''

            mocked_get_module_toolchain.return_value = toolchain
            mocked_qac_commands.apply_path_blacklist.return_value = \
                [message, return_code]

            configure_exclude_filter_for_module(self.config, module)
            mocked_get_module_toolchain.assert_called_once_with(
                self.config, module)
            mocked_qac_commands.apply_path_blacklist(
                self.config, module, self.config.analysis_filter_filepath,
                toolchain)

    def test_link_help_pages_to_warnings(self):
        """Tests link_help_pages_to_warnings()"""
        with patch.object(qac_create_module, 'link_custom_help_pages') \
            as mocked_link_custom_help_pages, \
            patch.object(qac_create_module, 'link_qac_builtin_help_pages') \
                as mocked_link_qac_builtin_help_pages:

            link_help_pages_to_warnings(self.config)
            mocked_link_custom_help_pages.assert_called_once_with(self.config)
            mocked_link_qac_builtin_help_pages.assert_called_once_with(
                self.config)

    def test_link_qac_builtin_help_pages(self):
        """Tests link_qac_builtin_help_pages()"""
        with patch.object(qac_create_module, 'set_builtin_qac_help') \
            as mocked_set_builtin_qac_help, \
            patch.object(qac_create_module, 'set_component_path_in_xml') \
                as mocked_set_component_path_in_xml:
            link_qac_builtin_help_pages(self.config)

            mocked_set_builtin_qac_help.assert_called_once_with(
                self.config.user_messages.get_result_filepath(),
                self.config.qac_home_path)

            mocked_set_component_path_in_xml.assert_called_once_with(
                self.config.user_messages.get_result_filepath(),
                self.config.qac_home_path)

    def test_link_custom_help_pages(self):
        """Tests link_custom_help_pages()"""
        with patch.object(qac_create_module, 'set_help_path_in_rcf') \
            as mocked_set_help_path_in_rcf, \
            patch.object(qac_create_module, 'set_help_path_in_user_messages') \
                as mocked_set_help_path_in_user_messages, \
            patch.object(qac_create_module, 'set_bosch_custom_help') \
                as mocked_set_bosch_custom_help:
            # help_pages_root_dir is not set
            self.config.help_pages_root_dir = ''

            expected_set_bosch_custom_help_calls = [
                mock.call(self.config.rcf_file.get_result_filepath(),
                          self.config.custom_help_path),
                mock.call(self.config.user_messages.get_result_filepath(),
                          self.config.custom_help_path)
            ]

            link_custom_help_pages(self.config)

            mocked_set_help_path_in_rcf.assert_not_called()
            mocked_set_help_path_in_user_messages.assert_not_called()

            mocked_set_bosch_custom_help.assert_has_calls(
                expected_set_bosch_custom_help_calls)

            # reset mocks
            mocked_set_bosch_custom_help.reset_mock()

            # help_pages_root_dir is set
            self.config.help_pages_root_dir = 'filepath'

            expected_set_bosch_custom_help_calls = [
                mock.call(self.config.rcf_file.get_result_filepath(),
                          self.config.custom_help_path),
                mock.call(self.config.user_messages.get_result_filepath(),
                          self.config.custom_help_path)
            ]

            link_custom_help_pages(self.config)

            mocked_set_help_path_in_rcf.assert_called_once_with(
                self.config.rcf_file.get_result_filepath(),
                self.config.help_pages_root_dir)
            mocked_set_help_path_in_user_messages.assert_called_once_with(
                self.config.user_messages.get_result_filepath(),
                self.config.help_pages_root_dir)
            mocked_set_bosch_custom_help.assert_has_calls(
                expected_set_bosch_custom_help_calls)

            # reset mocks
            mocked_set_bosch_custom_help.reset_mock()
            mocked_set_help_path_in_user_messages.reset_mock()
            mocked_set_help_path_in_rcf.reset_mock()

            # custom_help_path is not set
            # help_pages_root_dir is not set

            self.config.help_pages_root_dir = ''
            self.config.custom_help_path = ''

            link_custom_help_pages(self.config)

            mocked_set_help_path_in_rcf.assert_not_called()
            mocked_set_help_path_in_user_messages.assert_not_called()
            mocked_set_bosch_custom_help.assert_not_called()

    def test_run_post_create_qacli_commands(self):
        """Tests run_post_create_qacli_commands()"""
        with patch.object(qac_create_module, 'qac_commands') \
            as mocked_qac_commands:
            message = ''
            return_code = 0
            mocked_qac_commands.run_qacli_command.return_value = \
                [message, return_code]

            # qacli_post_create_commands is not defined
            self.config.qacli_post_create_commands = []

            run_post_create_qacli_commands(self.config)

            mocked_qac_commands.run_qacli_command.assert_not_called()

            # qacli_post_create_commands was defined with single command
            commands = ['foo bar']
            self.config.qacli_post_create_commands = commands

            run_post_create_qacli_commands(self.config)

            mocked_qac_commands.run_qacli_command.assert_called_once_with(
                self.config, commands[0])

            # reset mocks
            mocked_qac_commands.reset_mock()

            # qacli_post_create_commands was defined with multiple commands
            commands = ['foo bar', 'bar foo']
            self.config.qacli_post_create_commands = commands

            run_post_create_qacli_commands(self.config)

            expected_run_qacli_command_calls = [
                mock.call(self.config, commands[0]),
                mock.call(self.config, commands[1])
            ]

            mocked_qac_commands.run_qacli_command.assert_has_calls(
                expected_run_qacli_command_calls)
