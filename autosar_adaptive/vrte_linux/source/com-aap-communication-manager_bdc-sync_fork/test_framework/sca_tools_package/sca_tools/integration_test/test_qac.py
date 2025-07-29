# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename:     test_qac.py
# Author(s):     Claudia Chehade (CC-AD/ESW4)
# ----------------------------------------------------------------------------

import os
from unittest import TestCase

from common.logger import LOGGER
import qac.qac as qac

from . import test_common
from .test_common import QAC_BIN_PATH

_CURRENT_PATH = os.getcwd()


class TestQAC(TestCase):
    def setUp(self):
        self.dirpath = os.getcwd()
        LOGGER.info('Current path is {}'.format(self.dirpath))

        self.conf = test_common.get_config(_CURRENT_PATH, "test.json",
                                           QAC_BIN_PATH, 'create')
        self.expected_report_path = os.path.join(_CURRENT_PATH,
                                                 "integration_test",
                                                 "testdata", "expected")

    def test_check_analysis_output_for_nonzeros(self):
        os.chdir(_CURRENT_PATH)
        actual_output_log_file_harmful = os.path.join(
            self.expected_report_path,
            "analyze_output_catastrophic_backtracking.txt")
        str1 = 'path=/home/pbt2kor/aos/repos/carma/carma_qac_scripts/iceoryx/'\
            'iceoryx_posh/source/mepoo/memory_manager.cpp, module=namecheck, '\
            'return_code=1'
        str2 = 'path=/home/pbt2kor/aos/repos/carma/carma_qac_scripts/qaf,'\
            ' module=rcma, return_code=1'
        expected_failed_files = [str1, str2]
        actual_failed_files = qac.check_analysis_output_for_nonzeros(
            self.conf, actual_output_log_file_harmful, 0)
        self.assertEqual(actual_failed_files, expected_failed_files,
                         'Found failed files not like expected')
