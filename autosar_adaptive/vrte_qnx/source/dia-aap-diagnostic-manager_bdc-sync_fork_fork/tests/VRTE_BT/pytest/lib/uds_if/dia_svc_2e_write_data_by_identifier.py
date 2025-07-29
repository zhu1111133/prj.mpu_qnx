########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x2E - WriteDataByIdentifier
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_2E_WriteDataByIdentifier(uds_svc_base):
    """
    Class for accessing Service 0x2E - WriteDataByIdentifier
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_0x2E_WriteDataByIdentifier(self, f_Data,logEnabled=1,f_ExpectedResponseString='6E>', f_ecu_logical_address=None ) :
       return self.transmitMessage('2E %s'%f_Data,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='WDBI',f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
    
    def VRTE_WriteDataByIdentifier_ResponseCheck(self, dataIdentifier, dataRecord, expectedResponseOrNRC, isPositiveResponse=1, hasInteractionWithApp=0, f_ecu_logical_address=None ):
       if isPositiveResponse:
          expectedResponseString='6E {did}'.format(did=dataIdentifier)
       else:
          expectedResponseString='7F 2E {nrc}'.format(nrc=expectedResponseOrNRC)
       f_Data = '{did} {data}'.format(did=dataIdentifier, data=dataRecord)
       return self.send_0x2E_WriteDataByIdentifier( f_Data, f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address)