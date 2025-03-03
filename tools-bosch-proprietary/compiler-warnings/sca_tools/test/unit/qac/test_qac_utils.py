# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_qac_utils.py
# ----------------------------------------------------------------------------
""" Tests for qac/qac_utils.py """
import xml.etree.ElementTree as ET

from unittest import TestCase, mock
from unittest.mock import MagicMock, patch
from swq.qac import qac_utils
from swq.common.return_codes import RC_CMD_FAILED, RC_FILE_PARSE_FAILED, \
    RC_QAC_CONFIGURATION_INCONSISTENT, RC_QAC_MODULES_VERSION_MISMATCH, \
    RC_SUCCESS


class TestQacUtils(TestCase):
    """ TestQacUtils class """
    def setUp(self):
        self.config = mock.Mock(qac_bin_path='qac/bin/path',
                                qac_project_path='qac/project',
                                acf_file='acf.xml',
                                qac_modules=[],
                                project_root='/project/root',
                                custom_config_path='custom/config',
                                helper_logs_path='logs/path',
                                actual_sync_json='compile_commands.json',
                                severity_summary_xml_filepath='summary.xml',
                                analyze_list=None)

    @patch('swq.qac.qac_utils.QacVersion')
    def test_has_summary_export_true(self, mock_qac_version):
        """ Test has_summary_export_false() return true """
        instance = mock_qac_version.return_value
        instance.major_minor.return_value = (2019, 2)
        instance.is_helix.return_value = True
        self.assertTrue(qac_utils.has_summary_export(self.config))

        instance.major_minor.return_value = (2019, 1)
        self.assertFalse(qac_utils.has_summary_export(self.config))

        instance.is_helix.return_value = False
        instance.major_minor.return_value = (2, 4)
        self.assertFalse(qac_utils.has_summary_export(self.config))

    def test_get_components_from_acf_file(self):
        """Test get_components_from_acf_file()"""
        acf_filepath = 'foo'
        xml_content = '''<?xml version="1.0" encoding="UTF-8"?>
<acf xmlversion="2.0.0">
  <components>
    <component version="4.6.0" target="C++" name="qacpp"/>
    <component version="9.8.0" target="C" name="qac"/>
  </components>
</acf>'''

        expected_components = ['qacpp-4.6.0', 'qac-9.8.0']

        with patch('swq.qac.qac_utils.parse_xml_file') as mock_etree:
            mocked_getroot = mock.Mock()
            attrs = {'getroot.return_value': ET.fromstring(xml_content)}
            mocked_getroot.configure_mock(**attrs)
            mock_etree.return_value = mocked_getroot

            self.assertEqual(
                qac_utils.get_components_from_acf_file(acf_filepath),
                expected_components)

    def test_check_if_component_versions_differ(self):
        """Test check_if_component_versions_differ()"""
        # Versions match
        first_component = 'qacpp-4.7.0'
        second_component = 'qacpp-4.7.0'
        return_value = \
            qac_utils.check_if_component_versions_differ(
                first_component, second_component)
        self.assertFalse(return_value)

        # Versions mismatch
        first_component = 'qacpp-4.6.0'
        second_component = 'qacpp-4.7.0'
        return_value = \
            qac_utils.check_if_component_versions_differ(
                first_component, second_component)
        self.assertTrue(return_value)

    def test_verify_components_compatibility(self):
        """Test verify_components_compatibility()"""

        with patch('swq.qac.qac_utils.LOGGER'), \
            patch('swq.qac.qac_utils.get_components_from_acf_file') \
            as mock_get_components_from_acf_file, \
            patch('swq.qac.qac_utils.get_qac_installed_component_path') \
            as mock_get_qac_installed_component_path, \
            patch('swq.qac.qac_utils.path') as mock_os_path, \
            patch('swq.qac.qac_utils.log_and_exit') as mock_log_and_exit, \
            patch('swq.qac.qac_utils.'
                  'check_if_component_versions_differ') \
            as mock_qac_check_component_version:

            # Component is not present in ACF
            self.config.ignore_validation = False
            self.config.acf_file = mock.Mock()
            self.config.ignore_validation = False
            mock_get_components_from_acf_file.return_value = \
                ['qacpp-4.7.0']
            self.config.qac_modules = ['baseline-1.1.0']
            mock_get_qac_installed_component_path.return_value = 'some/path'
            mock_os_path.basename.return_value = 'qacpp-4.7.0'
            mock_qac_check_component_version.return_value = False
            qac_utils.verify_components_compatibility(self.config)
            mock_log_and_exit.assert_called_once_with(
                RC_QAC_CONFIGURATION_INCONSISTENT)
            mock_log_and_exit.reset_mock()
            mock_qac_check_component_version.reset_mock()

            self.config.ignore_validation = True
            mock_qac_check_component_version.return_value = True
            qac_utils.verify_components_compatibility(self.config)
            mock_log_and_exit.assert_not_called()

            # Component is present in ACF, but the version is differ from
            # components folder
            self.config.ignore_validation = False
            mock_qac_check_component_version.return_value = True
            mock_get_components_from_acf_file.return_value = \
                ['qacpp-4.7.0']
            self.config.qac_modules = ['qacpp-4.7.0']
            mock_get_qac_installed_component_path.return_value = 'some/path'
            mock_os_path.basename.return_value = 'qacpp-4.6.0'
            qac_utils.verify_components_compatibility(self.config)
            mock_qac_check_component_version.assert_called()
            mock_log_and_exit.assert_called_once_with(
                RC_QAC_MODULES_VERSION_MISMATCH)
            mock_log_and_exit.reset_mock()
            mock_qac_check_component_version.reset_mock()

            # Component from ACF cannot be found in components folder
            self.config.ignore_validation = False
            mock_qac_check_component_version.return_value = False
            mock_get_components_from_acf_file.return_value = \
                ['qacpp-4.7.0']
            self.config.qac_modules = ['qacpp-4.7.0']
            mock_get_qac_installed_component_path.return_value = None
            mock_os_path.basename.return_value = 'qacpp-4.6.0'
            qac_utils.verify_components_compatibility(self.config)
            mock_qac_check_component_version.assert_not_called()
            mock_log_and_exit.assert_not_called()

    def test_get_module_toolchain(self):
        """Test get_module_toolchain()"""
        xml_content = '''<?xml version="1.0" encoding="UTF-8"?>
<acf xmlversion="2.0.0">
  <components>
    <component version="4.6.0" target="C++" name="qacpp"/>
    <component version="1.1.0" target="C_CPP" name="namecheck"/>
  </components>
</acf>'''

        qacpp_module = 'qacpp-4.6.0'
        namecheck_module = 'namecheck-1.1.0'

        expected_cpp_toolchain = 'C++'
        expected_c_cpp_toolchain = 'C/C++'

        self.config.acf_file = mock.Mock()
        with patch('swq.qac.qac_utils.parse_xml_file') as mock_etree:
            mocked_getroot = mock.Mock()
            attrs = {'getroot.return_value': ET.fromstring(xml_content)}
            mocked_getroot.configure_mock(**attrs)
            mock_etree.return_value = mocked_getroot

            self.assertEqual(
                qac_utils.get_module_toolchain(self.config, qacpp_module),
                expected_cpp_toolchain)

            self.assertEqual(
                qac_utils.get_module_toolchain(self.config, namecheck_module),
                expected_c_cpp_toolchain)

    def test_resolve_filepath_list_from_path_or_pattern(self):
        """Test resolve_filepath_list_from_path_or_pattern()"""
        with patch('swq.qac.qac_utils.glob') as mock_glob:
            mock_glob.return_value = ["test/test/test.py", "test/test.py"]
            self.assertEqual(
                qac_utils.resolve_filepath_list_from_path_or_pattern(
                    "test.py"), ["test.py"])
            self.assertEqual(
                qac_utils.resolve_filepath_list_from_path_or_pattern(
                    "test/**/*.py"), ["test/test/test.py", "test/test.py"])

    def test_get_files_from_analyze_list(self):
        """Test get_files_from_analyze_list()"""
        self.config.get_absolute_path_or_relative_to_project_root = lambda x: x

        with patch('swq.qac.qac_utils.glob') as mock_glob, \
            patch('swq.qac.qac_utils.get_list_of_files_from_file') \
                    as mock_get_list_of_files_from_file:
            mock_glob.return_value = ["test/test/test.py", "test/test.py"]
            mock_get_list_of_files_from_file.return_value = [
                "test.py", "test/**/*.py"
            ]
            self.assertEqual(
                qac_utils.get_files_from_analyze_list(self.config),
                ["test.py", "test/test/test.py", "test/test.py"])

    def test_check_if_return_code_in_skip_list(self):
        """Tests check_if_return_code_in_skip_list()"""
        with patch('swq.qac.qac_utils.log_and_exit') as mock_log_and_exit:
            # skip code is in skip_exit_on_build_return_codes list
            self.config.skip_exit_on_build_return_codes = [0]
            message = ''
            return_code = 0
            exit_code = 1

            qac_utils.check_if_return_code_in_skip_list(
                self.config, return_code, message, exit_code)
            mock_log_and_exit.assert_not_called()

            # skip code is not in skip_exit_on_build_return_codes
            self.config.skip_exit_on_build_return_codes = [1]
            message = ''
            return_code = 2
            exit_code = 1

            qac_utils.check_if_return_code_in_skip_list(
                self.config, return_code, message, exit_code)
            mock_log_and_exit.assert_called_once_with(exit_code)

    def test_prepare_directory_tree(self):
        """Tests prepare_directory_tree()"""

        with patch.object(qac_utils, 'cleanup_qac_project_directory') \
            as mocked_cleanup_qac_project_directory, \
            patch.object(qac_utils, 'remove_qac_export_directories') \
                as mocked_remove_qac_export_directories, \
            patch.object(qac_utils,
                         'ensure_qac_project_initial_directory_tree_created') \
                as mocked_ensure_initial_dir_tree_created:

            # cleanup_on_create is set to False
            self.config.cleanup_on_create = False

            qac_utils.prepare_directory_tree(self.config)

            mocked_remove_qac_export_directories.assert_not_called()
            mocked_cleanup_qac_project_directory.assert_not_called()

            mocked_ensure_initial_dir_tree_created.\
                assert_called_once_with(self.config)

            # reset mocks
            mocked_ensure_initial_dir_tree_created.reset_mock()

            # cleanup_on_create is set to True

            self.config.cleanup_on_create = True

            qac_utils.prepare_directory_tree(self.config)

            mocked_remove_qac_export_directories.assert_called_once_with(
                self.config)
            mocked_cleanup_qac_project_directory.assert_called_once_with(
                self.config)

            mocked_ensure_initial_dir_tree_created.\
                assert_called_once_with(self.config)

    def test_configure_qac_software(self):
        """Tests configure_qac_software"""
        with patch(
            'swq.qac.license_checker.ensure_license_servers_configured') \
                as mocked_ensure_license_servers_configured, \
                patch.object(qac_utils, 'qac_commands') \
                as mocked_qac_commands, \
                patch.object(qac_utils, 'has_log_command'):

            # max_parallel_workers is set to 0
            self.config.max_parallel_workers = 0

            qac_utils.configure_qac_software(self.config)

            mocked_ensure_license_servers_configured.assert_called_once_with(
                self.config)
            mocked_qac_commands.set_debug_level.assert_called_once_with(
                self.config)
            mocked_qac_commands.set_maximum_cpu.assert_not_called()

            # reset mock calls
            mocked_ensure_license_servers_configured.reset_mock()
            mocked_qac_commands.reset_mock()

            # max_parallel_workers is set to 8
            max_parallel_workers = 8
            self.config.max_parallel_workers = max_parallel_workers

            qac_utils.configure_qac_software(self.config)

            mocked_ensure_license_servers_configured.assert_called_once_with(
                self.config)
            mocked_qac_commands.set_debug_level.assert_called_once_with(
                self.config)
            mocked_qac_commands.set_maximum_cpu.assert_called_once_with(
                self.config)

    def test_validate_analysis_results(self):
        """ Test validate_analysis_results"""
        with patch.object(qac_utils, 'path') as mock_path, \
            patch.object(qac_utils, 'log_and_exit') as mock_exit, \
            patch.object(qac_utils, 'load_json_file') as mock_load_json:

            mock_path.exists.return_value = False
            qac_utils.validate_analysis_results(self.config)
            mock_exit.assert_called_once()
            mock_exit.reset_mock()
            mock_load_json.reset_mock()

            mock_load_json.return_value = []
            mock_path.exists.return_value = True
            qac_utils.validate_analysis_results(self.config)
            mock_load_json.assert_called_once()
            mock_exit.assert_not_called()
            mock_load_json.reset_mock()

            mock_load_json.return_value = [{
                'module': 'qac',
                'return_code': 2,
                'path': 'path/to/file.ext'
            }]
            mock_path.exists.return_value = True
            qac_utils.validate_analysis_results(self.config)
            mock_load_json.assert_called_once()
            mock_exit.assert_called_once()

    @patch('swq.qac.qac_commands.export_project_summary')
    @patch('swq.qac.qac_utils.log_and_exit')
    def test_get_list_of_files_from_severity_summary_xml(
            self, mock_log_and_exit, mock_export_project_summary):
        """Test get_list_of_files_from_severity_summary_xml()"""
        xml_root = MagicMock()
        file1 = MagicMock()
        file1.find.return_value = MagicMock(text='file1')
        file2 = MagicMock()
        file2.find.return_value = MagicMock(text='file2')
        xml_root.iter.return_value = [file1, file2]
        safe_load_xml = MagicMock(return_value=MagicMock(getroot=MagicMock(
            return_value=xml_root)))

        mock_export_project_summary.return_value = (None, 0)

        with patch('swq.qac.qac_utils.safe_load_xml', safe_load_xml):
            files = qac_utils.get_list_of_files_from_severity_summary_xml(
                self.config)

        self.assertEqual(len(files), 2)
        self.assertIn("file1", files)
        self.assertIn("file2", files)
        mock_log_and_exit.assert_not_called()

        # Failed to parse severity summary XML

        file1.find.return_value = AttributeError
        xml_root.iter.return_value = [file1]
        safe_load_xml = MagicMock(return_value=MagicMock(getroot=MagicMock(
            return_value=xml_root)))

        with patch('swq.qac.qac_utils.safe_load_xml', safe_load_xml):
            qac_utils.get_list_of_files_from_severity_summary_xml(self.config)

        mock_log_and_exit.assert_called_once_with(RC_FILE_PARSE_FAILED)
        mock_log_and_exit.reset_mock()

        # Severity summary export failed
        mock_export_project_summary.return_value = (None, 1)
        with patch('swq.qac.qac_utils.safe_load_xml'):
            qac_utils.get_list_of_files_from_severity_summary_xml(self.config)

        mock_log_and_exit.assert_called_once_with(RC_CMD_FAILED)

    @patch('swq.qac.qac_utils.log_and_exit')
    def test_get_relevant_files_for_analysis_and_exit_if_none(
            self, mock_log_and_exit):
        """Test get_relevant_files_for_analysis_and_exit_if_none()"""
        self.config.analyze_list = 'foo'
        files_list = ['file1', 'file2', 'file4', 'file5']
        files_in_project = ['file1', 'file2', 'file3', 'file6']

        relevant_files = \
            qac_utils.get_relevant_files_for_analysis_and_exit_if_none(
                files_list, files_in_project, self.config.analyze_list)

        self.assertEqual(len(relevant_files), 2)
        self.assertIn('file1', relevant_files)
        self.assertIn('file2', relevant_files)
        mock_log_and_exit.assert_not_called()
        mock_log_and_exit.reset_mock()

        files_list = ['file3', 'file4']
        files_in_project = ['file5', 'file6']

        qac_utils.get_relevant_files_for_analysis_and_exit_if_none(
            files_list, files_in_project, self.config.analyze_list)

        mock_log_and_exit.assert_called_with(RC_SUCCESS)
        mock_log_and_exit.reset_mock()

        files_list = ['file1', 'file2', 'file3']
        files_in_project = ['file1', 'file2', 'file3']

        relevant_files = \
            qac_utils.get_relevant_files_for_analysis_and_exit_if_none(
                files_list, files_in_project, self.config.analyze_list)

        self.assertEqual(len(relevant_files), 3)
        self.assertIn('file1', relevant_files)
        self.assertIn('file2', relevant_files)
        self.assertIn('file3', relevant_files)
        mock_log_and_exit.assert_not_called()
