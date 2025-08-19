########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x34 - RequestDownload
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_34_RequestDownload(uds_svc_base):
    """
    Class for accessing Service 0x34 - RequestDownload
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_0x34_RequestDownload(self,f_Data,logEnabled=1,f_ExpectedResponseString='74>', f_ecu_logical_address=None ) :
       return self.transmitMessage('34 %s'%f_Data,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='RD',f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address).outcome.ok

    def VRTE_RequestDownload_ResponseCheck(self, dataFormatIdentifier, addressAndLengthFormatIdentifier, memorySpecification, expectedResponseOrNRC, isPositiveResponse, hasInteractionWithApp):
       if isPositiveResponse:
          expectedResponseString='74 {data}'.format(data=expectedResponseOrNRC)
       else:
          expectedResponseString='7F 34 {nrc}'.format(nrc=expectedResponseOrNRC)
       data = '{dfid} {alfid} {mem}'.format(dfid=dataFormatIdentifier, alfid=addressAndLengthFormatIdentifier, mem=memorySpecification)
       return self.send_0x34_RequestDownload( data, f_ExpectedResponseString=expectedResponseString)