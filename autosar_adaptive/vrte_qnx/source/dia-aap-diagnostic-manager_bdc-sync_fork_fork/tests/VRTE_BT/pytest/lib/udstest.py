# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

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
from pytatoo import ConnectionDetails, ConnectionDetailsFactory, SshClient
from pytatoo.variants import Variants
import lib.test_app_manager.ConfigUpdater as ConfigUpdater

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
    netConfig = netConfig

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
        self.tester_logical_address = 0x0767
        self.p2_time = .5
        self.test_result_path = pathlib.Path(r'c:\temp\udstest')
        self.tracemode = None
        self.tracelevel = '03'

        # check, if variant data is initialized
        # this is not the case, if pytest is used directly to execute tests
        try:
            variants = Variants()
            if not variants.variant_data.path_profiles:
                # no variant data loaded
                variants.load_from_store(store_tar_gz_path=pathlib.Path('variant-store.tar.gz'))
        except Exception as ex:
            raise RuntimeError('Variants system not ready.') from ex

        connection_details: ConnectionDetails = ConnectionDetailsFactory() \
            .with_name('udstest') \
            .with_hostname_port(self.netConfig.ipAddress, self.netConfig.sshPort) \
            .with_credentials_from_variants() \
            .build()
        self.ssh_client = SshClient(connection_details=connection_details)

    @classmethod
    def setUpClass(cls):
        super().setUpClass()

        if not ConfigUpdater.SendJsonFileToUdsservicesTestApp(cls.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")):
             raise RuntimeError('Setup defaults for UDS services test app failed!')

        if not ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(cls.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")):
             raise RuntimeError('Setup defaults for UDS services test app UCM failed!')

    def setUp(self, oemdata = 0x00, use_tls = False):
        # For testing purposes set use_tls to True
        # Precondition: /tls_utils/tls_server.py must run (Mock for TLS testing)
        # Later the DM should support TLS, then the Mock is not needed anymore.
        # Take care to forward the tls port in qemu_config files if you want to use the real TLS from DiagnosticManager. This cannot be done
        # as long as you use the TLS Mock server because it runs on localhost with the same port and you cannot forward a port which is already in usage.

        log_file_path = TEST_RESULT_PATH/_initial_file_time_stamp/('{}.html'.format(self.id()))
        print('Log file path:', log_file_path)

        self.dc = utils.createDoipClient(
            self.netConfig.ipAddress,
            self.netConfig.doipPort,
            self.tester_logical_address,
            log_file_path,
            oemdata,
            port_tls = self.netConfig.doip_port_tls)

        # connect the DoipClient with host
        if (self.dc.connect(use_tls=use_tls) is False):
            return False

        # init DLT trace
        if self.tracemode:
            utils.set_tracemode(self.dc, self.tracemode)
            utils.set_tracelevel(self.dc, self.tracelevel)
        return True

    def tearDown(self):
        # stop tracing
        if self.tracemode:
            utils.set_tracemode(self.dc, '00')

        time.sleep(0.2)
        self.dc.close()
        time.sleep(0.5)
        self.dc.generateReport()
