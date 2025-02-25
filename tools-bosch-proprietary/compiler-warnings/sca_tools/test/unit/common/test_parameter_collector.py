# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_parameter_collector.py
# ----------------------------------------------------------------------------
"""Tests for swq/common/params/parameter_collector.py"""
from os import path
from unittest import TestCase
from unittest.mock import Mock, patch
from swq.common.params.parameter_collector import _validate_parameter_type
from swq.common.params.parameter_properties import ParameterProperties
from swq.common.params.params_utils import existing_path


class TestValidateParameterType(TestCase):
    """TestValidateParameterType class"""
    def test_validate_parameter_type_valid_input(self):
        """Test _validate_parameter_type()"""
        # Test case for valid input
        mock_parameter = Mock(spec=ParameterProperties)
        mock_parameter.list = False
        mock_parameter.type = int
        mock_project_root = None

        # Test with integer input
        input_data = 42
        expected_output = input_data
        self.assertEqual(
            _validate_parameter_type(mock_parameter, input_data,
                                     mock_project_root), expected_output)

        # Test with string input
        input_data = "42"
        expected_output = 42
        self.assertEqual(
            _validate_parameter_type(mock_parameter, input_data,
                                     mock_project_root), expected_output)

    def test_validate_parameter_type_invalid_input(self):
        """Test _validate_parameter_type()"""
        # Test case for invalid input
        mock_parameter = Mock(spec=ParameterProperties)
        mock_parameter.list = False
        mock_parameter.type = int
        mock_project_root = None

        # Test with invalid input type
        input_data = [1, 2, 3]
        with self.assertRaises(ValueError):
            _validate_parameter_type(mock_parameter, input_data,
                                     mock_project_root)

    def test_validate_parameter_type_valid_input_list(self):
        """Test _validate_parameter_type()"""
        # Test case for valid input list
        mock_parameter = Mock(spec=ParameterProperties)
        mock_parameter.list = True
        mock_parameter.type = int
        mock_project_root = None

        # Test with integer input list
        input_data = [1, 2, 3]
        expected_output = [1, 2, 3]
        self.assertEqual(
            _validate_parameter_type(mock_parameter, input_data,
                                     mock_project_root), expected_output)

        # Test with string input list
        input_data = ["1", "2", "3"]
        expected_output = [1, 2, 3]
        self.assertEqual(
            _validate_parameter_type(mock_parameter, input_data,
                                     mock_project_root), expected_output)

    def test_validate_parameter_type_invalid_input_list(self):
        """Test _validate_parameter_type()"""
        # Test case for invalid input list
        mock_parameter = Mock(spec=ParameterProperties)
        mock_parameter.list = False
        mock_parameter.type = int
        mock_project_root = None

        # Test with invalid input type list
        input_data = [1, 2, 3]
        with self.assertRaises(ValueError):
            _validate_parameter_type(mock_parameter, input_data,
                                     mock_project_root)

    @patch('swq.common.params.parameter_collector.check_readable_file')
    def test_validate_parameter_type_existing_path(self, mocked_file_check):
        """Test _validate_parameter_type()"""
        # Test case for existing path
        mock_parameter = Mock(spec=ParameterProperties)
        mock_parameter.list = False
        mock_parameter.type.__name__ = 'existing_path'
        mock_parameter.type = existing_path
        mock_project_root = "/root"

        # Test with existing path
        input_data = "test.txt"
        expected_path_checked = path.normpath(
            path.join(mock_project_root, input_data))
        mocked_file_check.return_value = expected_path_checked
        self.assertEqual(
            _validate_parameter_type(mock_parameter, input_data,
                                     mock_project_root), expected_path_checked)
        mocked_file_check.assert_called_once_with(expected_path_checked)
        mocked_file_check.reset_mock()

        input_data = expected_path_checked = "/test.txt"
        mocked_file_check.return_value = expected_path_checked
        self.assertEqual(
            _validate_parameter_type(mock_parameter, input_data,
                                     mock_project_root), expected_path_checked)
        mocked_file_check.assert_called_once_with(expected_path_checked)
