########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x37 - TransferExit
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_37_TransferExit(uds_svc_base):
    """
    Class for accessing Service 0x37 - TransferExit
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_0x37_TransferExit(self,transferRequestParameterRecord,f_ExpectedResponseString='77>', f_ecu_logical_address=None):
       return self.transmitMessage('37 %s'%transferRequestParameterRecord,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='TransferExit',f_LogEnabled=1, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
    
    def VRTE_TransferExit_ResponseCheck(self, transferRequestParameterRecord, expectedResponseOrNRC,  isPositiveResponse=1, hasInteractionWithApp=0, f_ecu_logical_address=None ):
       if isPositiveResponse:
          expectedResponseString='77 {record}'.format(record=transferRequestParameterRecord)
       else:
          expectedResponseString='7F 37 {nrc}'.format(nrc=expectedResponseOrNRC)
       return self.send_0x37_TransferExit(transferRequestParameterRecord,f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address)
