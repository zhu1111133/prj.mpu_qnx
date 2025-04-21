/************************************************************************
 * FILE         : gp_client.cpp
 * SW-COMPONENT : GP CA
 * DESCRIPTION  : GP Client Application Implementation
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

#include "gp_client/gp_client.hpp"
#include "gp_client/ca_error_code.hpp"

#include <sys/mman.h>
#include <array>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <string>

namespace TEE_CLIENT {

GPClient::GPClient(const TEEC_UUID &ta_uuid) {
    memcpy(&ta_uuid_, &ta_uuid, sizeof(TEEC_UUID));
    const TEE_CLIENT::ErrorCode result = ConnectToTEE();
    if (ErrorCode::Success != result) {
        /* TEE context initialization failed; notify object creation failure */
        SECM_LOG_E() << ("TEE connection failed!");
    }
}

GPClient::~GPClient() { DisconnectFromTEE(); }

TEE_CLIENT::ErrorCode GPClient::ConnectToTEE() {
    /* check if TEE context already exists */
    if (nullptr != tee_context_) {
        SECM_LOG_I() << ("Already connected to TEE");
        return ErrorCode::Success;
    }
    /* allocate context object */
    tee_context_ = static_cast<TEEC_Context *>(malloc(sizeof(TEEC_Context)));
    if (nullptr == tee_context_) {
        SECM_LOG_E() << ("Memory allocation failed.");
        return ErrorCode::MemAllocFailed;
    }
    TEEC_Result res = TEEC_ERROR_GENERIC;
    /* initialize TEE context */
    res = TEEC_InitializeContext(nullptr, tee_context_);
    if (TEEC_SUCCESS != res) {
        SECM_LOG_E() << "TEEC_InitializeContext failed with ("
                     << ara::log::HexFormat(res) << ")";
        if (tee_context_ != nullptr) {
            free(tee_context_);
            tee_context_ = nullptr;
        }
        return ErrorCode::TeeNotReady;
    }
    SECM_LOG_I() << ("Connected to TEE.");
    return ErrorCode::Success;
}

TEE_CLIENT::ErrorCode GPClient::DisconnectFromTEE() {
    /* check if TEE context exists */
    if (nullptr == tee_context_) {
        SECM_LOG_I() << ("Not connected to TEE");
    } else {
        TEEC_FinalizeContext(tee_context_);
        free(tee_context_);
        tee_context_ = nullptr;
    }
    SECM_LOG_I() << ("Disconnected from TEE.");
    return ErrorCode::Success;
}

bool GPClient::IsTAReady() {
    TEE_CLIENT::ErrorCode result = ErrorCode::TaGenericError;
    bool is_ready = false;
    GPTEESession ta_session = {nullptr, nullptr, 0}; /* GP TA Session info */
    /* check if a valid session can be opened */
    result = OpenSession(&ta_session.session);
    if (ErrorCode::Success == result) {
        /* valid TA session can be opened */
        is_ready = true;
        /* close the session */
        CloseSession(ta_session.session);
    } else {
        SECM_LOG_E() << ("TA not ready.");
    }
    return is_ready;
}

TEE_CLIENT::ErrorCode GPClient::OpenSession(TEEC_Session **const session) {
    TEEC_Result result = TEEC_ERROR_GENERIC;
    TEEC_Session *sess = nullptr;
    /* allocate session object */
    sess = static_cast<TEEC_Session *>(malloc(sizeof(TEEC_Session)));
    if (nullptr == sess) {
        SECM_LOG_E() << ("Memory allocation failed.");
        *session = nullptr;
        return ErrorCode::MemAllocFailed;
    }
    uint32_t return_origin = 0xFFFFFFFF;
    /* open session to the TA */
    result = TEEC_OpenSession(tee_context_, sess, &ta_uuid_, TEEC_LOGIN_PUBLIC,
                              nullptr, nullptr, &return_origin);
    if (TEEC_SUCCESS != result) {
        SECM_LOG_E() << "TEEC_OpenSession failed with code ("
                     << ara::log::HexFormat(result) << ") origin ("
                     << ara::log::HexFormat(return_origin);
        free(sess);
        *session = nullptr;
    } else {
        *session = sess;
        SECM_LOG_I() << ("TEE Session Opened Successfully.");
    }
    return TEE_CLIENT::CovertTEECErrorCode(result);
}

