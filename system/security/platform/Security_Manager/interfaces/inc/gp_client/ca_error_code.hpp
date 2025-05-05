/************************************************************************
 * FILE         : ca_error_code.h
 * SW-COMPONENT : Error Code
 * DESCRIPTION  : Error Code
 * AUTHOR       : hu.zhang5@cn.bosch.com
 *
 * COPYRIGHT    : (c)2024 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#pragma once

#include <tee_client_api.h>
#include <cstdint>

namespace TEE_CLIENT {
enum ErrorCode {
    Success,
    InvalidParam,
    RewriteForbid,
    MemAllocFailed,
    GenericError,
    TeeNotReady,
    TaInvalidArguments,
    TaItemNotfound,
    TaMemAllocFailed,
    TaCmdNotSupported,
    TaNotReady,
    TaAccessDenied,
    SessionInvalid,
    TaGenericError,
    GetHRLifeCycleFailed = 30,
    ParserP12Failed
};
/**
 * @brief Convert TEE_Result to ErrorCode
 * @param [in] result TEEC_Result
 *
 * @return TEEC_Result value mapped to ErrorCode
 */
inline ErrorCode CovertTEECErrorCode(const TEEC_Result result) {
    ErrorCode status = ErrorCode::TaGenericError;
    switch (result) {
    case TEEC_SUCCESS:
        status = ErrorCode::Success;
        break;
    case TEEC_ERROR_BAD_PARAMETERS:
        status = ErrorCode::TaInvalidArguments;
        break;
    case TEEC_ERROR_OUT_OF_MEMORY:
        status = ErrorCode::TaMemAllocFailed;
        break;
    case TEEC_ERROR_ITEM_NOT_FOUND:
        status = ErrorCode::TaItemNotfound;
        break;
    case TEEC_ERROR_NOT_IMPLEMENTED:
    case TEEC_ERROR_NOT_SUPPORTED:
        status = ErrorCode::TaCmdNotSupported;
        break;
    case TEEC_ERROR_BAD_STATE:
        status = ErrorCode::TaNotReady;
        break;
    case TEEC_ERROR_ACCESS_DENIED:
        status = ErrorCode::TaAccessDenied;
        break;
    default:
        status = ErrorCode::TaGenericError;
        break;
    }
    return status;
}
}  // namespace TEE_CLIENT
