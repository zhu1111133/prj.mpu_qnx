# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	test_qac.py
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------
""" Tests for qac/qac.py """

from os import path, getcwd
from shutil import Error
from unittest import TestCase, mock
from unittest.mock import patch
from qac import qac

from common.return_codes import RC_CMD_FAILED, RC_PROJECT_DOES_NOT_EXISTS, \
    RC_EXPORT_FAILED, RC_ANALYZE_ERROR, RC_SYNC_ERROR


class TestQac(TestCase):
    """ TestQac class """
    def setUp(self):
        self.config = mock.Mock(
            sync_type=None,
            sync_type_json_path_pattern=None,
            sync_build_log_file='compile_commands.json',
            sync_build_log_via_arg=None,
            sync_build_command=None,
            use_python_build_shell=None,
            helper_suppress_c_header=None,
            helper_suppress_file_list_a=None,
            helper_suppress_file_list_s=None,
            project_root='not/existing/path',
            qacli='qacli.exe',
            qac_log_path="non/existing/path",
            qac_project_path='qac/project/path',
            qac_modules=None,
            qac_analysis_path_blacklist=None,
            qac_sync_settings_include_path=[],
            project_reports_path='qac/reports/path',
            custom_help_path="non/existing/path",
            local_baseline_cache_filepath='another/path/files.sup',
            local_baseline_cache_dir_path='another/path',
            local_baseline_path="non/existing/local/path",
            qa_help_path="",
            qac_bin_path="non/existing/path",
            use_flist="",
            optimization='',
            verbose=None,
            rcf_file='helix2019.2_1.5.1_ccda_cpp.rcf',
            acf_file='helix2019.2_1.5.1_ccda_cpp.acf',
            vcf_file='prqa_ccda_config_git_1.0.xml',
            ncf_file='prqa_ccda_config_cpp_naming_1.0.ncf',
            user_messages='helix2019.2_1.5.1_messages_cpp_4helper.xml',
            compiler_list=[],
            generate_html=None,
            project_git_commit=None,
            via_path=None,
            skip_exit_on_analysis_return_codes=None,
            skip_exit_on_build_return_codes=[0])
        self.build_log = self.config.sync_build_log_file
        self.build_log_modified = self.build_log + '.tmp'
        self.build_log_with_suppress = self.build_log + '.fil'

    @patch('qac.qac.LOGGER', create=True)
    @patch('qac.qac.chdir')
    def test_sync_project_json(self, chdir, logger):
        """ Test  sync_project() with sync type 'JSON' """
        chdir.return_value = None

        self.config.sync_type = 'JSON'

        with patch.object(qac, '_use_json_sync_filter')\
            as mock_use_json_sync_filter,\
                patch.object(qac, 'save_build_log')\
                as mock_save_build_log,\
                patch.object(qac, 'suppress_file_in_static_list_s')\
                as mock_suppress_file_in_static_list_s,\
                patch.object(qac.qac_commands, 'sync_project_json')\
                as mock_qac_command_sync_project_json,\
                patch.object(qac.qac_commands, 'sync_project_build_log')\
                as mock_qac_command_sync_project_build_log,\
                patch.object(qac.qac_commands, 'sync_project_monitor')\
                as mock_qac_command_sync_project_monitor:
            mock_use_json_sync_filter.return_value = self.build_log_modified
            mock_save_build_log.return_value = None
            mock_suppress_file_in_static_list_s.return_value = \
                self.build_log_with_suppress
            mock_qac_command_sync_project_json.return_value = [
                'Command Output', 0
            ]

            self.assertIs(qac.sync_project(self.config), 0)
            mock_save_build_log.assert_called_once_with(
                self.config.qac_project_path, self.build_log)
            mock_qac_command_sync_project_json.assert_called_once_with(
                self.config, self.build_log)

            self.config.sync_type_json_path_pattern = '.*modules/core/src/al.*'
            self.assertIs(qac.sync_project(self.config), 0)
            mock_save_build_log.assert_called_with(
                self.config.qac_project_path, self.build_log_modified)
            mock_qac_command_sync_project_json.assert_called_with(
                self.config, self.build_log_modified)

            self.config.helper_suppress_file_list_s = 'suppress.txt'
            self.assertIs(qac.sync_project(self.config), 0)
            mock_save_build_log.assert_called_with(
                self.config.qac_project_path, self.build_log_modified)
            mock_qac_command_sync_project_json.assert_called_with(
                self.config, self.build_log_with_suppress)

            mock_qac_command_sync_project_build_log.assert_not_called()
            mock_qac_command_sync_project_monitor.assert_not_called()

            logger.error.assert_not_called()

    @patch('qac.qac.LOGGER', create=True)
    @patch('qac.qac.chdir')
    def test_sync_project_build_log(self, chdir, logger):
        """ Test  sync_project() with sync type 'BUILD_LOG' """
        chdir.return_value = None

        self.config.sync_type = 'BUILD_LOG'

        with patch.object(qac.qac_commands, 'sync_project_build_log')\
            as mock_qac_command_sync_project_build_log,\
                patch.object(qac.qac_commands, 'sync_project_json')\
                as mock_qac_command_sync_project_json,\
                patch.object(qac.qac_commands, 'sync_project_monitor')\
                as mock_qac_command_sync_project_monitor,\
                patch.object(qac, 'suppress_file_in_static_list_s_build_log')\
                as mock_suppress_file_in_static_list_s_build_log:
            mock_qac_command_sync_project_build_log.return_value = [
                'Command Output', 0
            ]
            mock_suppress_file_in_static_list_s_build_log.return_value = \
                self.build_log_with_suppress

            self.assertIs(qac.sync_project(self.config), 0)
            mock_qac_command_sync_project_build_log.assert_called_once_with(
                self.config, self.build_log)

            self.config.helper_suppress_file_list_s = 'suppress.txt'
            self.assertIs(qac.sync_project(self.config), 0)
            mock_qac_command_sync_project_build_log.assert_called_with(
                self.config, self.build_log_with_suppress)

            mock_qac_command_sync_project_json.assert_not_called()
            mock_qac_command_sync_project_monitor.assert_not_called()

            logger.error.assert_not_called()

    @patch('qac.qac.LOGGER', create=True)
    @patch('qac.qac.chdir')
    def test_sync_project_monitor(self, chdir, logger):
        """ Test  sync_project() with sync type 'MONITOR' """
        chdir.return_value = None

        self.config.sync_type = 'MONITOR'

        with patch.object(qac.qac_commands, 'sync_project_build_log')\
            as mock_qac_command_sync_project_build_log,\
                patch.object(qac.qac_commands, 'sync_project_json')\
                as mock_qac_command_sync_project_json,\
                patch.object(qac.qac_commands, 'sync_project_monitor')\
                as mock_qac_command_sync_project_monitor,\
                patch.object(qac, 'optimize_helix_project')\
                as mock_optimize_helix_project:
            mock_qac_command_sync_project_monitor.return_value = [
                'Command Output', 0
            ]
            mock_optimize_helix_project.return_value = None

            self.assertIs(qac.sync_project(self.config), 0)
            mock_qac_command_sync_project_monitor.assert_called_once_with(
                self.config)

            mock_qac_command_sync_project_json.assert_not_called()
            mock_qac_command_sync_project_build_log.assert_not_called()

            logger.error.assert_not_called()

    @patch('qac.qac.LOGGER', create=True)
    @patch('qac.qac.chdir')
    @patch('common.return_codes.sys_exit')
    def test_sync_project_unknown(self, sysexit, chdir, logger):
        """ Test  sync_project() with non-existing sync type """
        chdir.return_value = None
        sysexit.return_value = 1

        self.config.sync_type = 'UNKNOWN'

        with patch.object(qac.qac_commands, 'sync_project_build_log')\
            as mock_qac_command_sync_project_build_log,\
                patch.object(qac.qac_commands, 'sync_project_json')\
                as mock_qac_command_sync_project_json,\
                patch.object(qac.qac_commands, 'sync_project_monitor')\
                as mock_qac_command_sync_project_monitor:

            self.assertIs(qac.sync_project(self.config), RC_SYNC_ERROR)
            mock_qac_command_sync_project_json.assert_not_called()
            mock_qac_command_sync_project_build_log.assert_not_called()
            mock_qac_command_sync_project_monitor.assert_not_called()
            logger.error.assert_called()
            sysexit.assert_called_once_with(RC_SYNC_ERROR)

    @patch('qac.qac.LOGGER', create=True)
    def test_create_new_project(self, logger):
        """ Test  create_new_project() """

        self.config.compiler_list.append('MS_VC++_CL_19_x64_C++.cct')
        compiler_list = '--cct MS_VC++_CL_19_x64_C++.cct'

        with patch.object(qac, '_cleanup_project') as mock_cleanup_project,\
            patch.object(qac, 'check_for_custom_help')\
                as mock_check_for_custom_help,\
                patch.object(qac, 'check_for_qa_msg')\
                as mock_check_for_qa_msg,\
                patch.object(qac, 'check_and_replace_component_path_in_xml')\
                as mock_check_and_replace_component_path_in_xml,\
                patch.object(qac, 'create_prqa_project')\
                as mock_create_prqa_project,\
                patch.object(qac.qac_commands, 'apply_sync_filters')\
                as mock_qac_command_apply_sync_filters,\
                patch.object(qac, 'apply_qac_analysis_path_blacklist')\
                as mock_apply_qac_analysis_path_blacklist,\
                patch.object(qac, 'validate_license_settings')\
                as mock_validate_license_settings,\
                patch.object(qac.qac_commands, 'set_debug_level')\
                as mock_qac_command_set_debug_level,\
                patch.object(qac.qac_commands, 'list_components')\
                as mock_qac_command_list_components,\
                patch.object(qac, 'suppress_c_header')\
                as mock_suppress_c_header,\
                patch.object(qac, 'suppress_file_in_static_list_a')\
                as mock_suppress_file_in_static_list_a, \
                patch.object(qac, '_create_directories_structure'):

            mock_cleanup_project.return_value = None
            mock_check_for_custom_help.return_value = self.config.rcf_file
            mock_check_for_qa_msg.return_value = None
            mock_check_and_replace_component_path_in_xml.return_value = \
                self.config.user_messages
            mock_create_prqa_project.return_value = 0
            mock_qac_command_apply_sync_filters.return_value = [
                'Command Output', 0
            ]
            mock_apply_qac_analysis_path_blacklist.return_value = None
            mock_validate_license_settings.return_value = None
            mock_qac_command_set_debug_level.return_value = [
                'Command Output', 0
            ]
            mock_qac_command_list_components.return_value = [
                'Command Output', 0
            ]
            mock_suppress_c_header.return_value = \
                'suppress_h.via', 'header_files.txt'
            mock_suppress_file_in_static_list_a.return_value = \
                'suppress_file_list.via'

            self.assertIs(qac.create_new_project(self.config), 0)
            mock_create_prqa_project.assert_called_once_with(
                self.config, compiler_list, self.config.rcf_file,
                self.config.acf_file, self.config.vcf_file,
                self.config.ncf_file, self.config.user_messages)
            mock_qac_command_list_components.assert_not_called()
            mock_suppress_c_header.assert_not_called()
            mock_suppress_file_in_static_list_a.assert_not_called()

            self.config.verbose = True
            self.assertIs(qac.create_new_project(self.config), 0)
            mock_create_prqa_project.assert_called_with(
                self.config, compiler_list, self.config.rcf_file,
                self.config.acf_file, self.config.vcf_file,
                self.config.ncf_file, self.config.user_messages)
            mock_qac_command_list_components.assert_called_once_with(
                self.config)
            mock_suppress_c_header.assert_not_called()
            mock_suppress_file_in_static_list_a.assert_not_called()

            self.config.helper_suppress_c_header = True
            self.assertIs(qac.create_new_project(self.config), 0)
            mock_create_prqa_project.assert_called_with(
                self.config, compiler_list, self.config.rcf_file,
                self.config.acf_file, self.config.vcf_file,
                self.config.ncf_file, self.config.user_messages)
            mock_qac_command_list_components.assert_called_with(self.config)
            mock_suppress_c_header.assert_called_once_with(self.config)
            mock_suppress_file_in_static_list_a.assert_not_called()

            self.config.helper_suppress_file_list_a = 'suppress.txt'
            self.assertIs(qac.create_new_project(self.config), 0)
            mock_create_prqa_project.assert_called_with(
                self.config, compiler_list, self.config.rcf_file,
                self.config.acf_file, self.config.vcf_file,
                self.config.ncf_file, self.config.user_messages)
            mock_qac_command_list_components.assert_called_with(self.config)
            mock_suppress_c_header.assert_called_with(self.config)
            mock_suppress_file_in_static_list_a.assert_called_once_with(
                self.config, self.config.helper_suppress_file_list_a)

            logger.info.assert_called()

    @patch.object(qac.qac_commands, 'set_source_code_root')
    @patch.object(qac.qac_commands, 'setup_c_as_cpp_extensions')
    @patch.object(qac.qac_commands, 'set_default_config')
    @patch.object(qac.qac_commands, 'set_source_root_path')
    def test_create_prqa_project(self, mock_set_source_root_path,
                                 mock_set_default_config,
                                 mock_set_c_as_cpp_extensions,
                                 mock_set_source_code_root):
        """ Test create_prqa_project() """
        with patch.object(qac.qac_commands, 'create_qac_project')\
                as mock_create_qac_project:
            mock_create_qac_project.return_value = ['Command Output', 0]
            config_files_pair = [('rcf', self.config.rcf_file),
                                 ('acf', self.config.acf_file),
                                 ('vcf', self.config.vcf_file),
                                 ('ncf', self.config.ncf_file),
                                 ('user-messages', self.config.user_messages)]
            qac.create_prqa_project(self.config, self.config.compiler_list,
                                    self.config.rcf_file, self.config.acf_file,
                                    self.config.vcf_file, self.config.ncf_file,
                                    self.config.user_messages)
            mock_create_qac_project.assert_called_with(
                self.config, self.config.compiler_list, config_files_pair)

            mock_set_c_as_cpp_extensions.assert_called()
            mock_set_default_config.assert_called()
            mock_set_source_code_root.assert_called()
            mock_set_source_root_path.assert_called()

    @patch('qac.qac.LOGGER', create=True)
    @patch('qac.qac.QacVersion')
    @patch.object(qac, '_safe_delete_dirtree')
    @patch.object(qac, 'copytree')
    def test_report(self, mock_copytree, mock_safe_delete_dirtree,
                    mock_qac_version, logger):
        """ Test report() """

        instance = mock_qac_version.return_value
        mock_safe_delete_dirtree.return_value = None
        mock_copytree.return_value = None

        with patch.object(qac.qac_commands, 'export_report')\
                as mock_qac_command_export_report:
            mock_qac_command_export_report.return_value = ['Command Output', 0]

            instance.major_minor.return_value = (2019, 2)
            instance.is_helix.return_value = True
            report_path = path.join(self.config.qac_project_path, "report")
            report_type = 'RCR'
            copy_to_report = False
            self.assertEqual(
                qac.report(self.config, report_type, copy_to_report),
                report_path)
            mock_qac_command_export_report.assert_called_with(
                self.config,
                report_type,
                parallel=False,
                ignore_dependencies=True)
            logger.error.assert_not_called()

            instance.major_minor.return_value = (2020, 2)
            self.assertEqual(
                qac.report(self.config, report_type, copy_to_report),
                report_path)
            mock_qac_command_export_report.assert_called_with(
                self.config,
                report_type,
                parallel=True,
                ignore_dependencies=True)
            logger.error.assert_not_called()

            instance.major_minor.return_value = (2018, 2)
            self.assertEqual(
                qac.report(self.config, report_type, copy_to_report),
                report_path)
            mock_qac_command_export_report.assert_called_with(
                self.config,
                report_type,
                parallel=False,
                ignore_dependencies=False)
            logger.error.assert_not_called()

            copy_to_report = True
            self.assertEqual(
                qac.report(self.config, report_type, copy_to_report),
                report_path)
            logger.error.assert_not_called()

            mock_safe_delete_dirtree.side_effect = Error('Boom!')
            self.assertEqual(
                qac.report(self.config, report_type, copy_to_report),
                report_path)
            logger.error.assert_called()

    @patch('qac.qac.ProjectState')
    def test_export_qacli_view(self, mock_project_state):
        """ Test export_qacli_view() """

        csv_values = 'csv_values'
        filtered_csv_values = 'filtered_csv_values'

        instance = mock_project_state.return_value
        instance.get_analysis_csv_values.return_value = csv_values

        with patch.object(qac, 'filter_csv_values_for_serverity_8_and_9')\
            as mock_filter_csv_values_for_serverity_8_and_9,\
                patch.object(qac, 'export_html_analysis_report')\
                as mock_export_html_analysis_report,\
                patch.object(qac, 'export_analysis_report')\
                as mock_export_analysis_report,\
                patch.object(qac, 'export_view_html_summary')\
                as mock_export_view_html_summary:
            mock_filter_csv_values_for_serverity_8_and_9.return_value = \
                filtered_csv_values

            qac.export_qacli_view(self.config)
            mock_export_analysis_report.assert_called_once_with(
                self.config, self.config.project_git_commit, csv_values)
            mock_export_html_analysis_report.assert_not_called()
            mock_export_view_html_summary.assert_not_called()

            self.config.generate_html = True
            qac.export_qacli_view(self.config)
            mock_export_analysis_report.assert_called_with(
                self.config, self.config.project_git_commit, csv_values)
            mock_export_html_analysis_report.assert_called_with(
                self.config, self.config.project_git_commit,
                filtered_csv_values)
            mock_export_view_html_summary.assert_called_once_with(
                self.config, csv_values)

    @patch('qac.qac.LOGGER', create=True)
    @patch('common.return_codes.sys_exit')
    def test_export_qa_message(self, sysexit, logger):
        """ Test  export_qa_message() """

        return_value = 0
        sysexit.return_value = return_value

        with patch.object(qac.qac_commands, 'export_project_overview')\
                as mock_qac_command_export_project_overview:
            mock_qac_command_export_project_overview.return_value = [
                'Command Output', return_value
            ]

            qac.export_qa_message(self.config)
            logger.error.assert_not_called()
            sysexit.assert_not_called()

            return_value = RC_EXPORT_FAILED
            mock_qac_command_export_project_overview.return_value = [
                'Command Output', return_value
            ]
            qac.export_qa_message(self.config)
            logger.error.assert_called()
            sysexit.assert_called_with(return_value)

    @patch('qac.qac.LOGGER', create=True)
    @patch('common.return_codes.sys_exit')
    @patch('os.path.exists')
    @patch.object(qac, '_save_analysis_logs')
    def test_check_analysis_output_for_nonzeros(self, mock_save_analysis_logs,
                                                path_exists, sysexit, logger):
        """ Test  check_analysis_output_for_nonzeros() """

        output_log_file = 'analyze_output.log'
        return_value = 0
        path_exists.return_value = False
        self.assertEqual(
            qac.check_analysis_output_for_nonzeros(self.config,
                                                   output_log_file,
                                                   return_value), None)

        path_exists.return_value = True
        file_content_mock = 'src/fileA.cpp:qacpp:0:1:1\n'
        failed_files = []
        with patch('common.config.config_parser_utils.open',
                   new=mock.mock_open(read_data=file_content_mock)):
            self.assertEqual(
                qac.check_analysis_output_for_nonzeros(self.config,
                                                       output_log_file,
                                                       return_value),
                failed_files)
            mock_save_analysis_logs.assert_not_called()
            sysexit.assert_not_called()
            logger.error.assert_not_called()

        return_value = 0
        file_content_mock = 'src/fileA.cpp:qacpp:1:1:1\n'
        failed_files = ['path=/fileA.cpp, module=qacpp, return_code=1']
        with patch('common.config.config_parser_utils.open',
                   new=mock.mock_open(read_data=file_content_mock)):
            self.assertEqual(
                qac.check_analysis_output_for_nonzeros(self.config,
                                                       output_log_file,
                                                       return_value),
                failed_files)
            mock_save_analysis_logs.assert_not_called()
            sysexit.assert_not_called()
            logger.error.assert_called()

        file_content_mock = 'src/fileA.cpp:qacpp:1:1:1 (123456.789)\n'
        failed_files = [
            'path=/fileA.cpp, module=qacpp, return_code=1, '
            'timestamp=(123456.789)'
        ]
        with patch('common.config.config_parser_utils.open',
                   new=mock.mock_open(read_data=file_content_mock)):
            self.assertEqual(
                qac.check_analysis_output_for_nonzeros(self.config,
                                                       output_log_file,
                                                       return_value),
                failed_files)
            mock_save_analysis_logs.assert_not_called()
            sysexit.assert_not_called()
            logger.error.assert_called()

        return_value = 3
        self.config.skip_exit_on_analysis_return_codes = (2, 3)
        with patch('common.config.config_parser_utils.open',
                   new=mock.mock_open(read_data=file_content_mock)):
            self.assertEqual(
                qac.check_analysis_output_for_nonzeros(self.config,
                                                       output_log_file,
                                                       return_value),
                failed_files)
            mock_save_analysis_logs.assert_not_called()
            sysexit.assert_not_called()

        return_value = RC_ANALYZE_ERROR
        with patch('common.config.config_parser_utils.open',
                   new=mock.mock_open(read_data=file_content_mock)):
            self.assertEqual(
                qac.check_analysis_output_for_nonzeros(self.config,
                                                       output_log_file,
                                                       return_value),
                failed_files)
            mock_save_analysis_logs.assert_called_once_with(self.config)
            sysexit.assert_called_once_with(return_value)

    @patch('qac.qac.LOGGER', create=True)
    def test_check_if_project_exists(self, logger):
        """ Test check_if_project_exists() with real path """
        self.assertIsNone(qac.check_if_project_exists(getcwd()))
        logger.assert_not_called()

    @patch('qac.qac.LOGGER', create=True)
    def test_check_if_project_not_exists(self, logger):
        """ Test check_if_project_exists() with unexisting path """
        with self.assertRaises(SystemExit) as expected_exception:
            qac.check_if_project_exists('directory/not/exist')
        self.assertEqual(expected_exception.exception.code,
                         RC_PROJECT_DOES_NOT_EXISTS)
        logger.error.assert_called()

    @patch('qac.qac.LOGGER', create=True)
    def test_check_for_custom_help(self, logger):
        """ Test check_for_custom_help() """
        file_to_check = 'file\\path\\mock'
        file_to_check_content = "some text\n"
        modified_file = path.join(self.config.qac_project_path,
                                  'custom_config', 'custom_rcf.xml')
        modified_file_content = "__bosch_help__\n"
        with patch('common.config.config_parser_utils.open',
                   new_callable=mock.mock_open,
                   read_data=file_to_check_content) as \
                mocked_qac_open:
            handlers = (
                mocked_qac_open.return_value,
                mock.mock_open(read_data=modified_file_content).return_value,
            )
            mocked_qac_open.side_effect = handlers
            self.assertEqual(
                modified_file,
                qac.check_for_custom_help(self.config, file_to_check))
            mocked_qac_open.assert_called_with(modified_file,
                                               mode='wt',
                                               buffering=mock.ANY,
                                               encoding='utf-8',
                                               errors=mock.ANY,
                                               newline=mock.ANY,
                                               closefd=mock.ANY,
                                               opener=mock.ANY)

        self.config.custom_help_path = ""
        self.assertEqual(file_to_check,
                         qac.check_for_custom_help(self.config, file_to_check))
        logger.info.assert_called()

    @patch('qac.qac.LOGGER', create=True)
    def test_check_for_qa_msg(self, logger):
        """ Test check_for_qa_msg() """
        file_content_mock = "__qa_help__"
        fake_file_path = 'file\\path\\mock'
        custom_message_xml = path.join('custom_config', 'custom_messages.xml')
        with patch('common.config.config_parser_utils.open',
                   new=mock.mock_open(read_data=file_content_mock)) as \
                fin:
            actual = qac.check_for_qa_msg(self.config, fake_file_path)
        expected = path.join(self.config.qac_project_path, custom_message_xml)
        self.assertEqual(actual, expected)

        fin.assert_called_with(expected,
                               mode='wt',
                               buffering=mock.ANY,
                               encoding='utf-8',
                               errors=mock.ANY,
                               newline=mock.ANY,
                               closefd=mock.ANY,
                               opener=mock.ANY)
        file_content_mock = "__test_value__"
        with patch('common.config.config_parser_utils.open',
                   new=mock.mock_open(read_data=file_content_mock)) as \
                fin:
            actual = qac.check_for_qa_msg(self.config, fake_file_path)
        self.assertEqual(actual, fake_file_path)
        fin.assert_called_with(fake_file_path,
                               mode='rt',
                               buffering=mock.ANY,
                               encoding='utf-8',
                               errors=mock.ANY,
                               newline=mock.ANY,
                               closefd=mock.ANY,
                               opener=mock.ANY)
        logger.info.assert_called()

    @patch('qac.qac.LOGGER', create=True)
    @patch('os.path.exists')
    @patch('os.path.join')
    @patch('os.path.abspath')
    def test_analyze_project(self, mock_qac_path_abspath, mock_qac_path_join,
                             mock_qac_path_exists, logger):
        """ Test analyze_project() """
        mock_qac_path_abspath.return_value = 'some//file'
        mock_qac_path_join.return_value = 'some//path'
        mock_qac_path_exists.return_value = False
        self.config.analyze_list = False
        with patch.object(qac, 'check_analysis_output_for_nonzeros')\
            as mock_qac_check_analysis_output_for_nonzeros,\
            patch.object(qac, '_save_analysis_logs')\
            as mock_qac_save_analysis_logs,\
            patch.object(qac, '_clean_analysis_logs')\
            as mock_qac_clean_analysis_logs,\
            patch.object(qac.qac_commands, 'analyze_file')\
                as mock_qac_commands_analyze_file:
            mock_qac_check_analysis_output_for_nonzeros.return_value = [
                'first_file', 'second_file'
            ]
            mock_qac_commands_analyze_file.return_value = [
                'Commands Outputs', 0
            ]
            mock_qac_clean_analysis_logs.return_value = None
            self.assertIs(qac.analyze_project(self.config), 0)
            mock_qac_clean_analysis_logs.assert_called_once_with(
                self.config.qac_log_path)
            mock_qac_save_analysis_logs.assert_called_once_with(self.config)

            self.config.use_flist = "True"
            self.config.analyze_file = "some_file"
            self.assertIs(qac.analyze_project(self.config), 0)
            mock_qac_commands_analyze_file.assert_called_with(
                self.config, self.config.analyze_file,
                mock_qac_path_join.return_value)
            logger.assert_not_called()

            self.config.analyze_list = "fake/filepath"
            with self.assertRaises(SystemExit) as expected_exception:
                qac.analyze_project(self.config)
            self.assertEqual(expected_exception.exception.code,
                             RC_ANALYZE_ERROR)
            logger.error.assert_called()

            mock_qac_path_exists.return_value = True
            with patch.object(qac, '_safe_remove_file')\
                    as mock_qac_safe_remove_file:
                mock_qac_commands_analyze_file.return_value = [
                    'Commands Outputs', 1
                ]
                self.assertIs(qac.analyze_project(self.config),
                              mock_qac_commands_analyze_file.return_value[1])
                mock_qac_check_analysis_output_for_nonzeros.assert_called_with(
                    self.config, mock_qac_path_join.return_value,
                    mock_qac_commands_analyze_file.return_value[1])
                mock_qac_safe_remove_file.assert_not_called()

    @patch('qac.qac.LOGGER', create=True)
    @patch('qac.qac.QacVersion')
    def test_optimize_project(self, mock_qac_version, logger):
        """ Test optimize_project() """
        instance = mock_qac_version.return_value
        file_path = path.join(self.config.qac_project_path, "custom_config",
                              "helix_optimization.txt")
        m_open = mock.mock_open()
        with patch('common.config.config_parser_utils.open', m_open)\
                as mocked_open,\
                patch.object(qac.qac_commands,
                             'delete_file_to_optimize_project') \
                as mock_delete_file_to_optimize_project:

            instance.is_helix.return_value = False
            qac.optimize_helix_project(self.config)
            mocked_open.assert_not_called()
            mock_delete_file_to_optimize_project.assert_not_called()
            logger.info.assert_not_called()

            instance.is_helix.return_value = True
            qac.optimize_helix_project(self.config)
            mocked_open.assert_called_once_with(file_path,
                                                mode='wt',
                                                buffering=mock.ANY,
                                                encoding='utf-8',
                                                errors=mock.ANY,
                                                newline=mock.ANY,
                                                closefd=mock.ANY,
                                                opener=mock.ANY)
            handle = m_open()
            handle.write.assert_called_once()
            mock_delete_file_to_optimize_project.assert_called_once_with(
                self.config, file_path)

    @patch('qac.qac.LOGGER', create=True)
    def test_build_project_when_json_or_build_log(self, logger):
        """ Test build_project_when_json_or_build_log() """

        with patch.object(qac.qac_commands, 'build_project_with_shell') \
            as mock_build_project_with_shell,\
                patch.object(qac.qac_commands, 'build_project_without_shell') \
                as mock_build_project_without_shell:

            self.config.sync_type = None
            qac.build_project_when_json_or_build_log(self.config)
            mock_build_project_with_shell.assert_not_called()
            mock_build_project_without_shell.assert_not_called()

            self.config.sync_type = 'JSON'
            self.config.sync_build_log_file = None
            qac.build_project_when_json_or_build_log(self.config)
            mock_build_project_with_shell.assert_not_called()
            mock_build_project_without_shell.assert_not_called()
            logger.warning.assert_called()
            logger.warning.reset_mock()

            self.config.sync_build_log_file = 'compile_commands.json'
            self.config.sync_build_command = None
            qac.build_project_when_json_or_build_log(self.config)
            mock_build_project_with_shell.assert_not_called()
            mock_build_project_without_shell.assert_not_called()
            logger.warning.assert_called()
            logger.warning.reset_mock()

            self.config.sync_type = 'BUILD_LOG'
            self.config.sync_build_log_file = None
            self.config.sync_build_log_via_arg = True
            self.config.sync_build_command = 'build.bat'
            self.config.use_python_build_shell = None
            mock_build_project_without_shell.return_value = ['', 0]
            qac.build_project_when_json_or_build_log(self.config)
            mock_build_project_with_shell.assert_not_called()
            mock_build_project_without_shell.assert_called_once_with(
                self.config)
            logger.warning.assert_not_called()
            mock_build_project_without_shell.reset_mock()

            self.config.use_python_build_shell = True
            mock_build_project_with_shell.return_value = ['', 0]
            qac.build_project_when_json_or_build_log(self.config)
            mock_build_project_with_shell.assert_called_once_with(self.config)
            mock_build_project_without_shell.assert_not_called()
            logger.warning.assert_not_called()

    @patch('qac.qac.LOGGER', create=True)
    @patch('qac.qac.glob')
    def test_check_and_replace_component_path_in_xml(self, mocked_glob,
                                                     logger):
        """ Test check_and_replace_component_path_in_xml() """

        xml_in_file = 'user_messages.xml'
        xml_in_content = """<message severity="6"/>"""
        xml_out_filepath = path.join(self.config.qac_project_path,
                                     'custom_config', 'custom_messages.xml')

        with mock.patch('common.config.config_parser_utils.open',
                        new=mock.mock_open(read_data=xml_in_content)) as \
                xml_in_file:
            self.assertEqual(
                qac.check_and_replace_component_path_in_xml(
                    self.config, xml_in_file), xml_in_file)

        xml_in_content = """<?xml version="1.0" encoding="UTF-8"?>
<user_messages>
  <messages component="certcppcm">
    <message severity="6" help="__component_path__\\doc-en_US\\messages\
        \\5003.html" id="5003" level="QA_WARNING">
      <text>Declaration or definition of a reserved identifier.</text>
    </message>
    <message severity="8" help="__component_path__\\doc-en_US\\messages\
        \\5006.html" id="5006" level="QA_WARNING">
      <text>Message.</text>
    </message>
  </messages>
</user_messages>"""
        self.config.qac_bin_path = path.join(self.config.qac_bin_path,
                                             'common', 'bin')
        mocked_glob.return_value = [path.join('component', 'fakecomponent')]
        with mock.patch('common.config.config_parser_utils.open',
                        new=mock.mock_open(read_data=xml_in_content)) as \
                xml_in_file:
            self.assertEqual(
                qac.check_and_replace_component_path_in_xml(
                    self.config, xml_in_file), xml_out_filepath)
            logger.error.assert_called_once()

        xml_in_content = """<?xml version="1.0" encoding="UTF-8"?>
<user_messages>
  <messages component="certcppcm">
    <message severity="6" help="__component_path__\\doc-en_US\\messages\
        \\5003.html" id="5003" level="QA_WARNING">
      <text>Declaration or definition of a reserved identifier.</text>
    </message>
    <message severity="8" help="\\doc-en_US\\messages\\5006.html" id="5006"\
         level="QA_WARNING">
      <text>Message.</text>
    </message>
  </messages>
  <messages>
    <message severity="6" help="__component_path__\\doc-en_US\\messages\
        \\5003.html" id="5003" level="QA_WARNING">
      <text>Declaration or definition of a reserved identifier.</text>
    </message>
    <message severity="8" help="__component_path__\\doc-en_US\\messages\
        \\5006.html" id="5006" level="QA_WARNING">
      <text>Message.</text>
    </message>
  </messages>
</user_messages>"""

        mocked_glob.return_value = [path.join('component', 'certcppcm')]
        with mock.patch('common.config.config_parser_utils.open',
                        new=mock.mock_open(read_data=xml_in_content)) as \
                xml_in_file:
            self.assertEqual(
                qac.check_and_replace_component_path_in_xml(
                    self.config, xml_in_file), xml_out_filepath)

            self.config.qac_bin_path = 'another/fake/path'
            self.assertEqual(
                qac.check_and_replace_component_path_in_xml(
                    self.config, xml_in_file), xml_out_filepath)

        logger.info.assert_called()

    @patch('qac.qac.LOGGER', create=True)
    def test_apply_qac_analysis_path_blacklist(self, logger):
        """ Test apply_qac_analysis_path_blacklist() """

        with patch('common.config.config_parser_utils.open',
                   new=mock.mock_open()) as mocked_open:
            with patch.object(
                    qac.qac_commands,
                    'apply_path_blacklist') as mock_apply_path_blacklist:
                qac.apply_qac_analysis_path_blacklist(self.config)
                mocked_open.assert_not_called()
                mock_apply_path_blacklist.assert_not_called()
                logger.info.assert_not_called()

                module = 'some_module'
                self.config.via_path = 'via'
                self.config.qac_modules = []
                self.config.qac_modules.append(module)
                self.config.qac_analysis_path_blacklist = 'blacklist.txt'
                analysis_filter_file = path.join(self.config.via_path,
                                                 'analysis_filter.via')
                qac.apply_qac_analysis_path_blacklist(self.config)
                mocked_open.assert_called_with(analysis_filter_file,
                                               mode='w+t',
                                               buffering=mock.ANY,
                                               encoding='utf-8',
                                               errors=mock.ANY,
                                               newline=mock.ANY,
                                               closefd=mock.ANY,
                                               opener=mock.ANY)
                mock_apply_path_blacklist.assert_called_once_with(
                    self.config, module, analysis_filter_file)

    @patch('qac.qac.LOGGER', create=True)
    def test_set_sync_settings(self, logger):
        """ Test set_sync_settings() """

        with patch.object(qac.qac_commands, 'apply_sync_settings') \
                as mock_apply_sync_settings:

            self.config.qac_sync_settings_include_path = None
            qac.set_sync_settings(self.config)
            mock_apply_sync_settings.assert_not_called()

            self.config.qac_sync_settings_include_path = ['-isystem']
            qac.set_sync_settings(self.config)
            mock_apply_sync_settings.assert_called_once_with(
                self.config, "INCLUDE_PATH", '-isystem')


