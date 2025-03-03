########################################################################################################################
# \file
#
# \brief  Class for accessing internal Service 0xBB - Utility
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base

class SVC_BB_Utility(uds_svc_base):
    """
    Class for accessing internal Service 0xBB - Utility
    """
    
    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_ResetPeakValues(self,logEnabled=1, f_ExpectedResponseString='FB 05>', f_ecu_logical_address=None ) :
       return self.transmitMessage('BB 05 FF','Reset Peak Values',logEnabled,f_ExpectedResponseString=f_ExpectedResponseString, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
    
    def send_RequestPeakValues(self,logEnabled=1, f_ExpectedResponseString='FB 05>', f_ecu_logical_address=None ) :
       return self.transmitMessage('BB 05','Request Peak Values',logEnabled,f_ExpectedResponseString=f_ExpectedResponseString, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
    
    def send_StopTracelogger(self, logEnabled=1, f_ExpectedResponseString='FB 07>', f_ecu_logical_address=None ) :
       return self.transmitMessage('BB 07','Stop Tracelogger',logEnabled,f_ExpectedResponseString=f_ExpectedResponseString, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
    
    def send_WaitFor_X_ms(self,waitTimeInMs,logEnabled=1, f_ExpectedResponseString='FB 06>', f_ecu_logical_address=None ) :
       return self.transmitMessage('BB 06 %s'%waitTimeInMs,'Wait for specified time',logEnabled,f_ExpectedResponseString=f_ExpectedResponseString, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
    
    def VRTE_InternalService_WaitFor_X_ms_ResponseCheck(self, f_SendString, f_ExpectedNRC='', f_IsPositiveResponse=1, f_ecu_logical_address=None, f_ResponseExpected=True) :
        sendStringParam = f_SendString.split()
    
        if f_IsPositiveResponse : #if positive reponse is expected
           expectedResponseString= 'FB 06'
        else:
           expectedResponseString='7F BB {nrc}'.format(nrc=f_ExpectedNRC)
    
        rsp = self.transmitMessage(f_SendString,'Internal UtilityService with wait time: %s%s ms '%(sendStringParam[2],sendStringParam[3]),1, f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address,f_ResponseExpected=f_ResponseExpected)
        print ('NRC78_Received: %s'%rsp.outcome.NRC78_Received)
        #If an intermediate NRC 0x78 is obtained, check if the final result matches expected result
        if rsp.outcome.NRC78_Received == True and rsp.outcome.validResponseAfterTimeout == True:
           rsp.outcome.ok = True
    
        return rsp.outcome.ok
    
    def send_GenerateTrace(self, identifier, logEnabled=1, f_ExpectedResponseString='FB 0A', f_ecu_logical_address=None ) :
       return self.transmitMessage('BB 0A %s'%identifier,'Add trace',logEnabled,f_ExpectedResponseString=f_ExpectedResponseString, f_ecu_logical_address=f_ecu_logical_address).outcome.ok

    def send_0xBB_GenerateFakeErrorEntry_FAILED(self, f_Data,logEnabled=1,f_ExpectedResponseString='FB 08', f_ecu_logical_address=None ) :
       if len(f_Data) > 0:
          return self.transmitMessage('BB 08 %s'%f_Data,'Generate Fake Error Entry - status(F)',logEnabled, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
       else:
          return self.transmitMessage('BB 08','Generate Fake Error Entry - status(F)',logEnabled, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
    
    def send_0xBB_GenerateFakeErrorEntry_PASSED(self, f_Data, logEnabled=1, f_ExpectedResponseString='FB 09', f_ecu_logical_address=None ) :
       if len(f_Data) > 0:
          return self.transmitMessage('BB 09 %s'%f_Data,'Generate Fake Error Entry - status(P)',logEnabled, f_ecu_logical_address=f_ecu_logical_address).outcome.ok
       else:
          return self.transmitMessage('BB 09','Generate Fake Error Entry - status(P)',logEnabled, f_ecu_logical_address=f_ecu_logical_address).outcome.ok

    def send_persist_error_memory(self, f_log_enabled=1, f_expected_response_string='FB 0B', f_ecu_logical_address=None) :
        self.transmitMessage('BB 0B', 'Persist event memory.', f_log_enabled, f_expected_response_string, f_ecu_logical_address)
        
    def send_generate_profiler_trace(self, f_log_enabled=1, f_expected_response_string='FB 0C', f_ecu_logical_address=None) :
        self.transmitMessage('BB 0C', 'Generate profiler trace.', f_log_enabled, f_expected_response_string, f_ecu_logical_address)
    
    def send_trace_fitness_report(self, f_log_enabled=1, f_expected_response_string='FB 0D', f_ecu_logical_address=None) :
        self.transmitMessage('BB 0D', 'Trace fitness report.', f_log_enabled, f_expected_response_string, f_ecu_logical_address)
    
    def generate_fitness_report_on_shutdown(self, f_log_enabled=1, f_expected_response_string='FB 0E', f_ecu_logical_address=None) :
        self.transmitMessage('BB 0E', 'Generate fitness report on shutdown.', f_log_enabled, f_expected_response_string, f_ecu_logical_address)
    
    def generate_fitness_report_file(self, f_log_enabled=1, f_expected_response_string='FB 0F', f_ecu_logical_address=None) :
        self.transmitMessage('BB 0F', 'Generate fitness report on shutdown.', f_log_enabled, f_expected_response_string, f_ecu_logical_address)
        