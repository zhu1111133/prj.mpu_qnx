########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x11 - ECUReset
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_11_EcuReset(uds_svc_base):
    """
    Class for accessing Service 0x11 - ECUReset
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def testEcuReset(self, in_reset_type, expectedNRC, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0):
       if expectedNRC == '00':
          expectedResponseString = '51 {reset} >'.format(reset=in_reset_type)
       else:
          expectedResponseString = '7F 11 {nrc}'.format(nrc=expectedNRC)
       data = '{reset}'.format(reset=in_reset_type)
       return self.send_0x11_EcuReset( data, expectedResponseString, countNRC78=countNRC78, minNumOfNRC78=minNumOfNRC78, maxNumOfNRC78=maxNumOfNRC78)
    
    def send_0x11_EcuReset(self, f_Data, expectedResponseString, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0):
       if(not countNRC78):
          return self.transmitMessage('11 %s'%f_Data, f_LogString='EcuReset', f_LogEnabled=1, f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=None, f_ResponseExpected=True).outcome.ok
       else:
          retVal = self.transmitMessage('11 %s'%f_Data, f_LogString='EcuReset', f_LogEnabled=1, f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=None, f_ResponseExpected=True, countNRC78=countNRC78)
          print("Total Count of the received NRC78 : ",retVal.outcome.NRC78Cnt)
          return (retVal.outcome.ok and (minNumOfNRC78 <= retVal.outcome.NRC78Cnt) and (retVal.outcome.NRC78Cnt <= maxNumOfNRC78))
