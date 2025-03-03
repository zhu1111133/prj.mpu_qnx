########################################################################################################################
#
# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
GenerateProfilerTrace
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent))

import pytest
import unittest
from lib.uds_if.uds_if import UdsIf

from lib.udstest import UdsTestCase, MissingTestDesign

#import lib.utils as utils

class dia_GenerateProfilerTrace(UdsTestCase):
    @MissingTestDesign()
    @pytest.mark.skip(reason="DeveloperScript")
    def test_DIA_GenerateProfilerTrace(self):

        # create high level interface to diagnostic manager (dm)
        dm = UdsIf(self.dc)

        # change to extended session
        dm.SVC_10_DiagnosticSessionControl.VRTE_DiagnosticSession(session=0x03)

        dm.SVC_BB_Utility.generate_fitness_report_file()

        #utils.VRTE_DiagnosticSession(self.dc, session=0x01)

        # initiate trace for thread info
        #dm.SVC_BB_Utility.send_generate_profiler_trace()
        #dm.SVC_BB_Utility.send_trace_fitness_report()

if __name__ == '__main__':
    unittest.main()
