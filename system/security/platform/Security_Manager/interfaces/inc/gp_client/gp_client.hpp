/************************************************************************
 * FILE         : gp_client.h
 * SW-COMPONENT : GP-Client Application
 * DESCRIPTION  : Base Class of GP CA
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

#include "gp_client/ca_error_code.hpp"
#include "SecMLog.h"

#include <tee_client_api.h>
#include <cstring>
#include <string>
#include <vector>
#include <memory>

namespace TEE_CLIENT {
/**
 * @brief GP TA Session context
 */
struct GPTEESession {
    TEEC_Session *session;         /**< TA session object */
    TEEC_SharedMemory *shared_mem; /**< Shared memory object */
    uint32_t shared_mem_size;
};
class GPClient {
 public:
    GPClient() = delete;
    explicit GPClient(const TEEC_UUID &ta_uuid);
    virtual ~GPClient();

    /**
     * @brief Connect to TEE, initializes on TEE context on success
     *
     * @return ErrorCode::Success, on success
     * @return ErrorCode::TaMemAllocFailed, on memory allocation failure
     * @return ErrorCode::TaGenericError, something failed.
     */
    TEE_CLIENT::ErrorCode ConnectToTEE();

    /**
     * @brief Disconnect from to TEE,free the TEE context on success
     *
     * @return ErrorCode::Success always
     */
    TEE_CLIENT::ErrorCode DisconnectFromTEE();

    /**
     * @brief Checks if the TA is ready, opens a session with the TA, if session
     * is valid then TA is ready for requests.
     *
     * @return true, if TA session is valid, false otherwise
     */
    bool IsTAReady();

    /**
     * @brief Open a session to the TA
     * @param [out] session the TEE Session to initialize
     *
     * @return ErrorCode::Success, on success,
     * @return ErrorCode::TaMemAllocFailed, on allocation failure
     * @return ErrorCode::TaGenericError, something failed.
     */
    TEE_CLIENT::ErrorCode OpenSession(TEEC_Session **const session);

    /**
     * @brief Close session with the TA
     * @param [out] session the TEE Session to close
     *
     * @return ErrorCode::Success, always
     */
    TEE_CLIENT::ErrorCode CloseSession(TEEC_Session *session);

#if 0
    /**
     * @brief Invokes a command on the TA, opens a session with the TA and sends
     * a command. The command needs to be have no parameter or returns values.
     *
     * TEEC_NONE, TEEC_NONE, TEEC_NONE, TEEC_NONE
     *
     * @param [in] session the TEE Session
     * @param [in] cmdId the command to invoke
     *
     * @return ErrorCode::Success, on success
     * @return ErrorCode on error
     */
    TEE_CLIENT::ErrorCode InvokeCommand(TEEC_Session *session,
                                        const uint32_t cmd_id);

    /**
     * @brief Invokes a command on the TA
     *
     * Opens a session with the TA and sends a command. The command needs to be
     * have no parameter and just one return value.
     *
     * TEEC_VALUE_OUTPUT, TEEC_NONE, TEEC_NONE, TEEC_NONE
     *
     * @param [in] session the TEE Session
     * @param [in] cmdId the command to invoke
     * @param [out] value returned value from the command
     *
     * @return TaResult::TaSuccess, on success
     * @return TaResult on error
     */
    TEE_CLIENT::ErrorCode InvokeCommand(TEEC_Session *session,
                                        const uint32_t cmd_id, uint32_t *value);

    /**
     * @brief Invokes a command on the TA
     *
     * Opens a session with the TA and sends a command. The command support
     * transmit memory data between TEE.
     *
     * TEEC_VALUE_INOUT, TEEC_VALUE_INOUT, TEEC_NONE, TEEC_MEMREF_PARTIAL_INOUT
     *
     * @param [in] tee_session the TEE Session, includs session, shared memmory,
     * shared memory size.
     * @param [in] cmdId the command to invoke
     * @param [in] params_in value passed to ta, max supprt 4 value.
     * @param [out] values_out value returned from ta, max supprt 4 value.
     * @param [in] input_vec data buffer passed to ta.
     * @param [out] output_vec data buffer returned from ta.
     *
     * @return TaResult::TaSuccess, on success
     * @return TaResult on error
     */
    TEE_CLIENT::ErrorCode InvokeCommand(struct GPTEESession &tee_session,
                                        const uint32_t cmd_id,
                                        uint32_t params_in[4],
                                        uint32_t values_out[4],
                                        std::vector<uint8_t> &input_vec,
                                        std::vector<uint8_t> &output_vec);
#endif

