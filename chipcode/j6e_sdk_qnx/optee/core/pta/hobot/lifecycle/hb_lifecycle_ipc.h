/**
 * @file hb_lifecycle_ipc.h
 *
 * @NO{S06E08C08}
 *
 * @ASIL{B}
 *
 */
#ifndef HOBOT_LIFECYCLE_IPC_H
#define HOBOT_LIFECYCLE_IPC_H

#include <stdint.h>
#include <tee_api_types.h>

TEE_Result hsm_ipc_lifecycle_read(uint32_t *state);
TEE_Result hsm_ipc_lifecycle_write(const uint32_t state);

TEE_Result hsm_ipc_lifecycle_auth_write(
	const uint32_t state,
	uint8_t *nouce,
	uint32_t nouce_size,
	const uint8_t *iv,
	uint32_t iv_size,
	uint8_t *gmac,
	uint32_t gmac_size);

#endif