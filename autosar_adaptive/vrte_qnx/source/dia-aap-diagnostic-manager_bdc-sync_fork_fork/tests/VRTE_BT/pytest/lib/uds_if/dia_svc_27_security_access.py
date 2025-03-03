########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x27 - SecurityAccess
#
# \copyright  (c) 2020-2023 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_27_SecurityAccess(uds_svc_base):
    """
    Class for accessing Service 0x27 - SecurityAccess
    """

    # member variables
    __SEED      = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
    __ZERO_SEED = '00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00'

    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_0x27_SecurityAccess(self,f_SecurityAccessType, logEnabled=1,f_ExpectedResponseString='67>', f_ecu_logical_address=None, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0) :
       if(not countNRC78):
          return self.transmitMessage('27 %s'%f_SecurityAccessType,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='SECA',f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
       else:
          retVal = self.transmitMessage('27 %s'%f_SecurityAccessType,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='SECA',f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address, countNRC78=countNRC78)
          print("Total Count of the received NRC78 : ",retVal.outcome.NRC78Cnt)
          return (retVal.outcome.ok and (minNumOfNRC78 <= retVal.outcome.NRC78Cnt) and (retVal.outcome.NRC78Cnt <= maxNumOfNRC78))

    def securityAccess_GetSeed(self, secLevel, expectedNRC, seedData=None, zeroSeed=False, f_ecu_logical_address=None, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0) :
       '''
       secLevel: expected a value 1,2,3,4,...  The function calculates automatically the access type (i.e. SecLevel_01 = 0x01, SecLevel_02 = 0x03, SecLevel_03 = 0x05 ...)
       '''
       seed = self.__SEED
       access_type = (secLevel * 2) - 1
       if zeroSeed :
          seed = self.__ZERO_SEED
       if expectedNRC == '00':
          expectedResponseString='67 {acct:02X} {seed}'.format(acct=access_type, seed=seed)
       else:
          expectedResponseString='7F 27 {nrc}'.format(nrc=expectedNRC)
       if seedData == None :
          data = '{:02X}'.format(access_type)
       else :
          data = '{acct:02X} {seedData}'.format(acct=access_type, seedData=seedData)
       return self.send_0x27_SecurityAccess( data, f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address, countNRC78=countNRC78, minNumOfNRC78=minNumOfNRC78, maxNumOfNRC78=maxNumOfNRC78)

    def securityAccess_SendKey(self, secLevel, keyValue, expectedNRC, f_ecu_logical_address=None ) :
       '''
       secLevel: expected a value 1,2,3,4,...  The function calculates automatically the access type (i.e. SecLevel_01 = 0x02, SecLevel_02 = 0x04, SecLevel_03 = 0x06 ...)
       '''
       access_type = secLevel * 2
       if expectedNRC == '00':
          expectedResponseString='67 {acct:02X}'.format(acct=access_type)
       else:
          expectedResponseString='7F 27 {nrc}'.format(nrc=expectedNRC)
       return self.send_0x27_SecurityAccess('{acct:02X} {key}'.format(acct=access_type, key=keyValue), f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address)

    def VRTE_UnlockSecurityLevel(self, secLevel, keyValue, f_ecu_logical_address=None ) :
       if not self.securityAccess_GetSeed( secLevel, '00', f_ecu_logical_address=f_ecu_logical_address):
          return False
       if not self.securityAccess_SendKey( secLevel, keyValue, '00', f_ecu_logical_address=f_ecu_logical_address) :
          return False
       return True

    def securityAccess_SendKeyWithInvalidKeyAndExceededNumberOfAttempts(self, secLevel, keyValueInvalid, numFailedSecurityAccess, f_ecu_logical_address=None ) :
       expectedNRC = '35' # invalidKey / IK
       while numFailedSecurityAccess > 0:
          numFailedSecurityAccess -= 1
          if not self.securityAccess_GetSeed( secLevel, '00', f_ecu_logical_address=f_ecu_logical_address) :
             return False
          if numFailedSecurityAccess <= 0:
             expectedNRC = '36' # ExpectedNumberOfAttempts / ENOA
          if not self.securityAccess_SendKey( secLevel, keyValueInvalid, expectedNRC, f_ecu_logical_address=f_ecu_logical_address) :
             return False
       return True
    
    def securityAccess_SendKeyWithInvalidKeyNonExceededNumberOfAttempts(self, secLevel, keyValueInvalid, numFailedSecurityAccess, f_ecu_logical_address=None ) :
       while numFailedSecurityAccess > 0:
          numFailedSecurityAccess -= 1
          if not self.securityAccess_GetSeed( secLevel, '00', f_ecu_logical_address=f_ecu_logical_address) :
             return False
          if not self.securityAccess_SendKey( secLevel, keyValueInvalid, '35', f_ecu_logical_address=f_ecu_logical_address) :
             return False
       return True