TEE_CLIENT::ErrorCode GPClient::CloseSession(TEEC_Session *const session) {
    /* close TA session */
    TEEC_CloseSession(session);
    if (nullptr != session) {
        free(session);
    }
    SECM_LOG_I() << ("TEE Session closed.");
    return ErrorCode::Success;
}

/* Allocate shared memory for HLOS <-> TA communication */
TEE_CLIENT::ErrorCode GPClient::AllocateSharedMem(
    const TEEC_Session *const session, TEEC_SharedMemory **const shared_mem,
    const uint32_t size) {
    /* check if TEE Session exists */
    if (nullptr == session) {
        SECM_LOG_E() << ("Session does not exist");
        return ErrorCode::SessionInvalid;
    }
    TEEC_SharedMemory *mem = nullptr;
    /* allocate object */
    mem = (TEEC_SharedMemory *)malloc(sizeof(TEEC_SharedMemory));  // NOLINT
    if (nullptr == mem) {
        SECM_LOG_E() << ("Memory allocation failed");
        return ErrorCode::MemAllocFailed;
    }
    TEEC_Result result = TEEC_ERROR_GENERIC;
    /* initialize the Shared Memory buffers */
    mem->size = size;
    mem->flags = TEEC_MEM_INPUT | TEEC_MEM_OUTPUT;
    /* allocate the underlying memory buffer. */
    result = TEEC_AllocateSharedMemory(tee_context_, mem);
    if (TEEC_SUCCESS != result) {
        SECM_LOG_E() << "TEEC_AllocateSharedMemory failed ("
                     << ara::log::HexFormat(result) << ")";
        /* cleanup */
        free(mem);
        mem = nullptr;
    } else {
        /* initialize buffer to all 0's */
        memset(mem->buffer, 0x0, mem->size);
        *shared_mem = mem;
    }
    return TEE_CLIENT::CovertTEECErrorCode(result);
}

TEE_CLIENT::ErrorCode GPClient::FreeSharedMem(
    TEEC_SharedMemory *const shared_mem) {
    // sanity check
    if (nullptr != shared_mem) {
        TEEC_ReleaseSharedMemory(shared_mem);
        free(shared_mem);
    }
    return ErrorCode::Success;
}

#if 0
/* send a command to the TA */
TEE_CLIENT::ErrorCode GPClient::InvokeCommand(TEEC_Session *session,
                                              const uint32_t cmd_id) {
    SECM_LOG_D() << "Invoking command :" << cmd_id;
    if (nullptr == session) {
        SECM_LOG_E() << ("Invalid TA session");
        return ErrorCode::SessionInvalid;
    }
    uint32_t return_origin = 0xFFFFFFFF;
    TEEC_Operation operation = {};
    /* setup command arguments */
    memset(&operation, 0, sizeof(operation));
    operation.paramTypes = TEEC_PARAM_TYPES(TEEC_NONE, TEEC_NONE, TEEC_NONE,
                                            TEEC_NONE);
    /* invoke command */
    const uint32_t res = TEEC_InvokeCommand(session, cmd_id, &operation,
                                            &return_origin);
    if (TEEC_SUCCESS != res) {
        SECM_LOG_E() << "TEEC_InvokeCommand failed res:("
                     << ara::log::HexFormat(res) << ")";
    }
    return TEE_CLIENT::CovertTEECErrorCode(res);
}

