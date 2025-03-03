########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x10 - DiagnosticSessionControl
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_10_DiagnosticSessionControl(uds_svc_base):
    """
    Class for accessing Service 0x10 - DiagnosticSessionControl
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    # DiagnosticSessionControl, Service 0x10
    def send_0x10_DiagnosticSessionControl(self,f_Session,logEnabled=1, f_ExpectedResponseString='50>',f_ecu_logical_address=None, f_ResponseExpected=True, f_ignoreTimeout = False) :
       return self.transmitMessage('10 %s'%f_Session,'DSC',logEnabled,f_ExpectedResponseString=f_ExpectedResponseString, f_ecu_logical_address=f_ecu_logical_address, f_ResponseExpected=f_ResponseExpected, f_ignoreTimeout = f_ignoreTimeout).outcome.ok

    def VRTE_DiagnosticSession(self, session, f_ecu_logical_address=None, f_ResponseExpected=True, f_ExpectedResponseString='50>', f_ignoreTimeout = False):
       return self.send_0x10_DiagnosticSessionControl( '{:02X}'.format(session), f_ecu_logical_address=f_ecu_logical_address,f_ResponseExpected=f_ResponseExpected, f_ExpectedResponseString=f_ExpectedResponseString, f_ignoreTimeout = f_ignoreTimeout)
    
    def VRTE_DiagnosticSession_ResponseCheck(self, session, expectedResponseString, f_ecu_logical_address=None, f_ResponseExpected=True, f_ignoreTimeout = False ):
       return self.send_0x10_DiagnosticSessionControl( '{:02X}'.format(session), 1, f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address, f_ResponseExpected=f_ResponseExpected, f_ignoreTimeout = f_ignoreTimeout)
