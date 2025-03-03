# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_create.py
# ----------------------------------------------------------------------------
"""Tests for qac create module integration"""

from unittest import TestCase
from unittest.mock import patch
from os import path

from test.module_integration.qac.shared_mocks import \
    SharedMocks
from swq.qac import create as create_module
from swq.qac import populate


# pylint: disable=R0902, R0915
class TestModuleQacCreate(TestCase):
    """Tests class for QAC Create module"""
    def setUp(self):

        self.shared_mocks = SharedMocks()
        self.shared_mocks.config. \
            get_absolute_path_or_relative_to_project_root.return_value = \
            path.join(self.shared_mocks.config.via_path, 'suppress_h.via')

    def test_qac_setup(self):
        """Tests qac_setup()"""
        with patch('swq.qac.license_checker.'
                    '_license_already_set_in_global_config_xml') \
                as mock_license_set_in_xml, \
                patch('swq.qac.qac_commands.run_command') \
                as mock_run_command, \
                patch.object(create_module, 'prepare_directory_tree'), \
                patch.object(create_module,
                             'verify_components_compatibility'), \
                patch.object(create_module,
                             'ensure_configuration_file_exists'), \
                patch.object(create_module, 'link_help_pages_to_warnings'), \
                patch.object(create_module, 'generate_analysis_filter_file'),\
                patch('swq.qac.suppress._get_analysis_excluded_header_paths'),\
                patch('swq.qac.suppress.write_lines_to_file'), \
                patch('swq.qac.suppress.makedirs'), \
                patch('os.path.normcase') as mock_path_normcase, \
                patch.object(create_module, 'get_module_toolchain') \
                as mock_get_module_toolchain, \
                patch('swq.qac.qac_utils.has_log_command') \
                as mock_has_log_command:

            mock_run_command.return_value = ('', 0)
            mock_path_normcase.return_value = self.shared_mocks.source_root
            mock_get_module_toolchain.return_value = \
                self.shared_mocks.config.module_toolchain
            mock_has_log_command.return_value = False

            mocked_calls = self.shared_mocks.get_mocked_calls()

            # Test case with all configuration parameters set
            mock_license_set_in_xml.return_value = False

            expected_calls = []
            expected_calls.extend(mocked_calls.set_license_server)
            expected_calls.extend(mocked_calls.list_license_servers)
            expected_calls.extend(mocked_calls.check_license)
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.set_cpus)
            expected_calls.extend(mocked_calls.create_qac_project)
            expected_calls.extend(mocked_calls.post_create_commands)
            expected_calls.extend(mocked_calls.set_default_config)
            expected_calls.extend(mocked_calls.set_source_root)
            expected_calls.extend(mocked_calls.setup_c_as_cpp_extensions)
            expected_calls.extend(mocked_calls.apply_sync_settings)
            expected_calls.extend(mocked_calls.apply_sync_filter)
            expected_calls.extend(mocked_calls.apply_path_blacklist)
            expected_calls.extend(mocked_calls.suppress_c_header)
            expected_calls.extend(mocked_calls.suppress_file_in_static_list_a)

            create_module.qac_setup(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case with license already set in XML
            mock_license_set_in_xml.return_value = True
            mock_has_log_command.return_value = True
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.list_license_servers)
            expected_calls.extend(mocked_calls.check_license)
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.set_cpus)
            expected_calls.extend(mocked_calls.create_qac_project)
            expected_calls.extend(mocked_calls.post_create_commands)
            expected_calls.extend(mocked_calls.set_default_config)
            expected_calls.extend(mocked_calls.set_source_root)
            expected_calls.extend(mocked_calls.setup_c_as_cpp_extensions)
            expected_calls.extend(mocked_calls.apply_sync_settings)
            expected_calls.extend(mocked_calls.apply_sync_filter)
            expected_calls.extend(mocked_calls.apply_path_blacklist)
            expected_calls.extend(mocked_calls.suppress_c_header)
            expected_calls.extend(mocked_calls.suppress_file_in_static_list_a)

            create_module.qac_setup(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case with verbosity unset
            self.shared_mocks.config.verbose = False
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.set_cpus)
            expected_calls.extend(mocked_calls.create_qac_project)
            expected_calls.extend(mocked_calls.post_create_commands)
            expected_calls.extend(mocked_calls.set_default_config)
            expected_calls.extend(mocked_calls.set_source_root)
            expected_calls.extend(mocked_calls.setup_c_as_cpp_extensions)
            expected_calls.extend(mocked_calls.apply_sync_settings)
            expected_calls.extend(mocked_calls.apply_sync_filter)
            expected_calls.extend(mocked_calls.apply_path_blacklist)
            expected_calls.extend(mocked_calls.suppress_c_header)
            expected_calls.extend(mocked_calls.suppress_file_in_static_list_a)

            create_module.qac_setup(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case with max_parallel_workers unset
            self.shared_mocks.config.max_parallel_workers = None
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.create_qac_project)
            expected_calls.extend(mocked_calls.post_create_commands)
            expected_calls.extend(mocked_calls.set_default_config)
            expected_calls.extend(mocked_calls.set_source_root)
            expected_calls.extend(mocked_calls.setup_c_as_cpp_extensions)
            expected_calls.extend(mocked_calls.apply_sync_settings)
            expected_calls.extend(mocked_calls.apply_sync_filter)
            expected_calls.extend(mocked_calls.apply_path_blacklist)
            expected_calls.extend(mocked_calls.suppress_c_header)
            expected_calls.extend(mocked_calls.suppress_file_in_static_list_a)

            create_module.qac_setup(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case with QACLI_POST_CREATE_COMMANDS unset
            self.shared_mocks.config.qacli_post_create_commands = []
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.create_qac_project)
            expected_calls.extend(mocked_calls.set_default_config)
            expected_calls.extend(mocked_calls.set_source_root)
            expected_calls.extend(mocked_calls.setup_c_as_cpp_extensions)
            expected_calls.extend(mocked_calls.apply_sync_settings)
            expected_calls.extend(mocked_calls.apply_sync_filter)
            expected_calls.extend(mocked_calls.apply_path_blacklist)
            expected_calls.extend(mocked_calls.suppress_c_header)
            expected_calls.extend(mocked_calls.suppress_file_in_static_list_a)

            create_module.qac_setup(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case with C files analyzed as C
            self.shared_mocks.config.c_files_analyzed_as_c = True
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.create_qac_project)
            expected_calls.extend(mocked_calls.set_default_config)
            expected_calls.extend(mocked_calls.set_source_root)
            expected_calls.extend(mocked_calls.apply_sync_settings)
            expected_calls.extend(mocked_calls.apply_sync_filter)
            expected_calls.extend(mocked_calls.apply_path_blacklist)
            expected_calls.extend(mocked_calls.suppress_c_header)
            expected_calls.extend(mocked_calls.suppress_file_in_static_list_a)

            create_module.qac_setup(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case without 'INCLUDE_PATH' SYNC setting
            self.shared_mocks.config.qac_sync_settings_include_path = []
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.create_qac_project)
            expected_calls.extend(mocked_calls.set_default_config)
            expected_calls.extend(mocked_calls.set_source_root)
            expected_calls.extend(mocked_calls.apply_sync_filter)
            expected_calls.extend(mocked_calls.apply_path_blacklist)
            expected_calls.extend(mocked_calls.suppress_c_header)
            expected_calls.extend(mocked_calls.suppress_file_in_static_list_a)

            create_module.qac_setup(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case without SYNC blacklist
            self.shared_mocks.config.project_sync_path_blacklist = []
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.create_qac_project)
            expected_calls.extend(mocked_calls.set_default_config)
            expected_calls.extend(mocked_calls.set_source_root)
            expected_calls.extend(mocked_calls.apply_path_blacklist)
            expected_calls.extend(mocked_calls.suppress_c_header)
            expected_calls.extend(mocked_calls.suppress_file_in_static_list_a)

            create_module.qac_setup(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case without analysis blacklist
            self.shared_mocks.config.qac_analysis_path_blacklist = []
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.create_qac_project)
            expected_calls.extend(mocked_calls.set_default_config)
            expected_calls.extend(mocked_calls.set_source_root)
            expected_calls.extend(mocked_calls.suppress_c_header)
            expected_calls.extend(mocked_calls.suppress_file_in_static_list_a)

            create_module.qac_setup(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case without helper_suppress_c_header
            self.shared_mocks.config.helper_suppress_c_header = False
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.create_qac_project)
            expected_calls.extend(mocked_calls.set_default_config)
            expected_calls.extend(mocked_calls.set_source_root)
            expected_calls.extend(mocked_calls.suppress_file_in_static_list_a)

            create_module.qac_setup(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case without helper_suppress_file_list_a
            self.shared_mocks.config.helper_suppress_file_list_a = False
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.create_qac_project)
            expected_calls.extend(mocked_calls.set_default_config)
            expected_calls.extend(mocked_calls.set_source_root)

            create_module.qac_setup(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

    def test_qac_sync(self):
        """Tests qac_sync()"""
        with patch('swq.qac.license_checker.'
                   '_license_already_set_in_global_config_xml') \
                as mock_license_set_in_xml, \
                patch('swq.qac.qac_commands.run_command') \
                as mock_run_command, \
                patch('swq.qac.baseline.os_path.exists') \
                as mock_os_path_exists, \
                patch.object(populate, 'check_if_file_exist_and_exit_if_not'),\
                patch.object(populate,
                             'check_if_filepath_exists_and_exit_if_not'),\
                patch.object(populate,
                             'ensure_qac_project_directory_tree_created'),\
                patch.object(populate, 'retrieve_validate_baseline_file'),\
                patch.object(populate,
                             'filter_project_populating_input_file'),\
                patch.object(populate, 'makedirs'), \
                patch.object(populate, 'write_lines_to_file'), \
                patch('swq.qac.qac_utils.has_log_command') \
                as mock_has_log_command, \
                patch.object(populate, 'QacVersion') as mock_qac_version, \
                patch.object(populate, 'open_t'):

            mock_run_command.return_value = ('', 0)
            mock_os_path_exists.return_value = True
            mock_license_set_in_xml.return_value = False
            mock_has_log_command.return_value = False
            mock_qac_version.return_value.major_minor.return_value = (2022, 2)

            # Test case with SYNC_TYPE = JSON
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_license_server)
            expected_calls.extend(mocked_calls.list_license_servers)
            expected_calls.extend(mocked_calls.check_license)
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.set_cpus)
            expected_calls.extend(mocked_calls.build_project_without_shell)
            expected_calls.extend(mocked_calls.setup_baseline)
            expected_calls.extend(mocked_calls.sync_project_json)
            expected_calls.extend(mocked_calls.project_files)
            expected_calls.extend(mocked_calls.remove_files_from_project)

            populate.qac_sync(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case with SYNC_TYPE = BUILD_LOG and BUILD_SHELL is set
            self.shared_mocks.config.sync_type = "BUILD_LOG"
            self.shared_mocks.config.use_python_build_shell = True
            mock_has_log_command.return_value = True
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_license_server)
            expected_calls.extend(mocked_calls.list_license_servers)
            expected_calls.extend(mocked_calls.check_license)
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.set_cpus)
            expected_calls.extend(mocked_calls.build_project_with_shell)
            expected_calls.extend(mocked_calls.setup_baseline)
            expected_calls.extend(mocked_calls.sync_project_build_log)
            expected_calls.extend(mocked_calls.project_files)
            expected_calls.extend(mocked_calls.remove_files_from_project)

            populate.qac_sync(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case with SYNC_TYPE = MONITOR
            self.shared_mocks.config.sync_type = "MONITOR"
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_license_server)
            expected_calls.extend(mocked_calls.list_license_servers)
            expected_calls.extend(mocked_calls.check_license)
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.set_cpus)
            expected_calls.extend(mocked_calls.setup_baseline)
            expected_calls.extend(mocked_calls.sync_project_monitor)
            expected_calls.extend(mocked_calls.project_files)
            expected_calls.extend(mocked_calls.remove_files_from_project)

            populate.qac_sync(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case with SYNC_TYPE = JSON and SYNC_BUILD_COMMAND is not set
            self.shared_mocks.config.sync_type = "JSON"
            self.shared_mocks.config.sync_build_command = None
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_license_server)
            expected_calls.extend(mocked_calls.list_license_servers)
            expected_calls.extend(mocked_calls.check_license)
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.set_cpus)
            expected_calls.extend(mocked_calls.setup_baseline)
            expected_calls.extend(mocked_calls.sync_project_json)
            expected_calls.extend(mocked_calls.project_files)
            expected_calls.extend(mocked_calls.remove_files_from_project)

            populate.qac_sync(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case with SYNC_TYPE = JSON
            # and HELPER_REMOVE_FILE_LIST is not set
            self.shared_mocks.config.helper_remove_file_list = []
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_license_server)
            expected_calls.extend(mocked_calls.list_license_servers)
            expected_calls.extend(mocked_calls.check_license)
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.set_cpus)
            expected_calls.extend(mocked_calls.setup_baseline)
            expected_calls.extend(mocked_calls.sync_project_json)
            expected_calls.extend(mocked_calls.project_files)

            populate.qac_sync(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()

            # Test case when baseline file not exists
            mock_os_path_exists.return_value = False
            mock_qac_version.return_value.major_minor.return_value = (2021, 2)
            mocked_calls = self.shared_mocks.get_mocked_calls()

            expected_calls = []
            expected_calls.extend(mocked_calls.set_license_server)
            expected_calls.extend(mocked_calls.list_license_servers)
            expected_calls.extend(mocked_calls.check_license)
            expected_calls.extend(mocked_calls.set_debug_level)
            expected_calls.extend(mocked_calls.enable_project_logging)
            expected_calls.extend(mocked_calls.set_cpus)
            expected_calls.extend(mocked_calls.sync_project_json)

            populate.qac_sync(self.shared_mocks.config)
            mock_run_command.assert_has_calls(expected_calls)
            self.assertEqual(mock_run_command.call_args_list, expected_calls)
            mock_run_command.reset_mock()
