########################################################################################################################
# \file
#
# \brief  Class for accessing Service 0x14 - ClearDTC
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_14_ClearDTC(uds_svc_base):
    """
    Class for accessing Service 0x14 - ClearDTC
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_0x14_ClearDiagnosticInformation(self,f_Data,logEnabled=1,f_ExpectedResponseString='54>', f_ecu_logical_address=None ) :
       return self.transmitMessage('14 %s'%f_Data,f_ExpectedResponseString=f_ExpectedResponseString,f_LogString='CDTCI',f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
    
    def VRTE_ClearDiagnosticInformation(self, groupOfDTC, f_ecu_logical_address=None) :
       return self.send_0x14_ClearDiagnosticInformation( groupOfDTC, f_ecu_logical_address=f_ecu_logical_address)
   