########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x3E - TesterPresent
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
import time
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_3E_TesterPresent(uds_svc_base):
    """
    Class for accessing Service 0x3E - TesterPresent
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_0x3E_TesterPresent(self, f_ecu_logical_address=None, f_SuppressResponse=False ) :
       return self.transmitMessage( '3E 00', 'Tester Present', 1, '7E 00', f_ecu_logical_address=f_ecu_logical_address).outcome.ok
    
    def VRTE_SleepFor(self, seconds, testerPresent=True, f_ecu_logical_address=None ) :
       print("Sleep " + str(seconds) + " seconds.")
       while seconds > 0:
          if (seconds < 1):
             time.sleep(seconds)
          else:
             time.sleep(1)
          seconds -= 1
          if testerPresent :
             self.send_0x3E_TesterPresent( f_ecu_logical_address=f_ecu_logical_address)
       return True
    
    def VRTE_TesterPresent(self, f_SendString, f_ExpectedNRC='', f_IsPositiveResponse=1, f_ecu_logical_address=None, f_ResponseExpected=True) :
       if f_IsPositiveResponse:
          expectedResponseString='7E 00'
       else:
          expectedResponseString='7F 3E {nrc}'.format(nrc=f_ExpectedNRC)
       return self.transmitMessage( f_SendString=f_SendString, f_LogString='Tester Present', f_LogEnabled=1, f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address, f_ResponseExpected=f_ResponseExpected).outcome.ok