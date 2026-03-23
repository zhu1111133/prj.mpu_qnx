/**
 * @file host_fw_prov_ipc.h
 *
 * @NO{S06E08C11}
 *
 * @ASIL{B}
 *
 */
#ifndef HOST_FW_PROV_IPC_H
#define HOST_FW_PROV_IPC_H

#include <stdint.h>
#include <tee_api_types.h>

TEE_Result host_ipc_prov_efusemap(uint8_t *efusemap_buf, uint32_t efusemap_bufsize);
TEE_Result host_ipc_prov_finish(uint8_t *efusemap_buf, uint32_t efusemap_bufsize);
TEE_Result host_ipc_prov_set_mode(uint32_t mode);
TEE_Result host_ipc_prov_get_chipmode(uint32_t *mode);
TEE_Result host_ipc_prov_get_provsta(uint32_t *provsta);
#endif
