########################################################################################################################
#
# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
Check debug features.
'''

import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent))

import pytest
import unittest
import lib.utils as utils
from lib.dia_log_level_manager import LogLevelManager, LogLevel

from lib.udstest import UdsTestCase, MissingTestDesign

class CheckLogLevelManager(UdsTestCase):
    @MissingTestDesign()
    @pytest.mark.skip(reason="DeveloperScript")
    def test_CheckLogLevelManager(self):
        """
        Assumes that the default log level is set to ERROR in startup.sh.
        """
        llm = LogLevelManager(self.dc)

        test_step = 'Prepare Test'
        self.assertTrue(llm.set_log_level(LogLevel.ERROR), msg = test_step)

        test_step = 'Check log level'
        self.assertTrue(LogLevel.ERROR == llm.get_log_level())
        self.assertTrue(LogLevel.ERROR == LogLevel(utils.get_tracelevel(self.dc)))

        test_step = 'Set log level to WARNING'
        self.assertTrue(llm.set_log_level(LogLevel.WARNING), msg = test_step)

        test_step = 'Check log level'
        self.assertTrue(LogLevel.WARNING == llm.get_log_level())
        self.assertTrue(LogLevel.WARNING == LogLevel(utils.get_tracelevel(self.dc)))

        test_step = 'Set log level to MINIMAL'
        self.assertTrue(llm.set_log_level(LogLevel.MINIMAL), msg = test_step)

        test_step = 'Check log level'
        self.assertTrue(LogLevel.MINIMAL == llm.get_log_level())
        self.assertTrue(LogLevel.MINIMAL == LogLevel(utils.get_tracelevel(self.dc)))

        test_step = 'Set log level to WARNING'
        self.assertTrue(llm.set_log_level(LogLevel.WARNING), msg = test_step)

        test_step = 'Check log level'
        self.assertTrue(LogLevel.WARNING == llm.get_log_level())
        self.assertTrue(LogLevel.WARNING == LogLevel(utils.get_tracelevel(self.dc)))

        test_step = 'Restore log level'
        self.assertTrue(llm.restore_log_level(), msg = test_step)

        test_step = 'Check log level'
        self.assertTrue(LogLevel.ERROR == llm.get_log_level())
        self.assertTrue(LogLevel.ERROR == LogLevel(utils.get_tracelevel(self.dc)))

if __name__ == '__main__':
    unittest.main()
