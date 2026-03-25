// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2018, Linaro Limited
 */
/**
 * @file hb_km_secure_key.h
 *
 * @NO{S06E05C01}
 * @ASIL{B}
 */

#ifndef __HB_KM_SECURE_KEY_H__
#define __HB_KM_SECURE_KEY_H__
#include <kernel/mutex.h>
#include <hsm_km_format.h>
#include <hsm_key_manager.h>
/**
 * @def HOBOT_KM_KEK_SIZE
 * Size of kek in optee
 */
#define HOBOT_KM_KEK_SIZE 32
/**
 * @def HOBOT_KM_KEK_IV_SIZE
 * Size of Initial value for kek in optee
 */
#define HOBOT_KM_KEK_IV_SIZE 32u
/* NA Reserve for future */
#define HOBOT_KM_AES_BLOCK_SIZE 16

TAILQ_HEAD(hobot_km_ctx_head, hobot_km_entry);

/**
 * @struct hobot_km_kek
 * @brief Describe kek in optee
 * @NO{S06E05C01}
 */
struct hobot_km_kek {
	bool is_init;  /**< kek generate or not */
	uint32_t key_id; /**< key id of kek*/
	uint8_t key[HOBOT_KM_KEK_SIZE]; /**< key material of kek */
	uint8_t iv[HOBOT_KM_KEK_IV_SIZE]; /**< iv when using kek */
};

/**
 * @struct hobot_km_entry
 * @brief Describe a key in ta
 * @NO{S06E05C01}
 */
struct hobot_km_entry {
	int64_t optee_key_id;
	uint8_t  desc_str[HB_MAX_PATH_LEN];	/**< key name string */
	uint32_t key_size; /**< key length in bit */
	uint32_t key_type; /**< key type */
	uint32_t curve_type; /**< ecc curve type */
	int64_t hsm_key_id; /**< key id from hsm */
	uint8_t  *key_data;
	uint32_t data_len;
	uint32_t ref_count;
	hb_key_perm perm; /**< key rights */
	uint32_t part_id;  /**< partition id or vm id */
	struct hsm_key_obj  key_obj;
	uint8_t key_workspace;
	uint8_t reserved[3];
	uint8_t tag[16];
	TAILQ_ENTRY(hobot_km_entry) link; /**< list of key in optee */
};

struct hobot_km_base_info {
	int64_t key_id; /**< key id from hsm */
	uint8_t  desc_str[HB_MAX_PATH_LEN];	/**< key name string */
	uint32_t key_size; /**< key length in bit */
	uint32_t key_type; /**< key type */
	uint32_t curve_type; /**< ecc curve type */
};

#define HOBOT_KM_BASE_INFO_SIZE sizeof(struct hobot_km_base_info)

/**
 * @struct hobot_km_ctx
 * @brief Describe contex of km ta
 * @NO{S06E05C01}
 */
struct hobot_km_ctx {
	bool is_open; /**< km session open or not */
	struct hobot_km_kek kek; /**< kek in optee */
	struct hobot_km_ctx_head key_ctxes; /**< use for key list */
	struct mutex key_mutex; /**< lock when add or delete a key */
	struct mutex keylist_mutex; /**< lock when use keylist */
};

TEE_Result hobot_km_get_448_prikey(struct montgomery_keypair *key, uint32_t key_type);
TEE_Result hobot_km_get_448_pubkey(struct montgomery_public_key *key, uint32_t key_type);
TEE_Result hobot_km_add_key_entry(int64_t key_id, uint8_t *desc, uint32_t key_bit_len,
				  uint32_t key_type, uint32_t part_id, int64_t *optee_key_id);
TEE_Result hobot_km_add_key_entry_full(int64_t key_id, uint8_t *desc, uint32_t key_bit_len,
				uint32_t key_type, uint32_t part_id, int64_t *optee_key_id,
				uint8_t key_workspace, struct hsm_key_obj *key_obj);
int64_t hobot_km_trans_opteekeyid2hsmkeyid(uint32_t optee_keyid);
int64_t hobot_km_trans_opteekeyid2hsmkeyidwithmagic(uint32_t optee_keyid);
TEE_Result hobot_km_suspend(void);
TEE_Result hobot_km_resume(void);

#endif /* __HB_KM_SECURE_KEY_H__ */