/* send a command to the TA */
TEE_CLIENT::ErrorCode GPClient::InvokeCommand(
    struct GPTEESession &tee_session, const uint32_t cmd_id,
    uint32_t params_in[4], uint32_t values_out[4],
    std::vector<uint8_t> &input_vec, std::vector<uint8_t> &output_vec) {
    SECM_LOG_D() << "Invoking command :" << cmd_id;
    if (nullptr == tee_session.session || nullptr == tee_session.shared_mem ||
        input_vec.size() > tee_session.shared_mem_size) {
        SECM_LOG_E() << ("Invalid Input parameter");
        return ErrorCode::TaInvalidArguments;
    }
    uint32_t return_origin = 0xFFFFFFFF;
    TEEC_Operation operation = {};
    /* setup command arguments */
    memset(&operation, 0, sizeof(operation));
    operation.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INOUT, TEEC_VALUE_INOUT,
                                            TEEC_VALUE_INPUT,
                                            TEEC_MEMREF_PARTIAL_INOUT);
    operation.started = 0U;
    /* set value parameters*/
    operation.params[0].value.a = params_in[0];
    operation.params[0].value.b = params_in[1];
    operation.params[1].value.a = params_in[2];
    operation.params[1].value.b = params_in[3];
    /* set mem ref parameters*/
    memcpy(tee_session.shared_mem->buffer, input_vec.data(), input_vec.size());
    operation.params[3].memref.parent = tee_session.shared_mem;
    operation.params[3].memref.offset = 0U;
    operation.params[3].memref.size = input_vec.size();
    /* GP Will update the memref size when using inout, use param[3] to
     * store buffer size
     */
    operation.params[2].value.a = (uint32_t)input_vec.size();
    /* invoke command */
    const uint32_t res = TEEC_InvokeCommand(tee_session.session, cmd_id,
                                            &operation, &return_origin);
    if (TEEC_SUCCESS != res) {
        SECM_LOG_E() << "TEEC_InvokeCommand failed res:("
                     << ara::log::HexFormat(res) << ")";
    } else {
        /* set return value */
        values_out[0] = operation.params[0].value.a;
        values_out[1] = operation.params[0].value.b;
        values_out[2] = operation.params[1].value.a;
        values_out[3] = operation.params[1].value.b;
        /* set return mem ref buffer */
        output_vec.assign(
            static_cast<uint8_t *>(tee_session.shared_mem->buffer),
            static_cast<uint8_t *>(tee_session.shared_mem->buffer) +
                (uint32_t)operation.params[3].memref.size);
    }
    return TEE_CLIENT::CovertTEECErrorCode(res);
}
#endif

/* send a command to the TA */
TEE_CLIENT::ErrorCode GPClient::InvokeCommand(struct GPTEESession &tee_session,
                                              const uint32_t cmd_id,
                                              uint32_t params_in[4],
                                              uint32_t values_out[4]) {
    SECM_LOG_D() << "Invoking command :" << cmd_id;
    if (nullptr == tee_session.session) {
        SECM_LOG_E() << ("Invalid Input parameter");
        return ErrorCode::TaInvalidArguments;
    }

    uint32_t return_origin = 0xFFFFFFFF;
    TEEC_Operation operation = {};
    /* setup command arguments */
    memset(&operation, 0, sizeof(operation));
    operation.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INOUT, TEEC_VALUE_INOUT,
                                            TEEC_NONE, TEEC_NONE);
    operation.started = 0U;
    /* set value parameters*/
    operation.params[0].value.a = params_in[0];
    operation.params[0].value.b = params_in[1];
    operation.params[1].value.a = params_in[2];
    operation.params[1].value.b = params_in[3];
    /* invoke command */
    const uint32_t res = TEEC_InvokeCommand(tee_session.session, cmd_id,
                                            &operation, &return_origin);
    if (TEEC_SUCCESS != res) {
        SECM_LOG_E() << "TEEC_InvokeCommand failed res:("
                     << ara::log::HexFormat(res) << ")";
    } else {
        /* set return value */
        values_out[0] = operation.params[0].value.a;
        values_out[1] = operation.params[0].value.b;
        values_out[2] = operation.params[1].value.a;
        values_out[3] = operation.params[1].value.b;
    }
    return TEE_CLIENT::CovertTEECErrorCode(res);
}

