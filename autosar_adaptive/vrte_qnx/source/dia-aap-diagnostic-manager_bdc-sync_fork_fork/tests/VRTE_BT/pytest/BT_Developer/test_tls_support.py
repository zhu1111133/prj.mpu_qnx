# @copyright 2024 ETAS GmbH. All rights reserved.

'''
DiagnosticSessionControl with TLS
'''

import unittest
import lib.utils as utils
from lib.udstest import UdsTestCase

class TestTlsSupport(UdsTestCase):
    def setUp(self):
      super().setUp(use_tls=True)
      
    def test_diagnostic_session_change_tls(self):
        '''
            Test Design
            -----------

            Goal
            ~~~~

            Validate that DM can change between Session 01, 02, 03 with usage of TLS
            If TLS is not supported, the test will be skipped.

            Procedure
            ~~~~~~~~~

            This is a workaround until Diagnostic Manager supports TLS.

            Send DSC requests in different alternatives.
            To run this test the mock for TLS must be running => python /tls_utils/tls_server.py and
            the test must be run as single test case.

            Verification
            ~~~~~~~~~~~~

            utils.VRTE_DiagnosticSession returns True for all requests.
        '''
        test_step = 'Diagnostic_Session_Control 01'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01, f_use_tls = True),
            msg=test_step
        )
        test_step = 'Diagnostic_Session_Control 02'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02, f_use_tls = True),
            msg=test_step
        )
        test_step = 'Diagnostic_Session_Control 03'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03, f_use_tls = True),
            msg=test_step
        )


if __name__ == '__main__':
    unittest.main()
