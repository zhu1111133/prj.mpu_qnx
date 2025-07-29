########################################################################################################################
# \file
#
# \brief  Baseclass for all concrete service related classes in this module.
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
import lib.doip_low_level_if.doip as doip
import time

class uds_svc_base:
    """
    Baseclass for all concrete service related classes in this module.
    """
    # member variables
    __dc = None

    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        self.__dc = f_doip_client

    def get_dc(self):
        return self.__dc

    def transmitMessage(
          self,
          f_SendString,
          f_LogString,
          f_LogEnabled=1,
          f_ExpectedResponseString='>',
          f_ecu_logical_address=None,
          f_ResponseExpected=True,
          f_suppressPosResp=False,

          # Increase f_numberOfSends for testing invalid behavior of tester by sending multiple requests.
          # If f_numberOfSends > 1 then for every send - except the 1st one - a NACK is expected.
          # If nevertheless an ACK will be received, transmitMessage will return an empty msg with
          # outcome.ok == False
          f_numberOfSends=1,
          f_ignoreTimeout = False,
          countNRC78 = False
       ):
       if(f_LogEnabled):
          l_TesterLogicalAddress = self.__dc.get_tester_logical_address()
          l_ECULogicalAddress = self.__dc.get_ecu_logical_address()
          if(f_ecu_logical_address != None):
             l_ECULogicalAddress = f_ecu_logical_address
          print('TX: 0x%04X -> 0x%04X: %s --> %s [Timestamp: %f ]'%(l_TesterLogicalAddress,l_ECULogicalAddress,f_SendString,f_LogString, time.time()))
       for index in range(f_numberOfSends) :
          retVal = self.__dc.send(f_SendString,ecu_logical_address=f_ecu_logical_address, prr = f_ResponseExpected, expectNACK = (index > 0), ignoreTimeout = f_ignoreTimeout)
          #print('retVal = %d'%retVal)
          if((index > 0) and (retVal == False)):
             msg = doip.DoIPMessage()
             msg.outcome.validResponseAfterTimeout = False
             msg.outcome.ok = False
             msg.outcome.NRC78Cnt=0
             return msg
       if(True == f_ResponseExpected):
          rsp = self.__dc.receive(f_ExpectedResponseString, suppressPosResp=f_suppressPosResp, ignoreTimeout = f_ignoreTimeout, countNRC78=countNRC78)
          if(f_suppressPosResp):
            if ((True == rsp.outcome.NRC78_Received) and (True == rsp.outcome.validResponseAfterTimeout)):
              rsp.outcome.ok = True
            elif (True == rsp.outcome.ReceiveTimeout):
              rsp.outcome.ok = True
          if(f_LogEnabled):
             print ('Response outcome: ', rsp.outcome.ok)
             print ('RX: %s [Timestamp: %f ]'%(rsp.hex,time.time()))
          return rsp
       else:
          msg = doip.DoIPMessage()
          msg.outcome.validResponseAfterTimeout = False
          if(0 == self.__dc.errCount):
             msg.outcome.ok = True
          else:
             msg.outcome.ok = False
          return msg