class TestQacExtended(TestQac):
    """ Extended TestQac class """
    @patch('qac.qac.LOGGER', create=True)
    def test_upload_to_qa_verify(self, logger):
        """ Test upload_to_qa_verify() """
        with patch.object(qac.qac_commands, 'upload_qaf_project') \
            as mock_upload_qaf_project,\
                patch.object(qac, 'save_output') as mock_save_output:
            mock_upload_qaf_project.return_value = ['Output', 0]
            mock_save_output.return_value = None

            qac.upload_to_qa_verify(self.config)
            mock_upload_qaf_project.assert_called_once_with(self.config)
            mock_save_output.assert_called()

            mock_upload_qaf_project.return_value = ['Output', 1]
            qac.upload_to_qa_verify(self.config)
            logger.error.assert_called()

    def test_update_baseline(self):
        """ Test update_baseline() """

        baseline_path = 'non/existing/path'

        with patch.object(
                qac,
                'copy_file_to_local_target_if_source_in_shared_folder') \
                as mock_copy_to_local_target,\
                patch.object(qac.qac_commands, 'setup_baseline') \
                as mock_setup_baseline:
            mock_copy_to_local_target.return_value = 'source/folder'

            previous_path = self.config.local_baseline_path
            self.config.local_baseline_path = None
            qac.update_baseline(self.config)
            mock_copy_to_local_target.assert_not_called()
            mock_setup_baseline.assert_not_called()

            self.config.local_baseline_path = previous_path
            qac.update_baseline(self.config)
            mock_copy_to_local_target.assert_called()
            mock_setup_baseline.assert_called_once_with(
                self.config, mock_copy_to_local_target.return_value)
