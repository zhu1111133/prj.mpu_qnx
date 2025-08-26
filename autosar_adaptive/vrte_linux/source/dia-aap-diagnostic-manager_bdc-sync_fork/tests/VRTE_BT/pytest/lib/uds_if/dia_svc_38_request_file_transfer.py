########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x38 - RequestFileTransfer
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_38_RequestFileTransfer(uds_svc_base):
    """
    Class for accessing Service 0x38 - RequestFileTransfer
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_0x38_RequestFileTransfer(self, data, logEnabled=1, f_ExpectedResponseString='78>', f_ecu_logical_address=None):
       return self.transmitMessage('38 %s'%data, f_ExpectedResponseString=f_ExpectedResponseString, f_LogString='RequestFileTransfer', f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address).outcome.ok    

    def VRTE_RequestFileTransfer_ResponseCheck(self, modeOfOperation, filePathAndNameLength, filePathAndName, dataFormatIdentifier, fileSizeParameterLength, fileSizeUnCompressed, fileSizeCompressed, expectedResponseOrNRC, isPositiveResponse=1, hasInteractionWithApp=0, f_ecu_logical_address=None):
       if isPositiveResponse:
          expectedResponseString='78 {data}'.format(data=expectedResponseOrNRC)
       else:
          expectedResponseString='7f 38 {nrc}'.format(nrc=expectedResponseOrNRC)
       data = '{mop} {fpnl} {fpn} {dfi} {fspl} {fsu} {fsc}'.format(mop=modeOfOperation,fpnl=filePathAndNameLength,fpn=filePathAndName,dfi=dataFormatIdentifier, fspl=fileSizeParameterLength, fsu=fileSizeUnCompressed, fsc=fileSizeCompressed)
       return self.send_0x38_RequestFileTransfer(data, f_ExpectedResponseString=expectedResponseString)