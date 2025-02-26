# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	test_config.py
# Author(s): 	Claudia Chehade (CC-AD/ESW4)
# ----------------------------------------------------------------------------

import os
from unittest import TestCase

import sca_tools
import qac.config_qac_parser as config_qac_parser

from . import test_common
from .test_common import QAC_BIN_PATH, MOCK_ENTRYPOINTS

_CURRENT_PATH = os.getcwd()


class TestConfig(TestCase):
    def setUp(self):
        os.environ["QAC_PATH"] = QAC_BIN_PATH
        self.confInst = test_common.get_config(_CURRENT_PATH,
                                               "test_buildlog.json",
                                               QAC_BIN_PATH, "create")
        self.prqa_helper_filepath = test_common.get_prqa_helper_filepath(
            _CURRENT_PATH, "test_buildlog.json")

    def test_get_target_configuration(self):
        os.chdir(_CURRENT_PATH)
        # test whether to get an attribute from the target configuration
        actual_acf_file = self.confInst.acf_file
        expected_acf_file = os.path.join(_CURRENT_PATH, "cfg", "acf",
                                         "helix2019.2_1.5_ccda_cpp.acf")
        self.assertTrue(expected_acf_file, actual_acf_file)

    def test_get_general_configuration(self):
        os.chdir(_CURRENT_PATH)
        # test whether to get an attribute from the general configuration
        actual_rcf_file = self.confInst.rcf_file
        expected_rcf_file = os.path.abspath(
            os.path.join(_CURRENT_PATH, "..", "..", "config", "rcf",
                         "helix2019.2_1.5_ccda_cpp.rcf"))
        self.assertTrue(expected_rcf_file, actual_rcf_file)

    def test_get_commandline_configuration(self):
        os.chdir(_CURRENT_PATH)
        # test whether to get an attribute from the commandline configuration
        actual_project_path = self.confInst.qac_project_path
        expected_project_path = os.path.join(_CURRENT_PATH, "integration_test",
                                             "bin", "qac1.5")
        self.assertEqual(expected_project_path, actual_project_path)

    def test_overwriting_general_by_commandline_configuration(self):
        os.chdir(_CURRENT_PATH)
        # test overwriting the general configuration by command line
        args = [
            'qac', 'analyze', '--datastore_path', self.prqa_helper_filepath,
            '--qac_bin_path', QAC_BIN_PATH, '--datastore_target', 'test_1_5',
            '--project_root', _CURRENT_PATH, '-al', '[\"build\"]'
        ]
        parsed_args = sca_tools._parse_arguments(MOCK_ENTRYPOINTS, args)
        self.confInst = config_qac_parser.parse_configuration_dicts(
            self.prqa_helper_filepath, vars(parsed_args))

        actual_analyze_list = self.confInst.analyze_list
        expected_analyze_list = '[\"build\"]'
        self.assertEqual(expected_analyze_list, actual_analyze_list)

    def test_overwriting_target_by_commandline_configuration(self):
        os.chdir(_CURRENT_PATH)
        # test overwriting the target configuration by command line
        args = [
            'qac', 'create', '--datastore_path', self.prqa_helper_filepath,
            '--qac_bin_path', QAC_BIN_PATH, '--datastore_target', 'test_1_5',
            '--project_root', _CURRENT_PATH, '--qac_project_path',
            _CURRENT_PATH
        ]
        parsed_args = sca_tools._parse_arguments(MOCK_ENTRYPOINTS, args)
        confInst = config_qac_parser.parse_configuration_dicts(
            self.prqa_helper_filepath, vars(parsed_args))

        actual_project_path = confInst.qac_project_path
        expected_project_path = _CURRENT_PATH
        self.assertEqual(expected_project_path, actual_project_path)

    def test_get_path_relative_to_project_root(self):
        os.chdir(_CURRENT_PATH)
        # test get_path_relative_to_project_root
        build_path = os.path.join('sca_tools', 'integration_test', 'test',
                                  'testdata', 'src', 'build')
        actual_resolved_path = self.confInst.get_path_relative_to_project_root(
            build_path)
        expected_resolved_filepath = os.path.join(_CURRENT_PATH, 'build')
        self.assertTrue(expected_resolved_filepath, actual_resolved_path)
