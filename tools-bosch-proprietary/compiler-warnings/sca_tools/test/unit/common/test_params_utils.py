# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_params_utils.py
# ----------------------------------------------------------------------------
"""Tests for swq.common.params/params_utils.py"""

import os
from unittest import TestCase, mock

from swq.common.params.params_utils import collect_cli_parameters, \
    parse_configuration_files
from swq.common.return_codes import RC_INVALID_PARAMETER


class TestParamsUtils(TestCase):
    """TestParamsUtils class"""
    def setUp(self):
        self.datastore_configs_path \
            = os.path.join(os.path.dirname(__file__), 'datastore_paths')

    def test_collect_cli_parameters(self):
        """Test test_collect_cli_parameters()"""
        param1_alias = 'parameter1'
        param1_value = 'value1'
        param2_alias = 'parameter2'
        param2_cli_option = 'parameter2_cli'
        param2_value = 'value2'
        param3_alias = 'parameter3'
        cli_args = {
            param1_alias: param1_value,
            param2_cli_option: param2_value,
            'not_expected_option': 'c'
        }
        param1_properties = mock.Mock(key=param1_alias,
                                      cli_option=param1_alias)
        param2_properties = mock.Mock(key=param2_alias,
                                      cli_option=param2_cli_option)
        param3_properties = mock.Mock(key=param3_alias,
                                      cli_option=param3_alias)
        cli_parameters = [
            param1_properties, param2_properties, param3_properties
        ]
        expected_result = {
            param1_alias: param1_value,
            param2_alias: param2_value
        }

        actual_result = collect_cli_parameters(cli_args, cli_parameters)

        self.assertEqual(actual_result, expected_result)

    def test_parse_configuration_files(self):
        """Tests parse_configuration_files() method"""
        params_mock = mock.MagicMock(
            key=mock.MagicMock(key='key', alias='key'),
            foo=mock.MagicMock(key='foo', alias='foo'),
            extra_parameter1=mock.MagicMock(key='extra_parameter1',
                                            alias='extra_parameter1'),
            extra_parameter1_1=mock.MagicMock(key='extra_parameter1_1',
                                              alias='extra_parameter1_1'),
            extra_parameter2=mock.MagicMock(key='extra_parameter2',
                                            alias='extra_parameter2'))

        params = [
            params_mock.key, params_mock.foo, params_mock.extra_parameter1,
            params_mock.extra_parameter1_1, params_mock.extra_parameter2
        ]

        first_datastore_path = os.path.join(self.datastore_configs_path,
                                            'datastore_path_first.json')
        second_datastore_path = os.path.join(self.datastore_configs_path,
                                             'datastore_path_second.json')
        third_datastore_path = os.path.join(self.datastore_configs_path,
                                            'datastore_path_third.json')
        fourth_datastore_path = os.path.join(self.datastore_configs_path,
                                             'datastore_path_fourth.json')

        first_datastore_target = 'first'
        second_datastore_target = 'second'

        # single datastore_path, without datastore_target
        datastore_paths = [first_datastore_path]
        datastore_targets = []

        merged_input_parameters = {
            'datastore_path': datastore_paths,
            'datastore_target': datastore_targets
        }

        (actual_general_config,
         actual_target_config) = parse_configuration_files(
             merged_input_parameters, datastore_paths, params,
             'datastore_target')

        expected_general_config = {'key': 'value', 'foo': 'bar'}
        expected_target_config = {}

        self.assertEqual(actual_general_config, expected_general_config)
        self.assertEqual(actual_target_config, expected_target_config)

        # multiple datastore_path, single datastore_target
        datastore_paths = [first_datastore_path, third_datastore_path]
        datastore_targets = [first_datastore_target]

        merged_input_parameters = {
            'datastore_path': datastore_paths,
            'datastore_target': datastore_targets
        }

        (actual_general_config,
         actual_target_config) = parse_configuration_files(
             merged_input_parameters, datastore_paths, params,
             'datastore_target')

        expected_general_config = {'key': 'value', 'foo': 'bar'}
        expected_target_config = {'extra_parameter1': 'value1'}

        self.assertEqual(actual_general_config, expected_general_config)
        self.assertEqual(actual_target_config, expected_target_config)

        # multiple datastore_path, single data_store target with overwriting
        datastore_paths = [
            first_datastore_path, third_datastore_path, second_datastore_path
        ]
        datastore_targets = [first_datastore_target]

        merged_input_parameters = {
            'datastore_path': datastore_paths,
            'datastore_target': datastore_targets
        }

        (actual_general_config,
         actual_target_config) = parse_configuration_files(
             merged_input_parameters, datastore_paths, params,
             'datastore_target')

        expected_general_config = {'key': 'value', 'foo': 'bar'}
        expected_target_config = {'extra_parameter1': 'not_value1'}

        self.assertEqual(actual_general_config, expected_general_config)
        self.assertEqual(actual_target_config, expected_target_config)

        # multiple datastore_path, multiple datastore_target, with overwriting
        datastore_paths = [second_datastore_path, third_datastore_path]
        datastore_targets = [first_datastore_target, second_datastore_target]

        merged_input_parameters = {
            'datastore_path': datastore_paths,
            'datastore_target': datastore_targets
        }

        (actual_general_config,
         actual_target_config) = parse_configuration_files(
             merged_input_parameters, datastore_paths, params,
             'datastore_target')

        expected_general_config = {}
        expected_target_config = {
            'extra_parameter1': 'value1',
            'extra_parameter2': 'value2'
        }

        self.assertEqual(actual_general_config, expected_general_config)
        self.assertEqual(actual_target_config, expected_target_config)

        # multiple datastore_path, multiple datastore_target, without
        # overwriting
        datastore_paths = [second_datastore_path, fourth_datastore_path]
        datastore_targets = [first_datastore_target, second_datastore_target]

        merged_input_parameters = {
            'datastore_path': datastore_paths,
            'datastore_target': datastore_targets
        }

        (actual_general_config,
         actual_target_config) = parse_configuration_files(
             merged_input_parameters, datastore_paths, params,
             'datastore_target')

        expected_general_config = {}
        expected_target_config = {
            'extra_parameter1': 'not_value1',
            'extra_parameter2': 'value2',
            'extra_parameter1_1': 'value1_1'
        }

        self.assertEqual(actual_general_config, expected_general_config)
        self.assertEqual(actual_target_config, expected_target_config)

        # datastore_target does not exist
        with mock.patch('swq.common.params.params_utils.log_and_exit') \
            as mocked_log_and_exit:
            expected_exception = Exception('datastore_taget does not exist')
            mocked_log_and_exit.side_effect = expected_exception

            with self.assertRaises(Exception) as actual_exception:

                datastore_paths = \
                    [second_datastore_path, fourth_datastore_path]
                datastore_targets = ['non_existent_target']

                merged_input_parameters = {
                    'datastore_path': datastore_paths,
                    'datastore_target': datastore_targets
                }

                (actual_general_config,
                 actual_target_config) = parse_configuration_files(
                     merged_input_parameters, datastore_paths, params,
                     'datastore_target')

                expected_general_config = {}
                expected_target_config = {}

                self.assertEqual(actual_general_config,
                                 expected_general_config)
                self.assertEqual(actual_target_config, expected_target_config)
                self.assertEqual(expected_exception, actual_exception)

                mocked_log_and_exit.assert_called_once_with(
                    RC_INVALID_PARAMETER)
