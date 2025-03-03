########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x22 - ReadDataByIdentifier
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_22_ReadDataByIdentifier(uds_svc_base):
    """
    Class for accessing Service 0x22 - ReadDataByIdentifier
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_0x22_ReadDataByIdentifier(self,f_Data,logEnabled=1,f_ExpectedResponseString='62>', f_ecu_logical_address=None, f_ResponseExpected=True, f_suppressPosResp=False, f_ignoreTimeout=False, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0) :
       if(not countNRC78):
            return self.transmitMessage('22 %s'%f_Data,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='RDBI',f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address, f_ResponseExpected=f_ResponseExpected, f_suppressPosResp=f_suppressPosResp, f_ignoreTimeout=f_ignoreTimeout).outcome.ok
       else:
            retVal = self.transmitMessage('22 %s'%f_Data,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='RDBI',f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address, f_ResponseExpected=f_ResponseExpected, f_suppressPosResp=f_suppressPosResp, f_ignoreTimeout=f_ignoreTimeout, countNRC78=countNRC78)
            print("Total Count of the received NRC78 : ",retVal.outcome.NRC78Cnt)
            return (retVal.outcome.ok and (minNumOfNRC78 <= retVal.outcome.NRC78Cnt) and (retVal.outcome.NRC78Cnt <= maxNumOfNRC78))

    def VRTE_ReadDataByIdentifier_ResponseCheck(self, dataIdentifier, expectedResponseOrNRC, isPositiveResponse=1, hasInteractionWithApp=0, furtherDataIdentifier=0, f_ecu_logical_address=None, f_ResponseExpected=True, f_suppressPosResp=False, f_ignoreTimeout=False, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0):
       if isPositiveResponse:
          if len(dataIdentifier) >= 11: # check if caller is MultipleDID test
             expectedResponseString='62 {data}'.format(data=expectedResponseOrNRC)
          else:
             expectedResponseString='62 {did} {data}'.format(did=dataIdentifier, data=expectedResponseOrNRC)
       else:
          expectedResponseString='7F 22 {nrc}'.format(nrc=expectedResponseOrNRC)
       return self.send_0x22_ReadDataByIdentifier( dataIdentifier, f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address, f_ResponseExpected=f_ResponseExpected, f_suppressPosResp=f_suppressPosResp, f_ignoreTimeout=f_ignoreTimeout, countNRC78=countNRC78, minNumOfNRC78=minNumOfNRC78, maxNumOfNRC78=maxNumOfNRC78)
