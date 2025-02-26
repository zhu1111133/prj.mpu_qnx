########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################'''
'''
MultiClient
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import os
import sys
import threading
import time
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import pytest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
import lib.dia_startup_watcher as dia_startup_watcher
from lib.udstest import UdsTestCase, tests, MissingTestDesign, TEST_RESULT_PATH, _initial_file_time_stamp

SESSION_DEFAULT = 0x01
SESSION_PROGRAMMING = 0x02
SESSION_EXTENDED = 0x03
SESSION_EXTENDED_NO_SECURITY_UNLOCK = 0x04
RESPONSE_NEGATIVE = 0
RESPONSE_POSITIVE = 1
RESPONSE_NONE = 2
RESPONSE_PENDING = 3
DELAY_RESPONSE = True

class MultiClient(UdsTestCase):
    '''
    This test uses below 3 UdsTestCase.
        self.dc     :   TesterSA is 0x767 and priority is 0
        self.dc2_p1 :   TesterSA is 0x787 and priority is 1
        self.dc3_p0 :   TesterSA is 0x7A7 and priority is 0
    '''
    def setUp(self):
        '''
        Initialize and prepare tester instancnes
        '''
        super().setUp()
        dc2_log = TEST_RESULT_PATH/_initial_file_time_stamp/f'{self.id()}_0x0787.html'
        self.dc2_p1 = self.createDoipClient(0x0787, dc2_log)
        self.dc2_p1.connect()
        dc3_log = TEST_RESULT_PATH/_initial_file_time_stamp/f'{self.id()}_0x07A7.html'
        self.dc3_p0 = self.createDoipClient(0x07A7, dc3_log)
        self.dc3_p0.connect()

    def tearDown(self):
        '''
        Stop and shutdown tester insatnces
        '''
        self.dc2_p1.close()
        self.dc2_p1.generateReport()
        self.dc3_p0.close()
        self.dc3_p0.generateReport()
        super().tearDown()

    def getExpectedResponse(self, cmdType, responeType):
        '''
        Function to generate the expected response value.
          This function generates the expected response value for the command specified by the parameter.
        [IN]
          self    : object of this class
          cmdType : command kind
             sid22              : Service 0x22
             sid22Multi         : Service 0x22(MultipleDid)
             sid22Element       : Service 0x22(ReadByDataElement)
             sid19              : Service 0x19
             sidbb              : Service 0xBB 06 (Wait for 2 seconds)
             sidbe              : Service 0xBE 06 (Wait for 2 seconds)
             sid28              : Service 0x28
             sid2E              : Service 0x2E
             sid31Start         : Service 0x31 SF 01
             sid31Stop          : Service 0x31 SF 02
             sid31RequestResult : Service 0x31 SF 03
             sid27GetSeed       : Service 0x27 SF 01
             sid27CompareKey    : Service 0x27 SF 02
             sid11Hard          : Service 0x11
             sid11KeyOffOn      : Service 0x11
             sid11Soft          : Service 0x11
          responeType : response type
             RESPONSE_POSITIVE  : case response is POSITIVE
             RESPONSE_NEGATIVE  : case response is NEGATIVE
             RESPONSE_NONE      : case no response
             RESPONSE_PENDING   : case response is PENDING (NRC78)
        [RETURN]
          string of expected response
        '''
        expectedResponse = ''
        if responeType == RESPONSE_POSITIVE:
            if cmdType == 'sid22':
                expectedResponse = '00 02 01 00 03 06 06 00 02 01 00 03 06 06'
            elif cmdType == 'sid19':
                expectedResponse = '59 03>'
            elif cmdType == 'sid22Multi':
                expectedResponse = 'F1 91 00 02 01 00 03 06 06 00 02 01 00 03 06 06 F1 8C 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02'
            elif cmdType == 'sid22Element':
                expectedResponse = '11 22 22 00 00 00 33 33 33 33 44 00'
            elif cmdType == 'sidbb':
                expectedResponse = 'FB 06>'
            elif cmdType == 'sidbe':
                expectedResponse = 'FE 06>'
            elif cmdType == 'sid31Start':
                expectedResponse = ''
            elif cmdType == 'sid31Stop':
                expectedResponse = ''
            elif cmdType == 'sid31RequestResult':
                expectedResponse = ''
            elif cmdType == 'sid2e':
                expectedResponse = ''
            elif cmdType == 'sid28':
                expectedResponse = '00'
            elif cmdType == 'sid27GetSeed':
                expectedResponse = '00'
            elif cmdType == 'sid27CompareKey':
                expectedResponse = '00'
            elif cmdType == 'sid11Hard':
                expectedResponse = '00'
            elif cmdType == 'sid11KeyOffOn':
                expectedResponse = '00'
            elif cmdType == 'sid11Soft':
                expectedResponse = '00'
        elif responeType == RESPONSE_NEGATIVE:
            if cmdType == 'sid22':
                expectedResponse = '21'
            elif cmdType == 'sid19':
                expectedResponse = '7F 19 21'
            elif cmdType == 'sid22Multi':
                expectedResponse = '21'
            elif cmdType == 'sid22Element':
                expectedResponse = '21'
            elif cmdType == 'sidbb':
                expectedResponse = '7F BB 21'
            elif cmdType == 'sidbe':
                expectedResponse = '7F BE 21'
            elif cmdType == 'sid31Start':
                expectedResponse = '21'
            elif cmdType == 'sid31Stop':
                expectedResponse = '21'
            elif cmdType == 'sid31RequestResult':
                expectedResponse = '21'
            elif cmdType == 'sid2e':
                expectedResponse = '21'
            elif cmdType == 'sid28':
                expectedResponse = '21'
            elif cmdType == 'sid27GetSeed':
                expectedResponse = '21'
            elif cmdType == 'sid27CompareKey':
                expectedResponse = '21'
            elif cmdType == 'sid11Hard':
                expectedResponse = '21'
            elif cmdType == 'sid11KeyOffOn':
                expectedResponse = '21'
            elif cmdType == 'sid11Soft':
                expectedResponse = '21'
        elif responeType == RESPONSE_NONE:
            expectedResponse = ''
        elif responeType == RESPONSE_PENDING:
            expectedResponse = '78'
        return expectedResponse

    def udsProcedureThread(self, dc, sessionType, cmdType, responseType, result, delay):
        '''
        Function working on the thread started by threading.Thread.
          This function issues commands such as DiagnosticSession, ReadDataByIdentifier,
          ReadDTCInformation, etc, and checks the result.
          The caller of this thread cannot know that it was asserted here,
          so set the asserted location to result and notify the caller.
        [IN]
          self    : object of this class
          dc            : instance of DoipClient
          sessionType   : session kind
             SESSION_DEFAULT                     : default
             SESSION_PROGRAMMING                 : programming
             SESSION_EXTENDED                    : extended and security unlock
             SESSION_EXTENDED_NO_SECURITY_UNLOCK : extended and no security unlock
          cmdType       : command kind
             sid22              : Service 0x22
             sid22Multi         : Service 0x22(MultipleDid)
             sid22Element       : Service 0x22(ReadByDataElement)
             sid19              : Service 0x19
             tp                 : TesterPresent(3E 80)
             sidbb              : Service 0xBB 06 (Wait for 2 seconds)
             sidbe              : Service 0xBE 06 (Wait for 2 seconds)
             sid31Start         : Service 0x31(StartRoutine)
             sid31Stop          : Service 0x31(StopRoutine)
             sid31RequestResult : Service 0x31(RequestResult)
             sid2e              : Service 0x2E
             sid28              : Service 0x28
             sid27GetSeed       : Service 0x27(GetSeed)
             sid27CompareKey    : Service 0x27(CompareKey)
             sid11Hard          : Service 0x11
             sid11KeyOffOn      : Service 0x11
             sid11Soft          : Service 0x11
         responseType : value for isPositiveResponse
             RESPONSE_POSITIVE : case response is POSITIVE
             RESPONSE_NEGATIVE : case response is NEGATIVE
             RESPONSE_NONE     : case no response
             RESPONSE_PENDING  : case response is PENDING (NRC78)
         delay  : flag to delay the response of the preceding command
             True  : delay
             False : no delay
        [IN/OUT]
          result : string of the test_case when error occurred
                   or empty when the function succeeded
        [RETURN]
          none
        '''
        print("=== udsProcedureThread " + str(hex(dc.get_tester_logical_address())) + ": start")

        if sessionType == SESSION_EXTENDED or sessionType == SESSION_PROGRAMMING or sessionType == SESSION_EXTENDED_NO_SECURITY_UNLOCK:
            if sessionType == SESSION_EXTENDED or sessionType == SESSION_EXTENDED_NO_SECURITY_UNLOCK:
                secLvlFrom = '01'
                securityLevel = 0x01
                sessionTypeRaw = 0x03
            else:
                secLvlFrom = '02'
                securityLevel = 0x02
                sessionTypeRaw = 0x02

            test_step = 'Diagnostic_session_non_default'
            result[0] = test_step
            self.assertTrue(utils.VRTE_DiagnosticSession(dc, session=sessionTypeRaw), msg=test_step)

            if sessionType != SESSION_EXTENDED_NO_SECURITY_UNLOCK:
                test_step = 'UnlockSecurityLevel'
                result[0] = test_step
                key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
                self.assertTrue(
                    utils.VRTE_UnlockSecurityLevel(dc, secLevel=securityLevel, keyValue=key),
                    msg=test_step
                )

        # To execute StopRoutine and RequestResult of RoutineControl, need to execute StartRoutine before.
        if cmdType == 'sid31Stop' or cmdType == 'sid31RequestResult':
            test_step = 'Setup_SID31_StartRoutine_done'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_RoutineControl_ResponseCheck(
                    dc,
                    routineControlType='01',
                    Routine_Identifier='F0 0D',
                    routineControlOptionRecord='',
                    expectedResponseOrNRC='',
                    isPositiveResponse=1,
                    hasInteractionWithApp=0
                ),
                msg=test_step
            )

        # To execute CompareKey of SecurityAccess, need to execute GetSeed before.
        if cmdType == 'sid27CompareKey':
            test_step = 'Setup_SID27_GetSeed_done'
            result[0] = test_step
            self.assertTrue(
                utils.securityAccess_GetSeed(
                    dc,
                    secLevel=0x01,
                    expectedNRC='00'
                ),
                msg=test_step
            )

        if delay == DELAY_RESPONSE:
            test_step = 'Setup_timeout_for_response'
            self.assertTrue(ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        expectedResponse = self.getExpectedResponse(cmdType, responseType)
        suppressPosResp = False
        ignoreTimeout = False

        # change RESPONSE_NONE to RESPONSE_NEGATIVE for isPositiveResponse
        if responseType == RESPONSE_NONE:
            responseType = RESPONSE_NEGATIVE
            suppressPosResp = True
        # change RESPONSE_PENDING to RESPONSE_NEGATIVE for isPositiveResponse
        elif responseType == RESPONSE_PENDING:
            responseType = RESPONSE_NEGATIVE
            suppressPosResp = True
            ignoreTimeout = True

        if cmdType == 'sid22':
            test_step = 'SID22_Response'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                    dc,
                    furtherDataIdentifier=0,
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                    dataIdentifier='F1 91',
                    hasInteractionWithApp=0,
                    f_suppressPosResp=suppressPosResp,
                    f_ignoreTimeout=ignoreTimeout,
                ),
                msg=test_step
            )

        elif cmdType == 'sid19':
            test_step = 'SID19_Response'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_ReadDTCInformation_ResponseCheck(
                    dc,
                    reportType='03',
                    parameter='',
                    expectedResponseString=expectedResponse,
                    f_suppressPosResp=suppressPosResp,
                    f_ignoreTimeout=True,
                ),
                msg=test_step
            )

        elif cmdType == 'sid22Multi':
            test_step = 'SID22_Multiple_DIDs'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                    dc,
                    furtherDataIdentifier=0,
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                    dataIdentifier='F1 91 F1 8C',
                    hasInteractionWithApp=0,
                ),
                msg=test_step
            )

        elif cmdType == 'sid22Element':
            test_step = 'SID22_ReadByDataElement'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                    dc,
                    furtherDataIdentifier=0,
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                    dataIdentifier='F1 AA',
                    hasInteractionWithApp=0,
                ),
                msg=test_step
            )

        elif cmdType == 'tp':
            test_step = 'Tester present Functionally-addressed with SPR bit set'
            result[0] = test_step
            self.assertTrue(utils.VRTE_TesterPresent(dc, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        elif cmdType == 'sidbb':
            test_step = 'Send doubled Wait for 2s (BB 06)'
            result[0] = test_step
            self.assertTrue(
                utils.transmitMessage(
                    dc,
                    f_SendString             = 'BB 06 07 D0',
                    f_LogString              = 'Wait for specified time',
                    f_LogEnabled             = 1,
                    f_ExpectedResponseString = expectedResponse,
                    f_ecu_logical_address    = None,
                ).outcome.ok
            )

        elif cmdType == 'sidbe':
            test_step = 'Send doubled Wait for 2s (BE 06)'
            result[0] = test_step
            self.assertTrue(
                utils.transmitMessage(
                    dc,
                    f_SendString             = 'BE 06 07 D0',
                    f_LogString              = 'Wait for specified time',
                    f_LogEnabled             = 1,
                    f_ExpectedResponseString = expectedResponse,
                    f_ecu_logical_address    = None,
                ).outcome.ok
            )

        elif cmdType == 'sid31Start':
            test_step = 'SID31_StartRoutine'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_RoutineControl_ResponseCheck(
                    dc,
                    routineControlType='01',
                    Routine_Identifier='F0 0D',
                    routineControlOptionRecord='',
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                    hasInteractionWithApp=0
                ),
                msg=test_step
            )

        elif cmdType == 'sid31Stop':
            test_step = 'SID31_StopRoutine'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_RoutineControl_ResponseCheck(
                    dc,
                    routineControlType='02',
                    Routine_Identifier='F0 0D',
                    routineControlOptionRecord='',
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                    hasInteractionWithApp=0
                ),
                msg=test_step
            )

        elif cmdType == 'sid31RequestResult':
            test_step = 'SID31_RequestResult'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_RoutineControl_ResponseCheck(
                    dc,
                    routineControlType='03',
                    Routine_Identifier='F0 0D',
                    routineControlOptionRecord='',
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                    hasInteractionWithApp=0
                ),
                msg=test_step
            )

        elif cmdType == 'sid2e':
            test_step = 'SID2E_Response'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                    dc,
                    dataRecord='01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16',
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                    dataIdentifier='F1 8A',
                    hasInteractionWithApp=1,
                ),
                msg=test_step
            )

        elif cmdType == 'sid28':
            test_step = 'SID28_Response'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_CommunicationControl_ResponseCheck(
                    dc,
                    controlType='00',
                    communicationType='02',
                    nodeIdentificationNumber='',
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                ),
                msg=test_step
            )

        elif cmdType == 'sid27GetSeed':
            test_step = 'SID27_GetSeed'
            result[0] = test_step
            self.assertTrue(
                utils.securityAccess_GetSeed(
                    dc,
                    secLevel=0x01,
                    expectedNRC=expectedResponse
                ),
                msg=test_step
            )

        elif cmdType == 'sid27CompareKey':
            test_step = 'SID27_CompareKey'
            result[0] = test_step
            key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
            self.assertTrue(
                utils.securityAccess_SendKey(
                    dc,
                    secLevel=0x01,
                    keyValue=key,
                    expectedNRC=expectedResponse
                ),
                msg=test_step
            )

        elif cmdType == 'sid11Hard':
            test_step = 'SID11_HardReset_Response'
            result[0] = test_step
            self.assertTrue(
                utils.testEcuReset(
                    dc,
                    in_reset_type='01',
                    expectedNRC=expectedResponse
                ),
                msg=test_step
            )

        elif cmdType == 'sid11KeyOffOn':
            test_step = 'SID11_KeyOffOnReset_Response'
            result[0] = test_step
            self.assertTrue(
                utils.testEcuReset(
                    dc,
                    in_reset_type='02',
                    expectedNRC=expectedResponse
                ),
                msg=test_step
            )

        elif cmdType == 'sid11Soft':
            test_step = 'SID11_SoftReset_Response'
            result[0] = test_step
            self.assertTrue(
                utils.testEcuReset(
                    dc,
                    in_reset_type='03',
                    expectedNRC=expectedResponse
                ),
                msg=test_step
            )

        result[0] = ''
        print("=== udsProcedureThread " + str(hex(dc.get_tester_logical_address())) + ": end")

    def initConversation(self):
        '''
        Function to initialize the session and conversation
        [IN]
          self    : object of this class
        [RETURN]
          none
        '''
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        # if the session is not Default, wait for the state changing.
        if  not utils.VRTE_CheckConversationStatus(f_netConfig = self.netConfig, f_diagSessionPolled = '01'):

            # Wait for TestApp done recording of session transition(to default) notificaion before reset ActivityCounter and RingBuffers.
            test_step = 'Wait_for_1s'
            time.sleep(1)

        test_step = 'Reset_Activity_Counter'
        self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

        test_step = 'Reset_Ringbuffers'
        self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig), msg=test_step)

        test_step = 'Reset_CancellationStatus'
        self.assertTrue(utils.VRTE_ResetCancellationStatus(self.netConfig), msg=test_step)

    def startThread(self, dc, sessionType, cmdType, responseType, result, delay=False):
        '''
        Function to start the thread with udsProcedureThread() to enable multiple clients connection
        [IN]
          self    : object of this class
          dc            : instance of DoipClient
          sessionType   : session kind
            SESSION_DEFAULT                     : default
            SESSION_PROGRAMMING                 : programming
            SESSION_EXTENDED                    : extended and security unlock
            SESSION_EXTENDED_NO_SECURITY_UNLOCK : extended and no security unlock
          cmdType       : command kind
            sid22              : Service 0x22
            sid22Multi         : Service 0x22(MultipleDid)
            sid22Element       : Service 0x22(ReadByDataElement)
            sid19              : Service 0x19
            tp                 : TesterPresent(3E 80)
            sidbb              : Service 0xBB 06 (Wait for 2 seconds)
            sidbe              : Service 0xBE 06 (Wait for 2 seconds)
            sid31Start         : Service 0x31(StartRoutine)
            sid31Stop          : Service 0x31(StopRoutine)
            sid31RequestResult : Service 0x31(RequestResult)
            sid2e              : Service 0x2E
            sid28              : Service 0x28
            sid27GetSeed       : Service 0x27(GetSeed)
            sid27CompareKey    : Service 0x27(CompareKey)
            sid11Hard          : Service 0x11 SubFunction 0x01
            sid11KeyOffOn      : Service 0x11 SubFunction 0x02
            sid11Soft          : Service 0x11 SubFunction 0x03
          responseType : value for isPositiveResponse
            RESPONSE_POSITIVE : case response is POSITIVE
            RESPONSE_NEGATIVE : case response is NEGATIVE
            RESPONSE_NONE     : case no response
            RESPONSE_PENDING  : case response is PENDING (NRC78)
          result : string udsProcedureThread() uses to set the result
          delay  : flag to delay the response of the preceding command
            True  : delay
            False : no delay
        [RETURN]
          identifier of the started thread
        '''
        th = threading.Thread(target=self.udsProcedureThread, args=([
                dc,
                sessionType,
                cmdType,
                responseType,
                result,
                delay]) )
        th.start()
        return th

    def checkThreadResult(self, firstResult, secondResult):
        '''
        Function to check the result of two threads.
          If firstResult or secondResult is not empty, call assertTrue() to show the FAILED result of this test.
        [IN]
          self         : object of this class
          firstResult  : The result of the first called thread.
                         If the first thread ends with success, firstResult is empty,
                         otherwise this has a string of the test_step when the error occurred.
          secondResult : The result of the second called thread
                         If the second thread ends with success, secondResult is empty,
                         otherwise this has a string of the test_step when the error occurred.
        [RETURN]
          none
        '''
        print("First = ", firstResult[0], "Second = ", secondResult[0])
        if firstResult[0]:
            self.assertTrue(False, firstResult[0])
        elif secondResult[0]:
            self.assertTrue(False, secondResult[0])

class MultiClient_Basic(MultiClient):
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00429')
    def test_MultiClient_Refuse_nonDefault_SessionExist(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test case is to test if an incomming lower priority request is refused when the assigned diagnostic conversation is in non-default session. To check if the incomming request is refused, its ensured that the assigned diagnostic sesssion is still in non-default session and security access remains unlocked.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester1_p0 with higher priority in extended session
        While 1st tester is keeping extended session, start thread for 2nd tester udsTester3_p0 with same priority as 1st tester in default session
        Check if session is extended and security is unlocked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result1)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_2nd_tester_with_same_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid19', RESPONSE_NEGATIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Extended and security is unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )
        
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00429', 'SWS_DM_00431')
    def test_MultiClient_Cancel_nonDefault_SessionExist(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that an incoming higher priority request for default session superseeds the a non-default session and locks security access.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in programming session
        While 1st tester is keeping programing session, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is default and security is locked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x02
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x02
            f_diagSecLvlFromCallback_3 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_PROGRAMMING, 'sid22', RESPONSE_POSITIVE, result1)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '02',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '02',
                f_diagSecLvlFromCallback_3  = 'ee',
            ), msg=test_step
        )
        
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00429')
    def test_MultiClient_Refuse_nonDefault_ExternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test proves the diagnostic session cannot be superseeded by a lower priority request. This is achieved by starting a higher priority programming session and the refusal of a lower priority default session request. As result the programming session shall still be active and the security access remains unlocked.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester1_p0 with higher priority in programming session
        While 1st tester is in external processing, start thread for 2nd tester udsTester2_p1 with lower priority as 1st tester in default session
        Check if session is pogramming and security is unlocked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x02
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x02
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_PROGRAMMING, 'sid22', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_2nd_tester_with_lower_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid19', RESPONSE_NEGATIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Programming and security is unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '02',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '02',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )
        
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00429', 'SWS_DM_00482', 'SWS_DM_00277', 'SWS_DM_00847', 'SWS_DM_00431', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified with non-default session active and locked security access.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is Default and security is locked
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x03
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x01
            f_diagSecLvlFromCallback_3 == 0xee
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_3 == 0x01
            f_SetNotifierCalled_3 == 0x01
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED, 'sid22', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_3  = '00',
                f_SetNotifierCalled_3 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_2s'
        time.sleep(2)

        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '03',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '01',
                f_diagSecLvlFromCallback_3  = 'ee',
            ), msg=test_step
        )

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_3  = '01',
                f_SetNotifierCalled_3 = '01',
            ), msg=test_step
        )
    
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00429')
    def test_MultiClient_Refuse_nonDefault_InternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that an active non-default session cannot be superseeded by the diagnostic request with same priority. Additionally security access stays unlocked.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester1_p0 with higher priority in programming session
        While 1st tester is in internal processing, start thread for 2nd tester udsTester3_p0 with same priority as 1st tester in default session
        Check if session is programming and security is unlocked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x02
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x02
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_PROGRAMMING, 'sidbe', RESPONSE_POSITIVE, result1)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_2nd_tester_with_same_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid19', RESPONSE_NEGATIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Programming and security is unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '02',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '02',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )
    
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00429', 'SWS_DM_00482', 'SWS_DM_00278', 'SWS_DM_00431')
    def test_MultiClient_Cancel_nonDefault_InternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        In this test case a lower priority request to programming session is responded with NRC 0x21 (provocated by test app) while the higher priority request to default session is accepted. Additionally security access stays locked all the time.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in programming session
        While 1st tester is in internal processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is default and security is locked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x02
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x02
            f_diagSecLvlFromCallback_3 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_PROGRAMMING, 'sidbe', RESPONSE_NEGATIVE, result1)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '02',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '02',
                f_diagSecLvlFromCallback_3  = 'ee',
            ), msg=test_step
        )
        
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00430')
    def test_MultiClient_Refuse_Default_ExternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that a second tester with same priority cannot connect to the same diagnostic session at the same time. This is verified by checking the values of respective callbacks.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester1_p0 with higher priority in default session
        While 1st tester is in external processing, start thread for 2nd tester udsTester3_p0 with same priority as 1st tester in default session
        Check if session is default

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionPolled == 0x01
            f_diagSessionFromCallback_1 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid22', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_2nd_tester_with_same_priority'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid19', RESPONSE_NEGATIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp polling the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Default'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionPolled         = '01',
                f_diagSessionFromCallback_1 = 'ee',
            ), msg=test_step
        )
        
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00430', 'SWS_DM_00482', 'SWS_DM_00277', 'SWS_DM_00431')
    def test_MultiClient_Cancel_Default_ExternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures the NRC 0x21 when the application delays the response to the lower priority request and accepts the higher priority request to default session.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in default session
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is default

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionPolled == 0x01
            f_diagSessionFromCallback_1 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid22', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp polling the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Default'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionPolled         = '01',
                f_diagSessionFromCallback_1 = 'ee',
            ), msg=test_step
        )
        
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00430')
    def test_MultiClient_Refuse_Default_InternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures a lower priority request cannot superseed an active higher priority conversation.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester1_p0 with higher priority in default session
        While 1st tester is in internal processing, start thread for 2nd tester udsTester2_p1 with lower priority as 1st tester in default session
        Check if session is Default

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionPolled == 0x01
            f_diagSessionFromCallback_1 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sidbe', RESPONSE_POSITIVE, result1)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_2nd_tester_with_lower_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid19', RESPONSE_NEGATIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp polling the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Default'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionPolled         = '01',
                f_diagSessionFromCallback_1 = 'ee',
            ), msg=test_step
        )
        
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00430', 'SWS_DM_00482', 'SWS_DM_00278', 'SWS_DM_00431')
    def test_MultiClient_Cancel_Default_InternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that an active delay of the application results in NRC 0x21 to the lower priority request and the higher priority request is accepted.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in default session
        While 1st tester is in internal processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is Default

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionPolled == 0x01
            f_diagSessionFromCallback_1 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sidbe', RESPONSE_NEGATIVE, result1)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp polling the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Default'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionPolled         = '01',
                f_diagSessionFromCallback_1 = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00380', 'SWS_DM_00381', 'SWS_DM_00382', 'SWS_DM_00383')
    def test_MultiClient_ReceiveTP_SameSA_nonDefault_SessionExist(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test sets up two connections of higher priority to default and extended session. Active session is extended and security access is unlocked. After waiting for timeout on server side (S3server) active session is default and security access is locked.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester1_p0 with higher priority in extended session
        While 1st tester is keeping extended session, start thread for same tester
        Check if session is extended and security is unlocked (1)
        After S3Timer is terminated, check if session is default and security is locked (2)

        Verification
        ~~~~~~~~~~~~

        1. Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0xee
        2. Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x03
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x01
            f_diagSecLvlFromCallback_3 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result1)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_same_tester_with_TesterPresent'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'tp', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status
        # testerPresent=True: sustain the current session for verification
        test_step = 'Wait for 1s with TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Check if session is Extended and security is unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )

        test_step = 'Wait for 6s without TP (Session Timeout)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=6, testerPresent=False), msg=test_step)

        # extended->default
        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '03',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '01',
                f_diagSecLvlFromCallback_3  = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00126')
    def test_MultiClient_ReceiveTP_OtherSA_nonDefault_SessionExist(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that an active extended session with lower priority can be superseeded by the a request of higher priority. After changing sessions back to default, the security access shall be locked.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        While 1st tester is keeping extended session, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is default and security is locked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result1)

        test_step = 'Wait for 1s with TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority_with_TesterPresent'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'tp', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status
        # testerPresent=True: sustain the current session for verification
        test_step = 'Wait for 1s with TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Check if session is extended and security is unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00126')
    def test_MultiClient_ReceiveTP_OtherSA_nonDefault_ExternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that a request for default session with higher priority is ignored without response supression when active session is extended and of lower priority.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is extended and security is unlocked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'tp', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status
        # testerPresent=True: sustain the current session for verification
        test_step = 'Wait for 1s with TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Check if session is Extended and security is unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )
        
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00277')
    def test_MultiClient_RBDIMulti_Cancel_nonDefault_ExternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that a lower priority extended session can be superseeded by a higher priority request for default session. Additionally the security access shall be locked.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is default and security is locked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x03
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x01
            f_diagSecLvlFromCallback_3 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED, 'sid22Multi', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '03',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '01',
                f_diagSecLvlFromCallback_3  = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00421')
    def test_MultiClient_PositiveResponse_with_AdditionalTester(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test enures the diagnostic session has changed to extended and SID 0x22 (RDBI) can be executed.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session and issue SID22
        Check SID22_Response (1)
        Check if session is extended

        Verification
        ~~~~~~~~~~~~

        1. Result of VRTE_ReadDataByIdentifier_ResponseCheck() returns positive response
        2. Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Diagnostic_session_non_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc2_p1, session=0x03), msg=test_step)

        expectedResponse = self.getExpectedResponse('sid22', RESPONSE_POSITIVE)

        test_step = 'SID22_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc2_p1,
                furtherDataIdentifier=0,
                expectedResponseOrNRC=expectedResponse,
                isPositiveResponse=RESPONSE_POSITIVE,
                dataIdentifier='F1 91',
                hasInteractionWithApp=0,
                f_suppressPosResp=False,
            ),
            msg=test_step
        )

        test_step = 'Check if session is Extended'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00380', 'SWS_DM_00381', 'SWS_DM_00382', 'SWS_DM_00383', 'SWS_DM_00421')
    @pytest.mark.longrunning
    def test_MultiClient_P2Timeout_with_AdditionalTester(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Ensure NRC 0x10 is sent after timeout

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Unlock security access to level 0x01
        Setup timeout for response
        Verify General Reject After Timeout

        Verification
        ~~~~~~~~~~~~

        NRC 0x10 (general reject) is received
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClientTimeout.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc2_p1, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc2_p1, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        #Timeout calculation = (maxNumberOfRequestCorrectlyReceivedResponsePending (31) * (p2StarServerMax (5.0 * 1000) - p2StarServerMaxThreshold (0.5 * 1000))) + 50 ms
        #                    = 31 * (5000 - 500) = 139500 ms
        # This timeout is added in json file which is extracted and transferred to TestApplication using SendTimeoutFromJson() function.
        test_step = 'Setup timeout for response'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClientTimeout.json")),
            msg=test_step
        )

        test_step = 'General Reject After Timeout'
        now = time.time()
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc2_p1,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='10',
                isPositiveResponse=0,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=0,
                countNRC78=True,
                minNumOfNRC78=0,
                maxNumOfNRC78=30
            ),
            msg=test_step
        )

        later = time.time()
        # the time which has already passed
        difference = int(later - now)

        if (difference < 140):
            sleepTime = 140 - difference
            test_step = "We will wait for MAX 140s to give the Test Application time for complete request"
            self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, sleepTime, testerPresent=False), msg=test_step)

    @tests('SWS_DM_00380', 'SWS_DM_00381', 'SWS_DM_00382', 'SWS_DM_00383', 'SWS_DM_00421')
    def test_MultiClient_S3Timeout_with_AdditionalTester(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Ensure session resets to default session after timeout

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in default session
        Change diagnostic session to extended
        Request (RDBI F1 93)
        Sleep for 8s, waiting for S3Timer is terminated
        Check if session is default

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x03
            f_diagSessionFromCallback_3 == 0xee
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc2_p1, session=0x01), msg=test_step)

        test_step = 'Sleep for 3s without TP (let the TestApp time to recognize the ActivityStatus)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=3, testerPresent=False), msg=test_step)

        test_step = 'Reset Activity Counter'
        self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

        test_step = 'Reset Ringbuffers'
        self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig), msg=test_step)

        test_step = 'Send DSC with NonDefaultSession (ExtendedSession)'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc2_p1, session=0x03), msg=test_step)

        test_step = 'Request (RDBI F1 93)'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc2_p1,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='>',
                isPositiveResponse=1,
                dataIdentifier='F1 93',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Wait for 6s without TP (Session Timeout)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=6, testerPresent=False), msg=test_step)

        test_step = 'Check if session is Default'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                    = self.netConfig,
                f_diagSessionFromCallback_1    = '01',
                f_diagSessionFromCallback_2    = '03',
                f_diagSessionFromCallback_3    = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00421')
    def test_MultiClient_S3KeepAlive_with_AdditionalTester(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        1. Ensure session stays non-default as long as TP messages are sent
        2. Ensure timeout for non-default session and return to default session after expiration

        Procedure
        ~~~~~~~~~

        Change diagnostic session to extended and unlock security level 0x01
        Check if session is Extended and security is unlocked
        Request (RDBI F1 93)
        Send TP message every second
        Check if session is still Extended and security is unlocked
        Wait for 3s without TP
        Check if session is Default and security is locked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x03
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x01
            f_diagSecLvlFromCallback_3 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Reset Ringbuffers'
        self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig), msg=test_step)

        test_step = 'Diagnostic session extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc2_p1, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc2_p1, secLevel=0x01, keyValue=key), msg=test_step)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Extended and security is unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )

        test_step = 'Request (RDBI F1 93)'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc2_p1,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='>',
                isPositiveResponse=1,
                dataIdentifier='F1 93',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc2_p1, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc2_p1, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc2_p1, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc2_p1, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc2_p1, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc2_p1, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Check if session is still Extended and security is unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )

        test_step = 'Wait for 6s without TP (Session Timeout)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=6, testerPresent=False), msg=test_step)

        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '03',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '01',
                f_diagSecLvlFromCallback_3  = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    def test_MultiClient_Cancel_Default_ExternalProcessing_ReadDataByIdentifier(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for ReadDataByIdentifier.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is keeped default.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in default session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is default
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionPolled = '01'
            f_diagSessionFromCallback_1 == 0xee
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid22', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid22', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp polling the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Default'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionPolled         = '01',
                f_diagSessionFromCallback_1 = 'ee',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s'
        time.sleep(2)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_RoutineControl_StartRoutine(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for StartRoutine of RoutineControl.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session is extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid31Start', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid31Start', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp polling the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Extended'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s'
        time.sleep(2)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_RoutineControl_StopRoutine(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for StopRoutine of RoutineControl.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session is extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_2 == 0x01
            f_SetNotifierCalled_2 == 0x01
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid31Stop', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_2  = '00',
                f_SetNotifierCalled_2 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid31Start', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp polling the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Extended'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_2  = '01',
                f_SetNotifierCalled_2 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_RoutineControl_RequestResult(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for RequestResult of RoutineControl.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session is Extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_2 == 0x01
            f_SetNotifierCalled_2 == 0x01
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid31RequestResult', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_2  = '00',
                f_SetNotifierCalled_2 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid31Start', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp polling the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Extended'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s'
        time.sleep(2)
        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_2  = '01',
                f_SetNotifierCalled_2 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_WriteDataByIdentifier(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for WriteDataByIdentifier.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session and security are updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session is extended and security is unlocked
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0x00
            f_diagSecLvlFromCallback_3 == 0x01
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_3 == 0x01
            f_SetNotifierCalled_3 == 0x01
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED, 'sid2e', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_3  = '00',
                f_SetNotifierCalled_3 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED, 'sid2e', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp polling the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Extended and security is Unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = '00',
                f_diagSecLvlFromCallback_3  = '01',
            ), msg=test_step
        )

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_3  = '01',
                f_SetNotifierCalled_3 = '01',
            ), msg=test_step
        )
    @pytest.mark.skip(reason="DEM and Comm Control features are disabled for WAVE3 Project since those features will be used from CUBAS.")
    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_CommunicationControl(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for CommunicationControl. (GenericService)
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session is extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid28', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid28', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp polling the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Extended'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s'
        time.sleep(2)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00614', 'SWS_DM_00615')
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_SecurityAccess_GetSeed(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for GetSeed of SecurityAccess.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        Start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session is reset to default and change to extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid27GetSeed', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid27GetSeed', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Extended'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s'
        time.sleep(2)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00614', 'SWS_DM_00615')
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_SecurityAccess_CompareKey(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for CompareKey of SecurityAccess.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        Start thread for 2nd tester udsTester1_p0 with higher priority as tester udsTester2_p1 in extended session
        Check if session is reset to default and change to extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_2 == 0x01
            f_SetNotifierCalled_2 == 0x01
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid27CompareKey', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_2  = '00',
                f_SetNotifierCalled_2 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid27CompareKey', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Extended'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s'
        time.sleep(2)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_2  = '01',
                f_SetNotifierCalled_2 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_EcuReset_Hard(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for EcuReset(Hard reset).
        1. This test ensures that a higher priority request can supersede a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        Start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session transition as (dc2)Extended -> (dc1)Default -> (dc1)Extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid11Hard', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid22', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is (dc2)Extended -> (dc1)Default -> (dc1)Extended'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s'
        time.sleep(2)

        test_step = 'Check if dc2 Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_EcuReset_KeyOffOn(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for EcuReset(KeyOffOn reset).
        1. This test ensures that a higher priority request can supersede a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        Start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session transition as (dc2)Extended -> (dc1)Default -> (dc1)Extended and security level transition as Unlocked(0x01) -> Locked(0x00) -> Unlocked(0x01)
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0x00
            f_diagSecLvlFromCallback_3 == 0x01
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_3 == 0x01
            f_SetNotifierCalled_3 == 0x01
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED, 'sid11KeyOffOn', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_3  = '00',
                f_SetNotifierCalled_3 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is (dc2)Extended -> (dc1)Default -> (dc1)Extended and security level is 0x01'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = '00',
                f_diagSecLvlFromCallback_3  = '01',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s'
        time.sleep(2)

        test_step = 'Check if dc2 Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_3  = '01',
                f_SetNotifierCalled_3 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_EcuReset_Soft(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for EcuReset(Soft reset).
        1. This test ensures that a higher priority request can supersede a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        Start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session transition as (dc2)Extended -> (dc1)Default -> (dc1)Extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid11Soft', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid22', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is (dc2)Extended -> (dc1)Default -> (dc1)Extended'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s'
        time.sleep(2)

        test_step = 'Check if dc2 Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00614', 'SWS_DM_00615')
    def test_MultiClient_Cancel_Default_ExternalProcessing_ReadByDataElement(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for ReadByDataElement.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is keeped default.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in default session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        Start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is default
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionPolled == 0x01
            f_diagSessionFromCallback_1 == 0xee
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_F1AA.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid22Element', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid22Element', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp polling the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Default'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionPolled         = '01',
                f_diagSessionFromCallback_1 = 'ee',
            ), msg=test_step
        )

        test_step = 'Wait_for_5s'
        time.sleep(5)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

class MultiClient_ResponseOnSecondDeclineRequest(MultiClient):
    def setUp(self):
        '''
        To conduct the test there is need to replace the original configuration file (aradiagd__prp_class1_SWCL_flatcfg.bin) with new one having responseOnSecondDeclineRequest value configured to FALSE as this testcase tests the behaviour of DM in case of responseOnSecondDeclineRequest set to FALSE.
        '''
        super().setUp()
        test_step = 'Copy aradiagd__prp_class1_SWCL_flatcfg.bin (ResponseOnSecondDeclineRequestFalse) to destination'
        if os.system(f"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {self.netConfig.sshPort} root@{self.netConfig.ipAddress} \"cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ResponseOnSecondDeclineRequest/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin\"") == 0:
            print('copying aradiagd__prp_class1_SWCL_flatcfg.bin (ResponseOnSecondDeclineRequestFalse) successful')
        else:
            print('copying aradiagd__prp_class1_SWCL_flatcfg.bin (ResponseOnSecondDeclineRequestFalse) Unsuccessful')

        test_step = 'Setup SoftReset Positive Response'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_SoftReset_PosResp.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = "Initiate a Soft reset to reload the new configuration with responseOnSecondDeclineRequest set to FALSE"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '03', expectedNRC='00'), msg=test_step)

        test_step = "Validate that ECU Reset request is under process. Diagnostic Session Control - default, Expect ResponsePending as request will not be accepted."
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01, f_ExpectedResponseString='7F 10 78', f_ignoreTimeout=True), msg=test_step)

        test_step = "As DM will be restarted, wait for the closing of the DoIP connection"
        self.assertTrue(self.dc.waitForClose(30), msg=test_step)
        self.assertTrue(self.dc2_p1.waitForClose(30), msg=test_step)
        self.assertTrue(self.dc3_p0.waitForClose(30), msg=test_step)

        # We need to wait for the target to reboot before rb_dm.log file can be polled. Otherwise, old file will be polled
        test_step = "Wait 10s to give the VM time for restart"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 10, testerPresent=False), msg=test_step)

        test_step = "Wait for rb-dm and test app to be ready"
        self.assertTrue(dia_startup_watcher.waitForStartupOfSwBinUnderTest(self.netConfig))

        test_step = "Reconnect the DoIP connection"
        self.assertTrue(self.dc.connect(), msg=test_step)
        self.assertTrue(self.dc2_p1.connect(), msg=test_step)
        self.assertTrue(self.dc3_p0.connect(), msg=test_step)

        test_step = "Validate if ECU Reset is successful by changing the Session"
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

    def tearDown(self):
        '''
        Restore the Original configuration aradiagd__prp_class1_SWCL_flatcfg.bin file for further tests and initiate a Reset to load the Actual Configuration.
        '''
        test_step = 'Restore aradiagd__prp_class1_SWCL_flatcfg.bin (ResponseOnSecondDeclineRequestFalse) with original Configuration'
        if os.system(f"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {self.netConfig.sshPort} root@{self.netConfig.ipAddress} \"cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin\"") == 0:
            print('Restoring Original configuration file successful')
        else:
            print('Restoring Original configuration file Unsuccessful')

        test_step = 'Setup SoftReset Positive Response'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_SoftReset_PosResp.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = "Initiate a Soft reset to reload the original configuration"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '03', expectedNRC='00'), msg=test_step)

        test_step = "Validate that ECU Reset request is under process. Diagnostic Session Control - default, Expect ResponsePending as request will not be accepted."
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01, f_ExpectedResponseString='7F 10 78', f_ignoreTimeout=True), msg=test_step)

        test_step = "As DM will be restarted, wait for the closing of the DoIP connection"
        self.assertTrue(self.dc.waitForClose(30), msg=test_step)
        self.assertTrue(self.dc2_p1.waitForClose(30), msg=test_step)
        self.assertTrue(self.dc3_p0.waitForClose(30), msg=test_step)

        # TODO: This should be replaced by waiting for the DoIP VehicleAnnouncement
        # We need to wait for the target to reboot before rb_dm.log file can be polled. Otherwise, old file will be polled
        test_step = "Wait 10s to give the VM time for restart"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 10, testerPresent=False), msg=test_step)

        test_step = "Wait for rb-dm and test app to be ready"
        self.assertTrue(dia_startup_watcher.waitForStartupOfSwBinUnderTest(self.netConfig))

        test_step = "Reconnect the DoIP connection"
        self.assertTrue(self.dc.connect(), msg=test_step)
        self.assertTrue(self.dc2_p1.connect(), msg=test_step)
        self.assertTrue(self.dc3_p0.connect(), msg=test_step)

        test_step = "Validate if ECU Reset is successful by changing the Session"
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        super().tearDown()
        
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00290')
    @pytest.mark.longrunning
    def test_MultiClient_Refuse_nonDefault_ExternalProcessing_with_responseOnSecondDeclinedRequest_FALSE(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test case for NRC 21 is not responding when the request is refused

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with higher priority in extended session
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with lower priority as 1st tester in default session
        Check if session is extended and security is unlocked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_2nd_tester_with_lower_priority'
        result2 = ['']
        th2 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid19', RESPONSE_NONE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status
        # testerPresent=True: sustain the current session for verification
        test_step = 'Wait for 1s with TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Check if session is Extended and security is unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )
        
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00290')
    @pytest.mark.longrunning
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_with_responseOnSecondDeclinedRequest_FALSE(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures NRC 21 is not responding when the request is canceled

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in programming session
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is Default and security is locked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x02
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x02
            f_diagSecLvlFromCallback_3 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_PROGRAMMING, 'sid22', RESPONSE_PENDING, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status (waiting time should be less than S3Timer(5s))
        test_step = 'Wait_for_1s'
        time.sleep(1)

        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '02',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '02',
                f_diagSecLvlFromCallback_3  = 'ee',
            ), msg=test_step
        )
        
    @pytest.mark.skip(reason="DEM features are disabled for WAVE3 Project since the DEM of Cubas will be used.")
    @tests('SWS_DM_00290')
    @pytest.mark.longrunning
    def test_MultiClient_Refuse_nonDefault_SessionExist_with_responseOnSecondDeclinedRequest_FALSE(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test case for refusing before response transmission

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with higher priority in programming session
        While 1st tester is keeping programing session, start thread for 2nd tester udsTester1_p0 with lower priority as 1st tester in default session
        Check if session is programming and security is unlocked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x02
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x02
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversation()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_PROGRAMMING, 'sid22', RESPONSE_POSITIVE, result1)

        test_step = 'Wait for 1s with TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_lower_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid19', RESPONSE_NONE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status
        # testerPresent=True: sustain the current session for verification
        test_step = 'Wait for 1s with TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Check if session is Programming and security is unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 = '02',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '02',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