/* send a command to the TA */
TEE_CLIENT::ErrorCode GPClient::InvokeCommand(
    struct GPTEESession &tee_session, const uint32_t cmd_id,
    uint32_t params_in[4], uint32_t values_out[4],
    const std::vector<uint8_t> &input_vec) {
    SECM_LOG_D() << "Invoking Command :" << cmd_id << "input data";
    if (nullptr == tee_session.session || nullptr == tee_session.shared_mem ||
        input_vec.size() > tee_session.shared_mem_size) {
        SECM_LOG_E() << ("Invalid Input parameter");
        return ErrorCode::TaInvalidArguments;
    }
    uint32_t return_origin = 0xFFFFFFFF;
    TEEC_Operation operation = {};
    /* setup command arguments */
    memset(&operation, 0, sizeof(operation));
    operation.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INOUT, TEEC_VALUE_INOUT,
                                            TEEC_NONE,
                                            TEEC_MEMREF_PARTIAL_INPUT);
    operation.started = 0U;
    /* set value parameters*/
    operation.params[0].value.a = params_in[0];
    operation.params[0].value.b = params_in[1];
    operation.params[1].value.a = params_in[2];
    operation.params[1].value.b = params_in[3];
    /* set mem ref parameters*/
    memcpy(tee_session.shared_mem->buffer, input_vec.data(), input_vec.size());
    operation.params[3].memref.parent = tee_session.shared_mem;
    operation.params[3].memref.offset = 0U;
    operation.params[3].memref.size = input_vec.size();
    /* GP Will update the memref size when using inout, use param[3] to
     * store buffer size
     */
    // operation.params[2].value.a = (uint32_t)input_vec.size();
    /* invoke command */
    const uint32_t res = TEEC_InvokeCommand(tee_session.session, cmd_id,
                                            &operation, &return_origin);
    if (TEEC_SUCCESS != res) {
        SECM_LOG_E() << "TEEC_InvokeCommand failed res:("
                     << ara::log::HexFormat(res) << ")";
    } else {
        /* set return value */
        values_out[0] = operation.params[0].value.a;
        values_out[1] = operation.params[0].value.b;
        values_out[2] = operation.params[1].value.a;
        values_out[3] = operation.params[1].value.b;
    }
    return TEE_CLIENT::CovertTEECErrorCode(res);
}

/* send a command to the TA */
TEE_CLIENT::ErrorCode GPClient::InvokeCommand(
    struct GPTEESession &tee_session, const uint32_t cmd_id,
    uint32_t params_in[4], uint32_t values_out[4],
    std::vector<uint8_t> &output_vec) {
    SECM_LOG_D() << "Invoking Command :" << cmd_id << "output data";
    if (nullptr == tee_session.session || nullptr == tee_session.shared_mem) {
        SECM_LOG_E() << ("Invalid Input parameter");
        return ErrorCode::TaInvalidArguments;
    }
    uint32_t return_origin = 0xFFFFFFFF;
    TEEC_Operation operation = {};
    /* setup command arguments */
    memset(&operation, 0, sizeof(operation));
    operation.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INOUT, TEEC_VALUE_INOUT,
                                            TEEC_NONE,
                                            TEEC_MEMREF_PARTIAL_OUTPUT);
    operation.started = 0U;
    /* set value parameters*/
    operation.params[0].value.a = params_in[0];
    operation.params[0].value.b = params_in[1];
    operation.params[1].value.a = params_in[2];
    operation.params[1].value.b = params_in[3];
    /* set mem ref parameters*/
    operation.params[3].memref.parent = tee_session.shared_mem;
    operation.params[3].memref.offset = 0U;
    operation.params[3].memref.size = 4096U;
    /* invoke command */
    const uint32_t res = TEEC_InvokeCommand(tee_session.session, cmd_id,
                                            &operation, &return_origin);
    if (TEEC_SUCCESS != res) {
        SECM_LOG_E() << "TEEC_InvokeCommand failed res:("
                     << ara::log::HexFormat(res) << ")";
    } else {
        /* set return value */
        values_out[0] = operation.params[0].value.a;
        values_out[1] = operation.params[0].value.b;
        values_out[2] = operation.params[1].value.a;
        values_out[3] = operation.params[1].value.b;
        /* set return mem ref buffer */
        output_vec.assign(
            static_cast<uint8_t *>(tee_session.shared_mem->buffer),
            static_cast<uint8_t *>(tee_session.shared_mem->buffer) +
                (uint32_t)operation.params[3].memref.size);
    }
    return TEE_CLIENT::CovertTEECErrorCode(res);
}
}  // namespace TEE_CLIENT
