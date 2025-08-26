########################################################################################################################
# \file
#
# \brief  Utilities to implement functional tests using UDS
#
# \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
import pathlib
import time
import unittest
import warnings
import os
import datetime
import pytest

from . import utils
from lib.doip_low_level_if import doipclient
from netconfig import netConfig

def getFileTimeStamp():
    """
    Generate a timestamp string from current time.
    """
    return (datetime.datetime.now().isoformat()).replace(':','_').replace('.','_').replace('-','_')

if os.name == "nt":
    TEST_RESULT_PATH = pathlib.Path(r'c:\temp\udstest')
else:
    TEST_RESULT_PATH = pathlib.Path(r'/tmp/logfiles')
_initial_file_time_stamp = getFileTimeStamp()

# Mock pytest functionality if we can't load it
try:
    import pytest
    def tests(*needs_ids):
        'Specifies which Needs IDs (e.g. requirement ID) are tested by this testcase'
        return pytest.mark.tests(*needs_ids)
    def MissingTestDesign():
        return pytest.mark.MissingTestDesign
    def draft():
        return pytest.mark.draft
except ImportError:
    warnings.warn(
        'Could not load pytest. Falling back to basic unittest. '
        'Some functionality like discovering of RQM IDs will not be available!'
    )
    def identity(arg):
        'Identity helper function'
        return arg
    def tests(*needs_ids):
        'Specifies which Needs IDs (e.g. requirement ID) are tested by this testcase'
        # Will return the test function without any further wrapping
        return identity
    def MissingTestDesign():
        return pytest.mark.MissingTestDesign

class UdsTestCase(unittest.TestCase):
    '''
    Sets up `self.dc` to contain a doipclient.DoipClient object that can be used
    to send UDS requests. If the settings of the DoipClient need to be changed
    the test case class can override the setUp() method and change parameters
    there before calling the setUp() of the base class. Example:

        import udstest
        class MyUdsTestSuite(udstest.UdsTestCase):
            def setUp(self):
                # Use special value for this test
                self.p2_time = 0.5
                super().setUp()

            def test_mytest_case_name():
                foo
    '''
    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self.netConfig = netConfig
        self.tester_logical_address = 0x0767
        self.p2_time = .5
        self.test_result_path = pathlib.Path(r'c:\temp\udstest')
        self.tracemode = None
        self.tracelevel = '03'

    def setUp(self,oemdata = 0x00):
        log_file_path = TEST_RESULT_PATH/_initial_file_time_stamp/('{}.html'.format(self.id()))
        print('Log file path:', log_file_path)

        self.dc = self.createDoipClient(self.tester_logical_address, log_file_path,oemdata)

        # connect the DoipClient with host
        if (self.dc.connect() == False):
            return False

        # init DLT trace
        if self.tracemode:
            utils.set_tracemode(self.dc, self.tracemode)
            utils.set_tracelevel(self.dc, self.tracelevel)
        return True

    def createDoipClient(self, logical_address, log_file_path,oemdata=0x00):
        # create instance of DoipClient (dc)
        dc = doipclient.DoipClient(
            self.netConfig.ipAddress,
            self.netConfig.doipPort,
            logical_address,
            logFilePath=str(log_file_path),
            flashcedereEnv=False,
            routeActivationType=0x00,
            routeActRsvMfData=oemdata,
            logWriteImmediate=False
        )

        # set the P2 timing
        # values like spec: P2=0.05, P3Max=5.0, P2Star=5.0
        dc.setP2(self.p2_time)
        dc.setP3Max(5.0)
        dc.setP2Star(5.0)
        dc.__p2_P3_Delta=0.5

        return dc


    def tearDown(self):
        # stop tracing
        if self.tracemode:
            utils.set_tracemode(self.dc, '00')

        time.sleep(0.2)
        self.dc.close()
        time.sleep(0.5)
        self.dc.generateReport()
