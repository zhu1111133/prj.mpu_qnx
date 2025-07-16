/************************************************************************
 * FILE         : sec_service.c
 * SW-COMPONENT : sec_service
 * DESCRIPTION  : Main Function of security service
 * AUTHOR       : hu.zhang5@cn.bosch.com
 *
 * COPYRIGHT    : (c)2025 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#include "error_info.h"
#include "sec_service.h"
#include "store_data.h"
#include "oem_sa.h"

#include <stdint.h>
#include <stdlib.h>

/**
 *  Function TA_CreateEntryPoint
 *  Description:
 *    This is the Trusted Application constructor.
 *    It is called once and only once in the life-time of the Trusted
 * Application instance. If this function fails, the instance is not created.
 */
TEE_Result TA_CreateEntryPoint(void) {
    /* Nothing to do */
    return TEE_SUCCESS;
}
/**
 *  Function TA_DestroyEntryPoint
 *  Description:
 *    This is the Trusted Application destructor.
 *    The Trusted Core Framework calls this function just before the Trusted
 * Application instance is terminated.
 */
void TA_DestroyEntryPoint(void) { /* Nothing to do */ }
/**
 *  Function TA_OpenSessionEntryPoint
 *  Description:
 *    This function is called whenever a client attempts to connect to
 *    the Trusted Application instance to open a new session. If this
 *    function returns an error, the connection is rejected and no
 *    new session is opened.
 *    In this function, the Trusted Application can attach an opaque
 *    void* context to the session. This context is recalled in all
 *    subsequent TA calls within the session
 */
TEE_Result TA_OpenSessionEntryPoint(uint32_t __unused param_types,
                                    TEE_Param __unused params[4],
                                    void __unused **session) {
    /* Nothing to do */
    return TEE_SUCCESS;
}
/**
 *  Function TA_CloseSessionEntryPoint:
 *  Description:
 *    The Framework calls the function TA_CloseSessionEntryPoint to close a
 * client session. The Trusted Application implementation is responsible for
 * freeing any resources consumed by the session being closed. Note that the
 * Trusted Application cannot refuse to close a session, but can hold the
 * closing until it returns from TA_CloseSessionEntryPoint. This is why this
 * function cannot return a return code. .
 */
void TA_CloseSessionEntryPoint(void __unused *session) { /* Nothing to do */ }
/**
 *  Function TA_InvokeCommandEntryPoint:
 *  Description:
 *    The Framework calls this function when the client invokes a command
 *    within the given session.
 */
TEE_Result TA_InvokeCommandEntryPoint(void __unused *session_context,
                                      uint32_t command_id,
                                      uint32_t __unused param_types,
                                      TEE_Param params[4]) {
    TEE_Result result = TEE_ERROR_GENERIC;
    // IMSG("TA_InvokeCommandEntryPoint()");
    // IMSG("nParamTypes[%d][%d][%d][%d]", TEE_PARAM_TYPE_GET(param_types, 0),
    //      TEE_PARAM_TYPE_GET(param_types, 1), TEE_PARAM_TYPE_GET(param_types,
    //      2), TEE_PARAM_TYPE_GET(param_types, 3));
    // IMSG("command_id[%d]", command_id);

    switch (command_id) {
    case STORE_SEC_DATA: {
        result = (TEE_Result)StoreSecData(
            &params[0].value.a, params[0].value.b, params[1].value.a,
            (uint8_t *)params[3].memref.buffer, params[3].memref.size);
        break;
    }
    case GET_SEC_DATA: {
        result = (TEE_Result)GetSecData(params[0].value.a, params[0].value.b,
                                        (uint8_t *)params[3].memref.buffer,
                                        &params[3].memref.size);
        break;
    }
    case GET_SEC_DATA_NO_LOG: {
        result = (TEE_Result)GetSecDataWithoutLog(
            params[0].value.a, params[0].value.b,
            (uint8_t *)params[3].memref.buffer, &params[3].memref.size);
        break;
    }
    case GET_PUBKEY_CHECKSUM: {
        result = (TEE_Result)GetPubkeyCheckSum(
            params[0].value.a, params[0].value.b,
            (uint8_t *)params[3].memref.buffer, &params[3].memref.size);
        break;
    }
    case GET_DATA_STATUS: {
        result = (TEE_Result)GetSecDataStatus(&params[0].value.a,
                                              params[0].value.b);
        break;
    }
    case VERIFY_VBF_SIG: {
        result = (TEE_Result)VerifyVBFSignatureByKMS(
            params[0].value.a, params[0].value.b, params[1].value.a,
            (uint8_t *)params[3].memref.buffer, params[3].memref.size);
        break;
    }
    case VERIFY_OEM_SA: {
        result = (TEE_Result)VerifyOemSAKey(
            params[0].value.a, params[0].value.b, params[1].value.a,
            (uint8_t *)params[3].memref.buffer, params[3].memref.size);
        break;
    }
    case GENERATE_RSA_SIGN_IN_TLS: {
        result = (TEE_Result)GenerateSignatureByKMS(
            params[0].value.a, params[0].value.b,
            (uint8_t *)params[3].memref.buffer, &params[3].memref.size);
        break;
    }
    case GENERATE_ECDSA_SIGN_IN_TLS: {
        result = (TEE_Result)GenerateSignatureByKMS(
            params[0].value.a, params[0].value.b,
            (uint8_t *)params[3].memref.buffer, &params[3].memref.size);
        break;
    }
    case LOAD_RSA_PRIVATEKEY_INTO_KMS: {
        result = (TEE_Result)LoadRSAPrivKeyToKMSGetKMSKeyid(&params[0].value.a,
                                                            params[0].value.b);
        break;
    }
    default: {
        IMSG("Invalid command ID [%d]", command_id);
        result = TEE_ERROR_NOT_SUPPORTED;
        break;
    }
    }
    return result;
}