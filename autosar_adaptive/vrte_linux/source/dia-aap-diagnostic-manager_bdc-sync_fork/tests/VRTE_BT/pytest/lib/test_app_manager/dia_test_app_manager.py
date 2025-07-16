########################################################################################################################
# \file
#
# \brief  HighLevel Interface for accessing the DiagnosticManager (DM) via python methods.
#
# \copyright  (c) 2020-2023 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
import re
import time
import lib.test_app_manager.SendTcpCommandToTestApp as SendTcpCommandToTestApp
import lib.test_app_manager.CustomUdsService as CustomUdsService
import lib.utils as utils


class DiaTestAppManager:
    """
    Manager for communication with the test applications directly via TCP/IP
    """
    def __init__(self, netConfig):
        # member variables
        self.netConfig = netConfig

    # functions
    def VRTE_ResetActivityCounter(self) :
        print('Reset ActivityCounter of rbdiag_udsservices_test_app via TCP-Command')
        l_Command = 0x04 # command number for reset the activity counter, hard coded in rbdiag_udsservices_test_app (enum class CommandTypes)
        retString = SendTcpCommandToTestApp.SendTcpCommandToTestApp(self.netConfig.ipAddress, self.netConfig.rbDiagUdsservicesTestAppPort, l_Command, f_expectedReturnBytes = 1)
        if(retString == None) :
            return False
        return True

    def VRTE_ResetRingbuffers(self) :
        print('Reset Ringbuffers of rbdiag_udsservices_test_app via TCP-Command')
        l_Command = 0x06 # command number for reset the ring buffers, hard coded in rbdiag_udsservices_test_app (enum class CommandTypes)
        retString = SendTcpCommandToTestApp.SendTcpCommandToTestApp(self.netConfig.ipAddress, self.netConfig.rbDiagUdsservicesTestAppPort, l_Command, f_expectedReturnBytes = 1)
        if(retString == None) :
            return False
        return True

    def VRTE_CheckConversationStatus(
          self,
          f_activityStatusPolled         ='..',
          f_diagSessionPolled            ='..',
          f_diagSecLvlPolled             ='..',
          f_activityCounter              ='..',
          f_inactivityCounter            ='..',
          f_activityStatusFromCallback_1 ='..',
          f_activityStatusFromCallback_2 ='..',
          f_activityStatusFromCallback_3 ='..',
          f_diagSessionFromCallback_1    ='..',
          f_diagSessionFromCallback_2    ='..',
          f_diagSessionFromCallback_3    ='..',
          f_diagSecLvlFromCallback_1     ='..',
          f_diagSecLvlFromCallback_2     ='..',
          f_diagSecLvlFromCallback_3     ='..',
       ) :

       l_Command = 0x05
       response = SendTcpCommandToTestApp.SendTcpCommandToTestApp(self.netConfig.ipAddress, self.netConfig.rbDiagUdsservicesTestAppPort, l_Command, f_expectedReturnBytes = 14)
       if(response == None) :
          return False

       f_expectedResponseRegEx='%s %s %s %s %s %s %s %s %s %s %s %s %s %s'%(
          f_activityStatusPolled,
          f_diagSessionPolled,
          f_diagSecLvlPolled,
          f_activityCounter,
          f_inactivityCounter,
          f_activityStatusFromCallback_1,
          f_activityStatusFromCallback_2,
          f_activityStatusFromCallback_3,
          f_diagSessionFromCallback_1,
          f_diagSessionFromCallback_2,
          f_diagSessionFromCallback_3,
          f_diagSecLvlFromCallback_1,
          f_diagSecLvlFromCallback_2,
          f_diagSecLvlFromCallback_3,
       )

       '''

          ee: Uninitialized field (still no information was received for the info by the TestApp):

          SecurityLevel depends from context

          Session:
             01: kDefaultSession
             02: kProgrammingSession
             03: kExtendedDiagnosticSession
             04: kSafetySystemDiagnosticSession

          ActivityStatus:
             00: kActive
             01: kInactive

       '''

       print('          ActivityStatusPolled')
       print('          |  SessionPolled')
       print('          |  |  SecLvlPolled')
       print('          |  |  |  ActivityCounter')
       print('          |  |  |  |  InactivityCounter')
       print('          |  |  |  |  |  ActivityStatus_1')
       print('          |  |  |  |  |  |  ActivityStatus_2')
       print('          |  |  |  |  |  |  |  ActivityStatus_3')
       print('          |  |  |  |  |  |  |  |  Session_1')
       print('          |  |  |  |  |  |  |  |  |  Session_2')
       print('          |  |  |  |  |  |  |  |  |  |  Session_3')
       print('          |  |  |  |  |  |  |  |  |  |  |  SecLvl_1')
       print('          |  |  |  |  |  |  |  |  |  |  |  |  SecLvl_2')
       print('          |  |  |  |  |  |  |  |  |  |  |  |  |  SecLvl_3')
       print('Response: %s'%response)
       print('RegEx   : %s'%f_expectedResponseRegEx)
       l_patternObject = re.compile(f_expectedResponseRegEx)
       l_match = l_patternObject.match(response)
       return (l_match != None)

    def VRTE_GetDiagnosticSessionShortName(self, f_expectedName):
        l_command = 0x07 # CommandTypes::enGetSessionShortName
        print("Trigger test app to call GetDiagnosticShortName() with param ara::diag::SessionControlType::kDefaultSession (0x01)")
        response = SendTcpCommandToTestApp.SendTcpCommandToTestApp(self.netConfig.ipAddress, self.netConfig.rbDiagUdsservicesTestAppPort, l_command, f_expectedReturnBytes = len(f_expectedName))
        if(response == None) :
          return False
        # The response received from SendTcpCommandToTestApp is a string containing hex data bytes represented as string.
        # We convert the expected string to the same representation.
        convertedExpectedResponse = ''.join(('%s '%hex(ord(ch)).lstrip('0x')) for ch in f_expectedName)
        return (convertedExpectedResponse == response)

    def VRTE_ResetCancellationStatus(self) :
        print('Reset CancellationStatus of rbdiag_udsservices_test_app via TCP-Command')
        l_Command = 0x08 # command number for reset the cancellation status, hard coded in rbdiag_udsservices_test_app (enum class CommandTypes)
        retString = SendTcpCommandToTestApp.SendTcpCommandToTestApp(self.netConfig.ipAddress, self.netConfig.rbDiagUdsservicesTestAppPort, l_Command, f_expectedReturnBytes = 1)
        if(retString == None) :
            return False
        return True

    def VRTE_CheckCancellationStatus(
          self,
          f_IsCanceledStatus_1  ='..',
          f_SetNotifierCalled_1 ='..',
          f_IsCanceledStatus_2  ='..',
          f_SetNotifierCalled_2 ='..',
          f_IsCanceledStatus_3  ='..',
          f_SetNotifierCalled_3 ='..',
          f_IsCanceledStatus_4  ='..',
          f_SetNotifierCalled_4 ='..',
          f_IsCanceledStatus_5  ='..',
          f_SetNotifierCalled_5 ='..',
       ) :
       l_Command = 0x09
       response = SendTcpCommandToTestApp.SendTcpCommandToTestApp(self.netConfig.ipAddress, self.netConfig.rbDiagUdsservicesTestAppPort, l_Command, f_expectedReturnBytes = 10)
       if(response == None) :
          return False

       f_expectedResponseRegEx='%s %s %s %s %s %s %s %s %s %s'%(
          f_IsCanceledStatus_1,
          f_SetNotifierCalled_1,
          f_IsCanceledStatus_2,
          f_SetNotifierCalled_2,
          f_IsCanceledStatus_3,
          f_SetNotifierCalled_3,
          f_IsCanceledStatus_4,
          f_SetNotifierCalled_4,
          f_IsCanceledStatus_5,
          f_SetNotifierCalled_5,
       )

       '''

          ee: Uninitialized field (still no information was received for the info by the TestApp):

          IsCanceledStatus:
             00: false
             01: true

          SetNotifierCalled:
             00: not called
             01: called
       '''

       print('          IsCanceledStatus_1')
       print('          |  SetNotifierCalled_1')
       print('          |  |  IsCanceledStatus_2')
       print('          |  |  |  SetNotifierCalled_2')
       print('          |  |  |  |  IsCanceledStatus_3')
       print('          |  |  |  |  |  SetNotifierCalled_3')
       print('          |  |  |  |  |  |  IsCanceledStatus_4')
       print('          |  |  |  |  |  |  |  SetNotifierCalled_4')
       print('          |  |  |  |  |  |  |  |  IsCanceledStatus_5')
       print('          |  |  |  |  |  |  |  |  |  SetNotifierCalled_5')
       print('Response: %s'%response)
       print('RegEx   : %s'%f_expectedResponseRegEx)
       l_patternObject = re.compile(f_expectedResponseRegEx)
       l_match = l_patternObject.match(response)
       return (l_match != None)

    """
    Protocol of RbdiagEventmanagementTestApp:

    	                            SVC-ID  Sub-Id  Param 0 Param 1	Param 2	Param 3	Description
    ===========================================================================================================================================
    OperationCycleRequestHandler    0xBC    0x00    id                              Restart OperationCycle
    ===========================================================================================================================================
    MonitorRequestHandler           0xBD    0x00    id      key**)                  report Event
                                            0x01    id                              get Status of InitMonitor ***)
    ===========================================================================================================================================
    InformationRequestHandler       0xBE    0x00    id                              Read DTC Status gotten within DtcStatusChanged notification
                                            0x01    id      DTC     DTC     DTC     Read DTC Status directory by GetCurrentStatus
    ===========================================================================================================================================
    ConditionRequestHandler         0xB1    0x00    id                              GetCondition
                                            0x01    id   true/false                 SetCondition
    ===========================================================================================================================================

    *) supported states:
        kOperationCycleStart = 0x00 ///< Start/restart the operation cycle.

    **) supported keys:
        kPassed              = 0x00 ///<  Monitor reports qualified test result passed.
        kFailed              = 0x01 ///<  Monitor reports qualified test result failed
        kPrepassed           = 0x02 ///<  Monitor reports unqualified test result pre-passed.
        kPrefailed           = 0x03 ///<  Monitor reports unqualified test result pre-failed.
        kResetTestFailed     = 0x05 ///<  Reset TestFailed Bit without any other side effects like readiness

    ***) supported states:
        kClear     = 0x00 ///<  Event was cleared and all internal values and states are reset.
        kRestart   = 0x01 ///<  Operation cycle of the event was (re-)started
        kReenabled = 0x02 ///<  Enable conditions are fulfilled and control DTC setting is set to on
        kDisabled  = 0x03 ///<  Enable conditions no longer fulfilled, or Control DTC setting is set to off



        DTC-Mapping:

        0x0A: 12 34 56
        0x0B: AB CD EF
        0x0C: BC DE FA
        0x0D: CD EF AB
        0x0E: 32 16 54
        0x0F: EF AB CD

    """

    def operation_cycle_restart(self, f_id):
        '''
        Restart OperationCycle
        - first stops OperationCylce, then starts OperationCylce

        Communication with RbdiagEventmanagementTestApp
        '''

        l_service_id  = 'BC' # OperationCycle
        l_subfunction = '00' # start

        l_response_service_id = 'FC'
        l_response_data = '00'

        l_log_string  = 'Restart OperationCycle'

        l_send_string = ('%s %s %s'%(l_service_id, l_subfunction, f_id))
        l_expected_response_string = ('%s %s %s'%(l_response_service_id, l_subfunction, l_response_data))

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbdiagEventmanagementTestAppPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )


    def operation_cycle_restart_check_callbacks(self, expected_callback_bit_count):
        '''
        Check how many of the existing callbacks for operation cycle restart were called

        Communication with RbdiagEventmanagementTestApp
        '''

        l_service_id  = 'BC' # OperationCycle
        l_subfunction = '01' # check callbacks count

        l_response_service_id = 'FC'

        l_log_string  = 'OperationCycle check callback '

        l_send_string = ('%s %s'%(l_service_id, l_subfunction))
        l_expected_response_string = ('%s %s %s'%(l_response_service_id, l_subfunction, expected_callback_bit_count))

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbdiagEventmanagementTestAppPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )

    def monitor_request_cause_fail_event(self, f_id):
        '''
        Cause fail event

        Communication with RbdiagEventmanagementTestApp, ServiceId 0xBD, SubFunction 0x00 (reportEvent)
        '''
        l_service_id  = 'BD' # monitor request
        l_subfunction = '00' # reportEvent
        l_key         = '01' # state 'fail'

        l_response_service_id = 'FD'
        l_response_data = '00'

        l_log_string  = 'Call MonitorAction(fail)'

        l_send_string = ('%s %s %s %s'%(l_service_id, l_subfunction, f_id, l_key))
        l_expected_response_string = ('%s %s %s'%(l_response_service_id, l_subfunction, l_response_data))

        result = CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbdiagEventmanagementTestAppPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )

        time.sleep(1)

        return result
    

    def monitor_request_cause_prefailed_event(self, f_id):
        '''
        Cause kPrefailed event

        Communication with RbdiagEventmanagementTestApp, ServiceId 0xBD, SubFunction 0x00 (reportEvent)
        '''
        l_service_id  = 'BD' # monitor request
        l_subfunction = '00' # reportEvent
        l_key         = '03' # kPrefailed

        l_response_service_id = 'FD'
        l_response_data = '00'

        l_log_string  = 'Call MonitorAction(prefailed)'

        l_send_string = ('%s %s %s %s'%(l_service_id, l_subfunction, f_id, l_key))
        l_expected_response_string = ('%s %s %s'%(l_response_service_id, l_subfunction, l_response_data))

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbdiagEventmanagementTestAppPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )

    def monitor_request_cause_prepassed_event(self, f_id):
        '''
        Cause kPrepassed event

        Communication with RbdiagEventmanagementTestApp, ServiceId 0xBD, SubFunction 0x00 (reportEvent)
        '''
        l_service_id  = 'BD' # monitor request
        l_subfunction = '00' # reportEvent
        l_key         = '02' # state kPrepassed

        l_response_service_id = 'FD'
        l_response_data = '00'

        l_log_string  = 'Call MonitorAction(prepassed)'

        l_send_string = ('%s %s %s %s'%(l_service_id, l_subfunction, f_id, l_key))
        l_expected_response_string = ('%s %s %s'%(l_response_service_id, l_subfunction, l_response_data))

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbdiagEventmanagementTestAppPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )



    def monitor_request_cause_normal_event(self, f_id):
        '''
        Cause fail event

        Communication with RbdiagEventmanagementTestApp, ServiceId 0xBD, SubFunction 0x00 (reportEvent)
        '''
        l_service_id  = 'BD' # monitor request
        l_subfunction = '00' # reportEvent
        l_key         = '00' # state 'normal'

        l_response_service_id = 'FD'
        l_response_data = '00'

        l_log_string  = 'Call MonitorAction(normal)'

        l_send_string = ('%s %s %s %s'%(l_service_id, l_subfunction, f_id, l_key))
        l_expected_response_string = ('%s %s %s'%(l_response_service_id, l_subfunction, l_response_data))

        result = CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbdiagEventmanagementTestAppPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )
        
        time.sleep(1)

        return result
    

    def monitor_report_Reset_Test_failed_event(self, f_id):
        '''
        Report kResetTestFailed

        Communication with RbdiagEventmanagementTestApp, ServiceId 0xBD, SubFunction 0x00 (reportEvent)
        '''
        l_service_id  = 'BD' # monitor request
        l_subfunction = '00' # reportEvent
        l_key         = '05' # state kResetTestFailed

        l_response_service_id = 'FD'
        l_response_data = '00'

        l_log_string  = 'Call MonitorAction(ResetTestFailed)'

        l_send_string = ('%s %s %s %s'%(l_service_id, l_subfunction, f_id, l_key))
        l_expected_response_string = ('%s %s %s'%(l_response_service_id, l_subfunction, l_response_data))

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbdiagEventmanagementTestAppPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )


    def monitor_verify_init(self, f_id, f_expected_status):
        '''
        Verify the status of InitMonitor(f_id)

        kClear     = 0x00 ///<  Event was cleared and all internal values and states are reset.
        kRestart   = 0x01 ///<  Operation cycle of the event was (re-)started
        kReenabled = 0x02 ///<  Enable conditions are fulfilled and control DTC setting is set to on
        kDisabled  = 0x03 ///<  Enable conditions no longer fulfilled, or Control DTC setting is set to off

        Communication with RbdiagEventmanagementTestApp
        '''

        l_service_id  = 'BD' # monitor request
        l_subfunction = '01' # get status of InitMonitor

        l_response_service_id = 'FD'

        l_log_string  = 'Monitor verify init'

        l_send_string = ('%s %s %s'%(l_service_id, l_subfunction, f_id))
        l_expected_response_string = ('%s %s %s'%(l_response_service_id, l_subfunction, f_expected_status))

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbdiagEventmanagementTestAppPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )

    def information_request_clearDTC(self, f_id, f_dtc_group, f_expected_result):
        '''
        Clear DTC group

        kNoError     = 0x00 ///<  DTCGroup cleared successfully
        kBusy        = 0x6d ///<  Another clear operation already in progress or timeout
        kFailed      = 0x6e ///<  Clearing of DTC group has failed
        kMemoryError = 0x6f ///<  Errors occured while clearing the non-volatile memory
        kWrongDtc    = 0x70 ///<  Invalid DTC or DTC group used

        Communication with RbdiagEventmanagementTestApp
        '''
        l_service_id  = 'BE' # dtcinformation request
        l_subfunction = '02' # clear DTC group
        
        l_response_service_id = 'FE'

        l_log_string  = ('Call Clear DTC Group %s %s %s %s'%(l_service_id, l_subfunction, f_id, f_dtc_group))

        l_send_string = ('%s %s %s %s %s'%(l_service_id, l_subfunction, f_id, f_dtc_group, f_expected_result))
        
        l_expected_response_string = ('%s %s %s %s'%(l_response_service_id, l_subfunction, f_dtc_group, f_expected_result))

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbdiagEventmanagementTestAppPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )

    def information_request_verify_event_status(self, f_id, f_DTC, f_expected_status):
        '''
        Read DTC Status directory by GetCurrentStatus
        '''

        l_service_id  = 'BE' # dtcinformation request
        l_subfunction = '01' # read DTC Status directory by GetCurrentStatus

        l_response_service_id = 'FE'

        l_log_string = 'Call GetDTCInformation'

        l_send_string = ('%s %s %s %s'%(l_service_id, l_subfunction, f_id, f_DTC))
        l_expected_response_string = ('%s %s %s %s'%(l_response_service_id, l_subfunction, f_DTC, f_expected_status))

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbdiagEventmanagementTestAppPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )

    def verify_DTC_status_changed_notification(self, f_id, f_DTC, f_expected_status):
        '''
        Read DTC status changed notification
        '''

        l_service_id  = 'BE' # dtcinformation request
        l_subfunction = '00' # Read DTC Status received within DTCStatusChanged notification

        l_response_service_id = 'FE'

        l_log_string = 'Read DTC Status received within DTCStatusChanged notification'

        l_send_string = ('%s %s %s %s'%(l_service_id, l_subfunction, f_id, f_DTC))
        l_expected_response_string = ('%s %s %s %s'%(l_response_service_id, l_subfunction, f_DTC, f_expected_status))

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbdiagEventmanagementTestAppPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )

    def event_status_verify(self, f_id, f_expected_status):
        '''
        Read Event Status
        '''

        l_service_id  = 'BF' # eventinformation request
        l_subfunction = '01' # read event Status

        l_response_service_id = 'FF'

        l_log_string = 'Read Event Status'

        l_send_string = ('%s %s %s'%(l_service_id, l_subfunction, f_id))
        l_expected_response_string = ('%s %s %s'%(l_response_service_id, l_subfunction, f_expected_status))

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbDiagEventmanagementTestAppEventInfoPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )

    def verify_event_status_changed_notification(self, f_id, f_expected_status):
        '''
        Read Event Status
        '''

        l_service_id  = 'BF' # eventinformation request
        l_subfunction = '00' # Read Event Status received within EventStatusChanged notification

        l_response_service_id = 'FF'

        l_log_string = 'Read Event Status received within EventStatusChanged notification'

        l_send_string = ('%s %s %s'%(l_service_id, l_subfunction, f_id))
        l_expected_response_string = ('%s %s %s'%(l_response_service_id, l_subfunction, f_expected_status))

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbDiagEventmanagementTestAppEventInfoPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )

    def verify_event_status_changed_notification_negAck (self, f_id):
        '''
        Read Event Status
        '''

        l_service_id  = 'BF' # eventinformation request
        l_subfunction = '00' # Read Event Status received within EventStatusChanged notification

        l_response_service_id = 'FF'

        l_log_string = 'Try to Read Event Status when EventStatusChanged notification is not triggred'

        l_send_string = ('%s %s %s'%(l_service_id, l_subfunction, f_id))
        l_expected_response_string = ('7F BF 00')

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbDiagEventmanagementTestAppEventInfoPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )
    
    def set_condition(self, f_id, f_condState):
        '''
        SetCondition
                Communication with RbdiagEventmanagementTestApp
        '''
        l_service_id  = 'B1' # Condition
        l_subfunction = '01' # setCondition
        
        l_response_service_id = 'F1'

        l_response_data = '00'

        l_log_string  = ('SetCondition .... %s %s %s %s'%(l_service_id, l_subfunction, f_id, f_condState))

        l_send_string = ('%s %s %s %s'%(l_service_id, l_subfunction, f_id, f_condState))
        
        l_expected_response_string = ('%s %s %s'%(l_response_service_id, l_subfunction, l_response_data))

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbDiagEventmanagementTestAppConditionsPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )
    
    def get_condition(self, f_id, f_expected_condState):
        '''
        GetCondition 
                Communication with RbdiagEventmanagementTestApp
        '''
        l_service_id  = 'B1' # ConditionState
        l_subfunction = '00' # get conditionState
        
        l_response_service_id = 'F1'

        l_log_string  = ('GetCondition .... %s %s %s %s'%(l_service_id, l_subfunction, f_id, f_expected_condState))

        l_send_string = ('%s %s %s'%(l_service_id, l_subfunction, f_id))
        
        l_expected_response_string = ('%s %s %s'%(l_response_service_id, l_subfunction, f_expected_condState))

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbDiagEventmanagementTestAppConditionsPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )

    def Trigger_Session_Change_To_ProgrammingSession (self, f_id):
        '''
        Trigger Session Change from Application.
        '''

        l_service_id  = '10' # Session Control
        l_subfunction = '02' # Programming Session

        l_log_string = 'Send Session Change Request to Application.'

        l_send_string = ('%s %s %s'%(l_service_id, l_subfunction, f_id))
        l_expected_response_string = ('50 02 00')

        return CustomUdsService.transmitCustomUdsMessage(
            hostname                 = self.netConfig.ipAddress,
            port                     = self.netConfig.rbExternalSessionTriggerTestAppPort,
            f_SendString             = l_send_string,
            f_LogString              = l_log_string,
            f_ExpectedResponseString = l_expected_response_string
            )
