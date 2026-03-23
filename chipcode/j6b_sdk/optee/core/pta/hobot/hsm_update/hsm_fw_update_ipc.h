/**
 * @file hsm_fw_update_ipc.h
 *
 * @NO{S06E08C11}
 *
 * @ASIL{B}
 *
 */
#ifndef HSM_FW_UPDATE_IPC_H
#define HSM_FW_UPDATE_IPC_H

#include <stdint.h>
#include <tee_api_types.h>
#include <crypto/crypto.h>
#include <crypto/crypto_impl.h>

TEE_Result hsm_ipc_fw_update_init(uint32_t fw_type, uint8_t* cert_addr, uint32_t cert_size,
    uint8_t* hsm_fw_addr, uint32_t hsm_fw_size, uint8_t* nouce_addr, uint32_t *nouce_size);
TEE_Result hsm_ipc_fw_update_auth(uint32_t fw_type, uint8_t *sig_addr, uint32_t sig_size);
TEE_Result hsm_ipc_fw_update_recrypt(uint32_t fw_type, uint8_t *fw_buf, uint32_t fw_size);
TEE_Result hsm_ipc_fw_update_load_rca2hsm(uint8_t *rca_buf, uint32_t rca_size);

#endif
