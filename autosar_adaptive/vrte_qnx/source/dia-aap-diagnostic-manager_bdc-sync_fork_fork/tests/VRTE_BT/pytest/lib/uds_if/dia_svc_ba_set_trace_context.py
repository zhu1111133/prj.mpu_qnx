########################################################################################################################
# \file
#
# \brief  Class for accessing internal Service 0xBA - SetTraceContext
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_BA_SetTraceContext(uds_svc_base):
    """
    Class for accessing internal Service 0xBA - SetTraceContext
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    # Trace access, Service 0xBA
    def set_tracemode(self, mode,context = '',logEnabled=1, f_ExpectedResponseString='FA 01>', f_ecu_logical_address=None ):
       return self.transmitMessage('BA 01 %s %s'%(mode,context),'Set Trace Mode',logEnabled,f_ExpectedResponseString=f_ExpectedResponseString, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
    
    def set_tracelevel(self,level,logEnabled=1, f_ExpectedResponseString='FA 02>', f_ecu_logical_address=None ):
       return self.transmitMessage('BA 02 %s'%level,'Set Trace Level',logEnabled,f_ExpectedResponseString=f_ExpectedResponseString, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
    
    def get_tracelevel(self, logEnabled=1, f_ExpectedResponseString='FA 05>', f_ecu_logical_address=None ):
       """
       Determine the current tracelevel from DM. Returns result as integer.
       Hint: The 3rd byte (00) is currently useless but must be sent as workaround for the 3 byte minimal length check in 'ServiceHandlerInternalSetTraceContext'.
       This must be fixed in the future.
       """
       return int(self.transmitMessage('BA 05 00','Get Trace Level',logEnabled,f_ExpectedResponseString=f_ExpectedResponseString, f_ecu_logical_address=f_ecu_logical_address).hex[7:8],16)
    
    def get_threadinfo(self, logEnabled=1, f_ExpectedResponseString='FA 04>'):
       """
       Initiate a trace of the current thread info.
       Hint: The 3rd byte (00) is currently useless but must be sent as workaround for the 3 byte minimal length check in 'ServiceHandlerInternalSetTraceContext'.
       This must be fixed in the future.
       """
       return self.transmitMessage('BA 04 00','Get ThreadInfo',logEnabled,f_ExpectedResponseString=f_ExpectedResponseString, f_ecu_logical_address=None).outcome.ok