    /**
     * @brief Invokes a command on the TA
     *
     * Opens a session with the TA and sends a command. The command support
     * transmit memory data between TEE.
     *
     * TEEC_VALUE_INOUT, TEEC_VALUE_INOUT, TEEC_NONE, TEEC_NONE
     *
     * @param [in] tee_session the TEE Session, includs session, shared memmory,
     * shared memory size.
     * @param [in] cmdId the command to invoke
     * @param [in] params_in value passed to ta, max supprt 4 value.
     * @param [out] values_out value returned from ta, max supprt 4 value.
     *
     * @return TaResult::TaSuccess, on success
     * @return TaResult on error
     */
    TEE_CLIENT::ErrorCode InvokeCommand(struct GPTEESession &session,
                                        const uint32_t cmd_id,
                                        uint32_t params_in[4],
                                        uint32_t values_out[4]);

    /**
     * @brief Invokes a command on the TA
     *
     * Opens a session with the TA and sends a command. The command support
     * transmit memory data between TEE.
     *
     * TEEC_VALUE_INOUT, TEEC_VALUE_INOUT, TEEC_NONE, TEEC_MEMREF_PARTIAL_INPUT
     *
     * @param [in] tee_session the TEE Session, includs session, shared memmory,
     * shared memory size.
     * @param [in] cmdId the command to invoke
     * @param [in] input_vec data buffer passed to ta.
     *
     * @return TaResult::TaSuccess, on success
     * @return TaResult on error
     */
    TEE_CLIENT::ErrorCode InvokeCommand(struct GPTEESession &tee_session,
                                        const uint32_t cmd_id,
                                        uint32_t params_in[4],
                                        uint32_t values_out[4],
                                        const std::vector<uint8_t> &input_vec);

    /**
     * @brief Invokes a command on the TA
     *
     * Opens a session with the TA and sends a command. The command support
     * transmit memory data between TEE.
     *
     * TEEC_VALUE_INOUT, TEEC_VALUE_INOUT, TEEC_MEMREF_PARTIAL_OUTPUT
     *
     * @param [in] tee_session the TEE Session, includs session, shared memmory,
     * shared memory size.
     * @param [in] cmdId the command to invoke
     * @param [in] params_in value passed to ta, max supprt 4 value.
     * @param [out] values_out value returned from ta, max supprt 4 value.
     * @param [out] output_vec data buffer returned from ta.
     *
     * @return TaResult::TaSuccess, on success
     * @return TaResult on error
     */
    TEE_CLIENT::ErrorCode InvokeCommand(struct GPTEESession &tee_session,
                                        const uint32_t cmd_id,
                                        uint32_t params_in[4],
                                        uint32_t values_out[4],
                                        std::vector<uint8_t> &output_vec);

    /**
     * @brief Allocate shared memory between CA and TA.
     *
     * @param [in] session the TEE Session to allocate memory
     * @param [in] size the size of allocated memory
     * @param [out] shared_mem shared memory ptr.
     *
     * @return ErrorCode::Success, on success
     * @return ErrorCode on error
     */
    TEE_CLIENT::ErrorCode AllocateSharedMem(
        const TEEC_Session *const session, TEEC_SharedMemory **const shared_mem,
        const uint32_t size);

    /**
     * @brief Free shared memory between CA and TA.
     *
     * @param [in] shared_mem shared memory ptr.
     *
     * @return ErrorCode::Success
     */
    TEE_CLIENT::ErrorCode FreeSharedMem(TEEC_SharedMemory *const shared_mem);

 private:
    TEEC_UUID ta_uuid_ = {};
    TEEC_Context *tee_context_ = nullptr;
};
}  // namespace TEE_CLIENT
