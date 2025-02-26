########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x36 - TransferData
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_36_TransferData(uds_svc_base):
    """
    Class for accessing Service 0x36 - TransferData
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_0x36_TransferData(self, data, logEnabled=1, f_ExpectedResponseString='76>', f_ecu_logical_address=None):
       return self.transmitMessage('36 %s'%data, f_ExpectedResponseString=f_ExpectedResponseString, f_LogString='TransferData', f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address).outcome.ok    

    def VRTE_TransferData_ResponseCheck(self, blockSequenceCounter, transferRequestParameterRecord, expectedResponseOrNRC, isPositiveResponse=1, hasInteractionWithApp=0, f_ecu_logical_address=None):
       if isPositiveResponse:
          expectedResponseString='76 {bsc}'.format(bsc=blockSequenceCounter)
       else:
          expectedResponseString='7f 36 {nrc}'.format(nrc=expectedResponseOrNRC)
       data = '{bsc} {record}'.format(bsc=blockSequenceCounter,record=transferRequestParameterRecord)
       return self.send_0x36_TransferData(data, f_ExpectedResponseString=expectedResponseString)