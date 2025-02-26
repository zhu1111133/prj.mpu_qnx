########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x28 - CommunicationControl
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_28_CommunicationControl(uds_svc_base):
    """
    Class for accessing Service 0x28 - CommunicationControl
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)   
    
    def send_0x28_CommunicationControl(self,f_Data,logEnabled=1,f_ExpectedResponseString='68>', f_ecu_logical_address=None):
       return self.transmitMessage('28 %s'%f_Data,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='CC',f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
    
    def VRTE_CommunicationControl_ResponseCheck(self, controlType, communicationType, nodeIdentificationNumber, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address=None):
       if isPositiveResponse:
          expectedResponseString='68 {conttype}'.format(conttype=controlType)
       else:
          expectedResponseString='7F 28 {nrc}'.format(nrc=expectedResponseOrNRC)
       data = '{conttype} {comtype} {nid}'.format(conttype=controlType, comtype=communicationType, nid=nodeIdentificationNumber)
       return self.send_0x28_CommunicationControl( data, f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address)