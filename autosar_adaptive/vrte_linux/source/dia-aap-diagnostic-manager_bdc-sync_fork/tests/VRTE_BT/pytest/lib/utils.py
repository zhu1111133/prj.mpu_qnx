########################################################################################################################
# \file
#
# \brief  wrapper for compatibility with deprecated coded tests
#
# Please use these wrappers only for existing tests which are written in old
# style. For new tests you can use the object oriented style with usage of
# UdsIf. Also extensions and new functionality should be implemented
# only in UdsIf if possible.
#
# \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
from lib.uds_if.dia_svc_baseclass import uds_svc_base
from lib.uds_if.uds_if import UdsIf
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager


def transmitMessage(
        dc,
        f_SendString,
        f_LogString,
        f_LogEnabled=1,
        f_ExpectedResponseString='>',
        f_ecu_logical_address=None,
        f_ResponseExpected=True,
        f_suppressPosResp=False,
        f_numberOfSends=1,
        f_ignoreTimeout=False,
        countNRC78=False):
    return uds_svc_base(dc).transmitMessage(
        f_SendString,
        f_LogString,
        f_LogEnabled,
        f_ExpectedResponseString,
        f_ecu_logical_address,
        f_ResponseExpected,
        f_suppressPosResp,
        f_numberOfSends,
        f_ignoreTimeout,
        countNRC78)


