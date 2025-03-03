########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x19 - ReadDTC
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_19_ReadDTC(uds_svc_base):
    """
    Class for accessing Service 0x19 - ReadDTC
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_0x19_ReadDTCInformation(self,f_Data,logEnabled=1,f_ExpectedResponseString='59>', f_ecu_logical_address=None, f_suppressPosResp=False, f_ResponseExpected=True, f_ignoreTimeout=False ) :
       return self.transmitMessage('19 %s'%f_Data,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='RDTCI',f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address, f_suppressPosResp=f_suppressPosResp, f_ResponseExpected=f_ResponseExpected, f_ignoreTimeout=f_ignoreTimeout).outcome.ok
    
    def VRTE_ReadDTCInformation_ResponseCheck(self, reportType, parameter, expectedResponseString, f_ecu_logical_address=None, f_suppressPosResp=False, f_ResponseExpected=True, f_ignoreTimeout=False) :
       return self.send_0x19_ReadDTCInformation( '{subFunc} {data}'.format(subFunc=reportType,data=parameter),logEnabled=1,f_ExpectedResponseString=expectedResponseString,f_ecu_logical_address=f_ecu_logical_address,f_suppressPosResp=f_suppressPosResp,f_ResponseExpected=f_ResponseExpected,f_ignoreTimeout=f_ignoreTimeout)
