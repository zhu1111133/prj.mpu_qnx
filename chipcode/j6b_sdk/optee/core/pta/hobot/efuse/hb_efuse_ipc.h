/**
 * @file hb_efuse_ipc.h
 *
 * @NO{S06E08C09}
 *
 * @ASIL{B}
 *
 */
#ifndef HOBOT_EFUSE_IPC_H
#define HOBOT_EFUSE_IPC_H

#include <stdint.h>
#include <tee_api_types.h>

TEE_Result hsm_ipc_efuse_read(const uint32_t bank, uint32_t *value);
TEE_Result hsm_ipc_efuse_write(const uint32_t bank, const uint32_t value);
TEE_Result hsm_ipc_efuse_lock(const uint32_t bank);
TEE_Result hsm_ipc_efuse_get_lock_status(const uint32_t bank, uint32_t *status);
TEE_Result hsm_ipc_efuse_get_perm(const uint32_t bank, uint32_t *perm);

TEE_Result hsm_ipc_efuse_destroy_key(
	const uint8_t *nouce,
	uint32_t nouce_size,
	const uint8_t *iv,
	uint32_t iv_size,
	const uint8_t *gmac,
	uint32_t gmac_size);
TEE_Result hsm_ipc_efuse_host_anti_write(
	const uint32_t anti_num,
	const uint8_t *nouce,
	uint32_t nouce_size,
	const uint8_t *iv,
	uint32_t iv_size,
	const uint8_t *gmac,
	uint32_t gmac_size);
TEE_Result hsm_ipc_efuse_host_anti_read(uint32_t *anti_num);

TEE_Result hsm_ipc_efuse_set_autodebug(void);
TEE_Result hsm_ipc_efuse_set_normal(void);

TEE_Result hsm_ipc_efuse_hsm_anti_read(uint32_t *anti_num, uint8_t *header, uint32_t length, bool efuse);
TEE_Result hsm_ipc_efuse_hsm_anti_update(uint8_t *header, uint32_t length);

#endif
