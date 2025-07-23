########################################################################################################################
# \file
#
# \brief  Class for accessing CustomService
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_CustomService(uds_svc_base):
    """
    Class for accessing CustomService
    """

    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_CustomService(self, f_Data, f_ExpectedResponseString, logEnabled=1, f_ecu_logical_address=None,  f_ResponseExpected=True, f_suppressPosResp=False, f_ignoreTimeout=False, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0) :
       if(not countNRC78):
          return self.transmitMessage(f_Data,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='CustomService',f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address, f_ResponseExpected=f_ResponseExpected, f_suppressPosResp=f_suppressPosResp, f_ignoreTimeout=f_ignoreTimeout).outcome.ok
       else:
          retVal = self.transmitMessage(f_Data,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='CustomService',f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address, f_ResponseExpected=f_ResponseExpected, f_suppressPosResp=f_suppressPosResp, f_ignoreTimeout=f_ignoreTimeout, countNRC78=countNRC78)
          print("Total Count of the received NRC78 : ",retVal.outcome.NRC78Cnt)
          return (retVal.outcome.ok and (minNumOfNRC78 <= retVal.outcome.NRC78Cnt) and (retVal.outcome.NRC78Cnt <= maxNumOfNRC78))

    def VRTE_CustomService_ResponseCheck(self, serviceIdentifier, dataRecord, expectedResponseOrNRC, isPositiveResponse=1, hasInteractionWithApp=0, f_ecu_logical_address=None, f_ResponseExpected=True, f_suppressPosResp=False, f_ignoreTimeout=False, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0 ):
       if isPositiveResponse:  
          expectedResponseString= str(hex((int(serviceIdentifier,base=16) + int("40",16))).lstrip('0x')) + ' {data}'.format(data=expectedResponseOrNRC)
       else:
          expectedResponseString='7F {serviceId} {nrc}'.format(serviceId = serviceIdentifier , nrc=expectedResponseOrNRC)
       f_Data = '{serviceId} {data}'.format(serviceId=serviceIdentifier, data=dataRecord)
       return self.send_CustomService( f_Data, f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address,  f_ResponseExpected=f_ResponseExpected, f_suppressPosResp=f_suppressPosResp, f_ignoreTimeout=f_ignoreTimeout, countNRC78=countNRC78, minNumOfNRC78=minNumOfNRC78, maxNumOfNRC78=maxNumOfNRC78)

    def VRTE_CustomService_WaitFor_X_ms_ResponseCheck(self, f_SendString, f_ExpectedNRC='', f_IsPositiveResponse=1, f_ecu_logical_address=None, f_ResponseExpected=True) :
        sendStringParam = f_SendString.split()

        if f_IsPositiveResponse : #if positive reponse is expected
           expected_response_string= 'FE 06'
        else:
           expected_response_string='7F BE {nrc}'.format(nrc=f_ExpectedNRC)

        rsp = self.transmitMessage(f_SendString,'Custom UtilityService with wait time: %s%s ms '%(sendStringParam[2],sendStringParam[3]),1, f_ExpectedResponseString=expected_response_string, f_ecu_logical_address=f_ecu_logical_address,f_ResponseExpected=f_ResponseExpected)
        print ('NRC78_Received: %s'%rsp.outcome.NRC78_Received)
        #If an intermediate NRC 0x78 is obtained, check if the final result matches expected result
        if rsp.outcome.NRC78_Received == True and rsp.outcome.validResponseAfterTimeout == True:
           rsp.outcome.ok = True

        return rsp.outcome.ok
