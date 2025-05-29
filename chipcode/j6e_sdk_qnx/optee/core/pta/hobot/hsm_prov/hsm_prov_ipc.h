/**
 * @file hsm_fw_prov_ipc.h
 *
 * @NO{S06E08C11}
 *
 * @ASIL{B}
 *
 */
#ifndef HSM_FW_PROV_IPC_H
#define HSM_FW_PROV_IPC_H

#include <stdint.h>
#include <tee_api_types.h>

TEE_Result hsm_ipc_prov_key(void);
TEE_Result hsm_ipc_prov_fw_finish(void);
TEE_Result hsm_ipc_prov_set_mode(uint32_t mode);
TEE_Result hsm_ipc_prov_disable_fakemode(void);

#endif