def set_tracemode(dc, mode, context='', logEnabled=1, f_ExpectedResponseString='FA 01>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_BA_SetTraceContext.set_tracemode(mode, context, logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def set_tracelevel(dc, level, logEnabled=1, f_ExpectedResponseString='FA 02>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_BA_SetTraceContext.set_tracelevel(level, logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def get_tracelevel(dc, logEnabled=1, f_ExpectedResponseString='FA 05>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_BA_SetTraceContext.get_tracelevel(logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def get_threadinfo(dc, logEnabled=1, f_ExpectedResponseString='FA 04>'):
    return UdsIf(dc).SVC_BA_SetTraceContext.get_threadinfo(logEnabled, f_ExpectedResponseString)


def send_ResetPeakValues(dc, logEnabled=1, f_ExpectedResponseString='FB 05>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_BB_Utility.send_ResetPeakValues(logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def send_RequestPeakValues(dc, logEnabled=1, f_ExpectedResponseString='FB 05>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_BB_Utility(logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def send_StopTracelogger(dc, logEnabled=1, f_ExpectedResponseString='FB 07>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_BB_Utility.send_StopTracelogger(logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def VRTE_InternalService_WaitFor_X_ms_ResponseCheck(dc, f_SendString, f_ExpectedNRC='', f_IsPositiveResponse=1, f_ecu_logical_address=None, f_ResponseExpected=True) :
    return UdsIf(dc).SVC_CustomService.VRTE_CustomService_WaitFor_X_ms_ResponseCheck(f_SendString, f_ExpectedNRC, f_IsPositiveResponse, f_ecu_logical_address, f_ResponseExpected)


def send_GenerateTrace(dc, identifier, logEnabled=1, f_ExpectedResponseString='FB 0A', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_BB_Utility.send_GenerateTrace(identifier, logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def send_0x10_DiagnosticSessionControl(dc, f_Session, logEnabled=1, f_ExpectedResponseString='50>', f_ecu_logical_address=None, f_ResponseExpected=True, f_ignoreTimeout=False):
    return UdsIf(dc).SVC_10_DiagnosticSessionControl.send_0x10_DiagnosticSessionControl(f_Session, logEnabled, f_ExpectedResponseString, f_ecu_logical_address, f_ResponseExpected, f_ignoreTimeout)


def VRTE_DiagnosticSession(dc, session, f_ecu_logical_address=None, f_ResponseExpected=True, f_ExpectedResponseString='50>', f_ignoreTimeout=False):
    return UdsIf(dc).SVC_10_DiagnosticSessionControl.VRTE_DiagnosticSession(session, f_ecu_logical_address, f_ResponseExpected, f_ExpectedResponseString, f_ignoreTimeout)


def VRTE_DiagnosticSession_ResponseCheck(dc, session, expectedResponseString, f_ecu_logical_address=None, f_ResponseExpected=True, f_ignoreTimeout=False):
    return UdsIf(dc).SVC_10_DiagnosticSessionControl.VRTE_DiagnosticSession_ResponseCheck(session, expectedResponseString, f_ecu_logical_address, f_ResponseExpected, f_ignoreTimeout)


def send_0x14_ClearDiagnosticInformation(dc, f_Data, logEnabled=1, f_ExpectedResponseString='54>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_14_ClearDTC.send_0x14_ClearDiagnosticInformation(f_Data, logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def VRTE_ClearDiagnosticInformation(dc, groupOfDTC, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_14_ClearDTC.send_0x14_ClearDiagnosticInformation(groupOfDTC, f_ecu_logical_address)


def send_0x19_ReadDTCInformation(dc, f_Data, logEnabled=1, f_ExpectedResponseString='59>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_19_ReadDTC.send_0x19_ReadDTCInformation(f_Data, logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def VRTE_ReadDTCInformation_ResponseCheck(dc, reportType, parameter, expectedResponseString, f_ecu_logical_address=None, f_suppressPosResp=False, f_ResponseExpected=True, f_ignoreTimeout=False):
    return UdsIf(dc).SVC_19_ReadDTC.VRTE_ReadDTCInformation_ResponseCheck(reportType, parameter, expectedResponseString, f_ecu_logical_address, f_suppressPosResp, f_ResponseExpected, f_ignoreTimeout)


def send_0x22_ReadDataByIdentifier(dc, f_Data, logEnabled=1, f_ExpectedResponseString='62>', f_ecu_logical_address=None, f_ResponseExpected=True, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0):
    return UdsIf(dc).SVC_22_ReadDataByIdentifier.send_0x22_ReadDataByIdentifier(f_Data, logEnabled, f_ExpectedResponseString, f_ecu_logical_address, f_ResponseExpected, countNRC78, minNumOfNRC78, maxNumOfNRC78)


def send_0x28_CommunicationControl(dc, f_Data, logEnabled=1, f_ExpectedResponseString='68>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_28_CommunicationControl.send_0x28_CommunicationControl(f_Data, logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def VRTE_CommunicationControl_ResponseCheck(dc, controlType, communicationType, nodeIdentificationNumber, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_28_CommunicationControl.VRTE_CommunicationControl_ResponseCheck(controlType, communicationType, nodeIdentificationNumber, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address)


def VRTE_Authentication_Configuration(dc, authSubFunction, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_29_Authentication.VRTE_Authentication_Configuration(authSubFunction, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address)


def VRTE_Authentication_deAuthenticate(dc, authSubFunction, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_29_Authentication.VRTE_Authentication_deAuthenticate(authSubFunction, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address)


def VRTE_Authentication_verifyCertificate(dc, authSubFunction, commConfig, clientCertLength, certClient, clientChallengeLength, challengeClient, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_29_Authentication.VRTE_Authentication_verifyCertificate(authSubFunction, commConfig, clientCertLength, certClient, clientChallengeLength, challengeClient, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address)


def VRTE_Authentication_proofOfOwnership(dc, authSubFunction, pownClientLength, pownClient, ephemeralPublicKeyClientLength, ephemeralPublicKeyClient, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_29_Authentication.VRTE_Authentication_proofOfOwnership(authSubFunction, pownClientLength, pownClient, ephemeralPublicKeyClientLength, ephemeralPublicKeyClient, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address)


def VRTE_Authentication_transmitCertificate(dc, authSubFunction, certificateEvaluationId, lengthOfCertificateData, certificateData, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_29_Authentication.VRTE_Authentication_transmitCertificate(authSubFunction, certificateEvaluationId, lengthOfCertificateData, certificateData, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address)


def send_0x34_RequestDownload(dc, f_Data, logEnabled=1, f_ExpectedResponseString='74>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_34_RequestDownload.send_0x34_RequestDownload(f_Data, logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def send_0x37_TransferExit(dc, transferRequestParameterRecord, f_ExpectedResponseString='77>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_37_TransferExit(transferRequestParameterRecord, f_ExpectedResponseString, f_ecu_logical_address)


def send_0x36_TransferData(dc, data, logEnabled=1, f_ExpectedResponseString='76>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_36_TransferData.send_0x36_TransferData(data, logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def VRTE_TransferExit_ResponseCheck(dc, transferRequestParameterRecord, expectedResponseOrNRC,  isPositiveResponse=1, hasInteractionWithApp=0, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_37_TransferExit.VRTE_TransferExit_ResponseCheck(transferRequestParameterRecord, expectedResponseOrNRC, isPositiveResponse, hasInteractionWithApp, f_ecu_logical_address)


def VRTE_TransferData_ResponseCheck(dc, blockSequenceCounter, transferRequestParameterRecord, expectedResponseOrNRC,  isPositiveResponse=1, hasInteractionWithApp=0, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_36_TransferData.VRTE_TransferData_ResponseCheck(blockSequenceCounter, transferRequestParameterRecord, expectedResponseOrNRC, isPositiveResponse, hasInteractionWithApp, f_ecu_logical_address)


def VRTE_RequestFileTransfer_ResponseCheck(dc, modeOfOperation, filePathAndNameLength, filePathAndName, dataFormatIdentifier, fileSizeParameterLength, fileSizeUnCompressed, fileSizeCompressed, expectedResponseOrNRC, isPositiveResponse=1, hasInteractionWithApp=0, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_38_RequestFileTransfer.VRTE_RequestFileTransfer_ResponseCheck(modeOfOperation, filePathAndNameLength, filePathAndName, dataFormatIdentifier, fileSizeParameterLength, fileSizeUnCompressed, fileSizeCompressed, expectedResponseOrNRC, isPositiveResponse, hasInteractionWithApp, f_ecu_logical_address)


def VRTE_RequestDownload_ResponseCheck(dc, dataFormatIdentifier, addressAndLengthFormatIdentifier, memorySpecification, expectedResponseOrNRC, isPositiveResponse, hasInteractionWithApp):
    return UdsIf(dc).SVC_34_RequestDownload.VRTE_RequestDownload_ResponseCheck(dataFormatIdentifier, addressAndLengthFormatIdentifier, memorySpecification, expectedResponseOrNRC, isPositiveResponse, hasInteractionWithApp)


def VRTE_ReadDataByIdentifier_ResponseCheck(dc, dataIdentifier, expectedResponseOrNRC, isPositiveResponse=1, hasInteractionWithApp=0, furtherDataIdentifier=0, f_ecu_logical_address=None, f_ResponseExpected=True, f_suppressPosResp=False, f_ignoreTimeout=False, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0):
    return UdsIf(dc).SVC_22_ReadDataByIdentifier.VRTE_ReadDataByIdentifier_ResponseCheck(dataIdentifier, expectedResponseOrNRC, isPositiveResponse, hasInteractionWithApp, furtherDataIdentifier, f_ecu_logical_address, f_ResponseExpected, f_suppressPosResp, f_ignoreTimeout, countNRC78, minNumOfNRC78, maxNumOfNRC78)

def VRTE_CustomService_ResponseCheck(dc, serviceIdentifier, dataRecord, expectedResponseOrNRC, isPositiveResponse=1, hasInteractionWithApp=0, f_ecu_logical_address=None,  f_ResponseExpected=True, f_suppressPosResp=False, f_ignoreTimeout=False, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0  ):
   return UdsIf(dc).SVC_CustomService.VRTE_CustomService_ResponseCheck(serviceIdentifier, dataRecord, expectedResponseOrNRC, isPositiveResponse, hasInteractionWithApp, f_ecu_logical_address,  f_ResponseExpected, f_suppressPosResp, f_ignoreTimeout, countNRC78, minNumOfNRC78, maxNumOfNRC78)


def VRTE_ResetActivityCounter(f_netConfig):
    return DiaTestAppManager(f_netConfig).VRTE_ResetActivityCounter()


def VRTE_ResetRingbuffers(f_netConfig):
    return DiaTestAppManager(f_netConfig).VRTE_ResetRingbuffers()


def VRTE_CheckConversationStatus(
    f_netConfig,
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
    return DiaTestAppManager(f_netConfig).VRTE_CheckConversationStatus(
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
    )


def VRTE_GetDiagnosticSessionShortName(f_netConfig, f_expectedName):
    return DiaTestAppManager(f_netConfig).VRTE_GetDiagnosticSessionShortName(f_expectedName)


def VRTE_ResetCancellationStatus(f_netConfig):
    return DiaTestAppManager(f_netConfig).VRTE_ResetCancellationStatus()


def VRTE_CheckCancellationStatus(
    f_netConfig,
    f_IsCanceledStatus_1='..',
    f_SetNotifierCalled_1='..',
    f_IsCanceledStatus_2='..',
    f_SetNotifierCalled_2='..',
    f_IsCanceledStatus_3='..',
    f_SetNotifierCalled_3='..',
    f_IsCanceledStatus_4='..',
    f_SetNotifierCalled_4='..',
    f_IsCanceledStatus_5='..',
    f_SetNotifierCalled_5='..',
):
    return DiaTestAppManager(f_netConfig).VRTE_CheckCancellationStatus(
        f_IsCanceledStatus_1,
        f_SetNotifierCalled_1,
        f_IsCanceledStatus_2,
        f_SetNotifierCalled_2,
        f_IsCanceledStatus_3,
        f_SetNotifierCalled_3,
        f_IsCanceledStatus_4,
        f_SetNotifierCalled_4,
        f_IsCanceledStatus_5,
        f_SetNotifierCalled_5
    )


def extract_RoutineType_and_suppressPosRespBit(routineControlType):
    extract_rtype = bin(int(routineControlType, 16) & 0x7F)
    extract_suppressPosRespBit = bin(int(routineControlType, 16) & 0x80)
    rtype_bin = int(extract_rtype, 2)
    suppressPosRespBit = int(extract_suppressPosRespBit, 2)
    if (suppressPosRespBit == 0x80):
        suppressPosRespBit_bin = True
    else:
        suppressPosRespBit_bin = False
    rtype_str = hex(rtype_bin)[2:]
    rtype_str_filled = rtype_str.zfill(2)
    return rtype_str_filled, suppressPosRespBit_bin


def VRTE_RoutineControl_ResponseCheck(dc, routineControlType, Routine_Identifier, routineControlOptionRecord, expectedResponseOrNRC, isPositiveResponse, hasInteractionWithApp, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0):
    return UdsIf(dc).SVC_31_RoutineControl.VRTE_RoutineControl_ResponseCheck(routineControlType, Routine_Identifier, routineControlOptionRecord, expectedResponseOrNRC, isPositiveResponse, hasInteractionWithApp, countNRC78, minNumOfNRC78, maxNumOfNRC78)


def send_0x27_SecurityAccess(dc, f_SecurityAccessType, logEnabled=1, f_ExpectedResponseString='67>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_27_SecurityAccess.send_0x27_SecurityAccess(f_SecurityAccessType, logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def securityAccess_GetSeed(dc, secLevel, expectedNRC, seedData=None, zeroSeed=False, f_ecu_logical_address=None, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0):
    return UdsIf(dc).SVC_27_SecurityAccess.securityAccess_GetSeed(secLevel, expectedNRC, seedData, zeroSeed, f_ecu_logical_address, countNRC78, minNumOfNRC78, maxNumOfNRC78)


def securityAccess_SendKey(dc, secLevel, keyValue, expectedNRC, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_27_SecurityAccess.securityAccess_SendKey(secLevel, keyValue, expectedNRC, f_ecu_logical_address)


def VRTE_UnlockSecurityLevel(dc, secLevel, keyValue, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_27_SecurityAccess.VRTE_UnlockSecurityLevel(secLevel, keyValue, f_ecu_logical_address)


def securityAccess_SendKeyWithInvalidKeyAndExceededNumberOfAttempts(dc, secLevel, keyValueInvalid, numFailedSecurityAccess, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_27_SecurityAccess.securityAccess_SendKeyWithInvalidKeyAndExceededNumberOfAttempts(secLevel, keyValueInvalid, numFailedSecurityAccess, f_ecu_logical_address)


def send_0x2E_WriteDataByIdentifier(dc, f_Data, logEnabled=1, f_ExpectedResponseString='6E>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_2E_WriteDataByIdentifier.send_0x2E_WriteDataByIdentifier(f_Data, logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def VRTE_WriteDataByIdentifier_ResponseCheck(dc, dataIdentifier, dataRecord, expectedResponseOrNRC, isPositiveResponse=1, hasInteractionWithApp=0, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_2E_WriteDataByIdentifier.VRTE_WriteDataByIdentifier_ResponseCheck(dataIdentifier, dataRecord, expectedResponseOrNRC, isPositiveResponse, hasInteractionWithApp, f_ecu_logical_address)


def send_0x31_RoutineControl(dc, f_Data, logEnabled=1, f_ExpectedResponseString='71>', f_ecu_logical_address=None, f_suppressPosResp=False):
    return UdsIf(dc).SVC_31_RoutineControl.send_0x31_RoutineControl(f_Data, logEnabled, f_ExpectedResponseString, f_ecu_logical_address, f_suppressPosResp)


def send_0x85_ControlDTCSetting(dc, f_Data, logEnabled=1, f_ExpectedResponseString='C5>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_85_ControlDTCSetting.send_0x85_ControlDTCSetting(f_Data, logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def VRTE_ControlDTCSetting(dc, f_SubFunction='01', f_DTC='', f_ExpectedResponseString='C5>', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_85_ControlDTCSetting.VRTE_ControlDTCSetting(f_SubFunction, f_DTC, f_ExpectedResponseString, f_ecu_logical_address)


def VRTE_CheckControlDTCSetting(f_netConfig, dc, f_DTC='FF FF FF', f_ControlDTCSettingOn=True, f_ExpectErrorMemoryEntry=True, f_ExpectControlDTCSettingSuccess=True, f_Session=0x03, f_EnableSecurityAccess=False):
    return UdsIf(dc).SVC_85_ControlDTCSetting.VRTE_CheckControlDTCSetting(f_netConfig, f_DTC, f_ControlDTCSettingOn, f_ExpectErrorMemoryEntry, f_ExpectControlDTCSettingSuccess, f_Session, f_EnableSecurityAccess)


def send_0xBB_GenerateFakeErrorEntry_FAILED(dc, f_Data, logEnabled=1, f_ExpectedResponseString='FB 08', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_BB_Utility.send_0xBB_GenerateFakeErrorEntry_FAILED(f_Data, logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def send_0xBB_GenerateFakeErrorEntry_PASSED(dc, f_Data, logEnabled=1, f_ExpectedResponseString='FB 09', f_ecu_logical_address=None):
    return UdsIf(dc).SVC_BB_Utility.send_0xBB_GenerateFakeErrorEntry_PASSED(f_Data, logEnabled, f_ExpectedResponseString, f_ecu_logical_address)


def send_0x3E_TesterPresent(dc, f_ecu_logical_address=None, f_SuppressResponse=False):
    return UdsIf(dc).SVC_3E_TesterPresent.send_0x3E_TesterPresent(f_ecu_logical_address, f_SuppressResponse)


def VRTE_SleepFor(dc, seconds, testerPresent=True, f_ecu_logical_address=None):
    return UdsIf(dc).SVC_3E_TesterPresent.VRTE_SleepFor(seconds, testerPresent, f_ecu_logical_address)


def VRTE_TesterPresent(dc, f_SendString, f_ExpectedNRC='', f_IsPositiveResponse=1, f_ecu_logical_address=None, f_ResponseExpected=True):
    return UdsIf(dc).SVC_3E_TesterPresent.VRTE_TesterPresent(f_SendString, f_ExpectedNRC, f_IsPositiveResponse, f_ecu_logical_address, f_ResponseExpected)


def testEcuReset(dc, in_reset_type, expectedNRC, countNRC78=False, minNumOfNRC78=0, maxNumOfNRC78=0):
    return UdsIf(dc).SVC_11_EcuReset.testEcuReset(in_reset_type, expectedNRC, countNRC78, minNumOfNRC78, maxNumOfNRC78)


def send_0x11_EcuReset(dc, f_Data, expectedResponseString):
    return UdsIf(dc).SVC_11_EcuReset.send_0x11_EcuReset(f_Data, expectedResponseString)


def send_0xBD_ContextUpdateTrigger(dc):
    return UdsIf(dc).SVC_BD_Utility.send_0xBD_ContextUpdateTrigger()
