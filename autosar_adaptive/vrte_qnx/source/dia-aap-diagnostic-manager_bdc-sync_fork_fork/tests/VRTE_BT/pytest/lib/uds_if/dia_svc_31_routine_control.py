########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x31 - RoutineControl
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_31_RoutineControl(uds_svc_base):
    """
    Class for accessing Service 0x31 - RoutineControl
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def extract_RoutineType_and_suppressPosRespBit(self, routineControlType):
        extract_rtype=bin(int(routineControlType,16) & 0x7F)
        extract_suppressPosRespBit=bin(int(routineControlType,16) & 0x80)
        rtype_bin=int(extract_rtype,2)
        suppressPosRespBit=int(extract_suppressPosRespBit,2)
        if(suppressPosRespBit == 0x80):
           suppressPosRespBit_bin = True
        else:
           suppressPosRespBit_bin = False
        rtype_str = hex(rtype_bin)[2:]
        rtype_str_filled = rtype_str.zfill(2)
        return rtype_str_filled,suppressPosRespBit_bin

    def send_0x31_RoutineControl(self, f_Data,logEnabled=1,f_ExpectedResponseString='71>', f_ecu_logical_address=None, f_suppressPosResp=False, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0) :
       print("countNRC78 : ",countNRC78)
       print("minNumOfNRC78 : ", minNumOfNRC78, "  maxNumOfNRC78 : ", maxNumOfNRC78)
       if(not countNRC78):
         return self.transmitMessage('31 %s'%f_Data,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='RC',f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address, f_suppressPosResp=f_suppressPosResp).outcome.ok   
       else:
         retVal = self.transmitMessage('31 %s'%f_Data,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='RC',f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address, f_suppressPosResp=f_suppressPosResp, countNRC78=countNRC78)
         print("Total Count of the received NRC78 : ",retVal.outcome.NRC78Cnt)
         return (retVal.outcome.ok and (minNumOfNRC78 <= retVal.outcome.NRC78Cnt) and (retVal.outcome.NRC78Cnt <= maxNumOfNRC78))

    def VRTE_RoutineControl_ResponseCheck(self, routineControlType, Routine_Identifier, routineControlOptionRecord, expectedResponseOrNRC, isPositiveResponse, hasInteractionWithApp, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0):
       rtype,suppressPosRespBit_bin = self.extract_RoutineType_and_suppressPosRespBit(routineControlType)
       print ('Routine ID : '+rtype+' f_suppressPosResp  : %d '%suppressPosRespBit_bin)
       if isPositiveResponse:
          expectedResponseString='71 {rct} {rid} {resp}'.format(rct=rtype, rid=Routine_Identifier, resp=expectedResponseOrNRC)
       else:
          expectedResponseString='7F 31 {nrc}'.format(nrc=expectedResponseOrNRC)
       data = '{rct} {rid} {record}'.format(rct=routineControlType, rid=Routine_Identifier, record=routineControlOptionRecord)
       return self.send_0x31_RoutineControl( data, f_ExpectedResponseString=expectedResponseString, f_suppressPosResp=suppressPosRespBit_bin, countNRC78=countNRC78, minNumOfNRC78=minNumOfNRC78, maxNumOfNRC78=maxNumOfNRC78)
