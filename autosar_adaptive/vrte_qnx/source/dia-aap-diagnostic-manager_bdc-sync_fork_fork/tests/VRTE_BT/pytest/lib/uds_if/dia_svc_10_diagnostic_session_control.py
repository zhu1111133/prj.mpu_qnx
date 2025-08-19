# @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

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
    def send_0x10_DiagnosticSessionControl(
          self,
          f_Session,
          logEnabled=1,
          f_ExpectedResponseString='50>',
          f_ecu_logical_address=None,
          f_ResponseExpected=True,
          f_ignoreTimeout = False,
          f_count_nrc_78 = False,
          f_use_tls = False) :
       return self.transmitMessage(
          '10 %s'%f_Session,
          'DSC',
          logEnabled,
          f_ExpectedResponseString=f_ExpectedResponseString,
          f_ecu_logical_address=f_ecu_logical_address,
          f_ResponseExpected=f_ResponseExpected,
          f_ignoreTimeout = f_ignoreTimeout,
          countNRC78 = f_count_nrc_78,
          f_use_tls = f_use_tls
          ).outcome.ok

    def VRTE_DiagnosticSession(
          self,
          session,
          f_ecu_logical_address=None,
          f_ResponseExpected=True,
          f_ExpectedResponseString='50>',
          f_ignoreTimeout = False,
          f_count_nrc_78 = False,
          f_use_tls = False):
       return self.send_0x10_DiagnosticSessionControl(
          '{:02X}'.format(session),
          f_ecu_logical_address=f_ecu_logical_address,
          f_ResponseExpected=f_ResponseExpected,
          f_ExpectedResponseString=f_ExpectedResponseString,
          f_ignoreTimeout = f_ignoreTimeout,
          f_count_nrc_78 = f_count_nrc_78,
          f_use_tls = f_use_tls)

    def VRTE_DiagnosticSession_ResponseCheck(
          self,
          session,
          expectedResponseString,
          f_ecu_logical_address=None,
          f_ResponseExpected=True,
          f_ignoreTimeout = False,
          f_count_nrc_78 = False,
          f_use_tls = False):
       return self.send_0x10_DiagnosticSessionControl(
          '{:02X}'.format(session),
          1,
          f_ExpectedResponseString=expectedResponseString,
          f_ecu_logical_address=f_ecu_logical_address,
          f_ResponseExpected=f_ResponseExpected,
          f_ignoreTimeout = f_ignoreTimeout,
          f_count_nrc_78 = f_count_nrc_78,
          f_use_tls = f_use_tls)
