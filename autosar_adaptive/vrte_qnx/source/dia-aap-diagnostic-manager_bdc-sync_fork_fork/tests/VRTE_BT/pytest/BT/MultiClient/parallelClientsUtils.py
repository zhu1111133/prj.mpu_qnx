# @copyright 2023-2024 ETAS GmbH. All rights reserved.

import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
import threading
import time
from lib.udstest import UdsTestCase, TEST_RESULT_PATH, _initial_file_time_stamp
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater


SESSION_DEFAULT = 0x01
SESSION_PROGRAMMING = 0x02
SESSION_EXTENDED = 0x03
SESSION_EXTENDED_NO_SECURITY_UNLOCK = 0x04
SESSION_PROGRAMMING_NO_SECURITY_UNLOCK = 0x05
RESPONSE_NEGATIVE = 0
RESPONSE_POSITIVE = 1
RESPONSE_NONE = 2
RESPONSE_PENDING = 3
DELAY_RESPONSE = True

class ParallelClients_Utils(UdsTestCase):
    '''
    This test uses below 3 UdsTestCase.
        self.dc     :   TesterSA is 0x767 and priority is 0 (high)
        self.dc2_p1 :   TesterSA is 0x787 and priority is 1 (low)
        self.dc3_p0 :   TesterSA is 0x7A7 and priority is 0 (high)
    '''
    def setUp(self):
        '''
        Initialize and prepare tester instances
        '''
        super().setUp()
        dc2_log = TEST_RESULT_PATH/_initial_file_time_stamp/f'{self.id()}_0x0787.html'
        self.dc2_p1 = utils.createDoipClient(self.netConfig.ipAddress, self.netConfig.doipPort, 0x0787, dc2_log, port_tls=self.netConfig.doip_port_tls)
        self.dc2_p1.connect()
        dc3_log = TEST_RESULT_PATH/_initial_file_time_stamp/f'{self.id()}_0x07A7.html'
        self.dc3_p0 = utils.createDoipClient(self.netConfig.ipAddress, self.netConfig.doipPort, 0x07A7, dc3_log, port_tls=self.netConfig.doip_port_tls)
        self.dc3_p0.connect()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClient.json")), msg=test_step)

    def tearDown(self):
        '''
        Stop and shutdown tester instances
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
             sid22                  : Service 0x22
             sid22_F190             : Service 0x22 F190
             sid22Multi             : Service 0x22(MultipleDid)
             sid22Element           : Service 0x22(ReadByDataElement)
             sid19                  : Service 0x19
             sid19_01_08            : Service 0x19_01_08
             sidbb                  : Service 0xBB 06 (Wait for 2 seconds)
             sidbe                  : Service 0xBE 06 (Wait for 2 seconds)
             sid28                  : Service 0x28
             sid29_deauthenticate   : Service 0x29 SF 0x00
             sid29_verifyCertUni    : Service 0x29 SF 0x01
             sid29_verifyCertBi     : Service 0x29 SF 0x02
             sid29_proofOfOwnership : Service 0x29 SF 0x03
             sid29_transmitCert     : Service 0x29 SF 0x04
             sid29_authConf         : Service 0x29 SF 0x08
             sid2E                  : Service 0x2E
             sid31Start             : Service 0x31 SF 01
             sid31Start_F002        : Service 0x31 SF 01 F0 02
             sid31Stop              : Service 0x31 SF 02
             sid31RequestResult     : Service 0x31 SF 03
             sid27GetSeed           : Service 0x27 SF 01
             sid27CompareKey        : Service 0x27 SF 02
             sid11Hard              : Service 0x11
             sid11KeyOffOn          : Service 0x11
             sid11Soft              : Service 0x11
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
            elif cmdType == 'sid22_F190':
                expectedResponse = '00 02 01 00 03 06 06 00 02 01 00 03 06 06 01 02 03'
            elif cmdType == 'sid22Multi':
                expectedResponse = 'F1 91 00 02 01 00 03 06 06 00 02 01 00 03 06 06 F1 8C 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02'
            elif cmdType == 'sid22Element':
                expectedResponse = '11 22 22 00 00 00 33 33 33 33 44 00'
            elif cmdType == 'sid19':
                expectedResponse = '59 03>'
            elif cmdType == 'sid19_01_08':
                expectedResponse = '59 >'
            elif cmdType == 'sidbb':
                expectedResponse = 'FB 06>'
            elif cmdType == 'sidbe':
                expectedResponse = 'FE 06>'
            elif cmdType == 'sid31Start':
                expectedResponse = ''
            elif cmdType == 'sid31Stop':
                expectedResponse = ''
            elif cmdType == 'sid31StopNotStarted':
                expectedResponse = '24'
            elif cmdType == 'sid31RequestResult':
                expectedResponse = ''
            elif cmdType == 'sid31Start_F002':
                expectedResponse = '33 01'
            elif cmdType == 'sid2e':
                expectedResponse = ''
            elif cmdType == 'sid28':
                expectedResponse = '00'
            elif cmdType == 'sid29_deauthenticate':
                expectedResponse = '10'
            elif cmdType == 'sid29_verifyCertUni':
                expectedResponse = '11 00 05 01 02 03 04 05 00 04 05 02 02 03'
            elif cmdType == 'sid29_verifyCertBi':
                expectedResponse = '11 00 05 01 02 03 04 05 00 04 AA BB CC DD 00 02 AB CD 00 04 05 02 02 03'
            elif cmdType == 'sid29_proofOfOwnership':
                expectedResponse = '12 00 05 01 02 03 04 05'
            elif cmdType == 'sid29_transmitCert':
                expectedResponse = '13'
            elif cmdType == 'sid29_authConf':
                expectedResponse = '02'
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
            elif cmdType == 'sid22_F190':
                expectedResponse = '21'
            elif cmdType == 'sid22Multi':
                expectedResponse = '21'
            elif cmdType == 'sid22Element':
                expectedResponse = '21'
            elif cmdType == 'sid19':
                expectedResponse = '7F 19 21'
            elif cmdType == 'sid19_01_08':
                expectedResponse = '7F 19 21'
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
            elif cmdType == 'sid31Start_F002':
                expectedResponse = '21'
            elif cmdType == 'sid2e':
                expectedResponse = '21'
            elif cmdType == 'sid28':
                expectedResponse = '21'
            elif cmdType == 'sid29_deauthenticate':
                expectedResponse = '>'
            elif cmdType == 'sid29_verifyCertUni':
                expectedResponse = '>'
            elif cmdType == 'sid29_verifyCertBi':
                expectedResponse = '>'
            elif cmdType == 'sid29_proofOfOwnership':
                expectedResponse = '>'
            elif cmdType == 'sid29_transmitCert':
                expectedResponse = '>'
            elif cmdType == 'sid29_authConf':
                expectedResponse =   '>'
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

    def udsProcedureThread(self, dc, sessionType, cmdType, responseType, result, delay, securityUnlock):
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
             SESSION_DEFAULT                        : default
             SESSION_PROGRAMMING                    : programming
             SESSION_EXTENDED                       : extended and security unlock
             SESSION_EXTENDED_NO_SECURITY_UNLOCK    : extended and no security unlock
             SESSION_PROGRAMMING_NO_SECURITY_UNLOCK : programming and no security unlock
          cmdType       : command kind
             sid22                  : Service 0x22
             sid22_F190             : Service 0x22 F190
             sid22Multi             : Service 0x22(MultipleDid)
             sid22Element           : Service 0x22(ReadByDataElement)
             sid19                  : Service 0x19
             sid19_01_08            : Service 0x19_01_08
             tp                     : TesterPresent(3E 80)
             sidbb                  : Service 0xBB 06 (Wait for 2 seconds)
             sidbe                  : Service 0xBE 06 (Wait for 2 seconds)
             sid31Start             : Service 0x31(StartRoutine)
             sid31Start_F002        : Service 0x31(StartRoutine) F0 02
             sid31Stop              : Service 0x31(StopRoutine)
             sid31RequestResult     : Service 0x31(RequestResult)
             sid2e                  : Service 0x2E
             sid28                  : Service 0x28
             sid29_deauthenticate   : Service 0x29 SF 0x00
             sid29_verifyCertUni    : Service 0x29 SF 0x01
             sid29_verifyCertBi     : Service 0x29 SF 0x02
             sid29_proofOfOwnership : Service 0x29 SF 0x03
             sid29_transmitCert     : Service 0x29 SF 0x04
             sid29_authConf         : Service 0x29 SF 0x08
             sid27GetSeed           : Service 0x27(GetSeed)
             sid27CompareKey        : Service 0x27(CompareKey)
             sid11Hard              : Service 0x11
             sid11KeyOffOn          : Service 0x11
             sid11Soft              : Service 0x11
         responseType : value for isPositiveResponse
             RESPONSE_POSITIVE : case response is POSITIVE
             RESPONSE_NEGATIVE : case response is NEGATIVE
             RESPONSE_NONE     : case no response
             RESPONSE_PENDING  : case response is PENDING (NRC78)
         delay  : flag to delay the response of the preceding command
             True  : delay
             False : no delay
         securityUnlock : flag to process the security unlock
             True  : unlock the security level
             False : no unlock
        [IN/OUT]
          result : string of the test_case when error occurred
                   or empty when the function succeeded
        [RETURN]
          none
        '''
        print("=== udsProcedureThread " + str(hex(dc.get_tester_logical_address())) + ": start")

        if securityUnlock:
            self.unlockSecurityLevel(dc, sessionType, result)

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
        elif cmdType == 'sid22_F190':
            test_step = 'SID22_F190_Response'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                    dc,
                    furtherDataIdentifier=0,
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                    dataIdentifier='F1 90',
                    hasInteractionWithApp=0,
                    f_suppressPosResp=suppressPosResp,
                    f_ignoreTimeout=ignoreTimeout,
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
        elif cmdType == 'sid19_01_08':
            test_step = 'SID19_01_08_Response'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_ReadDTCInformation_ResponseCheck(
                    dc,
                    reportType='01',
                    parameter='08',
                    expectedResponseString=expectedResponse,
                    f_suppressPosResp=suppressPosResp,
                    f_ignoreTimeout=True,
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
        elif cmdType == 'sid31Start_F002':
            test_step = 'StartRoutine_uint8_t'
            result[0] = test_step
            self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                    dc,
                    routineControlType='01',
                    Routine_Identifier='F0 02',
                    routineControlOptionRecord='01',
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

        elif cmdType == 'sid29_deauthenticate':
            test_step = 'SID29_DA_Response'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_Authentication_deAuthenticate(
                    self.dc,
                    authSubFunction='00',
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                ),  # Positive response expected
                msg=test_step
            )

        elif cmdType == 'sid29_verifyCertUni':
            test_step = 'SID29_VCU_Response'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_Authentication_verifyCertificate(
                    dc,
                    authSubFunction='01',
                    commConfig='01',
                    clientCertLength='00 04',
                    certClient='11 22 33 44',
                    clientChallengeLength='00 04',
                    challengeClient='55 44 33 22',
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                ),  # Positive response expected
                msg=test_step
            )

        elif cmdType == 'sid29_verifyCertBi':
            test_step = 'SID29_VCB_Response'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_Authentication_verifyCertificate(
                    self.dc,
                    authSubFunction='02',
                    commConfig='01',
                    clientCertLength='00 04',
                    certClient='11 22 33 44',
                    clientChallengeLength='00 04',
                    challengeClient='55 44 33 22',
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                ),# Positive response expected
                msg=test_step
            )

        elif cmdType == 'sid29_proofOfOwnership':
            test_step = 'SID29_POO_Response'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_Authentication_proofOfOwnership(
                    self.dc,
                    authSubFunction='03',
                    pownClientLength='00 04',
                    pownClient='44 33 22 11',
                    ephemeralPublicKeyClientLength='00 04',
                    ephemeralPublicKeyClient='55 44 22 11',
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                    ),  # Positive response expected
                msg=test_step
            )

        elif cmdType == 'sid29_transmitCert':
            test_step = 'SID29_TC_Response'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_Authentication_transmitCertificate(
                    self.dc,
                    authSubFunction='04',
                    certificateEvaluationId='00 0A',
                    lengthOfCertificateData='00 05',
                    certificateData='01 02 03 04 05',
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                ), # Positive response expected
                msg=test_step
            )

        elif cmdType == 'sid29_authConf':
            test_step = 'SID29_AC_Response'
            result[0] = test_step
            self.assertTrue(
                utils.VRTE_Authentication_Configuration(
                    self.dc,
                    authSubFunction='08',
                    expectedResponseOrNRC=expectedResponse,
                    isPositiveResponse=responseType,
                ),  # Positive response expected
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

        else:
            result[0] = 'cmdNotSupported'
            print("=== udsProcedureThread cmdType not supported: " + cmdType)

        result[0] = ''
        print("=== udsProcedureThread " + str(hex(dc.get_tester_logical_address())) + ": end")

    def unlockSecurityLevel(self, dc, sessionType, result):
        '''
        Function to UnlockSecurityLevel
        [IN]
          self          : object of this class
          dc            : instance of DoipClient
          sessionType   : session kind
        [IN/OUT]
          result : string of the test_step when error occurred
                   or empty when the function succeeded
        [RETURN]
          none
        '''
        if not sessionType == SESSION_DEFAULT:
            if sessionType == SESSION_EXTENDED or sessionType == SESSION_EXTENDED_NO_SECURITY_UNLOCK:
                securityLevel = 0x01
                sessionTypeRaw = 0x03
            else:
                securityLevel = 0x02
                sessionTypeRaw = 0x02

            test_step = 'Diagnostic_session_non_default'
            result[0] = test_step
            self.assertTrue(utils.VRTE_DiagnosticSession(dc, session=sessionTypeRaw), msg=test_step)

            if sessionType != SESSION_EXTENDED_NO_SECURITY_UNLOCK and sessionType != SESSION_PROGRAMMING_NO_SECURITY_UNLOCK:
                test_step = 'UnlockSecurityLevel'
                result[0] = test_step
                key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
                self.assertTrue(
                    utils.VRTE_UnlockSecurityLevel(dc, secLevel=securityLevel, keyValue=key),
                    msg=test_step
                )

    def startThread(self, dc, sessionType, cmdType, responseType, result, delay=False, securityUnlock=True):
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
            sid22                   : Service 0x22
            sid22_F190              : Service 0x22 F190
            sid22Multi              : Service 0x22(MultipleDid)
            sid22Element            : Service 0x22(ReadByDataElement)
            sid19                   : Service 0x19
            sid19_01_08             : Service 0x19_01_08
            tp                      : TesterPresent(3E 80)
            sidbb                   : Service 0xBB 06 (Wait for 2 seconds)
            sidbe                   : Service 0xBE 06 (Wait for 2 seconds)
            sid31Start              : Service 0x31(StartRoutine)
            sid31Start_F002         : Service 0x31(StartRoutine) F0 02
            sid31Stop               : Service 0x31(StopRoutine)
            sid31RequestResult      : Service 0x31(RequestResult)
            sid2e                   : Service 0x2E
            sid28                   : Service 0x28
            sid29_deauthenticate    : Service 0x29 SF 0x00
            sid29_verifyCertUni     : Service 0x29 SF 0x01
            sid29_verifyCertBi      : Service 0x29 SF 0x02
            sid29_proofOfOwnership  : Service 0x29 SF 0x03
            sid29_transmitCert      : Service 0x29 SF 0x04
            sid29_authConf          : Service 0x29 SF 0x08
            sid27GetSeed            : Service 0x27(GetSeed)
            sid27CompareKey         : Service 0x27(CompareKey)
            sid11Hard               : Service 0x11 SubFunction 0x01
            sid11KeyOffOn           : Service 0x11 SubFunction 0x02
            sid11Soft               : Service 0x11 SubFunction 0x03
          responseType : value for isPositiveResponse
            RESPONSE_POSITIVE : case response is POSITIVE
            RESPONSE_NEGATIVE : case response is NEGATIVE
            RESPONSE_NONE     : case no response
            RESPONSE_PENDING  : case response is PENDING (NRC78)
          result : string udsProcedureThread() uses to set the result
          delay  : flag to delay the response of the preceding command
            True  : delay
            False : no delay
          securityUnlock : flag to choose where to process the security unlock
            True  : execution happens while thread is running
            False : execution happens before starting the thread
        [RETURN]
          identifier of the started thread
        '''
        if not securityUnlock:
            self.unlockSecurityLevel(dc, sessionType, result)

        th = threading.Thread(target=self.udsProcedureThread, args=([
                dc,
                sessionType,
                cmdType,
                responseType,
                result,
                delay,
                securityUnlock]) )
        th.start()
        return th

    def checkThreadResult(self, firstResult, secondResult = [''], thirdResult = ['']):
        '''
        Function to check the result of three threads.
          If firstResult or secondResult or thirdResult is not empty, call assertTrue() to show the FAILED result of this test.
        [IN]
          self         : object of this class
          firstResult  : The result of the first called thread.
                         If the first thread ends with success, firstResult is empty,
                         otherwise this has a string of the test_step when the error occurred.
          secondResult : The result of the second called thread
                         If the second thread ends with success, secondResult is empty,
                         otherwise this has a string of the test_step when the error occurred.
          thirdResult : The result of the third called thread
                         If the third thread ends with success, thirdResult is empty,
                         otherwise this has a string of the test_step when the error occurred.
        [RETURN]
          none
        '''
        print("First = ", firstResult[0], "Second = ", secondResult[0], "Third = ", thirdResult[0])
        if firstResult[0]:
            self.assertTrue(False, firstResult[0])
        elif secondResult[0]:
            self.assertTrue(False, secondResult[0])
        elif thirdResult[0]:
            self.assertTrue(False, thirdResult[0])

    def initConversations(self, f_noOfConversations = 1):
        '''
        Function to initialize the session and conversation
        [IN]
          self                : object of this class
          f_noOfConversations : number of conversations to be initialized
        [RETURN]
          none
        '''

        # Cleanup all activity counters before triggering the DefaultSession change
        for convIdx in range(f_noOfConversations):
            test_step = 'Reset_Activity_Counter'
            self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig, f_conversationId=str(convIdx+1)), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        # Wait for TestApp done recording of session transition(to default) notification before reset ActivityCounter and RingBuffers.
        test_step = 'Check if session is Default'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionPolled         = '01',
                f_activityCounter           = '01',
                f_inactivityCounter         = '01',
            ), msg=test_step
        )

        # Perform a second cleanup of all activity counters so the upcoming tests are not impacted by the session change
        # No requests are active at this point so the TestApp values can be safely reset
        for convIdx in range(f_noOfConversations):
            test_step = 'Reset_Activity_Counter'
            self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig, f_conversationId=str(convIdx+1)), msg=test_step)

            test_step = 'Reset_Ringbuffers'
            self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig, f_conversationId=str(convIdx+1)), msg=test_step)

        test_step = 'Reset_CancellationStatus'
        self.assertTrue(utils.VRTE_ResetCancellationStatus(self.netConfig), msg=test_step)

    def checkConversationStatusWithRetry(
            self,
            f_conversationId='1',
            f_maxNumberOfRetrials='03',
            f_activityStatusPolled='..',
            f_diagSessionPolled='..',
            f_diagSecLvlPolled='..',
            f_activityCounter='..',
            f_inactivityCounter='..',
            f_activityStatusFromCallback_1='..',
            f_activityStatusFromCallback_2='..',
            f_activityStatusFromCallback_3='..',
            f_diagSessionFromCallback_1='..',
            f_diagSessionFromCallback_2='..',
            f_diagSessionFromCallback_3='..',
            f_diagSecLvlFromCallback_1='..',
            f_diagSecLvlFromCallback_2='..',
            f_diagSecLvlFromCallback_3='..',
            ):
        '''
        Function to check the status of a conversation with retrials at 1 second intervals
        '''
        for i in range(int(f_maxNumberOfRetrials)):
            if utils.VRTE_CheckConversationStatus(
                    self.netConfig,
                    f_conversationId,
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
                    f_diagSecLvlFromCallback_3
                    ):
                return True

            if i < ( int(f_maxNumberOfRetrials) - 1 ):
                if not utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False):
                    return False

        return False
